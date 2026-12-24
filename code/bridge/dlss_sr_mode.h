// GTAVXR-owned translation of our selection to the public NGX SR enum.
// These are interface values, not shader/model implementation or NR policy.
#pragma once
#include "eye_chain.h"
namespace gx_eye_chain {
inline bool NgxSrQuality(uint32_t mode,uint32_t& quality){
    switch(mode){
    case QUALITY:quality=2;return true;
    case BALANCED:quality=1;return true;
    case PERFORMANCE:quality=0;return true;
    case ULTRA:quality=3;return true;
    default:quality=0;return false; // OFF/invalid never creates an SR feature.
    }
}
}
