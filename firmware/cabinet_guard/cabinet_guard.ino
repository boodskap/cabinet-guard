// Cabinet guard: Seeed XIAO nRF52840 Sense + Wio-SX1262 in an electrical or telecom cabinet. It tells
// the home receiver or a LoRaWAN gateway when it gets too hot or too damp inside, when the door opens,
// when somebody knocks or tampers, and when the power fails. Sleeping, radio, LoRaWAN and settings are
// in sensor_node.h, which every sensor product shares.
#include "sensor_node.h"

#include "cabinet_logic.h"
#include "door_and_power.h"
#include "locker_watch.h"
#include "power_watch.h"
#include "sht_sensor.h"
#include "wake_up.h"

// Door contact and power together: see door_and_power.h. This pin of the XIAO must not be joined to
// the radio board, which pulls it up through 10 k: cut it, as the README shows.
constexpr uint8_t PIN_INPUTS = D0;
constexpr uint8_t PIN_CLOCK = D6;  // SCL of the climate sensor
constexpr uint8_t PIN_DATA = D7;   // SDA

constexpr uint8_t FAULT_AFTER = 3;          // failures in a row, so that one bad moment is no fault
constexpr uint32_t CHECK_EVERY_MS = 60000;  // how often the accelerometer is checked, or tried again

// What a report says besides the numbers
struct News {
  bool open, leftOpen, disturbed, mainsOn, powerCut, alarm, fault;
  uint16_t times;
  bool operator!=(const News& o) const {
    return open != o.open || leftOpen != o.leftOpen || disturbed != o.disturbed || mainsOn != o.mainsOn ||
           powerCut != o.powerCut || alarm != o.alarm || fault != o.fault || times != o.times;
  }
};
News onItsWay = {}, told = {};
bool everTold = false;

inputs::Reader door_and_power;
cabinet::Door door;
power::Watch mains;
LockerWatch handling;
cabinet::TooHigh hot, damp;
ShtSensor climateSensor(PIN_CLOCK, PIN_DATA);
climate::Reading latest;
bool haveReading = false;  // the last try worked
uint8_t climateFailures = 0, feelingFailures = 0;
bool sampled = false;
uint32_t sampledAt = 0;
bool feeling = false;      // the accelerometer runs with the limit below
uint8_t limitNow = 0;
uint32_t feelingCheckedAt = 0;

// ---------- Door and power ----------

int32_t inputLevel() { return analogRead(PIN_INPUTS) * 1000L / 4096; }
void waitForContact() { delay(15); }

void lookAtInputs() {
  analogReference(AR_VDD4);  // the level counts as a share of the supply
  analogSampleTime(20);      // the pin hangs on large resistors
  door_and_power.look(inputLevel, waitForContact);
  analogReference(AR_INTERNAL_3_0);  // as sensor_node.h needs it for the battery
  analogSampleTime(3);
  if (!door_and_power.known()) return;
  const uint32_t now = millis();
  door.look(door_and_power.doorOpen(), now, setting(sensorlink::kDoorDelayMin) * power::kMinute);
  mains.look(door_and_power.mainsOn(), now, POWER_GONE_MS);
}

// ---------- Knocks and movements ----------

// Starts the accelerometer, and starts it again if it stopped or the sensitivity was changed.
void keepFeeling() {
  const uint8_t wanted = wakeSteps(setting(sensorlink::kSensitivity));
  const bool changed = wanted != limitNow;
  if (!changed && millis() - feelingCheckedAt < CHECK_EVERY_MS) return;
  feelingCheckedAt = millis();
  if (feeling && !changed && wakeup::healthy(wanted)) {
    feelingFailures = 0;
    return;
  }
  limitNow = wanted;
  feeling = wakeup::start(wanted);
  if (feeling) feelingFailures = 0;
  else if (feelingFailures < FAULT_AFTER) feelingFailures++;
}

bool onUsb() { return NRF_POWER->USBREGSTATUS & POWER_USBREGSTATUS_VBUSDETECT_Msk; }

void lookForMovement() {
  keepFeeling();
  bool answers = true;
  const bool moved = feeling && wakeup::moved(answers);
  if (!answers) feeling = false;  // keepFeeling() starts it again at its next check
  const uint32_t now = millis();
  // While the door is open somebody is working inside, and shutting it shakes the cabinet too.
  // That is already told as "open", so movements count again a minute after the door has shut.
  if (onUsb() || !door_and_power.known() || door.openNow()) handling.settle(now);
  handling.look(moved, now, setting(sensorlink::kHoldMin) * power::kMinute);
}

