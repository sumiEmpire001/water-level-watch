#include "SampleWatchdog.h"
#include <cassert>
#include <stdint.h>
int main() {
  waterlevel::SampleWatchdog w(100U);
  assert(!w.healthy(0U));                 // no startup sample: fail closed
  assert(w.accept(10U, true));
  assert(w.healthy(110U));                // inclusive timeout boundary
  assert(!w.healthy(111U));               // stale sample latches fault
  assert(w.fault_latched());
  assert(!w.accept(112U, false));          // invalid sample cannot recover
  assert(w.fault_latched());
  assert(w.accept(113U, true));            // explicit valid sample recovers
  assert(w.healthy(113U));
  waterlevel::SampleWatchdog wrap(20U);
  assert(wrap.accept(0xFFFFFFF0UL, true));
  assert(wrap.healthy(0x00000004UL));       // unsigned millis rollover
  assert(!wrap.healthy(0x00000005UL));
  waterlevel::SampleWatchdog bad(0U);
  assert(!bad.configuration_valid());
  assert(!bad.accept(1U, true));
  return 0;
}
