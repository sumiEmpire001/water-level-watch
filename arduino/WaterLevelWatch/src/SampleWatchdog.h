#ifndef LORD_SUMI_WATERLEVEL_SAMPLE_WATCHDOG_H
#define LORD_SUMI_WATERLEVEL_SAMPLE_WATCHDOG_H
#include <stdint.h>
namespace waterlevel {
// Fail-closed sample freshness gate. Caller must pass monotonic millis()-style time.
class SampleWatchdog {
 public:
  explicit SampleWatchdog(uint32_t timeout_ms)
    : timeout_(timeout_ms), last_(0), seen_(false), fault_(true) {}
  bool configuration_valid() const {
    return timeout_ > 0U && timeout_ < 0x80000000UL;
  }
  // Invalid sensor data latches the fault. A valid sample explicitly recovers.
  bool accept(uint32_t now_ms, bool sample_valid) {
    if (!configuration_valid() || !sample_valid) {
      fault_ = true;
      return false;
    }
    last_ = now_ms;
    seen_ = true;
    fault_ = false;
    return true;
  }
  bool healthy(uint32_t now_ms) {
    if (!configuration_valid() || !seen_ ||
        static_cast<uint32_t>(now_ms - last_) > timeout_) {
      fault_ = true;
    }
    return !fault_;
  }
  bool fault_latched() const { return fault_; }
 private:
  uint32_t timeout_, last_;
  bool seen_, fault_;
};
}
#endif
