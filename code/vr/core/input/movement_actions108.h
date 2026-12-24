#pragma once
#include "action_bindings.h"
#include <math.h>
#include <stdint.h>
namespace gx_move108 {
// Independent source codes preserve the existing six-button/seven-action encoding.
enum Source { NATIVE=0,A=1,B,X,Y,L3,R3,RIGHT_UP,SourceCount };
inline bool allowedBike(int source,const gx_action_bindings::Config& bindings,const int* map=0){
    if(source<=0||source>=SourceCount)return source==0;
    if(source==RIGHT_UP)return true;
    const unsigned button=unsigned(source-1);
    const int selected=map?gx_button_map::sanitize(map[button]):gx_button_map::SAME;
    const int defaults[]={gx_button_map::T_A,gx_button_map::T_B,gx_button_map::T_X,gx_button_map::T_Y,gx_button_map::T_L3,gx_button_map::T_R3};
    const int target=selected==gx_button_map::SAME?defaults[button]:selected;
    // Do not consume the source that still supplies pedalling or vehicle exit.
    if(target==gx_button_map::T_A||target==gx_button_map::T_Y)return false;
    for(unsigned a=0;a<gx_action_bindings::COUNT;++a)
        if((gx_action_bindings::contexts(a)&gx_action_bindings::VEHICLE)&&bindings.get(a).button==button)return false;
    return true;
}
inline const char* name(int source,bool spanish){
    static const char* names[]={"As usual","A","B","X","Y","L3","R3","Right stick up"};
    if(source<0||source>=SourceCount)source=0;
    if(spanish&&source==0)return "Como siempre";
    if(spanish&&source==RIGHT_UP)return "Stick derecho arriba";
    return names[source];
}
struct Latch {
    unsigned context;int source;bool armed,down;uint64_t tick;
    Latch():context(0),source(0),armed(false),down(false),tick(0){}
    void reset(){context=0;source=0;armed=down=false;tick=0;}
    bool update(unsigned ctx,int bind,bool eligible,double pressure,uint64_t now){
        if(!eligible||!ctx||bind<=0||bind>=SourceCount||pressure!=pressure||pressure<0||pressure>1){reset();return false;}
        if(context!=ctx||source!=bind||!tick||now<tick||now-tick>200){armed=down=false;context=ctx;source=bind;}
        tick=now;
        if(pressure<=.25){armed=true;down=false;}
        else if(pressure>=.70&&armed){down=true;armed=false;}
        return down;
    }
};
}
