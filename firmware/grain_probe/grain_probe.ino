// Solar grain silo probe: Seeed XIAO nRF52840 + Wio-SX1262 + a hanging cable with up to five DS18B20.
// Shows the temperature at each depth, and says when the grain is too warm or is warming up.
// Sleeping, radio, LoRaWAN and settings are in sensor_node.h, which every sensor product shares.
#include <OneWire.h>

#include "grain_logic.h"
#include "sensor_node.h"

constexpr uint8_t PIN_CABLE = D0;        // the cable's data wire, with 4.7 k to the switched supply
constexpr uint8_t PIN_POWER = D6;        // LOW = the cable has power
constexpr uint32_t WAKE_MS = 20;         // the cable's capacitor fills, and the sensors start
constexpr uint32_t CONVERSION_MS = 800;  // the DS18B20 needs 750 ms for its finest steps
constexpr int TRIES = 3;
constexpr uint32_t HOLD_MS = 600000;     // how long to wait for a warm hand

struct Sensor {
  uint8_t address[8];
  grain::Mark mark;
  int16_t t;  // tenths of a degree, or grain::kNone
};

OneWire bus(PIN_CABLE);
grain::TooWarm tooWarm;
grain::Warming warming;
const int32_t depthCodes[grain::kPlaces] = {sensorlink::kDepth1, sensorlink::kDepth2, sensorlink::kDepth3,
                                            sensorlink::kDepth4, sensorlink::kDepth5};

// The cable has power only while it is read. A crushed cable then can't empty the battery, and no
// voltage stands in the grain in between.
void cablePower(bool on) {
  digitalWrite(PIN_POWER, on ? LOW : HIGH);
  pinMode(PIN_CABLE, INPUT);
  delay(WAKE_MS);
}

// Looks for the sensors on the cable. A sixth one and more are left alone.
size_t findSensors(Sensor* list) {
  size_t count = 0;
  uint8_t a[8];
  bus.reset_search();
  while (count < grain::kPlaces && bus.search(a)) {
    if (OneWire::crc8(a, 7) != a[7] || a[0] != 0x28) continue;  // disturbed, or not a DS18B20
    memcpy(list[count].address, a, 8);
    list[count].mark = grain::Mark();
    list[count++].t = grain::kNone;
  }
  return count;
}

// Measures with one sensor. One after the other, so that the supply's safety resistor drops little.
bool readSensor(Sensor& s) {
  for (int i = 0; i < TRIES; i++) {
    if (!bus.reset()) continue;
    bus.select(s.address);
    bus.write(0x44);  // measure
    delay(CONVERSION_MS);
    uint8_t data[9];
    if (!bus.reset()) continue;
    bus.select(s.address);
    bus.write(0xBE);
    for (uint8_t& b : data) b = bus.read();
    if (OneWire::crc8(data, 8) != data[8] || data[4] == 0) continue;  // all zeros: a short circuit
    s.mark = grain::readMark(data[2], data[3]);
    const int16_t raw = static_cast<int16_t>(data[1] << 8 | data[0]);
    if (raw == 0x0550) continue;  // 85 °C: it lost power and has not measured
    s.t = grain::tenths(raw);
    return true;
  }
  s.t = grain::kNone;
  return false;
}

// ---------- Numbering ----------

void blink(uint8_t led, int times) {
  for (int i = 0; i < times; i++) {
    digitalWrite(led, LOW);
    delay(200);
    digitalWrite(led, HIGH);
    delay(250);
  }
}

// Writes a sensor's place into its own memory, together with the finest steps.
void writeMark(const Sensor& s, const grain::Mark& m) {
  if (!bus.reset()) return;
  bus.select(s.address);
  bus.write(0x4E);
  bus.write(grain::firstByte(m));
  bus.write(grain::secondByte(m));
  bus.write(0x7F);
  if (!bus.reset()) return;
  bus.select(s.address);
  bus.write(0x48);  // keep it without power
  delay(20);
}

