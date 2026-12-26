// Runs the sketch itself against a pretend cabinet: door, power, sensor chip and accelerometer.
// Runs on a computer: tests/run.sh
#include <cstdio>
#include <cstdlib>

#include "cabinet_guard.ino"

static int failures_ = 0;
#define CHECK(x) do { if (!(x)) { std::printf("FAILED line %d: %s\n", __LINE__, #x); failures_++; } } while (0)

uint32_t fakeMs = 0;
uint16_t fakeBatteryMv = 4000;
FakePower fakePower, *NRF_POWER = &fakePower;
FakeSettings settings;
bool fakeMoved = false, fakeFeels = true;

// ---------- The pretend chip ----------

struct FakeChip {
  bool fitted = true, four = false, damaged = false;
  uint8_t address = 0x44;
  float celsius = 26, percent = 60;

  bool powered = false, heated = false;
  uint32_t poweredAt = 0, poweredFor = 0;
  bool hostClock = true, hostData = true;  // true: let go
  bool pullData = false;                   // the chip pulls the data wire down
  enum { kIdle, kAddress, kWrite, kRead } state = kIdle;
  int bits = 0, sent = 0;
  uint8_t shift = 0, command[2] = {}, commandSize = 0, reply[6] = {};
  bool acknowledging = false, ready = false;
  uint32_t readyAt = 0;

  bool data() const { return powered && hostData && !pullData; }

  void fill() {
    const uint16_t t = static_cast<uint16_t>((celsius + 45) / 175 * 65535);
    const uint16_t h = static_cast<uint16_t>((four ? (percent + 6) / 125 : percent / 100) * 65535);
    const uint8_t raw[6] = {uint8_t(t >> 8), uint8_t(t), 0, uint8_t(h >> 8), uint8_t(h), 0};
    memcpy(reply, raw, 6);
    reply[2] = climate::crc8(reply, 2) ^ (damaged ? 1 : 0);
    reply[5] = climate::crc8(reply + 3, 2);
  }
  void power(bool on) {
    if (on && !powered) {
      poweredAt = fakeMs;
      state = kIdle;
      pullData = acknowledging = ready = false;
    }
    if (!on && powered) poweredFor += fakeMs - poweredAt;
    powered = on;
  }
  void wires(bool clock, bool dataWire) {
    const bool oldClock = hostClock, oldData = hostData;
    hostClock = clock;
    hostData = dataWire;
    if (!fitted || !powered || fakeMs - poweredAt < 2) return;
    if (oldClock && clock && oldData && !dataWire) {  // start
      state = kAddress;
      bits = 0;
      acknowledging = pullData = false;
      return;
    }
    if (oldClock && clock && !oldData && dataWire) {  // stop
      if (state == kWrite && commandSize) {
        const bool known = four ? commandSize == 1 && command[0] == 0xFD : commandSize == 2 && command[0] == 0x24 && command[1] == 0;
        ready = known;
        heated |= four && command[0] == 0x24;
        readyAt = fakeMs + (four ? 9 : 16);
      }
      state = kIdle;
      return;
    }
    if (!oldClock && clock) rise();
    if (oldClock && !clock) fall();
  }

 private:
  void rise() {
    if (state == kIdle || acknowledging) {
      if (state == kRead && acknowledging && hostData) state = kIdle;  // the host has had enough
      return;
    }
    if (state != kRead) shift = shift << 1 | hostData;
    bits++;
  }
  void fall() {
    if (state == kIdle) {
      pullData = false;
      return;
    }
    if (acknowledging) {
      acknowledging = pullData = false;
      bits = 0;
      if (state == kAddress) {
        state = shift & 1 ? kRead : kWrite;
        commandSize = 0;
        sent = 0;
      } else if (state == kRead) {
        sent++;
      }
      if (state == kRead) offer();
      return;
    }
    if (bits < 8) {
      if (state == kRead) offer();
      return;
    }
    acknowledging = true;
    pullData = false;
    if (state == kAddress) {
      const bool mine = shift >> 1 == address && (!(shift & 1) || (ready && fakeMs >= readyAt));
      if (!mine) {
        state = kIdle;
        acknowledging = false;
        return;
      }
      if (shift & 1) fill();
      pullData = true;
    } else if (state == kWrite) {
      if (commandSize < 2) command[commandSize++] = shift;
      pullData = true;
    }
  }
  void offer() { pullData = sent < 6 && !(reply[sent] >> (7 - bits) & 1); }
};
static FakeChip chip;

static uint8_t mode[40] = {}, level[40] = {};
static void apply() {
  // Nobody may push a wire up: the pull-ups on the sensor board do that.
  CHECK(!(mode[D6] == OUTPUT && level[D6] == HIGH) && !(mode[D7] == OUTPUT && level[D7] == HIGH));
  chip.wires(mode[D6] != OUTPUT, mode[D7] != OUTPUT);
}
void pinMode(uint8_t pin, uint8_t m) { mode[pin] = m; apply(); }
void digitalWrite(uint8_t pin, uint8_t l) { level[pin] = l; apply(); }
int digitalRead(uint8_t pin) { return pin == D7 && chip.data() ? HIGH : LOW; }


