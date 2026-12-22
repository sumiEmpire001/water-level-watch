#pragma once
#include <stdint.h>
namespace waterlevel {
class PumpRuntimeInterlock {
 public:
  PumpRuntimeInterlock(uint32_t max_run_ms, uint32_t cooldown_ms)
    : max_run_(max_run_ms), cooldown_(cooldown_ms), running_(false),
      locked_(false), started_(0), tripped_at_(0) {}
  bool permit(uint32_t now_ms, bool sensor_valid, bool tank_safe, bool request_on) {
    if (!sensor_valid || !tank_safe || max_run_ == 0 ||
        max_run_ >= 0x80000000UL || cooldown_ >= 0x80000000UL) {
      running_=false; locked_=true; tripped_at_=now_ms; return false;
    }
    if (locked_) return false; // manual inspection/reset required
    if (!request_on) { running_=false; return false; }
    if (!running_) { running_=true; started_=now_ms; return true; }
    const uint32_t elapsed=now_ms-started_;
    if (elapsed >= 0x80000000UL || elapsed > max_run_) {
      running_=false; locked_=true; tripped_at_=now_ms; return false;
    }
    return true;
  }
  bool reset(uint32_t now_ms, bool independent_safe_confirmation) {
    if (!locked_ || !independent_safe_confirmation) return false;
    const uint32_t elapsed=now_ms-tripped_at_;
    if (elapsed >= 0x80000000UL || elapsed < cooldown_) return false;
    locked_=false; running_=false; started_=0; return true;
  }
  bool locked() const { return locked_; }
 private:
  uint32_t max_run_,cooldown_,started_,tripped_at_;
  bool running_,locked_;
};
}
