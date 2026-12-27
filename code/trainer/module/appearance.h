#pragma once
#include <stdint.h>
namespace menyoo_vr {
enum LanguageId { English=0,Spanish=1,Portuguese=2 };
struct Colour {uint32_t r,g,b,a;};
struct Appearance {uint32_t size,version,language,reserved;};
inline Appearance defaultAppearance(){Appearance a={};a.size=sizeof(a);a.version=1;a.language=English;return a;}
inline bool validAppearance(const Appearance&a){return a.size==sizeof(a)&&a.version==1&&a.language<=Portuguese&&!a.reserved;}
}
