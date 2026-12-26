// A one-wire bus with pretend DS18B20 sensors on it. They remember their two spare bytes as the real
// ones do, and answer only while the cable has power.
#pragma once
#include <vector>

#include "Arduino.h"

struct FakeProbe {
  uint8_t address[8];
  int16_t raw = 400;                          // sixteenths of a degree
  bool damaged = false;                       // answers with a wrong checksum
  bool forgets = false;                       // a copy of the chip, without a lasting memory
  uint8_t kept[3] = {0x4B, 0x46, 0x7F};       // the lasting memory, as the maker leaves it
  uint8_t pad[3] = {0x4B, 0x46, 0x7F};
  int16_t measured = 0x0550;                  // 85 °C until it has measured
};
extern std::vector<FakeProbe> fakeProbes;

class OneWire {
 public:
  explicit OneWire(uint8_t) {}
  bool reset() { at_ = 0; chosen_ = nullptr; writing_ = 0; return cableOn && !fakeProbes.empty(); }
  void select(const uint8_t a[8]) {
    for (FakeProbe& p : fakeProbes) if (cableOn && !memcmp(p.address, a, 8)) chosen_ = &p;
  }
  void write(uint8_t v) {
    if (!chosen_) return;
    if (writing_) { chosen_->pad[3 - writing_--] = v; return; }
    if (v == 0x44) chosen_->measured = chosen_->raw;
    if (v == 0x4E) writing_ = 3;
    if (v == 0x48 && !chosen_->forgets) memcpy(chosen_->kept, chosen_->pad, 3);
  }
  uint8_t read() {
    if (!chosen_) return 0xFF;
    uint8_t d[9] = {uint8_t(chosen_->measured & 0xFF), uint8_t(chosen_->measured >> 8), chosen_->pad[0], chosen_->pad[1], chosen_->pad[2], 0xFF, 0, 0x10, 0};
    d[8] = crc8(d, 8) ^ (chosen_->damaged ? 1 : 0);
    return d[at_++];
  }
  void reset_search() { next_ = 0; }
  bool search(uint8_t* a) {
    if (!cableOn || next_ >= fakeProbes.size()) return false;
    memcpy(a, fakeProbes[next_++].address, 8);
    return true;
  }
  static uint8_t crc8(const uint8_t* data, uint8_t length) {
    uint8_t crc = 0;
    while (length--) {
      crc ^= *data++;
      for (int i = 0; i < 8; i++) crc = crc & 1 ? (crc >> 1) ^ 0x8C : crc >> 1;
    }
    return crc;
  }

 private:
  size_t next_ = 0;
  int at_ = 0, writing_ = 0;
  FakeProbe* chosen_ = nullptr;
};