// ---------- The pretend cabinet ----------

static bool doorShut = true, charger = true, shorted = false, joined = false;  // joined: D0 was not cut
static uint32_t analogReads = 0;
static uint8_t reference = AR_INTERNAL_3_0;
void analogReference(uint8_t r) { reference = r; }
int analogRead(uint8_t pin) {
  CHECK(pin == D0 && reference == AR_VDD4);
  analogReads++;
  if (shorted) return 0;
  const double up = 1 / 220e3 + (joined ? 1 / 10e3 : 0);
  const double down = (doorShut ? 1 / 220e3 : 0) + (charger ? 1 / 100e3 : 0);
  const double extra = charger ? 0.1 / 3.3 / 100e3 : 0;  // the optocoupler's own 0.1 V
  return static_cast<int>((up + extra) / (up + down) * 4095);
}

// ---------- The guard's life ----------

static int early = 0;
static bool receiverThere = true;
static sensorlink::Report last;
static sensorlink::Report round() {
  sensorlink::Report r;
  measure(r, 25);
  CHECK(reference == AR_INTERNAL_3_0);
  reported(receiverThere);
  return last = r;
}
static void sleepSeconds(uint32_t seconds) {
  const uint32_t start = millis();
  while (millis() - start < seconds * 1000) {
    if (reportNow()) {
      early++;
      round();
    }
    delay(1000);
  }
}
static int32_t value(uint8_t code) { return last.values.get(code, -9999); }
static void shake(int seconds) {
  for (int i = 0; i < seconds; i++) {
    fakeMoved = true;
    sleepSeconds(1);
  }
  fakeMoved = false;
}

