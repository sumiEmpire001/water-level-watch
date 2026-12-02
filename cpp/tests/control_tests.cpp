#include <iostream>
#include <limits>
#include "WaterLevelWatch.h"
static int failures=0;
static void check(bool ok,const char* label){if(!ok){std::cerr<<"FAIL: "<<label<<std::endl;++failures;}}
int main(){
 using namespace waterlevel;
 Monitor m(Settings(100,20,80,300));
 Report low=m.record(1,90,1);
 check(low.valid&&low.pump_on&&low.level_percent==10,"low level requests pump indicator");
 check(m.record(2,50,2).pump_on,"hysteresis holds pump state");
 Report high=m.record(3,10,3);
 check(high.valid&&!high.pump_on&&high.level_percent==90,"high level stops pump indicator");
 Report bad=m.record(4,-1,4);
 check(!bad.valid&&!bad.pump_on,"negative distance fails closed");
 bad=m.record(5,std::numeric_limits<double>::quiet_NaN(),5);
 check(!bad.valid&&!bad.pump_on,"NaN distance fails closed");
 check(!m.record(6,30,400).valid,"stale reading rejected");
 check(!m.record(8,30,7).valid,"future reading rejected");
 check(m.record(9,50,9).valid,"valid reading accepted after fault");
 check(!m.record(9,50,9).valid,"duplicate timestamp rejected");
 Monitor calibrated(Settings(100,20,80,300,5.0));
 Report cal=calibrated.record(10,25,10);
 check(cal.valid&&cal.level_percent==70.0,"apply distance calibration offset");
 Monitor wrap(Settings(100,20,80,100));
 Report first=wrap.record(0xFFFFFFF0UL,90,0xFFFFFFF0UL);
 check(first.valid&&first.pump_on,"accept sample before millis rollover");
 Report second=wrap.record(20UL,50,20UL);
 check(second.valid&&second.pump_on,"accept newer sample after millis rollover");
 Report old=wrap.record(19UL,10,21UL);
 check(!old.valid&&!old.pump_on,"reject out-of-order timestamp across rollover");
 Monitor bad_settings(Settings(100,20,80,0));
 check(!bad_settings.record(1,50,1).valid,"zero maximum age fails closed");
 Monitor bad_calibration(Settings(100,20,80,100,60));
 check(!bad_calibration.record(1,50,1).valid,"invalid corrected distance fails closed");
 wrap.reset();
 check(!wrap.record(20,50,20).pump_on,"reset clears pump state and timestamp history");
 if(failures)std::cerr<<failures<<" checks failed"<<std::endl;
 return failures?1:0;
}
