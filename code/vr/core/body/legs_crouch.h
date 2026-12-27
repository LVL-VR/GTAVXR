#pragma once
 
// Legacy proximity rule. The current Light feet policy lives in legs_contact.h.
// Here, a held object qualifies regardless of mass. Other loose objects must be light and close.


// The veto acts on the contact pair (the existing body pair gate), so walking, stepping and vehicles are unchanged.
// No game headers, C++03.
namespace gx_legs_crouch
{
// Mass limit in kilograms for a loose object that is not held.
inline double LIGHT_KG()
{
    return 25.0;
}
inline bool finite(double v)
{
    return v == v && v < 1e30 && v > -1e30;
}
// Maximum hand gap to the object's bounding sphere in metres.

inline double REACH_GAP_M()
{
    return .35;
}
inline bool vetoNear(bool enabled, bool loose, bool held, double mass, double handGap)
{
    if (!enabled || !loose)
        return false;
    if (held)
        return true;
    return finite(mass) && mass > 0 && mass <= LIGHT_KG() && finite(handGap) && handGap <= REACH_GAP_M();
}
}
