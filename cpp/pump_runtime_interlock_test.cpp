#include "pump_runtime_interlock.hpp"
#include <cassert>
int main() {
  waterlevel::PumpRuntimeInterlock p(100,50);
  assert(p.permit(10,true,true,true));
  assert(p.permit(110,true,true,true));
  assert(!p.permit(111,true,true,true)); assert(p.locked());
  assert(!p.reset(140,true)); assert(!p.reset(161,false));
  assert(p.reset(161,true)); assert(p.permit(170,true,true,true));
  waterlevel::PumpRuntimeInterlock unsafe(100,20);
  assert(!unsafe.permit(1,false,true,true)); assert(unsafe.locked());
  waterlevel::PumpRuntimeInterlock wrap(30,5);
  assert(wrap.permit(0xfffffff0UL,true,true,true));
  assert(wrap.permit(5,true,true,true));
}