// ---------- Temperature and humidity ----------

void sample() {
  haveReading = climateSensor.read(latest);
  sampledAt = millis();
  sampled = true;
  if (!haveReading) {
    if (climateFailures < FAULT_AFTER) climateFailures++;
    return;
  }
  climateFailures = 0;
  latest.temperature += setting(sensorlink::kOffset);
  const uint32_t delayMs = setting(sensorlink::kAlarmDelayMin) * power::kMinute;
  int32_t limitC = setting(sensorlink::kHighC);
  if (limitC > CELL_LIMIT_C) limitC = CELL_LIMIT_C;
  hot.look(latest.temperature, limitC * 10, 20, sampledAt, delayMs);
  damp.look(latest.humidity, setting(sensorlink::kHighHumidity) * 10, 30, sampledAt, delayMs);
}

// ---------- What sensor_node.h asks for ----------

News newsNow() {
  News n;
  n.open = door.open();
  n.leftOpen = door.leftOpen();
  n.disturbed = handling.disturbed();
  n.mainsOn = mains.on();
  n.powerCut = mains.cut();
  n.alarm = hot.yes() || damp.yes();
  n.fault = climateFailures >= FAULT_AFTER || feelingFailures >= FAULT_AFTER || door_and_power.faulty();
  n.times = handling.times();
  return n;
}

// Measuring the battery costs charge, and news can wait for hours if the receiver is off.
bool batteryIsGood() {
  static uint32_t lookedAt = 0;
  static bool looked = false, good = false;
  if (!looked || millis() - lookedAt >= 10000) {
    good = readBatteryMv() >= BATTERY_STOP_MV;
    lookedAt = millis();
    looked = true;
  }
  return good;
}

// A LoRaWAN gateway does not say whether it heard a report, and in a power cut it may be off as well.
// So over LoRaWAN the cut is told once more when the gateway has had time to start.
bool gatewayIsBack() { return mains.backFor(millis()) >= power::kGatewayStart; }

void prepareSensor() {
  // The board's microphone is never used, so it stays off.
  pinMode(PIN_PDM_PWR, OUTPUT);
  digitalWrite(PIN_PDM_PWR, LOW);
  climateSensor.begin();
  lookAtInputs();
  handling.settle(millis());
}

// Asked every second while the sensor sleeps.
bool reportNow() {
  lookAtInputs();
  lookForMovement();
  if ((!sampled || millis() - sampledAt >= SAMPLE_EVERY_MS) && batteryIsGood()) sample();
  News now = newsNow();
  // "Mains off" is told together with the cut, so that a flicker does not cost a report.
  if (!now.mainsOn && !now.powerCut) now.mainsOn = told.mainsOn;
  const bool cutAgain = mains.untold() && settings.link == kLorawan && gatewayIsBack();
  return (!everTold || now != told || cutAgain) && batteryIsGood();
}

void measure(sensorlink::Report& report, float) {
  lookAtInputs();
  lookForMovement();
  sample();
  onItsWay = newsNow();
  // The receiver takes the first value as the main one.
  if (haveReading) {
    report.values.add(sensorlink::kTemperature, latest.temperature);
    report.values.add(sensorlink::kHumidity, latest.humidity);
  }
  if (door_and_power.known()) {
    report.values.add(sensorlink::kOpen, onItsWay.open);
    report.values.add(sensorlink::kLeftOpen, onItsWay.leftOpen);
    report.values.add(sensorlink::kMainsOn, onItsWay.mainsOn);
    report.values.add(sensorlink::kPowerCut, onItsWay.powerCut);
  }
  report.values.add(sensorlink::kDisturbed, onItsWay.disturbed);
  report.values.add(sensorlink::kAlarm, onItsWay.alarm);
  report.values.add(sensorlink::kSensorFault, onItsWay.fault);
}

void reported(bool delivered) {
  if (!delivered) return;
  told = onItsWay;
  everTold = true;
  if (onItsWay.open) door.heard();
  handling.heard(onItsWay.disturbed, onItsWay.times);
  if (onItsWay.powerCut && (settings.link == kHomeReceiver || gatewayIsBack())) mains.told();
}

void setup() { beginNode(); }
void loop() { runNode(); }
