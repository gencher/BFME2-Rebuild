// ArmySummarySystem.h: the army summary registry GameLogic holds as a member at +0x184.
// Target facts (code RVAs, vtable VAs):
//  - SIZE 0x2C: the members end at +0x2C; GameLogic's constructor 0x002470AE constructs it at
//    +0x184 (0x0040E039) and stores its own +0x1B4 next, and GameLogic::init 0x00243EE7 writes
//    GameLogic +0x1B0, which the constructor 0x0040E039 does not touch.
//  - Snapshot table 0x00C394CC: deleting destructor 0x0040E09B, the shared empty loadPostProcess
//    0x000B3FD0, GetSnapshotName 0x0040DBA3 ("ArmySummarySystem", VA 0x00C394DC), xfer 0x0040E6F6.
//  - xfer 0x0040E6F6: version 1, Coord2D +4 (Xfer slot 20), Bool +0xC (slot 36), Int +0x10 (slot 31),
//    then the two vectors of Ints at +0x14 and +0x20 (both element transfers use the Int slot 31).
//  - The constructor 0x0040E039 stores 0 at +0xC and 0xFF000000 at +0x10 before the vectors and
//    zeroes +4/+8 after them; the destructor 0x0040DB52 frees the +0x20 vector, then the +0x14 one.
//  - +0x14 holds army IDs: 0x0040D2C3 looks each one up with 0x0040D008 (LivingWorldLogic::findPlayerArmy).
#pragma once
#ifndef BFME2_ARMYSUMMARYSYSTEM_H
#define BFME2_ARMYSUMMARYSYSTEM_H

#include "Common/GameType.h"
#include "Common/Coord2D.h"
#include "Common/Snapshot.h"
#include "Common/Vector.h"

class Xfer;
class Object;

class ArmySummarySystem : public Snapshot
{
public:
	ArmySummarySystem();				// 0x0040E039
	virtual ~ArmySummarySystem();			// 0x0040DB52; deleting 0x0040E09B
	void Save(Object *firstObject);	// 0x0040F19D (GameLogic::LivingWorldTacticalBattleComplete passes the object list)

protected:
	virtual void loadPostProcess() {}		// slot 1, the shared empty body 0x000B3FD0
	virtual const char *GetSnapshotName() const;	// slot 2, 0x0040DBA3
	virtual void xfer(Xfer *xfer);			// slot 3, 0x0040E6F6

private:
	Coord2D m_unk0x04;			// +0x04
	Bool m_unk0x0C;				// +0x0C
	Int m_unk0x10;				// +0x10 (0xFF000000 in the constructor)
	_STL::vector<Int> m_armyIDs;		// +0x14
	_STL::vector<Int> m_unk0x20;		// +0x20
};
// SIZE 0x2C

#endif
