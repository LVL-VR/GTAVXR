#pragma once
// Extra state of the iFruit XR menu. Travels in a free text row of overlay version 3, which draws no text.
// The same bytes are used by the game and by the bridge, so the finger that is drawn is the finger that touches.
#include <stdint.h>
#pragma pack(push,4)
struct GxMenuLook {
    enum { Magic=0x31314647, Row=1 };
    // Hover, Grab, Drag, Press, Ray and Finger take one bit per hand. Ray and Finger say which pointer is in
    // charge: the game decides once and the bridge draws only that one. With neither, the stick leads.
    enum { Contrast=1, Calm=2, Hover=4, Grab=16, Drag=64, Press=256, Ray=1024, Finger=4096 };
    uint32_t magic,accent,flags,scene;
};
#pragma pack(pop)
static_assert(sizeof(GxMenuLook)==16,"menu look POD");
namespace gx_menu_look {
// Metres shown for every metre of the base panel (.7 m at 1.4 m).
inline double scale(){return 1.75;}
// Point of contact: where an extended index finger ends while the hand holds the controller.
// It follows the pointing direction, so the drawn finger always continues the real hand.
inline GxPose fingertip(const GxPose& grip,const GxPose* aim,double reach){
    GxPose base=grip;
    if(!aim){const GxPose o={0,0,-reach,0,0,0,1};return gx_panel::compose(base,o);}
    base.qx=aim->qx;base.qy=aim->qy;base.qz=aim->qz;base.qw=aim->qw;
    const GxPose o={0,.018,-(reach+.040),0,0,0,1};
    return gx_panel::compose(base,o);
}
}
