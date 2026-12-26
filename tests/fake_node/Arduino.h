// Just enough of Arduino to run the sketch on a computer. Time passes only in delay().
#pragma once
#include <math.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>

enum { LOW, HIGH, INPUT, OUTPUT, INPUT_PULLUP, INPUT_PULLDOWN, D0 = 0, D6 = 6, D7 = 7, LED_RED = 20, LED_GREEN, LED_BLUE };
extern uint32_t fakeMs;
extern bool cableOn;          // follows the power pin, LOW = on
void fakePowerLost();         // the cable's supply went away
void fakeTick();              // called as time passes
inline uint32_t millis() { return fakeMs; }
inline void delay(uint32_t ms) { fakeMs += ms; fakeTick(); }
inline void pinMode(uint8_t, uint8_t) {}
inline void digitalWrite(uint8_t pin, uint8_t level) {
  if (pin != D6) return;
  if (cableOn && level == HIGH) fakePowerLost();
  cableOn = level == LOW;
}
