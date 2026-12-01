// AnimConditionInfo.h: the animation list of one model condition state of the scripted model draw module.
// Target facts: the animation vector sits at +0x50 (begin) and +0x54 (end) and holds 0x40-byte entries;
// an entry's weight is its word at +0x30 (pickRandomAnimation sums them, one less for the entry to avoid).
#pragma once
#ifndef BFME2_ANIMCONDITIONINFO_H
#define BFME2_ANIMCONDITIONINFO_H

#include <vector>
#include "Common/GameType.h"
#include "Common/AsciiString.h"
#include "GameClient/ParticleBoneInfo.h"

// One animation of an animation state. The field names are the INI tokens of the animation block's field table
// (AnimationName, Distance, AnimationMode, AnimationBlendTime, AnimationSpeedFactorRange, AnimationMustCompleteBlend,
// UseWeaponTiming, AnimationPriority, FadeBeginFrame, FadeEndFrame, FadingIn); the constructor takes the name and the
// distance and fills the defaults.
struct AnimConditionAnimation
{
	AnimConditionAnimation(const AsciiString &name, Real distance);
	AnimConditionAnimation(const AnimConditionAnimation &src);
	AnimConditionAnimation &operator=(const AnimConditionAnimation &src);
	~AnimConditionAnimation();

	std::vector<AsciiString> m_animationNames;	// 0x00: AnimationName
	AsciiString m_name;							// 0x0C
	AsciiString m_unk0x10;						// 0x10
	Real m_distance;							// 0x14: Distance
	Real m_unk0x18;								// 0x18: -1 by default
	Int m_animationMode;						// 0x1C: AnimationMode (LOOP by default)
	Real m_animationBlendTime;					// 0x20: AnimationBlendTime (5 frames by default)
	Real m_animSpeedFactorMin;					// 0x24: AnimationSpeedFactorRange
	Real m_animSpeedFactorMax;					// 0x28
	Bool m_animationMustCompleteBlend;			// 0x2C: AnimationMustCompleteBlend
	Bool m_useWeaponTiming;						// 0x2D: UseWeaponTiming
	Int m_animationPriority;					// 0x30: AnimationPriority, the weight of the random pick
	Real m_fadeBeginFrame;						// 0x34: FadeBeginFrame (-1 by default)
	Real m_fadeEndFrame;						// 0x38: FadeEndFrame (-1 by default)
	Bool m_fadingIn;							// 0x3C: FadingIn
};
typedef char AnimConditionAnimationSize[(sizeof(AnimConditionAnimation) == 0x40) ? 1 : -1];

struct AnimConditionInfo
{
	// Picks an animation index weighted by each entry's weight, skipping the one to avoid once; 0 when there is nothing to choose between.
	Int pickRandomAnimation(Int avoid, Int maximum);
	// The mode of the animation m_unk0x70 picks, LOOP when there is none.
	Int rva000B495B();

	Byte m_unk0x00[0x50];
	std::vector<AnimConditionAnimation> m_animations;		// 0x50
	Byte m_unk0x5C[0x70 - 0x5C];
	Int m_unk0x70;											// 0x70: an animation index (-1: none)
	ParticleBoneList m_particleBones;						// 0x74
};

#endif
