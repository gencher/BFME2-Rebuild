// BehaviorSlot32Interface.h: the interface a behavior module answers at BehaviorModuleInterface slot 32
// (Object::rva0028BD17 returns the first non-null answer; the map has no name for it).
// Target facts (retail game.dat): RebuildHoleBehavior::update 0x00483645 calls slot 10 and then slot 4 with
// true on the interface of a structure it has just built, and tests only whether the interface exists when
// the reconstruction finishes. Object::doCommandButton's repair commands use slots 4, 7, 8, 21, 22, 25 and 26.
// The other slots are not recovered; they are declared only to place these.
#pragma once
#ifndef BFME2_BEHAVIORSLOT32INTERFACE_H
#define BFME2_BEHAVIORSLOT32INTERFACE_H

#include "Common/GameType.h"

class Player;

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
	virtual Bool slot7(Player *player) = 0;	// 7: the self-repair command asks it with the controlling player
	virtual Bool slot8() = 0;		// 8: both repair commands test it first
	virtual void slot9() = 0;
	virtual void slot10(Bool value) = 0;	// 10
	virtual void slot11() = 0;
	virtual void slot12() = 0;
	virtual void slot13() = 0;
	virtual void slot14() = 0;
	virtual void slot15() = 0;
	virtual void slot16() = 0;
	virtual void slot17() = 0;
	virtual void slot18() = 0;
	virtual void slot19() = 0;
	virtual void slot20() = 0;
	virtual void slot21(Bool value) = 0;		// 21: the neighborhood repair command starts it
	virtual Bool slot22(Player *player) = 0;	// 22: the neighborhood repair command asks it with the controlling player
	virtual void slot23() = 0;
	virtual void slot24() = 0;
	virtual Bool slot25() = 0;		// 25: the cancel-neighborhood command tests it
	virtual void slot26() = 0;		// 26: then cancels
};

#endif
