// Just enough of Arduino to run the sketch on a computer. Time passes only in delay(). The pins
// D6 and D7 lead to a pretend Sensirion chip that follows the I2C signals bit by bit, and D0 to a
// pretend door contact and charger.
#pragma once
#include <math.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>

enum { LOW, HIGH, INPUT, OUTPUT, INPUT_PULLUP, INPUT_PULLDOWN, D0 = 0, D6 = 6, D7 = 7, PIN_PDM_PWR = 20 };
enum { AR_VDD4 = 1, AR_INTERNAL_3_0 };
extern uint32_t fakeMs;
inline uint32_t millis() { return fakeMs; }
inline void delay(uint32_t ms) { fakeMs += ms; }
inline void delayMicroseconds(uint32_t) {}
void pinMode(uint8_t pin, uint8_t mode);
void digitalWrite(uint8_t pin, uint8_t level);
int digitalRead(uint8_t pin);
void analogReference(uint8_t reference);
inline void analogSampleTime(uint8_t) {}
int analogRead(uint8_t pin);

struct FakePower { uint32_t USBREGSTATUS = 0; };
extern FakePower* NRF_POWER;
constexpr uint32_t POWER_USBREGSTATUS_VBUSDETECT_Msk = 1;
