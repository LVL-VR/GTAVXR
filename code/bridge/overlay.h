#pragma once
#include "bridge.h"
#include <cstring>
// Separate POD extension; no change to the existing frame/input ABI.
#pragma pack(push,8)
struct GxOverlay {
    // version 3 = the iFruit XR picture arrives with the frame. Fixed POD layout.
    uint32_t size,version,visible,selected,row_count,revision;
    char title[64],rows[12][80],footer[128];
};
#pragma pack(pop)
static_assert(sizeof(GxOverlay)==1176,"overlay POD ABI");
typedef int (GX_CALL *GxSetOverlay)(void*,const GxOverlay*);
namespace gx_ui {
inline bool valid(const GxOverlay&s){
    if(s.size!=sizeof(s)||s.version<1||s.version>3||s.visible>1||s.row_count>12||(s.row_count&&s.selected>=s.row_count)||
       !memchr(s.title,0,sizeof(s.title))||!memchr(s.footer,0,sizeof(s.footer)))return false;
    for(unsigned r=0;r<s.row_count;++r)if(!memchr(s.rows[r],0,sizeof(s.rows[r])))return false;return true;
}
}
