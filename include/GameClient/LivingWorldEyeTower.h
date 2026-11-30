#pragma once

#include "Common/GameType.h"
#include "Common/Vector.h"

// One point of the eye tower's camera path.
struct EyeTowerPair
{
    EyeTowerPair(Real x, Real y) : first(x), second(y) {}
    ~EyeTowerPair() {}
    Real first;
    Real second;
};

// Camera wander for the Eye of Sauron tower on the living-world map: it picks
// a random point from the list (or a default) and eases toward it.
// Only the members the current bodies touch are named; the rest is padding.
class LivingWorldEyeTower
{
private:
    void processItems();
    void *getPair();

    char m_unk0x00[0x3C];
    _STL::vector<EyeTowerPair> m_points; // 0x3C
    Int m_state;                         // 0x48
    EyeTowerPair m_to;                   // 0x4C
    EyeTowerPair m_from;                 // 0x54
    EyeTowerPair m_current;              // 0x5C
    Real m_rate64;
    Real m_progress68;
    Real m_rate6C;
    Real m_progress70;
};
