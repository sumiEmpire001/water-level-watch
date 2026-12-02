#ifndef LORD_SUMI_WATER_LEVEL_WATCH_H
#define LORD_SUMI_WATER_LEVEL_WATCH_H
#include <math.h>
#include <stdint.h>
namespace waterlevel {
struct Settings {
 double tank_height_cm,low_percent,high_percent,sensor_offset_cm;
 uint32_t max_age_ms;
 Settings(double height,double low=20,double high=80,uint32_t age_ms=300000UL,double offset_cm=0.0)
  :tank_height_cm(height),low_percent(low),high_percent(high),sensor_offset_cm(offset_cm),max_age_ms(age_ms){}
};
struct Report {
 bool valid;double level_percent;bool pump_on;
 Report(bool v,double l,bool p):valid(v),level_percent(l),pump_on(p){}
};
inline bool valid_settings(const Settings& s) {
 return isfinite(s.tank_height_cm)&&isfinite(s.low_percent)&&isfinite(s.high_percent)&&
   isfinite(s.sensor_offset_cm)&&s.tank_height_cm>0&&s.low_percent>=0&&
   s.low_percent<s.high_percent&&s.high_percent<=100&&s.max_age_ms>0&&
   s.max_age_ms<0x80000000UL;
}
class Monitor {
 public:
 explicit Monitor(Settings settings):settings_(settings),pump_(false),has_last_(false),last_ms_(0){}
 Report record(uint32_t timestamp_ms,double raw_distance_cm,uint32_t now_ms) {
   const uint32_t age_ms=now_ms-timestamp_ms;
   if (!valid_settings(settings_) || age_ms>=0x80000000UL || age_ms>settings_.max_age_ms ||
       (has_last_&&!is_newer(timestamp_ms,last_ms_)) || !isfinite(raw_distance_cm)) {
     pump_=false;
     return Report(false,0,false);
   }
   const double distance_cm=raw_distance_cm+settings_.sensor_offset_cm;
   if(!isfinite(distance_cm)||distance_cm<0||distance_cm>settings_.tank_height_cm){
     pump_=false;return Report(false,0,false);
   }
   double percent=100.0*(settings_.tank_height_cm-distance_cm)/settings_.tank_height_cm;
   percent=floor(percent*100.0+0.5)/100.0;
   if (percent<=settings_.low_percent) pump_=true;
   else if (percent>=settings_.high_percent) pump_=false;
   has_last_=true; last_ms_=timestamp_ms;
   return Report(true,percent,pump_);
 }
 void reset(){pump_=false;has_last_=false;last_ms_=0;}
 private:
 Settings settings_;bool pump_,has_last_;uint32_t last_ms_;
 static bool is_newer(uint32_t candidate,uint32_t previous){
  const uint32_t delta=candidate-previous;
  return delta!=0U&&delta<0x80000000UL;
 }
};
}
#endif
