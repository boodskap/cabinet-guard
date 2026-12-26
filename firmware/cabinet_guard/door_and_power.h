// Reads the door contact and whether the mains is there, both from one pin, because the radio and
// the climate sensor leave only one free. No Arduino code here, so that it can be tested on a computer.
//
//   3.3 V --- 220 k --- pin --- 100 nF --- GND
//                       pin --- 220 k --- door contact, closed while the door is shut --- GND
//                       pin --- 100 k --- optocoupler, on while the 5 V charger has mains --- GND
//
// The level, in thousandths of the supply voltage:
//   door open, mains off  1000      door shut, mains off  500
//   door open, mains on    312      door shut, mains on   238
// The optocoupler keeps up to 0.1 V, which lifts the last two to about 335 and 255. A broken cable
// reads as an open door or as a power cut, and never as "all is well".
#pragma once
#include <stdint.h>

namespace inputs {

enum class State : uint8_t { kUnknown, kOpenOff, kShutOff, kOpenOn, kShutOn };

inline State stateAt(int32_t level) {
  if (level > 920) return State::kOpenOff;
  if (level > 750) return State::kUnknown;  // the pin is still joined to the radio board's 10 k
  if (level > 415) return State::kShutOff;
  if (level > 290) return State::kOpenOn;
  if (level > 150) return State::kShutOn;
  return State::kUnknown;                   // a short circuit
}

class Reader {
 public:
  // read() gives the level, wait() lets some milliseconds pass. A new state counts only when three
  // looks in a row agree, because contacts chatter when a door bangs.
  template <typename Read, typename Wait>
  void look(Read read, Wait wait) {
    const State now = stateAt(read());
    if (now != State::kUnknown && now == state_) {
      lost_ = 0;
      return;
    }
    for (int i = 0; i < 2; i++) {
      wait();
      if (stateAt(read()) != now) return lose();
    }
    if (now == State::kUnknown) return lose();
    state_ = now;
    lost_ = 0;
  }
  // Whether the two below can be believed
  bool known() const { return state_ != State::kUnknown && !faulty(); }
  bool doorOpen() const { return state_ != State::kShutOff && state_ != State::kShutOn; }
  bool mainsOn() const { return state_ == State::kOpenOn || state_ == State::kShutOn; }
  // Nothing sensible for this many looks in a row
  bool faulty() const { return lost_ >= 10; }

 private:
  void lose() {
    if (lost_ < 10) lost_++;
  }
  State state_ = State::kUnknown;
  uint8_t lost_ = 0;
};

}  // namespace inputs
