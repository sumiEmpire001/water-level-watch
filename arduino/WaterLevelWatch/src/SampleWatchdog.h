#ifndef LORD_SUMI_WATERLEVEL_SAMPLE_WATCHDOG_H
#define LORD_SUMI_WATERLEVEL_SAMPLE_WATCHDOG_H
#include <stdint.h>
namespace waterlevel {
// Fail-closed freshness gate. now_ms must be a wrapping uint32_t millis clock.
class SampleWatchdog {
 public:
  explicit SampleWatchdog(uint32_t timeout_ms)
    : timeout_(timeout_ms), last_(0), seen_(false), fault_(true) {}
  bool configuration_valid() const {
    return timeout_ > 0U && timeout_ < 0x80000000UL;
  }
  // Half-range ordering accepts normal uint32_t rollover but rejects old timestamps.
  bool accept(uint32_t now_ms, bool sample_valid) {
    if (!configuration_valid() || !sample_valid ||
        (seen_ && static_cast<uint32_t>(now_ms - last_) >= 0x80000000UL)) {
      fault_ = true;
      return false;
    }
    last_ = now_ms;
    seen_ = true;
    fault_ = false;
    return true;
  }
  bool healthy(uint32_t now_ms) {
    const uint32_t elapsed = static_cast<uint32_t>(now_ms - last_);
    if (!configuration_valid() || !seen_ || elapsed >= 0x80000000UL ||
        elapsed > timeout_) fault_ = true;
    return !fault_;
  }
  bool fault_latched() const { return fault_; }
 private:
  uint32_t timeout_, last_;
  bool seen_, fault_;
};
}
#endif
