// BehaviorSlot32Interface.h: the interface a behavior module answers at BehaviorModuleInterface slot 32
// (Object::rva0028BD17 returns the first non-null answer; the map has no name for it).
// Target facts (retail game.dat): RebuildHoleBehavior::update 0x00483645 calls slot 10 and then slot 4 with
// true on the interface of a structure it has just built, and tests only whether the interface exists when
// the reconstruction finishes. The other slots are not recovered; they are declared only to place these two.
#pragma once
#ifndef BFME2_BEHAVIORSLOT32INTERFACE_H
#define BFME2_BEHAVIORSLOT32INTERFACE_H

#include "Common/GameType.h"

class BehaviorSlot32Interface
{
public:
	virtual void slot0() = 0;
	virtual void slot1() = 0;
	virtual void slot2() = 0;
	virtual void slot3() = 0;
	virtual void slot4(Bool value) = 0;		// 4
	virtual void slot5() = 0;
	virtual void slot6() = 0;
	virtual void slot7() = 0;
	virtual void slot8() = 0;
	virtual void slot9() = 0;
	virtual void slot10(Bool value) = 0;	// 10
};

#endif