// Asks for a warm hand round each sensor, from the lowest up, and only writes when all are known.
// The blue light blinks 1 to 5 times: hold that sensor. Green: got it. Red: given up.
void numberSensors(Sensor* list, size_t count) {
  int16_t before[grain::kPlaces], now[grain::kPlaces];
  bool waiting[grain::kPlaces];
  uint8_t place[grain::kPlaces] = {};
  LOG("The cable has %u sensors without numbers. Sensor 1 is the lowest.\n", static_cast<unsigned>(count));
  for (size_t i = 0; i < count; i++) {
    waiting[i] = true;
    before[i] = readSensor(list[i]) ? list[i].t : grain::kNone;
  }
  for (uint8_t next = 1; next <= count; next++) {
    int found = -1;
    if (next == count) {  // only one is left
      for (size_t i = 0; i < count; i++) if (waiting[i]) found = static_cast<int>(i);
    } else {
      LOG("Hold sensor %u in your warm hand.\n", next);
    }
    const uint32_t start = millis();
    while (found < 0) {
      if (millis() - start >= HOLD_MS) {
        LOG("Nothing got warm. The sensors keep the numbers they had. Restart to try again.\n");
        blink(LED_RED, 5);
        return;
      }
      stillRunning();
      blink(LED_BLUE, next);
      for (size_t i = 0; i < count; i++) {
        now[i] = waiting[i] && readSensor(list[i]) ? list[i].t : grain::kNone;
        // A sensor that cools again, or did not answer at first, starts from there
        if (now[i] != grain::kNone && (before[i] == grain::kNone || now[i] < before[i])) before[i] = now[i];
      }
      found = grain::warmedByHand(before, now, waiting, count);
    }
    waiting[found] = false;
    place[found] = next;
    LOG("That is sensor %u.\n", next);
    blink(LED_GREEN, 2);
  }
  for (size_t i = 0; i < count; i++) {
    grain::Mark m;
    m.place = place[i];
    m.of = static_cast<uint8_t>(count);
    writeMark(list[i], m);
  }
  // Without power for a moment: a real DS18B20 remembers
  cablePower(false);
  delay(500);
  cablePower(true);
  bool kept = true;
  for (size_t i = 0; i < count; i++) {
    list[i].mark = grain::Mark();
    readSensor(list[i]);
    kept = kept && list[i].mark.place == place[i] && list[i].mark.of == count;
  }
  LOG(kept ? "All sensors have kept their numbers.\n" : "A sensor did not keep its number. It may be a copy of the DS18B20, or the cable is bad.\n");
  blink(kept ? LED_GREEN : LED_RED, 5);
}

void prepareSensor() {
  pinMode(PIN_POWER, OUTPUT);
  digitalWrite(PIN_POWER, HIGH);  // off
  pinMode(PIN_CABLE, INPUT);
}

// Once, before the first reading: a cable that has no numbers yet gets them now.
void numberIfNeeded() {
  Sensor list[grain::kPlaces];
  cablePower(true);
  const size_t count = findSensors(list);
  size_t unnumbered = 0;
  for (size_t i = 0; i < count; i++) {
    // One that does not answer is no reason to ask: it may have its number
    if (readSensor(list[i]) && !list[i].mark.place) unnumbered++;
  }
  if (count && (NUMBER_AGAIN || unnumbered == count)) numberSensors(list, count);
  cablePower(false);
}

// ---------- One round ----------

void measure(sensorlink::Report& report, float) {
  static bool first = true;
  if (first) numberIfNeeded();
  first = false;

  Sensor list[grain::kPlaces];
  int16_t depth[grain::kPlaces];
  for (int16_t& d : depth) d = grain::kNone;
  int16_t warmest = grain::kNone;
  uint8_t of = 0;
  bool good = true;

  cablePower(true);
  size_t count = 0;
  for (int i = 0; i < TRIES && !count; i++) count = findSensors(list);
  for (size_t i = 0; i < count; i++) {
    const Sensor& s = list[i];
    if (!readSensor(list[i])) {
      good = false;
      continue;
    }
    if (s.t > warmest) warmest = s.t;
    // No number, the same number twice, or numbers of two cables: it is not known where it hangs
    if (!s.mark.place || (of && s.mark.of != of) || depth[s.mark.place - 1] != grain::kNone) {
      good = false;
      continue;
    }
    of = s.mark.of;
    depth[s.mark.place - 1] = s.t;
  }
  cablePower(false);
  if (!count || count != of) good = false;  // one of them is missing

  const uint32_t now = millis();
  warming.tick(now);
  if (warmest != grain::kNone) {
    report.values.add(sensorlink::kWarmest, warmest);
    for (size_t i = 0; i < grain::kPlaces; i++) {
      if (depth[i] == grain::kNone) continue;
      report.values.add(depthCodes[i], depth[i]);
      warming.read(i, depth[i]);
    }
    const bool hot = tooWarm.read(warmest, now, setting(sensorlink::kHighC) * 10, setting(sensorlink::kAlarmDelayMin) * 60000UL);
    report.values.add(sensorlink::kAlarm, hot || (WARMER_IN_A_WEEK > 0 && warming.most() >= WARMER_IN_A_WEEK));
  }
  report.values.add(sensorlink::kSensorFault, !good);
}

void setup() { beginNode(); }
void loop() { runNode(); }