int main() {
  using namespace sensorlink;
  CHECK(sizeof(PRODUCT_SETTINGS) / sizeof(PRODUCT_SETTINGS[0]) <= kMaxSettings);
  chip.powered = true;
  fakeMs = 100;
  setup();
  sleepSeconds(5);
  CHECK(early == 1);  // the first report, and then nothing new
  CHECK(last.values.list[0].code == kTemperature && value(kTemperature) == 260 && value(kHumidity) == 600);
  CHECK(value(kOpen) == 0 && value(kLeftOpen) == 0 && value(kMainsOn) == 1 && value(kPowerCut) == 0);
  CHECK(value(kDisturbed) == 0 && value(kAlarm) == 0 && value(kSensorFault) == 0);
  CHECK(last.values.count <= kMaxValues);
  sleepSeconds(3600);
  CHECK(early == 1);
  // While nothing happens, one look a second
  analogReads = 0;
  sleepSeconds(100);
  CHECK(analogReads >= 90 && analogReads <= 110);

  // The door: told at once, left open after a quarter of an hour, and told when it is shut
  early = 0;
  doorShut = false;
  sleepSeconds(3);
  CHECK(early == 1 && value(kOpen) == 1 && value(kMainsOn) == 1);
  shake(20);  // work inside is not tampering
  sleepSeconds(13 * 60);
  CHECK(early == 1);
  sleepSeconds(3 * 60);
  CHECK(early == 2 && value(kLeftOpen) == 1 && value(kDisturbed) == 0);
  doorShut = true;
  shake(10);  // it is slammed
  CHECK(early == 3 && value(kOpen) == 0 && value(kLeftOpen) == 0 && value(kDisturbed) == 0);
  sleepSeconds(120);

  // Opened and shut while the receiver is off: told later
  receiverThere = false;
  doorShut = false;
  sleepSeconds(5);
  doorShut = true;
  sleepSeconds(300);
  receiverThere = true;
  early = 0;
  sleepSeconds(1);
  CHECK(early == 1 && value(kOpen) == 1);
  sleepSeconds(2);
  CHECK(early == 2 && value(kOpen) == 0);
  sleepSeconds(120);

  // Somebody handles the shut cabinet. One knock alone is nothing
  early = 0;
  shake(1);
  sleepSeconds(60);
  CHECK(early == 0);
  shake(5);
  CHECK(early == 1 && value(kDisturbed) == 1);
  sleepSeconds(6 * 60);
  CHECK(early == 2 && value(kDisturbed) == 0);

  // Power: a flicker is not told, a cut is, and when it is back
  early = 0;
  charger = false;
  sleepSeconds(30);
  charger = true;
  sleepSeconds(60);
  CHECK(early == 0);
  charger = false;
  sleepSeconds(70);
  CHECK(early == 1 && value(kMainsOn) == 0 && value(kPowerCut) == 1 && value(kOpen) == 0);
  doorShut = false;  // both at once
  sleepSeconds(3);
  CHECK(value(kOpen) == 1 && value(kMainsOn) == 0);
  doorShut = true;
  sleepSeconds(3);
  charger = true;
  sleepSeconds(20);
  CHECK(value(kMainsOn) == 1 && value(kPowerCut) == 0 && value(kOpen) == 0);
  // The receiver was off during the cut: it is told afterwards
  receiverThere = false;
  charger = false;
  sleepSeconds(600);
  charger = true;
  sleepSeconds(60);
  receiverThere = true;
  sleepSeconds(1);
  CHECK(value(kMainsOn) == 1 && value(kPowerCut) == 1);
  sleepSeconds(2);
  CHECK(value(kPowerCut) == 0);
  sleepSeconds(120);

  // Hot, and then damp
  early = 0;
  chip.celsius = 47;
  sleepSeconds(3 * 60);
  CHECK(early == 0);
  sleepSeconds(4 * 60);
  CHECK(early == 1 && value(kAlarm) == 1 && value(kTemperature) == 470);
  chip.celsius = 44;  // only just below: the warning stays
  sleepSeconds(10 * 60);
  CHECK(early == 1);
  chip.celsius = 40;
  sleepSeconds(2 * 60);
  CHECK(early == 2 && value(kAlarm) == 0);
  chip.percent = 88;
  sleepSeconds(7 * 60);
  CHECK(early == 3 && value(kAlarm) == 1);
  chip.percent = 60;
  sleepSeconds(2 * 60);
  CHECK(value(kAlarm) == 0);
  // The limit cannot be set above what the guard's own cell bears
  settings.change(kHighC, 90);
  chip.celsius = 57;
  sleepSeconds(7 * 60);
  CHECK(value(kAlarm) == 1);
  settings.change(kHighC, 45);
  chip.celsius = 26;
  sleepSeconds(2 * 60);

  // Faults: never old numbers, and never "all is well"
  early = 0;
  chip.fitted = false;
  sleepSeconds(5 * 60);
  CHECK(early == 1 && value(kSensorFault) == 1 && value(kTemperature) == -9999 && value(kHumidity) == -9999);
  chip.fitted = true;
  sleepSeconds(2 * 60);
  CHECK(value(kSensorFault) == 0 && value(kTemperature) == 260);
  shorted = true;
  sleepSeconds(20);
  CHECK(value(kSensorFault) == 1 && value(kOpen) == -9999 && value(kMainsOn) == -9999);
  shorted = false;
  sleepSeconds(20);
  CHECK(value(kSensorFault) == 0 && value(kOpen) == 0 && value(kMainsOn) == 1);
  joined = true;  // shut and powered, but D0 was not cut
  sleepSeconds(20);
  CHECK(value(kSensorFault) == 1);
  joined = false;
  sleepSeconds(20);
  fakeFeels = false;
  sleepSeconds(4 * 60);
  CHECK(value(kSensorFault) == 1);
  fakeFeels = true;
  sleepSeconds(2 * 60);
  CHECK(value(kSensorFault) == 0);

  // Every kind of sensor board, at both addresses
  for (int kind = 0; kind < 4; kind++) {
    chip.four = kind & 1;
    chip.address = kind & 2 ? 0x45 : 0x44;
    climateSensor = ShtSensor(PIN_CLOCK, PIN_DATA);
    climateSensor.begin();
    chip.celsius = -4.5f;
    round();
    CHECK(value(kTemperature) == -45);
  }
  CHECK(!chip.heated);

  // An empty battery is left alone
  fakeBatteryMv = 3200;
  sleepSeconds(20);
  early = 0;
  doorShut = false;
  sleepSeconds(60);
  CHECK(early == 0);

  // All levels, with resistors 1 % off and an optocoupler that keeps between 0 and 0.15 V
  for (int bits = 0; bits < 128; bits++) {
    const double up = 220e3 * (bits & 1 ? 1.01 : 0.99), rd = 220e3 * (bits & 2 ? 1.01 : 0.99), rm = 100e3 * (bits & 4 ? 1.01 : 0.99);
    const double keeps = bits & 8 ? 0.15 : 0, supply = bits & 16 ? 3.3 : 2.9;
    const bool shut = bits & 32, on = bits & 64;
    const double v = (supply / up + (on ? keeps / rm : 0)) / (1 / up + (shut ? 1 / rd : 0) + (on ? 1 / rm : 0));
    const inputs::State s = inputs::stateAt(static_cast<int32_t>(v / supply * 1000));
    CHECK(s == (shut ? on ? inputs::State::kShutOn : inputs::State::kShutOff : on ? inputs::State::kOpenOn : inputs::State::kOpenOff));
  }

  std::printf(failures_ ? "%d checks failed\n" : "Sketch: all checks passed\n", failures_);
  return failures_ ? EXIT_FAILURE : EXIT_SUCCESS;
}
