// Runs the sketch itself against a pretend cable. Runs on a computer: tests/run.sh
#include <cstdio>
#include <cstdlib>
#include <initializer_list>

#include "grain_probe.ino"

uint32_t fakeMs = 0;
bool cableOn = false;
std::vector<FakeProbe> fakeProbes;
static int hand = -1;             // the order in which somebody holds the sensors, or -1 for nobody
static std::vector<int> order;    // order[0] is the lowest sensor's place in fakeProbes

void fakePowerLost() {
  for (FakeProbe& p : fakeProbes) { memcpy(p.pad, p.kept, 3); p.measured = 0x0550; }
}
// A hand warms the sensor that is asked for by a sixteenth of a degree a second. The person moves on
// when the green light has said that it was found: here, when it is 1.5 degrees warmer.
void fakeTick() {
  static uint32_t last = 0;
  if (hand < 0) { last = fakeMs; return; }
  while (fakeMs - last >= 1000) {
    last += 1000;
    if (hand < static_cast<int>(order.size())) {
      FakeProbe& p = fakeProbes[order[hand]];
      if (++p.raw >= 400 + 32) hand++;
    }
  }
}

static int failures = 0;
#define CHECK(x) do { if (!(x)) { std::printf("FAILED line %d: %s\n", __LINE__, #x); failures++; } } while (0)
using namespace sensorlink;

static void cable(size_t n) {
  fakeProbes.clear();
  for (size_t i = 0; i < n; i++) {
    FakeProbe p;
    const uint8_t a[8] = {0x28, uint8_t(i * 37 + 1), 2, 3, 4, 5, 6, 0};
    memcpy(p.address, a, 8);
    p.address[7] = OneWire::crc8(a, 7);
    fakeProbes.push_back(p);
  }
}
static void set(int place, float c) { fakeProbes[order[place - 1]].raw = static_cast<int16_t>(c * 16); }
static Report hour(uint32_t waitMs = 3600000) {
  delay(waitMs);
  Report r;
  measure(r, 25);
  CHECK(!cableOn);  // no power stays on the cable
  return r;
}

int main() {
  // A new cable: the sensors come in any order, and a hand gives them their places
  cable(5);
  order = {3, 0, 4, 1, 2};
  setup();
  hand = 0;
  Report r = hour(0);
  hand = -1;
  CHECK(r.values.get(kSensorFault, 9) == 0);
  for (int i = 0; i < 5; i++) CHECK((fakeProbes[order[i]].kept[0] & 0x0F) == i + 1 && fakeProbes[order[i]].kept[1] == 0x55);

  for (int i = 1; i <= 5; i++) set(i, 28 + i);
  r = hour();
  CHECK(r.values.count == 8 && r.values.list[0].code == kWarmest && r.values.list[0].value == 330);
  CHECK(r.values.get(kDepth1, 0) == 290 && r.values.get(kDepth3, 0) == 310 && r.values.get(kDepth5, 0) == 330);
  CHECK(r.values.get(kAlarm, 9) == 0 && r.values.get(kSensorFault, 9) == 0);

  // A hot spot at the second place: only after the delay
  set(2, 43);
  for (int h = 0; h < 12; h++) { r = hour(); CHECK(r.values.get(kAlarm, 9) == 0); }
  r = hour();
  CHECK(r.values.get(kAlarm, 9) == 1 && r.values.get(kWarmest, 0) == 430 && r.values.get(kDepth2, 0) == 430);
  set(2, 30);
  r = hour();
  CHECK(r.values.get(kAlarm, 9) == 0);

  // One sensor fails: the others go on, and nothing is made up
  fakeProbes[order[2]].damaged = true;
  r = hour();
  CHECK(r.values.count == 7 && r.values.get(kDepth3, -1) == -1 && r.values.get(kDepth4, 0) == 320 && r.values.get(kSensorFault, 0) == 1);
  fakeProbes[order[2]].damaged = false;
  // One is gone altogether, also the highest
  const std::vector<FakeProbe> whole = fakeProbes;
  fakeProbes.erase(fakeProbes.begin() + order[4]);
  r = hour();
  CHECK(r.values.get(kSensorFault, 0) == 1 && r.values.get(kDepth5, -1) == -1 && r.values.get(kDepth1, 0) == 290);
  // Two with the same number
  fakeProbes = whole;
  memcpy(fakeProbes[order[1]].kept, fakeProbes[order[0]].kept, 3);
  fakePowerLost();
  r = hour();
  CHECK(r.values.get(kSensorFault, 0) == 1);
  // A cut cable
  fakeProbes.clear();
  r = hour();
  CHECK(r.values.count == 1 && r.values.get(kSensorFault, 0) == 1);

  // A slow rise of one degree a day at one depth, far below the fixed limit
  fakeProbes = whole;
  for (int i = 1; i <= 5; i++) set(i, 25);
  bool warned = false;
  for (int h = 0; h < 24 * 9; h++) { set(4, 25 + h / 24.0f); r = hour(3600000 - 5 * 850); warned = warned || r.values.get(kAlarm, 9) == 1; }
  CHECK(warned && r.values.get(kWarmest, 0) < 400);

  // Without a hand it gives up, writes nothing, and still tells the warmest
  cable(3);
  order = {0, 1, 2};
  numberIfNeeded();
  CHECK(fakeProbes[0].kept[0] == 0x4B && fakeProbes[1].kept[0] == 0x4B && !cableOn);
  r = hour();
  CHECK(r.values.count == 3 && r.values.get(kWarmest, 0) == 250 && r.values.get(kSensorFault, 0) == 1);
  // Copies of the chip that forget: never a depth that may be wrong
  for (FakeProbe& p : fakeProbes) p.forgets = true;
  hand = 0;
  numberIfNeeded();
  hand = -1;
  r = hour();
  CHECK(r.values.count == 3 && r.values.get(kSensorFault, 0) == 1);
  // A cable that has its numbers is left alone
  fakeProbes = whole;
  const uint32_t before = fakeMs;
  numberIfNeeded();
  CHECK(fakeMs - before < 10000);

  std::printf(failures ? "%d checks failed\n" : "Sketch: all checks passed\n", failures);
  return failures ? EXIT_FAILURE : EXIT_SUCCESS;
}
