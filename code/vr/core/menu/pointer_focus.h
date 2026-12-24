#pragma once
// One owner for the highlighted row. The hand and the stick never highlight at the same time: the last one the
// player used decides, and it keeps its row while the ray crosses an empty gap.
#include "spatial118.h"
namespace gx_spatial118 {
struct PointerFocus {
    bool stick;                 // the stick leads and the pointer is hidden
    Point lead;                 // last target of the pointer on this page
    unsigned page,view,offset;bool external,known;
    double since,last,rest;     // seconds
    GxPose calm[2];bool have[2];int hand;
    PointerFocus(){clear();}
    void clear(){
        stick=true;known=external=false;page=view=offset=0;since=last=rest=0;hand=-1;have[0]=have[1]=false;forget();
    }
    void forget(){lead=Point();lead.row=-1;}
    static double turned(const GxPose& a,const GxPose& b){
        const GxPose f={0,0,-1,0,0,0,1};
        const GxPose p=gx_panel::compose(a,f),q=gx_panel::compose(b,f);
        const double x=(p.x-a.x)-(q.x-b.x),y=(p.y-a.y)-(q.y-b.y),z=(p.z-a.z)-(q.z-b.z);
        return sqrt(x*x+y*y+z*z);
    }
    static double moved(const GxPose& a,const GxPose& b){
        const double x=a.x-b.x,y=a.y-b.y,z=a.z-b.z;return sqrt(x*x+y*y+z*z);
    }
    void turnPage(const Sheet& s,double now){
        if(known&&page==s.page&&view==s.view&&offset==s.offset&&external==s.external)return;
        known=true;page=s.page;view=s.view;offset=s.offset;external=s.external;since=now;forget();
    }
    // Decides who leads. The pointer comes back with a clear movement of the hand, the trigger or a touch;
    // the tremor of a hand that only pushes the stick, or a slow drift, does not bring it back.
    void update(const Point p[2],const GxPose* pose[2],const float trig[2],unsigned mask,bool pushed,double now){
        const double dt=now>last?now-last:0;last=now;
        if(pushed){stick=true;hand=-1;rest=now;}
        const bool still=now-rest<.25;
        const double k=dt>.5?1:1-exp(-dt/.6);
        for(int h=0;h<2;++h){
            if(!(mask&(1u<<h))||!pose[h]){have[h]=false;continue;}
            const GxPose& a=*pose[h];
            if(!have[h]||still){calm[h]=a;have[h]=true;if(!stick||still)continue;}
            const bool shown=p[h].visible;
            if(stick&&!pushed&&shown&&(trig[h]>.35f||(p[h].nearTip&&p[h].z<.03)||turned(a,calm[h])>.052||moved(a,calm[h])>.035)){
                stick=false;hand=h;
            }
            // Normalised blend: enough for the small angles this follows.
            GxPose& c=calm[h];
            const double side=c.qx*a.qx+c.qy*a.qy+c.qz*a.qz+c.qw*a.qw<0?-1:1;
            c.x+=(a.x-c.x)*k;c.y+=(a.y-c.y)*k;c.z+=(a.z-c.z)*k;
            c.qx+=(side*a.qx-c.qx)*k;c.qy+=(side*a.qy-c.qy)*k;c.qz+=(side*a.qz-c.qz)*k;c.qw+=(side*a.qw-c.qw)*k;
            const double n=sqrt(c.qx*c.qx+c.qy*c.qy+c.qz*c.qz+c.qw*c.qw);
            if(n>1e-6){c.qx/=n;c.qy/=n;c.qz/=n;c.qw/=n;}else c=a;
        }
    }
    void follow(const Point& cursor){if(!stick&&cursor.visible&&cursor.op)lead=cursor;}
    // What the page highlights. Without a target the row of the stick is shown; a new page waits a moment for
    // the pointer first, so the highlight does not jump twice.
    Point highlight(const Point& cursor,double now)const{
        Point q=cursor;
        if(stick){q=Point();q.row=-1;return q;}
        if(q.visible&&q.op)return q;
        q.visible=true;
        if(lead.op){q.op=lead.op;q.row=lead.row;return q;}
        if(now-since<.2){q.op=Enter;q.row=-99;return q;}
        q=cursor;return q;
    }
};
}
