// ParticleBoneInfo.h: one ParticleSysBone entry of a scripted model's condition state.
// Target facts: the INI reader builds the 0x20-byte record on the stack (its constructor zeroes every
// field), reads the bone name and the particle system template, then the optional FollowBone, HouseColor,
// FXTrigger, Persist, PersistID, OnlyIfOnWater and OnlyIfOnLand settings, and appends the record to the
// condition state's list.
#pragma once
#ifndef BFME2_PARTICLEBONEINFO_H
#define BFME2_PARTICLEBONEINFO_H

#include "Common/GameType.h"
#include "Common/AsciiString.h"
#include "Common/StlList.h"

class ParticleSystemTemplate;

struct ParticleBoneInfo
{
	ParticleBoneInfo();

	AsciiString m_boneName;							// 0x00
	Int m_trigger;									// 0x04 FXTrigger
	Int m_persistID;								// 0x08 PersistID
	Int m_persist;									// 0x0C Persist
	Int m_unk0x10;									// 0x10
	Int m_unk0x14;									// 0x14
	const ParticleSystemTemplate *m_particleSystem;	// 0x18
	Bool m_followBone;								// 0x1C FollowBone
	Bool m_houseColor;								// 0x1D HouseColor
	Bool m_onlyIfOnLand;							// 0x1E OnlyIfOnLand
	Bool m_onlyIfOnWater;							// 0x1F OnlyIfOnWater
};
typedef char ParticleBoneInfoSize[(sizeof(ParticleBoneInfo) == 0x20) ? 1 : -1];

typedef _STL::list<ParticleBoneInfo> ParticleBoneList;

// Retail keeps this list's push_back out of line (0x000BCE1C, with its own element copy); the body is
// not instantiated per user.
namespace _STL {
template <> void list<ParticleBoneInfo>::push_back(const ParticleBoneInfo &__x);
}

#endif
