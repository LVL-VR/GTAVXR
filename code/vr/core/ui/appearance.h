#pragma once
#include <stdint.h>
namespace menyoo_vr
{
enum LanguageId
{
    English = 0,
    Spanish = 1,
    Portuguese = 2 // Brazilian Portuguese
};
struct Appearance
{
    uint32_t size, version, language, reserved;
};
// Menu language option: English -> Spanish -> Portuguese -> English.
inline uint32_t nextLanguage(uint32_t language)
{
    return language == English ? Spanish : (language == Spanish ? Portuguese : English);
}
inline Appearance defaultAppearance()
{
    Appearance appearance = {};
    appearance.size = sizeof(appearance);
    appearance.version = 1;
    appearance.language = English;
    return appearance;
}
inline bool validAppearance(const Appearance& a)
{
    return a.size == sizeof(a) && a.version == 1 && a.language <= Portuguese && !a.reserved;
}
}
