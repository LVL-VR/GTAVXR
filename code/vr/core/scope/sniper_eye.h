#pragma once
 
// Claude. Review correction: help strings shortened to fit GxOverlay rows (char[80]); logic unchanged.
#include "sniper_eye_contract.h"

namespace gx_sniper_eye
{
inline unsigned parseSetting(int stored, unsigned fallback)
{
    return stored >= 0 && stored < SCOPE_EYE_SETTING_COUNT ? static_cast<unsigned>(stored) : fallback;
}

// UTF-8 escapes keep these static strings identical under both compiler code pages.
inline const char* settingLabel(unsigned setting, bool spanish)
{
    switch (setting)
    {
    case SCOPE_EYE_RIGHT:
        return spanish ? "Ojo de la mira: Derecho" : "Scope eye: Right";
    case SCOPE_EYE_LEFT:
        return spanish ? "Ojo de la mira: Izquierdo" : "Scope eye: Left";
    case SCOPE_EYE_AUTO:
        return spanish ? "Ojo de la mira: El m\303\241s cercano"
                       : "Scope eye: The nearest";
    default:
        return spanish ? "Ojo de la mira: Desconocido" : "Scope eye: Unknown";
    }
}

inline const char* settingHelp(unsigned setting, bool spanish)
{
    switch (setting)
    {
    case SCOPE_EYE_RIGHT:
        return spanish ? "La ves con el ojo derecho mientras sujetas el arma con las dos manos."
                       : "You see it with the right eye while both hands hold the weapon.";
    case SCOPE_EYE_LEFT:
        return spanish ? "La ves con el ojo izquierdo mientras sujetas el arma con las dos manos."
                       : "You see it with the left eye while both hands hold the weapon.";
    case SCOPE_EYE_AUTO:
        return spanish ? "Elige el ojo m\303\241s cercano a la mira y lo mantiene hasta que sueltes."
                       : "Chooses the eye nearest to the scope and keeps it until you let go.";
    default:
        return spanish ? "Derecho, izquierdo o el m\303\241s cercano."
                       : "Right, left or the nearest.";
    }
}

inline EyeLock::EyeLock() : active_(false), eye_(EYE_NONE), setting_(SCOPE_EYE_AUTO) {}
inline void EyeLock::reset()
{
    active_ = false;
    eye_ = EYE_NONE;
    setting_ = SCOPE_EYE_AUTO;
}
inline unsigned EyeLock::update(const Inputs& in)
{
    if (!in.support || !in.sniper || !in.valid)
    {
        reset();
        return eye_;
    }
    if (!active_)
    {
        if (in.setting == SCOPE_EYE_RIGHT)
            eye_ = EYE_RIGHT;
        else if (in.setting == SCOPE_EYE_LEFT)
            eye_ = EYE_LEFT;
        else
        {
            const V left = gx_physics::sub(in.eye[EYE_LEFT], in.ocular);
            const V right = gx_physics::sub(in.eye[EYE_RIGHT], in.ocular);
            eye_ = gx_physics::dot(left, left) < gx_physics::dot(right, right) ? EYE_LEFT : EYE_RIGHT;
        }
        active_ = true;
    }
    else if (in.setting != setting_)
    {
        if (in.setting == SCOPE_EYE_RIGHT)
            eye_ = EYE_RIGHT;
        else if (in.setting == SCOPE_EYE_LEFT)
            eye_ = EYE_LEFT;
        // Switching to Auto preserves this hold's eye, even after a fixed override.
    }
    setting_ = in.setting;
    return eye_;
}
inline unsigned EyeLock::locked() const
{
    return eye_;
}
inline bool EyeLock::active() const
{
    return active_;
}
}
