// What the grain probe decides: which sensor hangs where, when the grain is too warm, and when it is
// warming up. It uses no Arduino code, so it can also be tested on a computer. Times are millis(),
// and only differences are used, so it does not matter that they start again after 49 days.
#pragma once
#include <stddef.h>
#include <stdint.h>

namespace grain {

constexpr size_t kPlaces = 5;       // sensors on a cable, 1 is the lowest
constexpr int16_t kNone = INT16_MIN;
constexpr uint32_t kDay = 86400000;
constexpr int16_t kBackBy = 10;     // tenths: this far back inside before a warning ends

// Raw DS18B20 reading (sixteenths of a degree) to tenths, rounded.
inline int16_t tenths(int16_t raw) {
  const int32_t scaled = static_cast<int32_t>(raw) * 10;
  return static_cast<int16_t>((scaled + (scaled < 0 ? -8 : 8)) / 16);
}

// ---------- Where a sensor hangs ----------

// Every DS18B20 has two spare bytes that keep their value without power. The place is written there,
// with the number of sensors on the cable, so the cable itself knows them and a missing sensor is
// noticed. The upper halves tell our mark from what the maker left there (75 and 70 °C as a rule).
struct Mark {
  uint8_t place = 0;  // 1 to 5, or 0 for a sensor that has no number yet
  uint8_t of = 0;     // how many sensors the cable has
};
inline uint8_t firstByte(const Mark& m) { return static_cast<uint8_t>(0xA0 | m.place); }
inline uint8_t secondByte(const Mark& m) { return static_cast<uint8_t>(0x50 | m.of); }
inline Mark readMark(uint8_t first, uint8_t second) {
  Mark m;
  m.place = first & 0x0F;
  m.of = second & 0x0F;
  if ((first & 0xF0) != 0xA0 || (second & 0xF0) != 0x50 || !m.place || m.place > m.of || m.of > kPlaces) return Mark();
  return m;
}

// Picks the sensor that somebody holds in the hand: it has warmed by at least 1.5 °C since the start,
// and by 1 °C more than any other that is still waiting for its number. -1 for none.
inline int warmedByHand(const int16_t* before, const int16_t* now, const bool* waiting, size_t count) {
  int best = -1;
  int16_t most = kNone, second = kNone;
  for (size_t i = 0; i < count; i++) {
    if (!waiting[i] || before[i] == kNone || now[i] == kNone) continue;
    const int16_t rise = now[i] - before[i];
    if (rise > most) {
      second = most;
      most = rise;
      best = static_cast<int>(i);
    } else if (rise > second) {
      second = rise;
    }
  }
  if (best < 0 || most < 15 || (second != kNone && most - second < 10)) return -1;
  return best;
}

// ---------- Warnings ----------

// Too warm, at every reading for as long as the setting says.
class TooWarm {
 public:
  bool read(int16_t warmest, uint32_t now, int32_t limit, uint32_t forMs) {
    if (warmest <= (reached_ ? limit - kBackBy : limit)) {
      so_ = reached_ = false;
      return false;
    }
    if (!so_) {
      so_ = true;
      since_ = now;
    }
    if (now - since_ >= forMs) reached_ = true;  // remembered, because the time comes round again
    return reached_;
  }

 private:
  bool so_ = false, reached_ = false;
  uint32_t since_ = 0;
};

// Warming up over a week. It compares the coolest reading of each day, because that hides the sun on
// the roof and the heat of the day.
class Warming {
 public:
  Warming() {
    for (Place& p : places_)
      for (int16_t& d : p.days) d = kNone;
  }
  // Once a round, before the readings.
  void tick(uint32_t now) {
    if (!started_) {
      started_ = true;
      dayAt_ = now;
    }
    if (now - dayAt_ < kDay) return;
    dayAt_ = now;  // after a long silence this simply starts the next day
    for (Place& p : places_) {
      p.rise = 0;
      for (size_t i = 1; i < kDays; i++)
        if (p.days[0] != kNone && p.days[i] != kNone && p.days[0] - p.days[i] > p.rise) p.rise = p.days[0] - p.days[i];
      for (size_t i = kDays - 1; i > 0; i--) p.days[i] = p.days[i - 1];
      p.days[0] = kNone;
    }
  }
  void read(size_t place, int16_t t) {
    int16_t& today = places_[place].days[0];
    if (today == kNone || t < today) today = t;
  }
  // The most that any place has warmed within a week, in tenths. Worked out once a day.
  int16_t most() const {
    int16_t r = 0;
    for (const Place& p : places_) if (p.rise > r) r = p.rise;
    return r;
  }

 private:
  static constexpr size_t kDays = 8;  // today, and the seven days before
  struct Place {
    int16_t days[kDays];
    int16_t rise = 0;
  };
  Place places_[kPlaces];
  uint32_t dayAt_ = 0;
  bool started_ = false;
};

}  // namespace grain
