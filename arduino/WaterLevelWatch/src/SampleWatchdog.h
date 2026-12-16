#ifndef LORD_SUMI_WATERLEVEL_SAMPLE_WATCHDOG_H
#define LORD_SUMI_WATERLEVEL_SAMPLE_WATCHDOG_H
#include <stdint.h>
namespace waterlevel {
// Fail-closed freshness gate. now_ms is a wrapping uint32_t millis clock.
class SampleWatchdog {
 public:
  explicit SampleWatchdog(uint32_t timeout_ms)
    : timeout_(timeout_ms), last_sample_(0), last_clock_(0),
      sample_seen_(false), clock_seen_(false), fault_(true) {}
  bool configuration_valid() const {
    return timeout_ > 0U && timeout_ < 0x80000000UL;
  }
  // Half-range ordering accepts uint32_t rollover and rejects backward time.
  bool accept(uint32_t now_ms, bool sample_valid) {
    if (!observe_clock(now_ms) || !sample_valid || !configuration_valid()) {
      fault_ = true;
      return false;
    }
    last_sample_ = now_ms;
    sample_seen_ = true;
    fault_ = false;
    return true;
  }
  bool healthy(uint32_t now_ms) {
    if (!observe_clock(now_ms) || !configuration_valid() || !sample_seen_ ||
        static_cast<uint32_t>(now_ms - last_sample_) > timeout_) {
      fault_ = true;
    }
    return !fault_;
  }
  bool fault_latched() const { return fault_; }
 private:
  bool observe_clock(uint32_t now_ms) {
    if (clock_seen_ &&
        static_cast<uint32_t>(now_ms - last_clock_) >= 0x80000000UL) {
      return false;
    }
    last_clock_ = now_ms;
    clock_seen_ = true;
    return true;
  }
  uint32_t timeout_, last_sample_, last_clock_;
  bool sample_seen_, clock_seen_, fault_;
};
}
#endif
