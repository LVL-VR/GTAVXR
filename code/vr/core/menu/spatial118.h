#pragma once
#include "home_place.h"
#include "../ui/panel_placement.h"
#include "menu_look.h"
#include "../core/presentation_abi.h"
namespace gx_spatial118 {
enum { Nothing, Enter, Less, More, Up, Down, Back };
// World placement of the menu, in XR local coordinates. origin is the viewpoint the panel is
// drawn from, so the center always sits distance metres along its -Z axis.
struct Pin123 {
    enum { ViewLocked, Fixed, Companion };
    GxPose origin;
    bool held;
    unsigned serial;     // changes when the panel jumps. A slide or a drag keeps it, so a press survives
    bool manual,ready[2];
    int owner;GxPose gripStart,anchorStart;
    double distance,apart,since,last;bool glide;
    Pin123():origin(),held(false),serial(0),manual(false),owner(-1),distance(.48),apart(.48),since(0),last(0),glide(false){ready[0]=ready[1]=false;}
    void stop124(){owner=-1;ready[0]=ready[1]=false;}
    void leave124(){stop124();manual=glide=false;since=0;if(held){held=false;++serial;}}
    GxPose center()const{const GxPose f={0,0,-distance,0,0,0,1};return gx_panel::compose(origin,f);}
    // Upright panel at c whose front looks at the head. Never inherits head or wrist roll.
    static GxPose facing(const GxPose& head,const GxPose& c,double back){
        const double x=c.x-head.x,y=c.y-head.y,z=c.z-head.z,flat=sqrt(x*x+z*z);
        double yaw=atan2(-x,-z),pitch=atan2(y,flat);
        const double lim=1.05;pitch=pitch>lim?lim:pitch<-lim?-lim:pitch;
        const double sy=sin(yaw*.5),cy=cos(yaw*.5),sp=sin(pitch*.5),cp=cos(pitch*.5);
        GxPose q={0,0,0,cy*sp,sy*cp,-sy*sp,cy*cp};
        const GxPose f={0,0,back,0,0,0,1};
        const GxPose o=gx_panel::compose(q,f);
        q.x=c.x+o.x;q.y=c.y+o.y;q.z=c.z+o.z;return q;
    }
    static double yawOf(const GxPose& head){
        const GxPose f={0,0,-1,0,0,0,1};const GxPose d=gx_panel::compose(head,f);
        const double x=d.x-head.x,z=d.z-head.z;
        return x*x+z*z<.02?9.:atan2(-x,-z);
    }
    static double turn(double v){while(v>3.14159265)v-=6.2831853;while(v<-3.14159265)v+=6.2831853;return v;}
    // A new grip on the handle carries the panel in three axes. It keeps facing the player,
    // so it can also be brought closer or pushed away.
    bool move124(const GxPose& head,const GxPose hands[2],const float grips[2],unsigned mask,unsigned hot){
        if(!gx_panel::finitePose(head,1000.)){leave124();return false;}
        if(owner>=0){
            const int h=owner;
            if(!(mask&(1u<<h))||!(grips[h]>=.38f)||!gx_panel::finitePose(hands[h],1000.)){stop124();return true;}
            GxPose next=anchorStart;
            next.x+=hands[h].x-gripStart.x;next.y+=hands[h].y-gripStart.y;next.z+=hands[h].z-gripStart.z;
            double x=next.x-head.x,y=next.y-head.y,z=next.z-head.z,d=sqrt(x*x+y*y+z*z);
            if(d<.05||!gx_panel::finitePose(next,1000.)){stop124();return true;}
            const double keep=d<.30?.30:d>1.60?1.60:d;
            if(keep!=d){const double k=keep/d;next.x=head.x+x*k;next.y=head.y+y*k;next.z=head.z+z*k;}
            origin=facing(head,next,distance);apart=keep;glide=false;since=0;return true;
        }
        for(int h=0;h<2;h++){
            if(!(mask&(1u<<h))||!gx_panel::finitePose(hands[h],1000.)){ready[h]=false;continue;}
            if(grips[h]<.28f)ready[h]=true;
            if(grips[h]>=.68f){
                const bool start=ready[h]&&(hot&(1u<<h));ready[h]=false;
                if(start){
                    if(!held)origin=head;
                    anchorStart=center();gripStart=hands[h];owner=h;held=manual=true;return true;
                }
            }
        }
        return false;
    }
    // Fixed stays where it was opened. Companion waits until the player has clearly turned or
    // moved, then glides once to the front and rests again. Small head motion never moves it.
    void update(bool want,const GxPose& head,unsigned mode=Fixed,double metres=.48,double now=0){
        if(!want||!gx_panel::finitePose(head,1000.)){leave124();last=now;return;}
        const double dt=now>last?(now-last>.1?.1:now-last):0;last=now;
        if(metres!=distance&&metres>.3&&metres<3){distance=metres;if(held&&!manual){held=false;++serial;}}
        if(!held){
            GxPose c;const double yaw=yawOf(head);
            const GxPose f={0,0,-distance,0,0,0,1};
            c=gx_panel::compose(head,f);
            if(yaw>8.){c=head;c.z-=distance;}
            apart=distance;origin=facing(head,c,distance);
            held=true;glide=false;since=0;++serial;return;
        }
        if(owner>=0)return;
        const GxPose c=center();
        const double x=c.x-head.x,y=c.y-head.y,z=c.z-head.z,d=sqrt(x*x+y*y+z*z);
        if(!(d<apart+1.6)){manual=false;held=false;++serial;return;}
        if(mode!=Companion)return;
        const double look=yawOf(head);if(look>8.)return;
        const double mine=atan2(-x,-z),off=turn(look-mine);
        const double flat=sqrt(x*x+z*z),want_=apart<.3?.3:apart;
        const bool away=fabs(off)>.66||d>want_+.22||d<want_*.55;
        if(!glide){
            if(!away){since=0;return;}
            if(since<=0){since=now>0?now:1e-6;return;}
            if(now-since<.28)return;
            glide=true;
        }
        const double k=dt<=0?0:1-exp(-dt*5.5);if(k<=0)return;
        const double yaw=mine+off*k,dist=d+(want_-d)*k,level=flat>1e-4?atan2(y,flat):0;
        GxPose next=c;
        next.x=head.x-sin(yaw)*cos(level)*dist;next.z=head.z-cos(yaw)*cos(level)*dist;next.y=head.y+sin(level)*dist;
        origin=facing(head,next,distance);
        if(fabs(off)<.05&&fabs(d-want_)<.02){glide=false;since=0;}
    }
};
// The first four ids retain their saved RC09 colors. A custom tint encodes
// hue and softness in the same preference. Lift dark hues for text on slate.
// 18368 follows the protagonist with the colors of the game's own phones and character wheel.
inline unsigned hero128(unsigned key,unsigned actor){return key==18368u&&actor-1u<3u?18368u+actor:key;}
inline unsigned tone128(unsigned key){
    static const unsigned presets[]={0x55edff,0xabf15c,0xffba56,0xd2aaff,0xff9489,0x84baff,0xffa5d9,0xf6f9ff};
    if(key<8)return presets[key];
    if(key==18369)return 0x65b4d4;
    if(key==18370)return 0xabedab;
    if(key==18371)return 0xffa357;
    if(key>18367)return presets[0];
    unsigned hue=(key-8)%360, soft=(key-8)/360;
    unsigned m=64+soft*186/50,up=m+(255-m)*(hue%60)/60,down=255-up+m;
    unsigned r=255,g=m,b=m;
    switch(hue/60){
        case 0:g=up;break;
        case 1:r=down;g=255;break;
        case 2:r=m;g=255;b=up;break;
        case 3:r=m;g=down;b=255;break;
        case 4:r=up;b=255;break;
        case 5:b=down;break;
    }
    unsigned light=(r*21+g*72+b*7)/100;
    if(light<164){
        const unsigned n=164-light,d=255-light;
        r+=(255-r)*n/d;g+=(255-g)*n/d;b+=(255-b)*n/d;
    }
    return (r<<16)|(g<<8)|b;
}
struct Context126 {
    unsigned minute,day,actor,view,place;   // place: gx_home::Region
    char vehicle[32],area[64];
};
struct Sheet {
    Context126 world;
    enum { Basic, Coupe, FlightDeck, Magazine, Reticle, Calibration, Display, Figure, Motion, Garage, Orbit, Vibration,
        CarView, Steering, Tall, Neural, Force, Dash, Subs, HudEdit, Wrist, Pads, Stars, Slate, Headset, Tint, Wave, Canopy, Heroes, Terminal,
        // more pages of the VR menu
        WristKeys, WristPair, WristAxes, WristStars, ScopeView, GunAxes, HandAxes, Detail, Resolution, RoadFeel, StickMove, Punch, SeatPlace, PanelSet,
        // cheat pages
        Power, Money, ClockFace, Skies, Crowd, Wardrobe, Props, Clones, Showroom, Armory, MapArt, Ink, Wounds, Rockets, Gauge, Neon, Trail, Slam, Workshop,
        Paint, Rim, OpenDoor, Glazing, Emblem, Pieces, Beams, Motor, Kit, SmokeTrail, Beam, Loadout, SheetArts };
    unsigned art126;
    unsigned page,lang,offset,total,count,sel,blocked,choices,identity,view;
    unsigned span125;
    bool prev125()const{return span125||external?offset!=0:sel!=0;}
    bool next125()const{return span125||external?offset+count<total:sel+1<total;}
    unsigned long long stamp;
    double l,t,w,h,wide,high,distance;
    bool external;
    unsigned pinSerial;
    enum { Standard,Actions,Confirm,Lessons,Find,Interface,Map,Arms,Driving,Captions,Setup,Dashboard,Settings,Access,Grid,Card };
    unsigned design,wall,lesson,progress,chapter,quiet,phase,recents,subtitle,opacity;
    char query[16];
    unsigned sliders,facts,level[14];
    unsigned char glyph[14],badge[14];   // 1 + line icon, or 1 + app icon, at the start of each row
    unsigned swatch[14],tint;             // 0x1RRGGBB: the colour a row stands for, and the one being edited
    unsigned skin,handMode,reach,handMask,palette,compact,contrast,liveMode;
    unsigned hud,empty,turnRow,turnStep,drag,dragValue,app,autoTint;   // drag: 1 + thousandths of the track under the finger
    int aside;
    enum { AppResume,AppGuide,AppHud,AppShortcuts,AppSettings,AppRecenter,AppCheat,AppQuick,AppMods,AppStory,AppPeople,AppGame,
           AppSearch,AppVehicles,AppWeapons,AppSubtitles,AppInterface,AppCalibration,AppMovement,AppBody,AppPhysics,AppButtons,
           AppHaptics,AppImage,AppAppearance,AppCamera,AppDiagnostics,AppFlight,AppReload,AppHeight,AppWrist,AppConfirm,AppNeural,
           AppChute,AppPanels,
           AppPlayer,AppCash,AppTime,AppWeather,AppModel,AppWardrobe,AppProps,AppClone,AppTeleport,AppInk,AppDamage,AppRockets,AppBoost,AppNeon,AppRoute,
           AppSlam,AppWorkshop,AppPaint,AppWheels,AppDoors,AppWindows,AppEmblem,AppPieces,AppLights,AppEngine,AppKit,AppLaser,AppLoadout,AppSmoke,AppFavourites,AppCount };
    // Single source of coordinates in atlas pixels, shared by paint and picking. At 48 cm one
    // pixel is .328 mm: an 82 px target is 27 mm with 2.6 mm between neighbours.
    enum { Width=1280, Height=896, Atlas=896, Pitch=90, Row=82, Rows=7 };
    struct Rect {
        int x,y,w,h;
        bool inside(double u,double v)const{return u>=x&&v>=y&&u<x+w&&v<y+h;}
    };
    static Rect box(int x,int y,int w,int h){const Rect r={x,y,w,h};return r;}
    bool partAxes()const{return chapter==2||(chapter>=10&&chapter<30);}
    bool home()const{return skin==1;}
    bool bar()const{return skin==1&&compact;}
    bool hero()const{return external||design==Interface||(design>=Map&&design<=Access)||design==Lessons;}
    bool twin()const{return count>Rows&&!external&&design==Standard;}
    Rect tile(unsigned i)const{
        const int n=int(i);
        if(bar())return box(44+(n%6)*200,560+(n/6)*158,192,150);
        if(skin==1){
            if(!i)return box(58,632,408,104);
            if(n==11)return box(756,602,488,148);
            return box(508+((n-1)%3)*248,118+((n-1)/3)*160,240,156);
        }
        if(design==Confirm&&count==2)return box(198+n*452,560,432,116);
        if(design==Actions)return box(36+(n%5)*243,124+(n/5)*212,234,203);
        if(design==Grid)return box(36+(n%2)*610,124+(n/2)*Pitch,598,Row);
        if(design==Find)return box(36+(n%2)*610,222+(n/2)*Pitch,598,Row);
        if(design==Card){
            if(n<2)return box(440,124+n*Pitch,804,Row);
            if(n==2)return box(440,322,804,116);
            return box(440+((n-3)%2)*406,452+((n-3)/2)*100,398,92);
        }
        if(twin())return box(36+(n/7)*610,124+(n%7)*Pitch,598,Row);
        const int c=count<4?4:int(count),dy=c>Rows?630/c:c==Rows?Pitch:c==6?104:112;
        const int left=hero()?440:120;
        return box(left,124+n*dy,hero()?804:1040,dy-8);
    }
    // Value controls live inside their row, large enough for a fingertip.
    Rect plus(unsigned i)const{const Rect r=tile(i);return box(r.x+r.w-grab()-8,r.y+6,grab(),r.h-12);}
    int grab()const{return twin()?72:84;}
    int span()const{return twin()?172:236;}
    Rect track(unsigned i)const{const Rect r=tile(i);return box(r.x+r.w-grab()-16-span(),r.y+6,span(),r.h-12);}
    Rect minus(unsigned i)const{const Rect r=tile(i);return box(r.x+r.w-2*grab()-24-span(),r.y+6,grab(),r.h-12);}
    Rect dock(unsigned i)const{
        if(bar())return box(0,0,0,0);
        return box(36+int(i)*304,772,296,96);
    }
    Rect back()const{return bar()?box(60,474,104,72):box(36,20,112,84);}
    Rect scroll(int direction)const{return box(direction<0?36:1068,780,176,88);}
    Rect finder()const{return bar()?box(1000,474,220,72):box(508,16,488,92);}
    Rect handle()const{return bar()?box(190,474,780,72):home()?box(160,8,340,108):box(160,8,860,108);}
    bool colors128()const{return skin==2&&!external&&design==Interface&&sel==0;}
    enum { AutoColor=18368 };
    Rect swatch128(unsigned n)const{return box(52+int(n%3)*120,140+int(n/3)*88,112,80);}
    Rect spectrum128()const{return box(48,420,360,151);}
    int custom128(double u,double v)const{
        const Rect r=spectrum128();
        int x=int(u)-r.x,y=int(v)-r.y;
        return 8+(x<0?0:x>359?359:x)+360*(((y<0?0:y>150?150:y)+1)/3);
    }
    bool enabled126(unsigned n)const{
        if(n==29)return !empty&&total>0;
        if(n==26||n==27)return query[0]!=0;
        unsigned len=0;while(len<sizeof(query)&&query[len])++len;
        return len+1<sizeof(query) && (n<26||(n==28&&len&&query[len-1]!=' ')||(n==30&&(lang==1||lang==2)));
    }
    Rect key(unsigned n)const{
        // IDs are stable input tokens. Geometry is independent of ASCII order.
        const char* letters="QWERTYUIOPASDFGHJKLZXCVBNM";
        const int step=121,w_=113,h_=88,y0=412,dy=94;
        int i=0;while(i<26&&unsigned(letters[i]-'A')!=n)++i;
        if(i<26){
            if(i<10)return box(36+step*i,y0,w_,h_);
            if(i<19)return box((lang?36:97)+step*(i-10),y0+dy,w_,h_);
            return box(97+step*(i-19),y0+2*dy,w_,h_);
        }
        if(n==26)return box(97+step*7,y0+2*dy,300,h_);
        if(n==30&&lang)return box(36+step*9,y0+dy,w_,h_);
        if(n==27)return box(36,y0+3*dy,234,h_);
        if(n==28)return box(278,y0+3*dy,596,h_);
        if(n==29)return box(882,y0+3*dy,362,h_);
        return box(0,0,0,0);
    }
    double tip()const{return reach==1?.06:reach==2?.08:.07;}
    double scale()const{return gx_menu_look::scale();}

