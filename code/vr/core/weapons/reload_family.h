#pragma once
 
// Each supported family has its own Quick or Realistic reload setting.
// The menu and CPU controls share this policy.

namespace gx_reload
{
enum Family
{
    PISTOL,
    REVOLVER,
    SMG,
    RIFLE,
    SHOTGUN,
    SNIPER,
    MG,
    LAUNCHER,
    FAMILY_COUNT
};
enum Mode
{
    QUICK = 0,
    REALISTIC = 1
};
// Every family in the enum supports physical reloads.

 
inline bool realisticAvailable(unsigned family)
{
    return family < FAMILY_COUNT;
}
inline int sanitize(unsigned family, int mode)
{
    return mode == REALISTIC && realisticAvailable(family) ? REALISTIC : QUICK;
}
inline const char* key(unsigned family)
{
    static const char* keys[FAMILY_COUNT] = {"reload_pistol149", "reload_revolver149", "reload_smg149",
                                             "reload_rifle149",  "reload_shotgun149",  "reload_sniper149",
                                             "reload_mg149",     "reload_launcher149"};
    return family < FAMILY_COUNT ? keys[family] : "";
}
 
// FAMILY_COUNT leaves reloads to the game. Specific exceptions precede the group lookup.
inline unsigned familyOf(unsigned groupHash, unsigned weaponHash)
{
    switch (weaponHash)
    {
    case 0xC1B3C3D1u:
    case 0xCB96392Fu:
    case 0x97EA20B8u:
    case 0x917F6C8Cu:
        return REVOLVER; // revolvers (Revolver, Mk II, Double Action, Navy)
    case 0xDC4DB296u:
    case 0x47757124u:
        return PISTOL; // build152: Marksman, flare gun = break-action pistols
    case 0x3656C8C1u:
    case 0x45CD9CF3u:
    case 0xAF3696A1u:
        return FAMILY_COUNT; // stun guns, ray pistol: they recharge, no reload exists
    // Exclude the Perico pistol from the physical reload path.
     
    case 0x57A4368Cu:
        return FAMILY_COUNT;
    default:
        break;
    }
    switch (groupHash)
    {
    case 0x18D5FA97u:
        return PISTOL;
    case 0xC6E9A5C5u:
        return SMG;
    case 0x39D5C192u:
        return RIFLE;
    case 0x33431399u:
        return SHOTGUN;
    case 0xB7BBD827u:
        return SNIPER;
    case 0x451B04BCu:
        return MG;
    case 0xA27A4F9Fu:
        return LAUNCHER;
    default:
        return FAMILY_COUNT;
    }
}
inline const char* name(unsigned family, bool spanish)
{
    static const char* es[FAMILY_COUNT] = {"Pistolas",  "Rev\303\263lveres", "Subfusiles",     "Rifles",
                                           "Escopetas", "Francotirador",     "Ametralladoras", "Lanzadores"};
    static const char* en[FAMILY_COUNT] = {"Pistols",  "Revolvers",     "SMGs",         "Rifles",
                                           "Shotguns", "Sniper rifles", "Machine guns", "Launchers"};
    return family < FAMILY_COUNT ? (spanish ? es[family] : en[family]) : "";
}
}
 
namespace gx_recoil
{
enum Mode
{
    REDUCED = 0,
    REALISTIC = 1
};
inline int sanitize(int m)
{
    return m == REALISTIC ? REALISTIC : REDUCED;
}
}
