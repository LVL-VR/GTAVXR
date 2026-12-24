#pragma once
#ifndef GTAVXR_QUALITY_H
#define GTAVXR_QUALITY_H
// GTAVXR build141 C (F3): OPTIONAL quality page (VR Menu > Settings > Quality). Pure policy, modern + v110.
 
 
//  - INSTANT rows (FXAA, tessellation): individual scalar consumers, committed between completed eye pairs.
 
 
 
// Every editable value defaults to UNCHANGED (-1): opening the page forces/normalizes/saves nothing.
namespace gx_quality
{
enum Row
{
    FXAA = 0,
    TESSELLATION,
    VR_SCALE,
    SHADOWS,
    SOFT_SHADOWS,
    REFLECTIONS,
    MSAA,
    AMBIENT_OCCLUSION,
    WATER,
    POST_FX,
    GRASS,
    PARTICLES,
    TEXTURES,
    BACK,
    ROW_COUNT
}; // build164: the per-eye fixes submenu is gone (fixes are permanent)
enum Mode
{
    INSTANT = 0,
    RESTART_GAME = 1,
    GTA_RESET_UNVERIFIED = 2,
    NO_MODE = 3
};
const int Unchanged = -1;
inline unsigned mode(unsigned row)
{
    if (row == FXAA || row == TESSELLATION)
        return INSTANT;
    if (row == VR_SCALE || row == GRASS || row == PARTICLES || row == TEXTURES)
        return RESTART_GAME;
    if (row >= SHADOWS && row <= POST_FX)
        return GTA_RESET_UNVERIFIED;
    return NO_MODE;
}
inline bool editable(unsigned row)
{
    return row == FXAA || row == TESSELLATION || row == VR_SCALE;
}
inline const char* modeLabel(unsigned m, bool es)
{
    if (m == INSTANT)
        return es ? "Se aplica al instante" : "Applies at once";
    if (m == RESTART_GAME)
        return es ? "Se aplica al reiniciar el juego" : "Applies when you restart the game";
    if (m == GTA_RESET_UNVERIFIED)
        return es ? "C\303\241mbialo en el men\303\272 de gr\303\241ficos del juego, fuera de VR"
                  : "Change it in the game's graphics menu, outside VR";
    return "";
}
inline const char* rowName(unsigned row, bool es)
{
    static const char* const en[ROW_COUNT] = {
        "Edge smoothing (FXAA)",
        "Surface detail",
        "VR resolution",
        "Shadows",
        "Soft shadows",
        "Reflections",
        "Edge smoothing (MSAA)",
        "Contact shadows",
        "Water",
        "Light and lens effects",
        "Grass",
        "Particles",
        "Textures",
        "<  Back"};
    static const char* const sp[ROW_COUNT] = {
        "Suavizado de bordes (FXAA)",
        "Detalle de superficies",
        "Resoluci\303\263n VR",
        "Sombras",
        "Sombras suaves",
        "Reflejos",
        "Suavizado de bordes (MSAA)",
        "Sombras de contacto",
        "Agua",
        "Efectos de luz y lente",
        "Hierba",
        "Part\303\255culas",
        "Texturas",
        "<  Volver"};
    return row < ROW_COUNT ? (es ? sp[row] : en[row]) : "?";
}
struct Overrides
{
    int fxaa, tessellation,
        vrScale; // Unchanged, or FXAA 0/1, tessellation 0..3, VR scale 50..150 step 10 (percent)
    Overrides() : fxaa(Unchanged), tessellation(Unchanged), vrScale(Unchanged) {}
    bool same(const Overrides& o) const
    {
        return fxaa == o.fxaa && tessellation == o.tessellation && vrScale == o.vrScale;
    }
};
// Menu cycles: Unchanged -> values -> Unchanged.
inline int nextFxaa(int v)
{
    return v < 0 ? 0 : (v == 0 ? 1 : Unchanged);
}
inline int nextTessellation(int v)
{
    return v < 0 ? 0 : (v >= 3 ? Unchanged : v + 1);
}
inline int nextVrScale(int v)
{
    return v < 0 ? 50 : (v >= 150 ? Unchanged : ((v / 10) + 1) * 10);
}
// Stored/INI value -> valid override (anything invalid = Unchanged; never clamps a bad value into a forced setting).
inline int parseFxaa(int v)
{
    return v == 0 || v == 1 ? v : Unchanged;
}
inline int parseTessellation(int v)
{
    return v >= 0 && v <= 3 ? v : Unchanged;
}
inline const char* tessellationName(int v, bool es)
{
    static const char* const en[4] = {"Off", "Normal", "High", "Very high"};
    static const char* const sp[4] = {"No", "Normal", "Alto", "Muy alto"};
    return v >= 0 && v <= 3 ? (es ? sp[v] : en[v]) : "?";
}
// The game's own names for its stored levels (its graphics menu shows shadows one step below the stored value).
inline const char* levelName(unsigned row, int v, bool es)
{
    static const char* const en[4] = {"Normal", "High", "Very high", "Ultra"};
    static const char* const sp[4] = {"Normal", "Alto", "Muy alto", "Ultra"};
    static const char* const softEn[6] = {"Sharp", "Soft", "Softer", "Softest", "AMD CHS", "NVIDIA PCSS"};
    static const char* const softSp[6] = {"N\303\255tidas", "Suaves", "M\303\241s suaves", "Muy suaves", "AMD CHS", "NVIDIA PCSS"};
    if (row == SOFT_SHADOWS)
        return v >= 0 && v < 6 ? (es ? softSp[v] : softEn[v]) : "?";
    if (row == MSAA || row == AMBIENT_OCCLUSION)
        return v <= 0 ? (es ? "No" : "Off") : row == MSAA ? "?" : levelName(TEXTURES, v - 1, es);
    if (row == SHADOWS && --v < 0)
        return es ? "No" : "Off";
    return v >= 0 && v < 4 ? (es ? sp[v] : en[v]) : "?";
}
 
inline bool effectiveFxaa(int over, bool hostValue)
{
    return over < 0 ? hostValue : over == 1;
}
inline int effectiveTessellation(int over, int hostValue)
{
    return over < 0 ? hostValue : over;
}
}
#endif
