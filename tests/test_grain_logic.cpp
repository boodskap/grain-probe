// Checks the grain probe's decisions. Runs on a computer: tests/run.sh
#include <cstdio>
#include <cstdlib>
#include <initializer_list>

#include "../firmware/grain_probe/grain_logic.h"

static int failures = 0;
#define CHECK(x) do { if (!(x)) { std::printf("FAILED line %d: %s\n", __LINE__, #x); failures++; } } while (0)
using namespace grain;
constexpr uint32_t kHour = 3600000;

int main() {
  // The datasheet's own examples
  CHECK(tenths(0x0191) == 251 && tenths(0x00A2) == 101 && tenths(0x0008) == 5 && tenths(0) == 0);
  CHECK(tenths(static_cast<int16_t>(0xFFF8)) == -5 && tenths(static_cast<int16_t>(0xFE6F)) == -251);

  // Marks survive the way there and back, and nothing else is taken for one
  for (uint8_t of = 1; of <= 5; of++)
    for (uint8_t p = 1; p <= of; p++) {
      Mark m; m.place = p; m.of = of;
      const Mark r = readMark(firstByte(m), secondByte(m));
      CHECK(r.place == p && r.of == of);
    }
  CHECK(readMark(0x4B, 0x46).place == 0 && readMark(0xFF, 0xFF).place == 0 && readMark(0, 0).place == 0);
  CHECK(readMark(0xA0, 0x55).place == 0 && readMark(0xA4, 0x53).place == 0 && readMark(0xA6, 0x56).place == 0);

  // The hand
  const int16_t before[] = {250, 252, 249};
  const bool all[] = {true, true, true}, two[] = {true, false, true};
  { const int16_t now[] = {251, 252, 250}; CHECK(warmedByHand(before, now, all, 3) == -1); }
  { const int16_t now[] = {251, 270, 250}; CHECK(warmedByHand(before, now, all, 3) == 1); }
  { const int16_t now[] = {251, 290, 268}; CHECK(warmedByHand(before, now, two, 3) == 2); }  // 1 has its number
  { const int16_t now[] = {268, 270, 267}; CHECK(warmedByHand(before, now, all, 3) == -1); }  // the sun came out
  { const int16_t now[] = {251, 290, kNone}; CHECK(warmedByHand(before, now, all, 3) == 1); }

  // Too warm has to last, also across the end of millis()
  for (const uint32_t start : {0u, 0xFFFFFFFFu - 5 * kHour}) {
    TooWarm w;
    for (uint32_t h = 0; h < 12; h++) CHECK(!w.read(420, start + h * kHour, 400, 12 * kHour));
    CHECK(w.read(420, start + 12 * kHour, 400, 12 * kHour));
    CHECK(w.read(395, start + 13 * kHour, 400, 12 * kHour));   // not far enough back
    CHECK(!w.read(390, start + 14 * kHour, 400, 12 * kHour));
    CHECK(!w.read(420, start + 15 * kHour, 400, 12 * kHour));  // counts from the start again
  }
  { TooWarm w;  // stays on for 60 days, past the 49.7 days of millis()
    bool on = false;
    for (uint32_t h = 0; h < 24 * 60; h++) { const bool r = w.read(450, h * kHour, 400, 12 * kHour); if (h >= 12) CHECK(r); on = r; }
    CHECK(on); }

  // Warming: half a degree a day is 3.5 in a week and says nothing, one degree a day does
  for (const int perDay : {5, 10}) {
    Warming w;
    int16_t most = 0;
    for (uint32_t h = 0; h < 24 * 12; h++) {
      w.tick(h * kHour);
      w.read(2, static_cast<int16_t>(300 + perDay * static_cast<int>(h) / 24));
      w.read(0, 300);
      if (w.most() > most) most = w.most();
    }
    CHECK(perDay == 5 ? most < 50 && most > 25 : most >= 50 && most <= 80);
  }
  { // The sun on an uncovered sensor swings by 20 degrees every day
    Warming w;
    for (uint32_t h = 0; h < 24 * 20; h++) {
      w.tick(h * kHour);
      w.read(4, h % 24 > 8 && h % 24 < 18 ? 480 : 280);
      CHECK(w.most() == 0);
    }
  }
  { // It ends once the grain has stayed at its new temperature for a week, and cooling is no warning
    Warming w;
    for (uint32_t d = 0; d < 30; d++) {
      w.tick(d * kDay);
      w.read(1, d < 10 ? 300 : 370);
      if (d == 12) CHECK(w.most() == 70);
      if (d == 25) CHECK(w.most() == 0);
    }
    for (uint32_t d = 30; d < 45; d++) { w.tick(d * kDay); w.read(1, 250); CHECK(w.most() == 0); }
  }

  std::printf(failures ? "%d checks failed\n" : "Logic: all checks passed\n", failures);
  return failures ? EXIT_FAILURE : EXIT_SUCCESS;
}