    bool matches(const Sheet& b)const{
        return sliders==b.sliders && design==b.design && pinSerial==b.pinSerial && skin==b.skin && compact==b.compact && reach==b.reach && handMode==b.handMode && handMask==b.handMask && identity==b.identity && page==b.page && lang==b.lang && offset==b.offset &&
            choices==b.choices && blocked==b.blocked && count==b.count && total==b.total && view==b.view && external==b.external &&
            distance==b.distance && wide==b.wide && high==b.high;
    }
};
inline unsigned mix(unsigned h,const char* s){
    while(*s)h=(h^(unsigned char)*s++)*16777619u;return h;
}
inline unsigned identify(const menyoo_vr::DrawFrame& f,Sheet& a){
    unsigned hash=2166136261u;a.blocked=a.choices=0;
    for(unsigned i=0;i<f.count;++i){
        const menyoo_vr::DrawPrimitive& p=f.commands[i];
        if(p.kind!=2||p.rightAligned)continue;
        if(p.y<.155f){hash=mix(hash,p.text);continue;}
        int r=int((p.y-.159f)/.035f);
        if(r>=0&&unsigned(r)<a.count&&fabs(p.y-(.16f+.035f*r))<.002f){
            if(p.centered)a.blocked|=1u<<r;
            hash=mix(hash,p.text);
        }
    }
    for(unsigned j=0;j<f.count;++j){
        const menyoo_vr::DrawPrimitive& p=f.commands[j];
        if(p.kind!=2||!p.rightAligned||p.y<.16f||(a.external&&strcmp(p.texture,"adjust")))continue;
        unsigned r=unsigned((p.y-.16f)/.035f+.5f);
        if(r<a.count&&!(a.facts&(1u<<r)))a.choices|=1u<<r;
    }
    return hash;
}
struct Point {
    double x,y,z;
    int row,op;
    bool visible,nearTip;
};
inline void hit(Point& p,const Sheet& s,double x,double y){
    p.x=x;p.y=y;p.op=0;p.row=-1;
    p.visible=x>=s.l&&x<=s.l+s.w&&y>=s.t&&y<=s.t+s.h;
    if(!s.skin||!p.visible)return;
    {
        const double u=x*Sheet::Width,v=y*Sheet::Height;
        if(s.bar()&&v<460){p.visible=false;return;}
        if(s.back().inside(u,v)){p.op=Back;return;}
        if(s.skin==1){
            if(s.finder().inside(u,v)){p.op=Enter;p.row=-6;return;}
            for(unsigned j=0;j<4;j++)if(s.dock(j).inside(u,v)){p.op=Enter;p.row=-2-int(j);return;}
        }else if(s.count<s.total){
            if(s.prev125()&&s.scroll(-1).inside(u,v)){p.op=Up;return;}
            if(s.next125()&&s.scroll(1).inside(u,v)){p.op=Down;return;}
        }
        if(s.colors128()){
            for(unsigned i=0;i<9;i++)if(s.swatch128(i).inside(u,v)){p.row=i<8?-40-int(i):-49;p.op=Enter;return;}
            if(s.spectrum128().inside(u,v)){p.row=-48;p.op=Enter;return;}
        }
        if(s.design==Sheet::Find)for(unsigned k=0;k<(s.lang?31u:30u);++k)
            if(s.key(k).inside(u,v)&&s.enabled126(k)){p.row=-7-int(k);p.op=Enter;return;}
        if(s.empty)return;
        for(unsigned j=0;j<s.count;j++)if(s.tile(j).inside(u,v)&&!(s.blocked&(1u<<j))){
            p.row=int(s.offset+j);p.op=Enter;
            if(s.choices&(1u<<j)){
                // Forgive the gap between a sign and its value: the nearest one takes it.
                if(u>=s.plus(j).x-8)p.op=More;
                else if(u>=s.minus(j).x-10&&u<s.track(j).x)p.op=Less;
            }
            return;
        }
        return;
    }
}
// Finger or ray, never both. Once the finger is in charge it keeps the hand until it is clearly away.
enum { FingerIn=100, FingerOut=140 };   // millimetres in front of the panel
inline Point project(const Sheet& s,const GxPose& head,const GxPose* grip,const GxPose* aim,bool finger=false){
    Point p={};p.row=-1;
    if(!(s.wide>0&&s.high>0&&s.distance>.3))return p;
    if(grip&&s.handMode!=2){
        const GxPose q=gx_panel::relative(head,gx_menu_look::fingertip(*grip,aim,s.tip()));
        p.z=q.z+s.distance;
        const double front=(finger?FingerOut:FingerIn)*.001,edge=finger?.06:.025,back=finger?.12:.09;
        if(p.z>=-back&&p.z<front&&fabs(q.x)<s.wide*.5+edge&&fabs(q.y)<s.high*.5+edge){
            p.nearTip=true;
            hit(p,s,s.l+(.5+q.x/s.wide)*s.w,s.t+(.5-q.y/s.high)*s.h);
            return p;
        }
    }
    if(aim){
        const GxPose f={0,0,-1,0,0,0,1};
        const GxPose a=gx_panel::relative(head,*aim),b=gx_panel::compose(a,f);
        if(b.z<a.z-.05&&a.z>-s.distance){
            const double k=(-s.distance-a.z)/(b.z-a.z);
            hit(p,s,s.l+(.5+(a.x+k*(b.x-a.x))/s.wide)*s.w,s.t+(.5-(a.y+k*(b.y-a.y))/s.high)*s.h);
        }
    }
    return p;
}
struct Intent {int op,row,hand;};
struct Contact {
    int owner,hover,slider124;
    bool neutral[2],front[2],touch;
    Point start,cursor;Sheet held;
    Contact(){reset();}
    void reset(){slider124=owner=hover=-1;neutral[0]=neutral[1]=front[0]=front[1]=touch=false;cursor=Point();}
    static bool slide(const Sheet& s,const Point& q){
        return s.skin==2&&q.op==Enter&&q.row>=int(s.offset)&&q.row<int(s.offset+s.count)&&
            (s.sliders&(1u<<(q.row-s.offset)))&&s.track(q.row-s.offset).inside(q.x*1280.,q.y*896.);
    }
    // Where the finger is on the slider it pressed: 1..1001, or 0 when it is not moving one.
    unsigned dragging(const Sheet& s)const{
        return owner>=0&&slide(s,start)&&cursor.visible&&cursor.op==Enter&&cursor.row==start.row?1u+unsigned(portion(s,cursor)):0u;
    }
    static int portion(const Sheet& s,const Point& q){
        const Sheet::Rect r=s.track(q.row-s.offset);
        const double pos=(q.x*1280.-r.x-18)/(r.w-36);
        return pos<=0?0:pos>=1?1000:int(pos*1000.+.5);
    }
    Intent step(const Sheet& s,const Point p[2],const float trig[2],unsigned active){
        slider124=-1;Intent out={0,-1,-1};
        if(owner>=0&&(!held.matches(s)||!(active&(1u<<owner)))){reset();return out;}
        int pick=-1;const int was=owner;
        for(int j=0;j<2;j++){
            const int k=1-j;
            if(!(active&(1u<<k))){neutral[k]=front[k]=false;continue;}
            const Point& q=p[k];
            bool press=neutral[k]&&trig[k]>=.68f&&(!q.nearTip||q.z>.02); // in front of the glass the trigger also picks what the finger marks
            bool tap=q.nearTip&&q.z<.002&&front[k]&&trig[k]<.3f;
            if(trig[k]<.25f)neutral[k]=true;
            if(trig[k]>=.68f)neutral[k]=false;
            front[k]=q.nearTip&&(q.z>.016||(front[k]&&q.z>.002));
            if(!q.visible){front[k]=false;continue;}
            if(pick<0||q.nearTip||(!p[pick].nearTip&&hover==k))pick=k;
            if(was<0&&owner<0&&q.op&&(tap||press)){
                owner=k;start=q;held=s;touch=tap;
            }
        }
        hover=owner>=0?owner:pick;cursor=hover<0?Point():p[hover];
        if(owner<0)return out;
        const Point& q=p[owner];
        if(!q.visible||q.nearTip!=start.nearTip||(touch&&trig[owner]>=.3f)){reset();return out;}
        if(was>=0&&(touch?q.z>.014:trig[owner]<.25f)){
            const double dy=q.y-start.y,dx=q.x-start.x;
            if(s.colors128()&&start.row==-48&&q.row==-48&&q.op==Enter){
                slider124=s.custom128(q.x*1280.,q.y*896.);out.op=Enter;out.row=-48;
            }else if(slide(s,start)&&start.row==q.row){
                slider124=portion(s,q);out.op=Enter;out.row=q.row;
            }else if(s.skin!=1&&s.design!=Sheet::Confirm&&start.row>=0&&q.row>=0&&fabs(dy)>.075&&fabs(dy)>fabs(dx)){
                out.op=dy>0?Up:Down;
            }else if(start.row>=0&&q.row==start.row&&(s.choices&(1u<<(start.row-s.offset)))&&start.op==Enter&&fabs(dx)>.045){
                out.op=dx>0?More:Less;out.row=start.row;
            }else if(q.row==start.row&&q.op&&q.op==start.op&&fabs(dy)<.06&&fabs(dx)<.06){
                out.op=start.op;out.row=start.row;
            }
            out.hand=owner;owner=-1;
            neutral[0]=neutral[1]=front[0]=front[1]=false;
        }
        return out;
    }
};
}