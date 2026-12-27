#pragma once
#include "../../../core/menu/settings_file.h"
#include "../../../core/ui/appearance.h"
#include <windows.h>
#include <stdio.h>
namespace menyoo_vr
{
// The language of the menu. Read when settings start, never while drawing.
inline Appearance loadAppearance(const char* path)
{
    Appearance appearance = defaultAppearance();
    if (!path || !*path)
        return appearance;
    const unsigned language = GetPrivateProfileIntA("MenuAppearance", "language", English, path);
    if (language <= Portuguese)
        appearance.language = language;
    return appearance;
}
inline bool saveAppearance(const char* path, const Appearance& appearance)
{
    if (!path || !*path || !validAppearance(appearance))
        return false;
    char language[12] = {};
    sprintf_s(language, "%u", appearance.language);
    return gx_settings_file::write("MenuAppearance", "language", language, path) != 0;
}
}
