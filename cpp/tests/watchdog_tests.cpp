#include "SampleWatchdog.h"
#include <cassert>
#include <stdint.h>
int main() {
  waterlevel::SampleWatchdog w(100U);
  assert(!w.healthy(0U));
  assert(w.accept(10U, true));
  assert(w.healthy(110U));
  assert(!w.healthy(111U));
  assert(w.fault_latched());
  assert(!w.accept(112U, false));
  assert(w.fault_latched());
  assert(w.accept(113U, true));
  assert(w.healthy(113U));
  waterlevel::SampleWatchdog wrap(20U);
  assert(wrap.accept(0xFFFFFFF0UL, true));
  assert(wrap.healthy(0x00000004UL));
  assert(!wrap.healthy(0x00000005UL));
  assert(!wrap.accept(0x00000003UL, true)); // out-of-order after rollover
  assert(wrap.fault_latched());
  assert(wrap.accept(0x00000006UL, true)); // explicit forward recovery
  waterlevel::SampleWatchdog bad(0U);
  assert(!bad.configuration_valid());
  assert(!bad.accept(1U, true));
  return 0;
}
