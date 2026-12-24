#pragma once
#include "pose.h"
#include <cstdint>
namespace ready078 {
// When may the first image be shown? A steady tracked head is accepted after three poses: the first pose of some
// runtimes is valid and still jumps more than one metre. Everything else that is usable starts after a short limit,
// because a head-set that never satisfies a stricter rule would stay black for ever. Whatever is missing has a name.
enum Missing : unsigned { Ready, Session, Render, Views, Focus, Position, Orientation, Pose, Eyes, Steady, Tracking };
inline const char*name(unsigned m){
 static const char*const n[]{"none","session","should_render","views","focus","position","orientation","pose","eye_distance","steady_head","tracking"};
 return m<sizeof(n)/sizeof(*n)?n[m]:"unknown";
}
struct Gate {
 static constexpr uint64_t LimitMs=3000;
 // Only impossible separations: runtimes scale the reported distance with their world-size setting.
 static constexpr double MinEyes=.005,MaxEyes=.40;
 unsigned stable=0;
 Missing missing=Session;
 double eyes_m=0,cant_degrees=0;
 bool limited=false;
 uint64_t since=0;
 pose075::Pose previous{};
 void wait(Missing why){missing=why;stable=0;since=0;}
 bool accept(bool tracked,const std::array<pose075::Pose,2>&eyes,uint64_t now){
  for(const auto&p:eyes)(void)pose075::pose(p); // finite/unit quaternion, before arithmetic
  auto center=eyes[0];const auto&r=eyes[1];
  const double dx=center.x-r.x,dy=center.y-r.y,dz=center.z-r.z;
  eyes_m=std::sqrt(dx*dx+dy*dy+dz*dz);
  const double parallel=std::min(1.,std::abs(center.qx*r.qx+center.qy*r.qy+center.qz*r.qz+center.qw*r.qw));
  cant_degrees=2*std::acos(parallel)*180/3.141592653589793; // reported, never a reason to stay black
  if(!(eyes_m>=MinEyes&&eyes_m<=MaxEyes)){wait(Eyes);return false;}
  center.x=(center.x+r.x)*.5;center.y=(center.y+r.y)*.5;center.z=(center.z+r.z)*.5;
  const double x=center.x-previous.x,y=center.y-previous.y,z=center.z-previous.z;
  const double dot=std::min(1.,std::abs(center.qx*previous.qx+center.qy*previous.qy+center.qz*previous.qz+center.qw*previous.qw));
  const bool close=x*x+y*y+z*z<=.02*.02&&dot>=std::cos(1.*3.141592653589793/180.); // quaternion half-angle: 2deg
  stable=stable&&close?stable+1:1;previous=center;
  if(!since)since=now?now:1;
  limited=now-since>=LimitMs&&now>since;
  if((tracked&&stable>=3)||limited){limited=!(tracked&&stable>=3);missing=Ready;return true;}
  missing=tracked?Steady:Tracking;return false;
 }
};
}
