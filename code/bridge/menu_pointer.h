#pragma once
namespace gx_menu_hand {
// One pointer at a time. The leaving one is gone before the next appears, on both hands.
struct Blend {
    double ray[2],finger[2];
    Blend(){clear();}
    void clear(){ray[0]=ray[1]=finger[0]=finger[1]=0;}
    void step(double seconds,unsigned rays,unsigned fingers){
        const double k=seconds>0?(seconds>.1?1:seconds/.06):0;
        const auto fade=[&](double& v){v-=k;if(v<0)v=0;};
        const auto grow=[&](double& v){v+=k;if(v>1)v=1;};
        if(fingers)rays=0;
        bool busy=false;
        for(unsigned h=0;h<2;++h){
            if(!(rays&(1u<<h)))fade(ray[h]);
            if(!(fingers&(1u<<h)))fade(finger[h]);
            busy=busy||(ray[h]>0&&!(rays&(1u<<h)))||(finger[h]>0&&!(fingers&(1u<<h)));
        }
        if(!busy)for(unsigned h=0;h<2;++h){if(rays&(1u<<h))grow(ray[h]);if(fingers&(1u<<h))grow(finger[h]);}
    }
};
}
