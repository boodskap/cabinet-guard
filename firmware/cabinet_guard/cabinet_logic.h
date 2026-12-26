// What the cabinet guard decides: too hot or too damp for too long, and what the door did.
// No Arduino code here, so that it can be tested on a computer. Times are in milliseconds.
#pragma once
#include <stdint.h>

namespace cabinet {

// Says yes when a value stays above its limit, and no once it is clearly below again.
class TooHigh {
 public:
  // back: how far below the limit it has to fall before the warning ends
  void look(int32_t value, int32_t limit, int32_t back, uint32_t now, uint32_t delayMs) {
    if (value <= limit - back) yes_ = false;
    if (value <= limit) {
      above_ = false;
      return;
    }
    if (!above_) {
      above_ = true;
      since_ = now;
    }
    if (now - since_ >= delayMs) yes_ = true;
  }
  bool yes() const { return yes_; }

 private:
  bool above_ = false, yes_ = false;
  uint32_t since_ = 0;
};

// Watches the door. An opening that was over before anybody heard of it is still told.
class Door {
 public:
  // leftOpenMs: open for this long is too long, 0 for never
  void look(bool open, uint32_t now, uint32_t leftOpenMs) {
    if (open && !open_) {
      since_ = now;
      untold_ = true;
    }
    open_ = open;
    leftOpen_ = open && leftOpenMs > 0 && (leftOpen_ || now - since_ >= leftOpenMs);
  }
  bool open() const { return open_ || untold_; }  // what is reported
  bool openNow() const { return open_; }
  bool leftOpen() const { return leftOpen_; }
  // A report that said "open" has arrived.
  void heard() { untold_ = false; }

 private:
  bool open_ = false, untold_ = false, leftOpen_ = false;
  uint32_t since_ = 0;
};

}  // namespace cabinet
