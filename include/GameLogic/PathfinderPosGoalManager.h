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

class PathfindCell;

// One goal record the manager owns: the value is -666666 while the record is unused. The second record's
// m_layer is the manager's goal layer (Object::GetGoalLayer reads it).
struct PathfinderGoalSlot
{
	Int m_value;										// +0x00
	Int m_unk04;
	Int m_unk08;
	Int m_layer;										// +0x0C (read only for the second record)
	Int m_state;										// +0x10 which of a cell info's object lists the record's links join (3 or 4 for the first record, 0 or 2 for the second)
	PathfindCell *m_cells;								// +0x14 the last cell the record's object was linked into (each link's +0x04 chains the earlier ones)
};

// The cell visitor AddObjPtr hands to IterateCellsInRectangle (the map's placeholder class Rva004DD9E3): every cell
// of the footprint on each of up to two layers gets a link for the object in the record's list of the cell's info.
struct PathfinderGoalCellVisitor
{
	Int visitCell(Object *obj, Int cellX, Int cellY);	// (the map's placeholder name rva004DD9E3, which spells obj int; unused here, the other rectangle visitors take the object)
	PathfinderGoalSlot *m_slot;							// +0x00
	Int m_list;											// +0x04 the record's m_state
	Object *m_object;									// +0x08
	Int m_layers[2];									// +0x0C the record's layer, then the ground layer when the object touches a bridge end (0: none)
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
