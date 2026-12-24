#ifndef LORD_SUMI_WATER_LEVEL_WATCH_H
#define LORD_SUMI_WATER_LEVEL_WATCH_H
#include <math.h>
#include <stdint.h>
namespace waterlevel {
struct Settings {
 double tank_height_cm,low_percent,high_percent;uint32_t max_age_seconds;
 Settings(double height,double low=20,double high=80,uint32_t age=300):tank_height_cm(height),low_percent(low),high_percent(high),max_age_seconds(age){}
};
struct Report {
 bool valid;double level_percent;bool pump_on;
 Report(bool v,double l,bool p):valid(v),level_percent(l),pump_on(p){}
};
inline bool valid_settings(const Settings& s){
 return isfinite(s.tank_height_cm)&&isfinite(s.low_percent)&&isfinite(s.high_percent)&&s.tank_height_cm>0&&s.low_percent>=0&&s.low_percent<s.high_percent&&s.high_percent<=100&&s.max_age_seconds>0;
}
class Monitor {
 public:
 explicit Monitor(Settings settings):settings_(settings),pump_(false),has_last_(false),last_(0){}
 Report record(uint32_t timestamp,double distance_cm,uint32_t now){
  if(!valid_settings(settings_)||timestamp>now||now-timestamp>settings_.max_age_seconds||(has_last_&&timestamp<=last_)||!isfinite(distance_cm)||distance_cm<0||distance_cm>settings_.tank_height_cm){pump_=false;return Report(false,0,false);}
  double percent=100.0*(settings_.tank_height_cm-distance_cm)/settings_.tank_height_cm;
  percent=floor(percent*100.0+0.5)/100.0;
  if(percent<=settings_.low_percent)pump_=true;else if(percent>=settings_.high_percent)pump_=false;
  has_last_=true;last_=timestamp;return Report(true,percent,pump_);
 }
 private: Settings settings_;bool pump_,has_last_;uint32_t last_;
};
// Fixed five-sample median for rejecting isolated ultrasonic spikes.
// Until five valid readings exist, no filtered distance is available.
class MedianDistanceFilter {
 public:
 static const uint8_t WINDOW=5;
 explicit MedianDistanceFilter(double maximum_cm):maximum_cm_(maximum_cm),count_(0),next_(0){
  if(!isfinite(maximum_cm_)||maximum_cm_<=0)maximum_cm_=0;
 }
 bool add(double distance_cm,double& median_out){
  if(maximum_cm_<=0||!isfinite(distance_cm)||distance_cm<0||distance_cm>maximum_cm_)return false;
  samples_[next_]=distance_cm;next_=static_cast<uint8_t>((next_+1U)%WINDOW);
  if(count_<WINDOW)++count_;
  if(count_<WINDOW)return false;
  double sorted[WINDOW];
  for(uint8_t i=0;i<WINDOW;i++)sorted[i]=samples_[i];
  for(uint8_t i=1;i<WINDOW;i++){
   double value=sorted[i];int8_t j=static_cast<int8_t>(i)-1;
   while(j>=0&&sorted[static_cast<uint8_t>(j)]>value){sorted[static_cast<uint8_t>(j+1)]=sorted[static_cast<uint8_t>(j)];--j;}
   sorted[static_cast<uint8_t>(j+1)]=value;
  }
  median_out=sorted[WINDOW/2];return true;
 }
 void reset(){count_=0;next_=0;}
 uint8_t count()const{return count_;}
 private: double maximum_cm_,samples_[WINDOW];uint8_t count_,next_;
};
}
#endif
