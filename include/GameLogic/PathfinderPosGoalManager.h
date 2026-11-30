// PathfinderPosGoalManager.h: the per-object pathfinding goal record Object keeps at +0xA4.
// Target facts: Object's forwarders 0x0028ACCA..0x0028ADB0 test Object +0xA4 for NULL and
// tail-jump to these members (Pathfinder/PathfinderPosGoalManager.cpp, object O004DD619);
// Object::GetGoalLayer 0x0028AD6C reads +0x28 directly (1, the ground layer, without one).
// Method names are the map's; only the members a body proves are typed. SIZE unknown
// (at least 0x2C).
#pragma once
#ifndef BFME2_PATHFINDERPOSGOALMANAGER_H
#define BFME2_PATHFINDERPOSGOALMANAGER_H

#include "Common/GameType.h"

class Coord3D;
class Object;

// One goal record the manager owns: the value is -666666 while the record is unused. The second record's
// m_layer is the manager's goal layer (Object::GetGoalLayer reads it).
struct PathfinderGoalSlot
{
	Int m_value;										// +0x00
	Int m_unk04;
	Int m_unk08;
	Int m_layer;										// +0x0C (read only for the second record)
	Int m_state;										// +0x10 (3 or 4 for the first record, 0 or 2 for the second)
	Int m_unk14;
};

class PathfinderPosGoalManager
{
public:
	Bool rva004DD637();									// (Object::IsAtGoalPosition)
	Bool rva004DD80A(Coord3D *pos);						// (Object::GetGoalPosition)
	Real rva004DD843();									// (Object::GetGoalAngle)
	Bool rva004DD84D(Coord3D *pos);						// (Object::GetPathfinderPos)
	void rva004DDD6E();
	void rva004DDD80();
	void SetGoal(Int a, Real angle, Int b);
	void rva004DE24B(Int a);
	Bool rva004DE2ED();
	void LoadPostProcess();
	void rva004DE4E2(Int a);
	void AddObjPtr(PathfinderGoalSlot *slot);
	void rva004DE511(Int a, Int b);

	Object *m_object;									// +0x00
	PathfinderGoalSlot m_slot04;						// +0x04
	PathfinderGoalSlot m_slot1C;						// +0x1C (its layer word is Object::GetGoalLayer 0x0028AD6C's)
};

#endif
