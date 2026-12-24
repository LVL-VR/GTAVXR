#pragma once
// Update-owned identity tokens only. Never retain a dereferenceable native object.
 
#include <stdint.h>
namespace gx_identity
{
enum Phase
{
    OFFLINE,
    ACTIVE,
    DEAD,
    LOADING,
    TRACKING_LOST,
    RAGDOLL,
    ONLINE
};
enum Change
{
    UNCHANGED = 0,
    ACTOR = 1,
    MODEL = 2,
    SKELETON = 4,
    SESSION = 8,
    STATE = 16,
    SEAT = 32,
    FORCED = 64
};
struct Snapshot
{
    uintptr_t actor, model, skeleton, layout, vehicle;
    unsigned modelHash, bones, layoutSignature, activation, vehicleHash, handMask;
    int seat;
    Phase phase;
    bool human, headTracked;
    Snapshot()
        : actor(0), model(0), skeleton(0), layout(0), vehicle(0), modelHash(0), bones(0), layoutSignature(0),
          activation(0), vehicleHash(0), handMask(0), seat(-1), phase(OFFLINE), human(false), headTracked(false)
    {
    }
    bool usable() const
    {
        return phase == ACTIVE && actor && model && modelHash && skeleton && layout && bones;
    }
};
inline unsigned differences(const Snapshot& a, const Snapshot& b)
{
    unsigned d = 0;
    if (a.actor != b.actor)
        d |= ACTOR;
    if (a.model != b.model || a.modelHash != b.modelHash)
        d |= MODEL;
    if (a.skeleton != b.skeleton || a.layout != b.layout || a.bones != b.bones ||
        a.layoutSignature != b.layoutSignature || a.human != b.human)
        d |= SKELETON;
    if (a.activation != b.activation)
        d |= SESSION;
    if (a.phase != b.phase || a.handMask != b.handMask)
        d |= STATE;
    if (a.vehicle != b.vehicle || a.vehicleHash != b.vehicleHash || a.seat != b.seat)
        d |= SEAT;
    return d;
}
// Only hand availability changed. Keep spatial calibration, but invalidate all
// hand/gameplay publications normally. A lost head or native lifecycle change
// never takes this path, including when both happen in the same update.
inline bool handAvailabilityOnly(const Snapshot& before, const Snapshot& after)
{
    if (!before.headTracked || !after.headTracked || before.handMask == after.handMask)
        return false;
    Snapshot a = before, b = after;
    if (a.phase != (a.handMask ? ACTIVE : TRACKING_LOST) ||
        b.phase != (b.handMask ? ACTIVE : TRACKING_LOST))
        return false;
    a.handMask = b.handMask;
    a.phase = b.phase;
    return !differences(a, b) && a.actor && a.model && a.skeleton && a.layout;
}
class State
{
    Snapshot current_;
    unsigned epoch_, spatialEpoch_;
    bool ready_, spatialReady_;
    void advance()
    {
        if (++epoch_ == 0)
            ++epoch_;
    }

  public:
    State() : epoch_(0), spatialEpoch_(0), ready_(false), spatialReady_(false) {}
    const Snapshot& current() const
    {
        return current_;
    }
    unsigned epoch() const
    {
        return epoch_;
    }
    bool ready() const
    {
        return ready_ && current_.usable();
    }
    unsigned spatialEpoch() const { return spatialEpoch_; }
    bool spatialReady() const { return spatialReady_; }
    unsigned observe(const Snapshot& next)
    {
        const unsigned changed = differences(current_, next);
        if (!spatialEpoch_ || (changed && !handAvailabilityOnly(current_, next)))
            if (++spatialEpoch_ == 0) ++spatialEpoch_;
        if (changed || !epoch_)
            advance();
        current_ = next;
        ready_ = next.usable();
        Snapshot spatial = next;
        if (spatial.headTracked && spatial.phase == TRACKING_LOST && !spatial.handMask)
            spatial.phase = ACTIVE;
        spatialReady_ = spatial.headTracked && spatial.usable();
        return changed;
    }
    void invalidate()
    {
        advance();
        if (++spatialEpoch_ == 0) ++spatialEpoch_;
        ready_ = false;
        spatialReady_ = false;
    }
    bool matches(const Snapshot& now) const
    {
        return ready() && now.usable() && !differences(current_, now);
    }
    uint64_t poseEpoch(unsigned update) const
    {
        return ready() && current_.human && update ? (uint64_t(epoch_) << 32) | update : 0;
    }
};
}
