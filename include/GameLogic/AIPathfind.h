// AIPathfind.h: SAGE Pathfinder call surface (Zero Hour AIPathfind.h names).
// Target facts: the non-virtual members below are every map row of Pathfinder
// with an evidenced (N:ledger) name and no placeholder types, with the
// signature its decorated name states. Pathfinder also has virtuals (xfer
// 0x002F21F9, FindCollisionFreeQuickPath 0x002F64DD) whose slots are not yet
// placed. Its data layout is recovered from the ctor, dtor, reset and xfer
// (below); TheAI->pathfinder() (AI +0x10) is how callers reach it. Placeholder-typed rows (rvaXXXXXXXX) are
// left out except the ones existing callers already use.
#pragma once
class Object;
class LocomotorSet;
class Locomotor;
class PathfindCell;
class Path;
class PathNode;
class PolygonTrigger;
class HierarchicalPath;
class Coord3D;
struct ICoord2D;
struct TCheckMovementInfo;
class Weapon;
class Pathfinder;
class Bridge;
class Xfer;
#include <stddef.h>
#include "Common/GameType.h"
#include "Common/AsciiString.h"
#include "Common/Coord3D.h"
#include "Common/IRegion2D.h"
#include "Common/Snapshot.h"
#include "GameLogic/PathfindLayer.h"
#include "GameLogic/PathfindZoneManager.h"
#include "GameLogic/PathfindCell.h"
#include "Common/INI/FieldParse.h"
#include "Common/Xfer.h"
#include "Common/XferException.h"
#include <set>
#include <vector>
#include <queue>

// Layers: getCell 0x002E6D62 indexes m_layers only for 1 < layer <= 15 and
// otherwise reads the ground grid.
enum PathfindLayerEnum
{
	LAYER_INVALID = 0,
	LAYER_GROUND = 1,
	LAYER_LAST = 15
};

class Object;
class Coord3D;
struct RGBColor;
// Free pathfinding helpers (the ledger's placeholder names).
// The layer is one of the bridge layers (2 to 15). A header inline (the ledger's placeholder name): retail's
// callers call its out-of-line copy and keep cell words loaded before the call in saved registers across it, as
// across a call to a select-any copy whose body the compiler knows.
inline Bool Rva001E3679(Int layer) { return layer >= 2 && layer <= LAYER_LAST; }
Int Rva002EDE5B(Object *obj, Coord3D *pos);	// snaps pos for obj (Zero Hour's Pathfinder::snapPosition, without the pathfinder)
// Tints an object (red without a colour) and, in magenta, everything it contains: ProcessPathfindQueue marks a unit
// whose search took longer than GlobalData's TintUnitIfPathingForMoreThan.
void Rva002EBD99(Object *obj, const RGBColor *color);

// PathfindServicesInterface: Pathfinder's primary base. The table at VA
// 0x00C05408 (ctor 0x002F6E22 stores it at +0) has seven slots, in order
// 0x002FD344 FindPath, 0x002FA3F1 FindClosestPath, 0x002FAD13 FindAttackPath,
// 0x002FC9B1 FindAttackPathSideways, 0x002FB558 PatchPath, 0x002FB997
// FindSafePath, 0x002F64DD FindCollisionFreeQuickPath (the map's names for the
// slot targets; the map spells the first six non-virtual). No destructor slot:
// Pathfinder's virtual dtor comes from Snapshot. The weapon parameter type of
// the two attack paths is a role label (the map has a placeholder class).
class PathfindServicesInterface
{
public:
	virtual Path *FindPath(Object *obj, const LocomotorSet &locomotorSet, const Coord3D *from, const Coord3D *to, Bool *) = 0;
	virtual Path *FindClosestPath(Object *obj, const LocomotorSet &locomotorSet, const Coord3D *from, Coord3D *to, Bool, Real, Bool) = 0;
	virtual Path *FindAttackPath(Object *obj, const LocomotorSet &locomotorSet, const Coord3D *from, Object *victim, const Coord3D *victimPos, const Weapon *weapon, Bool, Bool *) = 0;
	virtual Path *FindAttackPathSideways(Object *obj, const LocomotorSet &locomotorSet, const Coord3D *from, Object *victim, const Coord3D *victimPos, const Weapon *weapon) = 0;
	virtual Path *PatchPath(Object *obj, const LocomotorSet &locomotorSet, Path *originalPath, Bool) = 0;
	virtual Path *FindSafePath(Object *obj, const LocomotorSet &locomotorSet, const Coord3D *from, const Coord3D *repulsorPos1, const Coord3D *repulsorPos2, Real repulsorRadius) = 0;
	virtual Path *FindCollisionFreeQuickPath(Object *obj, const Coord3D *to, PathNode *) = 0;
};

// PathfindRequestRing: a fixed ring of queued ObjectIDs. SIZE 0x808. Pathfinder
// holds two (+0x1C1E0 for path requests: queueForPath 0x002EBD31; +0x1C9E8 for
// collision responses: QueueForCollisionResponsePath 0x002EBD65); its ctor zeroes
// both rings' +0x800/+0x804. hasRoom 0x002EABF3, push 0x002EAC14 and contains
// 0x002EAC41 advance an index as `index == 511 ? 0 : index + 1`; the xfer
// 0x002EAC9F saves head, tail and the length 512.
// The ring's index step (out-of-line copy 0x002E7FC7, which the map names as a free
// int(int) function; the name stays the map's placeholder until a caller names it).
inline Int Rva002E7FC7(Int index) { return index == 512 - 1 ? 0 : index + 1; }

class PathfindRequestRing
{
public:
	enum { QUEUE_LEN = 512 };

	PathfindRequestRing() : m_head(0), m_tail(0) {}
	void clear() { m_head = m_tail = 0; }

	// Inline: retail emits out-of-line copies (0x002EABF3, 0x002EAC14,
	// 0x002EAC41) and its callers reload ecx after each call, as for a COMDAT.
	Bool hasRoom() const { return next(m_tail) != m_head; }
	void push(const ObjectID &id)
	{
		m_queue[m_tail] = id;
		m_tail = next(m_tail);
	}
	Bool contains(const ObjectID &id) const
	{
		for (UnsignedInt i = m_head; i != m_tail; i = next(i))
		{
			if (m_queue[i] == id)
				return true;
		}
		return false;
	}
	Bool isEmpty() const { return m_head == m_tail; }	// inline: ProcessPathfindQueue compares the indices itself
	// Takes the oldest request off the ring (out of line: ProcessPathfindQueue calls it).
	ObjectID pop();
	void rva002EAC9F(Xfer *xfer);					// 0x002EAC9F (map placeholder name: the ring's xfer)

	static UnsignedInt next(UnsignedInt index) { return Rva002E7FC7(index); }

	ObjectID m_queue[QUEUE_LEN];					// +0x000
	UnsignedInt m_head;						// +0x800 the oldest request (the xfer transfers both indices as unsigned ints)
	UnsignedInt m_tail;						// +0x804 where the next request goes
};
typedef char PathfindRequestRingSize[(sizeof(PathfindRequestRing) == 0x808) ? 1 : -1];

// Wall layers: 17..64 (IsPointOnWall treats any layer above 16 as a wall and GetWallHeight calls this).
// A header inline: retail keeps its out-of-line copy at the front of the pathfinder's object and its
// callers call that copy (a callback keeps its value in a saved register across the call, as across a
// call to a select-any copy, not across a known local function).
inline Bool isWallLayer(Int layer) { return layer >= 17 && layer <= 64; }

// The Pathfinder block's INI definition (0x002E7D28): hands a scratch word and the
// definition's field table to INI::initFromINI.
extern const FieldParse PathfinderFieldParse[];		// 0x009BD2F8 (0x1DC bytes)
void parsePathfinderDefinition(INI *ini);
Bool Rva001E3679(Int layer);
ICoord2D *Rva002E7875WorldToCell(ICoord2D *cell, Bool centerInCell, const Coord3D *pos);

// A cell's world position (0x002E79A8): the cell's centre (or near corner when
// centerInCell is false) at the terrain or layer height.
Coord3D cellToWorld(Bool centerInCell, Int cellX, Int cellY, PathfindLayerEnum layer);
Coord3D cellToWorld(Bool centerInCell, const ICoord2D &cell, PathfindLayerEnum layer);
Coord3D cellToWorld(Bool centerInCell, const PathfindCell *cell);	// the cell's own coordinates (its info block) and layer

// Line-walk callback objects. Zero Hour's iterateCellsAlongLine calls a
// CellAlongLineProc with a void* user block; BFME 2 makes the walk a member
// template over the block's type and calls the block's own
// cellCallback(from, to, x, y) (a thiscall on the block: each of the walk's
// copies differs only in the cellCallback its call names). Each struct is named
// for the Pathfinder member that walks with it (the Zero Hour struct name where
// Zero Hour has the same walk). Their fields are recovered with those callers.
struct ZoneChangeStruct				// cellCallback 0x002E7261; the walk 0x002F4AC1 (QuickDoesPathExistToStructure's): stops on the first cell whose obstacle is not m_obstacleID and records it
{
	Int cellCallback(PathfindCell *from, PathfindCell *to, Int toX, Int toY);
	Int m_unk0x00;					// +0x00
	ObjectID m_obstacleID;				// +0x04 the obstacle the walk may cross
	Int m_zone;					// +0x08 the stopping cell's +0x08 word
	Int m_cellX;					// +0x0C
	Int m_cellY;					// +0x10
};
struct ObstacleRunStruct			// cellCallback 0x002E6F92; 0x002ED535 (records each water cell as a world position, stops on any other type, noting a clear one)
{
	Int cellCallback(PathfindCell *from, PathfindCell *to, Int toX, Int toY);
	Coord3D m_pos;					// +0x00 the last water cell's corner, z 0
	Bool m_foundClear;				// +0x0C the walk stopped on a CELL_CLEAR cell
};
struct GroundCellCenterStruct			// cellCallback 0x002E7ED6; 0x002EE96B passes a 12-byte local as the block (stops on the first cell off the wall layers and stores its centre)
{
	Int cellCallback(PathfindCell *from, PathfindCell *to, Int toX, Int toY);
	Coord3D m_pos;					// +0x00
};
// IsGroundLineOnly 0x002ED219 walks with a block it never fills (retail places it
// in a whole dead parameter slot, [ebp+0xC], so it is one 4-byte word); the test is
// inline, so its walk 0x002E8251 has no call.
struct GroundLineOnlyStruct
{
	void *m_unused;
	Int cellCallback(PathfindCell *, PathfindCell *to, Int, Int) { return to->getLayer() != LAYER_GROUND; }
};
// The movement test block validMovementPosition 0x002E6DC4 reads (16 bytes;
// AdjustFlingDestination 0x002EE4DE builds one and copies it into FlingStruct,
// and LineBlockedStruct's init 0x002E931F builds one at +0x40).
struct PathfindMoveCheck
{
	PathfindMoveCheck() {}		// the line walks' blocks fill theirs with set()
	// Inline (retail keeps its COMDAT copy): the surfaces, no flag set and no limit (-1).
	PathfindMoveCheck(Int acceptableSurfaces) : m_acceptableSurfaces(acceptableSurfaces), m_unk0x04(false), m_unk0x05(false), m_unk0x08(-1), m_unk0x0C(false) {}
	// Out of line: a locomotor set's surfaces and its ScalesWalls flag, with the object's own three tests.
	PathfindMoveCheck(const LocomotorSet *locomotorSet, Bool unk0x04, Int unk0x08, Bool unk0x05);
	// Inline (retail keeps the uncalled copy): every field, in this argument order.
	PathfindMoveCheck &set(Int acceptableSurfaces, Bool unk0x04, Int unk0x08, Bool unk0x05, Bool unk0x0C)
	{
		m_acceptableSurfaces = acceptableSurfaces;
		m_unk0x04 = unk0x04;
		m_unk0x05 = unk0x05;
		m_unk0x08 = unk0x08;
		m_unk0x0C = unk0x0C;
		return *this;
	}
	UnsignedInt m_acceptableSurfaces;	// +0x00 tested against the cell type's surface bit (table 0x00DBD33C)
	Bool m_unk0x04;				// +0x04 when set, cells with bit 17 are refused
	Bool m_unk0x05;				// +0x05 when set, cells with bit 18 are refused
	Int m_unk0x08;				// +0x08 when >= 0, cells whose bits 19..20 exceed it are refused
	Bool m_unk0x0C;				// +0x0C when set, obstacle cells without bit 22 are refused
};
typedef char PathfindMoveCheckSize[(sizeof(PathfindMoveCheck) == 0x10) ? 1 : -1];

// The cell test checkForMovement runs over an object's footprint (Zero Hour's TCheckMovementInfo; 0x38 bytes: the
// constructor clears it, checkForMovement clears the outputs in Zero Hour's order).
struct TCheckMovementInfo
{
	TCheckMovementInfo();
	// Input (the cell as two Ints: the constructor initializes them in its list before the movement check, which a
	// POD ICoord2D cannot be)
	Int cellX;					// +0x00
	Int cellY;					// +0x04
	PathfindLayerEnum layer;			// +0x08
	Int radius;					// +0x0C
	Bool centerInCell;				// +0x10
	Bool considerTransient;				// +0x11 moving units present block too
	// What to test (bit 8: the cell's layer, bit 4: the movement check below, bit 2: refuse allies at their goal,
	// bits 0x10 / 0x01: enemies count unless they are the object's goal or victim; the line walk's constructor
	// sets 0x0C with 0x01 for heroes, else 0x10, and 0x02 unless told otherwise).
	UnsignedInt flags;				// +0x14
	ObjectID ignoreID;				// +0x18 the AI's ignored obstacle
	PathfindMoveCheck moveCheck;			// +0x1C
	// Output
	Int allyFixedCount;				// +0x2C
	Bool enemyFixed;				// +0x30
	Bool allyMoving;				// +0x31
	Bool allyGoal;					// +0x32
	Int blockedCount;				// +0x34 the cells refused by the layer, movement and bridge tests
};
typedef char TCheckMovementInfoSize[(sizeof(TCheckMovementInfo) == 0x38) ? 1 : -1];


// AdjustFlingDestination's walk block (the wrapper 0x002EB4A0, the walk
// 0x002E85AD with the test inline; retail keeps the out-of-line test 0x002E7D6D
// and constructor 0x002E7D3F as well, so both are ordinary out-of-line members): stops on an impassable cell, a cell the
// movement test refuses, or a wall cell reached from the ground, and otherwise
// moves the destination to the cell. Offsets from the walk's loads.
struct FlingStruct
{
	Pathfinder *m_pathfinder;		// +0x00
	Coord3D *m_dest;			// +0x04
	Int m_layer;				// +0x08
	PathfindMoveCheck m_check;		// +0x0C
	Bool m_checkMovement;			// +0x1C
	FlingStruct(Pathfinder *pathfinder, Coord3D *dest, Int layer, const PathfindMoveCheck &check, Bool checkMovement);	// 0x002E7D3F
	Int cellCallback(PathfindCell *from, PathfindCell *to, Int toX, Int toY);	// 0x002E7D6D (out of line, and inlined into the walk 0x002E85AD)
};

// IsLinePassable's walk block (0x60 bytes; the constructor is inline, retail keeps its COMDAT copy): when
// optimizing, a cell may not leave the bit-21 cells once in them, nor hold another unit's goal; then no fire on the
// cell, the movement test of LineBlockedStruct, no pinched or bit-23 cell unless allowed, and the cell's own check.
struct LinePassableStruct			// cellCallback 0x002ECE6A; IsLinePassable 0x002F1AF4, IsLinePassableForOptimize 0x002F1B66
{
	LinePassableStruct(Pathfinder *pathfinder, Object *obj, Int acceptableSurfaces, Bool considerTransient, Bool allowPinched, Bool machineFlag, Bool optimizing);	// inline
	Int cellCallback(PathfindCell *from, PathfindCell *to, Int toX, Int toY);
	Pathfinder *m_pathfinder;			// +0x00
	Object *m_obj;					// +0x04
	Bool m_allowPinched;				// +0x08
	TCheckMovementInfo m_info;			// +0x0C the object's footprint
	ICoord2D m_prevCell;				// +0x44
	PathfindMoveCheck m_moveCheck;			// +0x4C
	Bool m_optimizing;				// +0x5C (IsLinePassableForOptimize)
	Bool m_inBit21Cells;				// +0x5D the walk has entered a bit-21 cell
};
typedef char LinePassableStructSize[(sizeof(LinePassableStruct) == 0x60) ? 1 : -1];
// IsLineBlocked's walk block (0x58 bytes): each cell along the line must pass the movement test for the object's
// footprint (checkForMovement, or rva002EA658 after the first cell) with no cell refused, and then the cell's own
// movement check, except on a clear cell of the bridge layer the walk came from.
struct LineBlockedStruct			// cellCallback 0x002ED01E; IsLineBlocked 0x002F1B32
{
	LineBlockedStruct(Pathfinder *pathfinder, Object *obj, Int acceptableSurfaces);	// out of line
	Int cellCallback(PathfindCell *from, PathfindCell *to, Int toX, Int toY);
	Pathfinder *m_pathfinder;			// +0x00
	Object *m_obj;					// +0x04
	TCheckMovementInfo m_info;			// +0x08 a one-cell footprint (radius 0, centred)
	PathfindMoveCheck m_moveCheck;			// +0x40
	ICoord2D m_prevCell;				// +0x50 the previous cell of the walk
};
typedef char LineBlockedStructSize[(sizeof(LineBlockedStruct) == 0x58) ? 1 : -1];
// IsHordeMeleeLinePassable's walk block (0x5C bytes): LineBlockedStruct's test for the object's own footprint, where
// at most one cell may report enemyFixed.
struct HordeMeleeLinePassableStruct		// cellCallback 0x002ED15A; IsHordeMeleeLinePassable 0x002F1BA2
{
	HordeMeleeLinePassableStruct(Pathfinder *pathfinder, Object *obj, Int acceptableSurfaces);	// out of line
	Int cellCallback(PathfindCell *from, PathfindCell *to, Int toX, Int toY);
	Pathfinder *m_pathfinder;			// +0x00
	Object *m_obj;					// +0x04
	TCheckMovementInfo m_info;			// +0x08
	ICoord2D m_prevCell;				// +0x40
	PathfindMoveCheck m_moveCheck;			// +0x48
	Int m_enemyFixedCount;				// +0x58
};
typedef char HordeMeleeLinePassableStructSize[(sizeof(HordeMeleeLinePassableStruct) == 0x5C) ? 1 : -1];
struct ViewAttackBlockedStruct			// cellCallback 0x002F18D4; isAttackViewBlockedByObstacle 0x002F314A
{
	Int cellCallback(PathfindCell *from, PathfindCell *to, Int toX, Int toY);
};
// The tall-building segment test's walk block (Zero Hour's segmentIntersectsStruct): the walk stops on an obstacle
// cell whose object paths aircraft around it, other than the ignored one, and records it.
struct segmentIntersectsStruct			// cellCallback 0x002F1BD5; the tall-building segment test 0x002F3392
{
	Int cellCallback(PathfindCell *from, PathfindCell *to, Int toX, Int toY);
	Object *theTallBuilding;			// +0x00 (Zero Hour name) the building found
	ObjectID ignoreBuilding;			// +0x04 (Zero Hour name)
};
// CanApproachToTarget's walk block (0x24 bytes): along a line out from the target, the first cell the object can
// stand in with a path to it from the object's position ends the walk as found. Wall cells (bit 17, or above the
// bridge layers) end a line that already met a cell without a path, unless the weapon is a melee one or the
// line is still on its first cells.
struct ApproachToTargetStruct			// cellCallback 0x002F4D8B; CanApproachToTarget 0x002FA2DC
{
	ApproachToTargetStruct(Pathfinder *pathfinder, Object *obj, const LocomotorSet *locomotorSet, Bool isMelee, Bool stopOnBlocked);
	Int cellCallback(PathfindCell *from, PathfindCell *to, Int toX, Int toY);
	Pathfinder *m_pathfinder;			// +0x00
	Object *m_obj;					// +0x04
	const LocomotorSet *m_locomotorSet;		// +0x08
	PathfindMoveCheck m_moveCheck;			// +0x0C
	Bool m_found;					// +0x1C a cell with a path was found
	Bool m_isMelee;					// +0x1D the weapon is a melee weapon
	Bool m_atStart;					// +0x1E set before each line, cleared by the first open cell
	Bool m_blocked;					// +0x1F a cell on the line had no path
	Bool m_stopOnBlocked;				// +0x20 a cell without a path ends the line
};
typedef char ApproachToTargetStructSize[(sizeof(ApproachToTargetStruct) == 0x24) ? 1 : -1];
// TightenPath's walk block (the map names it Pathfinder_FuncTightenPath after its inline constructor; the
// walk instantiation keeps this name): along the
// walk, the last cell of the block's layer where the object fits (CheckForAdjust) becomes the new start.
struct TightenPathStruct
{
	TightenPathStruct(Pathfinder *pathfinder, Object *obj, const LocomotorSet &locomotorSet, PathfindLayerEnum layer, const Coord3D &goal);	// inline, after Pathfinder
	Int cellCallback(PathfindCell *from, PathfindCell *to, Int toX, Int toY);
	Pathfinder *m_pathfinder;			// +0x00
	Object *m_obj;					// +0x04
	const LocomotorSet *m_locomotorSet;		// +0x08
	Int m_radius;					// +0x0C
	Bool m_centerInCell;				// +0x10
	PathfindLayerEnum m_layer;			// +0x14 cells of other layers are skipped
	Bool m_found;					// +0x18
	Coord3D m_goal;					// +0x1C CheckForAdjust's target (and its adjusted cell)
	Coord3D m_destPos;				// +0x28 the last cell the object fits in
};
struct GroundPathPassableStruct			// cellCallback 0x002E93A7; IsGroundPathPassable 0x002EF663
{
	Int cellCallback(PathfindCell *from, PathfindCell *to, Int toX, Int toY);
	Pathfinder *m_pathfinder;			// +0x00
	Int m_pathDiameter;				// +0x04 the walk stops where fewer cells than this are clear
};
struct GroundPathPositionStruct			// cellCallback 0x002E7B29; AdjustGroundPathPosition 0x002EDFBD
{
	GroundPathPositionStruct(Pathfinder *pathfinder, Int pathDiameter, const Coord3D &pos);	// out of line
	Int cellCallback(PathfindCell *from, PathfindCell *to, Int toX, Int toY);
	Pathfinder *m_pathfinder;			// +0x00
	Int m_pathDiameter;				// +0x04 the walk stops on the first cell not clear for this diameter
	Coord3D m_pos;					// +0x08 the centre of the last clear cell
};
// MoveAlliesAwayFromDestination's walk block (Zero Hour's MADStruct; the map's callback row calls it
// Pathfinder_FuncMoveAlliesAwayFromDest).
struct MADStruct				// cellCallback 0x002F3F7D; MoveAlliesAwayFromDestination 0x002F714B
{
	MADStruct *init(Object *obj, const Coord3D *dest, ObjectID ignoreID);	// fills the block and returns it for the walk
	Int cellCallback(PathfindCell *from, PathfindCell *to, Int toX, Int toY);
	Object *m_obj;					// +0x00 (Zero Hour's MADStruct::obj)
	ObjectID m_ignoreID;				// +0x04 (Zero Hour's MADStruct::ignoreID: the object's AI ignored obstacle)
	Coord3D m_dest;					// +0x08
};
// FindGroundPath's walk block (Zero Hour's GroundCellsStruct, with the goal cell moved before the diameter and no
// crusher flag; FindGroundPath fills it field by field): each cell along the line that is not yet searched, not
// burning and clear for the path's diameter goes on the open list.
struct GroundCellsStruct			// cellCallback 0x002F4491; FindGroundPath 0x002F95F6
{
	Int cellCallback(PathfindCell *from, PathfindCell *to, Int toX, Int toY);
	Pathfinder *m_pathfinder;			// +0x00 (Zero Hour's thePathfinder)
	Bool m_centerInCell;				// +0x04 (Zero Hour's centerInCell; FindGroundPath stores false)
	PathfindCell *m_goalCell;			// +0x08 (Zero Hour's goalCell)
	Int m_pathDiameter;				// +0x0C (Zero Hour's pathDiameter)
};
// examineNeighboringCells' walk block (Zero Hour's ExamineCellsStruct with the movement test of the locomotor set in
// place of the locomotor pointer, the AI's ignored obstacle, the previous cell of the walk and the attack distance;
// the constructor is inline, retail keeps its called COMDAT copy): each cell along the line from the parent to the
// goal that is not on fire, not yet searched and passes the movement tests goes on the open list.
struct ExamineCellsStruct			// cellCallback 0x002F5925; the neighbour examination 0x002F83F5
{
	ExamineCellsStruct(Pathfinder *pathfinder, const LocomotorSet *locomotorSet, Bool centerInCell, Int radius, Object *obj, Bool isHuman, PathfindCell *goalCell, Int attackDistance);	// inline
	Int cellCallback(PathfindCell *from, PathfindCell *to, Int toX, Int toY);
	Pathfinder *m_pathfinder;			// +0x00 (Zero Hour's thePathfinder)
	PathfindMoveCheck m_moveCheck;			// +0x04 the locomotor set's movement test
	Bool m_centerInCell;				// +0x14 (Zero Hour's centerInCell)
	Bool m_isHuman;					// +0x15 (Zero Hour's isHuman)
	Int m_radius;					// +0x18 (Zero Hour's radius)
	Object *m_obj;					// +0x1C (Zero Hour's obj)
	PathfindCell *m_goalCell;			// +0x20 (Zero Hour's goalCell)
	ObjectID m_ignoreID;				// +0x24 the AI's ignored obstacle
	ICoord2D m_prevCell;				// +0x28 the previous cell of the walk
	Int m_attackDistance;				// +0x30 cells closer to the goal than this (in world units) end the walk
};
typedef char ExamineCellsStructSize[(sizeof(ExamineCellsStruct) == 0x34) ? 1 : -1];

// The wall layers ClassifyWall hands out (layer 17 + index; the arrays below
// hold one entry per wall layer and ClassifyWall stops adding at this count).
enum { MAX_WALL_LAYERS = 64 };

// One waypoint of a search's waypoint list (12 bytes: the hierarchical search
// steps the list backwards 12 bytes at a time and costs the cells at +4/+8;
// CheckChangeLayers compares +0 with the waypoint's ID).
struct PathfindWaypointCell
{
	UnsignedInt m_waypointID;				// +0x00
	ICoord2D m_cell;					// +0x04
};

// The open list's order (the heap helpers compare the two cells' info total
// costs, so the cheapest cell is on top).
struct PathfindCellCostCompare
{
	Bool operator()(const PathfindCell *a, const PathfindCell *b) const { return a->m_info->m_totalCost > b->m_info->m_totalCost; }
};

// The surfaces a locomotor needs to enter a cell of each type (a table in
// retail's data; the accessor is inline and retail keeps its out-of-line copy).
extern UnsignedInt s_cellTypeSurfaces[];
// The cells the current search has examined (the searches zero it; the examine callback counts it against the
// global data's limit of cells to examine towards the goal). The old data ledger's name.
extern UnsignedInt PathfinderSearchCellsVisited;
inline UnsignedInt validLocomotorSurfacesForCellType(UnsignedInt type) { return s_cellTypeSurfaces[type]; }

// iterateCircular1 tests (each takes the pathfinder and answers for one cell).
struct NearestGroundCellTest			// AdjustToNearestGroundCell: a cell of the ground layer
{
	Bool test(Int x, Int y);
	Pathfinder *m_pathfinder;
};
struct NearestValidCellTest			// AdjustToNearestValidCell: no cell, or a cell without bit 18 that is not cliff, impassable bridge, obstacle or water
{
	Bool test(Int x, Int y);
	Pathfinder *m_pathfinder;
};

// AdjustTargetDestination's per-cell test (0x20 bytes; filled by its out-of-line init, which returns the block
// for the search call, as the line-walk blocks' inits do).
struct TargetDestinationTest
{
	TargetDestinationTest *init(Pathfinder *pathfinder, Object *obj, Object *victim, const Coord3D *victimPos, Weapon *weapon, Coord3D *dest);
	Bool test(Int x, Int y);
	Pathfinder *m_pathfinder;			// +0x00
	Object *m_obj;					// +0x04
	Bool m_centerInCell;				// +0x08
	Int m_radius;					// +0x0C
	Coord3D *m_dest;				// +0x10
	Object *m_victim;				// +0x14
	const Coord3D *m_victimPos;			// +0x18
	Weapon *m_weapon;				// +0x1C
};

// AdjustDestination's per-cell test (the map's Pathfinder_IsCheckForAdjust, which its log lines name with
// allyCount and m_foundWithAllies; 0x3C bytes): a cell CheckForAdjust accepts passes; one accepted only with
// allies in the way fails, and the one with the fewest allies is remembered (objects that path through
// infantry ignore the allies).
struct Pathfinder_IsCheckForAdjust
{
	Pathfinder_IsCheckForAdjust(Pathfinder *pathfinder, Object *obj, const LocomotorSet &locomotorSet, const Coord3D &dest, const Coord3D *groupDest, Real originalZ, Int onlyIfLayer);	// inline
	Bool test(Int x, Int y);
	Pathfinder *m_pathfinder;			// +0x00
	Object *m_obj;					// +0x04
	const LocomotorSet *m_locomotorSet;		// +0x08
	Bool m_isHuman;					// +0x0C the controlling player is not the computer
	Bool m_center;					// +0x0D
	Int m_radius;					// +0x10
	const Coord3D *m_groupDest;			// +0x14
	PathfindLayerEnum m_layer;			// +0x18 the destination's layer (the group destination's when there is one)
	Real m_originalZ;				// +0x1C
	ICoord2D m_cellWithAllies;			// +0x20
	Int m_foundWithAllies;				// +0x28 the fewest allies in the way so far (0: no such cell)
	Int m_onlyIfLayer;				// +0x2C (CheckForAdjust's onlyIfLayer)
	Coord3D m_dest;					// +0x30
};

// AdjustHordeMeleeDestination's per-cell test (the map's Pathfinder_IsCheckForMeleeHordeAdjust; 0x34 bytes): the
// same bookkeeping as Pathfinder_IsCheckForAdjust around the melee horde check, without a group destination.
struct Pathfinder_IsCheckForMeleeHordeAdjust
{
	Pathfinder_IsCheckForMeleeHordeAdjust(Pathfinder *pathfinder, Object *obj, const LocomotorSet &locomotorSet, const Coord3D &dest, Real originalZ);	// inline
	Bool test(Int x, Int y);
	Pathfinder *m_pathfinder;			// +0x00
	Object *m_obj;					// +0x04
	const LocomotorSet *m_locomotorSet;		// +0x08
	Bool m_isHuman;					// +0x0C
	Bool m_center;					// +0x0D
	Int m_radius;					// +0x10
	PathfindLayerEnum m_layer;			// +0x14
	Real m_originalZ;				// +0x18
	ICoord2D m_cellWithAllies;			// +0x1C
	Int m_foundWithAllies;				// +0x24
	Coord3D m_dest;					// +0x28
};

// The save helper for a set of object IDs (a COMDAT in retail: an inline
// header function): the version, the count labelled "std::set", then each ID;
// a load refuses a set that is not empty.
inline Xfer *xferObjectIDSet(Xfer *xfer, _STL::set<ObjectID> *objects)
{
	Xfer::Version version(1, 1);
	*xfer == version;
	UnsignedInt count = objects->size();
	(*xfer == "std::set") == count;
	if (xfer->IsStoring())
	{
		for (_STL::set<ObjectID>::iterator it = objects->begin(); it != objects->end(); ++it)
			XferObjectID(xfer, const_cast<ObjectID *>(&*it));
	}
	else
	{
		if (objects->size() != 0)
			throw XferException(4, "Set must be empty on load");
		while (count--)
		{
			ObjectID id;
			XferObjectID(xfer, &id);
			objects->insert(id);
		}
	}
	return xfer;
}

// The save helper for the wall layer heights (Pathfinder::xfer's CRC pass):
// transfers the array length, refuses another length, then each height.
Xfer *xferWallLayerHeights(Xfer *xfer, Real *heights);

// Pathfinder. SIZE 0x1D200: AI's ctor 0x002FEA85 allocates 0x1D200 before
// calling Pathfinder's ctor 0x002F6E22.
//  - bases: PathfindServicesInterface (+0, table 0x00C05408) and Snapshot
//    (+4, table 0x00C053F8: deleting dtor thunk 0x002F21F1, loadPostProcess
//    folded 0x000B3FD0, GetSnapshotName 0x002F21EB "Pathfinder", xfer 0x002F21F9).
//  - members: the ctor zeroes +0x0C/+0x10/+0x34/+0x58/+0x5C; builds 16
//    PathfindLayers at +0x60 (vector ctor, 0x40 each), the zone manager at
//    +0x460 (ctor 0x00532361), 64 strings at +0x1BFBC, a set at +0x1C1C0
//    (ctor 0x000D3A71), a vector at +0x1C1CC, zeroes +0x1C1D8/+0x1C1DC/
//    +0x1C9E0/+0x1C9E4/+0x1D1E8/+0x1D1EC, builds the object at +0x1D1F0 (ctor
//    0x001F81BF), clears 64 dwords at +0x1C0BC, then calls 0x002F462C.
//    The member list below is the layout the ctor, the dtor (members destroyed
//    in reverse), reset and xfer (the CRC and save field order) agree on.
//  - getCell 0x002E6D62 bounds x/y by the extent at +0x14..+0x20 and reads the
//    ground grid's column pointers at +0x10 (16-byte cells); NewMap 0x002E8DAA
//    allocates the cell block at +0x0C and points each column into it.
//  - ForceMapRecalculation 0x002E7133 runs 0x0052F2EC only when +0x10 is set;
//    SetDebugPathPosition 0x002E74B5 copies a Coord3D to +0x4C; IsPointOnRamp
//    0x002E757D walks a Bridge list from +0x5C.
class Pathfinder : public PathfindServicesInterface, public Snapshot
{
public:
 void ProcessPathfindQueue(); // native 0x002F0F07, called by AI::update
 void reset(); // 0x002F462C (Zero Hour name; AI::reset calls it first)
	Int releaseOpenList();					// empties the open list, clearing each cell's open bit; returns the count
	PathfindCell *popOpenList();				// takes the cheapest cell off the open list (NULL when it is empty)
	Int cleanOpenAndClosedLists();				// (Zero Hour name) releases both lists and adds their counts to the totals
 int GetGroundLayer(const Coord3D *);
 bool rva002EDFF9(Object *,Coord3D *);
	Int moveToFirstGroundCellOffWall(Coord3D *position, const Coord3D *towards);	// 0x002EE96B: walks the ground cells from *position towards *towards (0x002EB675, GroundCellCenterStruct) and on success stores the first cell centre off the wall layers into position x and y; map row ?rva002EE96B@Pathfinder@@QAEHPAVCoord3D@@PBU2@@Z (an address spelling)
 bool AdjustDestination(Object *,const LocomotorSet &,Coord3D *,const Coord3D * = 0);
 // Reachability test FlammableUpdate's flee scan asks (0x0023E1D0 family).
 bool QuickDoesPathExist(Object *,const Coord3D *,const Coord3D *,int);
 // 0x002E99F9: the id of the broken bridge that blocks the way from one point to the other for this locomotor set, or 0 (AISkirmishPlayer::checkBridges 0x004EF6A0).
 ObjectID FindBrokenBridge(const LocomotorSet *locomotors, const Coord3D &from, const Coord3D *to);
 // Re-settles an object's pathfind layer (PhysicsBehavior::update 0x0039114B).
 void AdjustLayer(Object *obj);
 void AdjustFlingDestination(Object *obj, const Coord3D *from, Coord3D *dest);

	ObjectID getObstacleID(PathfindLayerEnum layer, const Coord3D *pos);	// N:ledger (the map spells the types QAEPAXHH): the obstacle occupying the cell at pos, or 0
	PathfindCell * getCell(PathfindLayerEnum, Int, Int);	// 0x002e6d62 N:ledger
	void ForceMapRecalculation();	// 0x002e7133 N:ledger
	void AddObjectToPathfindMap(Object *);	// 0x002e7178 N:ledger
	void rva00530212(Object *obj, Bool insert, Bool keepGateFlags, Bool goalOnly);	// 0x00530212 (map placeholder name; the four PathfindMap wrappers call it)
	void RemoveObjectFromPathfindMap(Object *);	// 0x002e718a N:ledger
	void RemoveObjectGoalFromPathfindMap(Object *);	// 0x002e719b N:ledger
	void RemoveObjectFromPathfindMapKeepingGateFlags(Object *);	// 0x002e71ad N:ledger
	Int AddBridge(Int);	// 0x002e71bf N:ledger
	void SetBridgeStateRepaired(Int, Bool);	// 0x002e7205 N:ledger
	Bool IsValidMovementTerrain(PathfindLayerEnum, const Locomotor *, const Coord3D *);	// 0x002e7296 N:ledger
	void SetDebugPathPosition(const Coord3D *);	// 0x002e74b5 N:ledger
	void SetDebugPath(Path *path);	// replaces m_debugPath, deleting the old path
	Path *getDebugPath();					// m_debugPath (out of line: W3DView::draw calls it; folded with other one-field getters)
	const Coord3D *getDebugPathPosition();	// &m_debugPathPosition (out of line, folded the same way)
	static void snapPosition(Object *obj, Coord3D *pos);	// snaps a position to its pathfind cell
	Bool IsPointOnRamp(const Coord3D *);	// 0x002e757d N:ledger
	void clip(Coord3D *, Coord3D *);	// 0x002e75a3 N:ledger
	void AdjustMeleeOffset(Object *, Object *, Coord3D *);	// 0x002e8c6e N:ledger
	void NewMap();	// 0x002e8daa N:ledger
	Bool IsValidMovementPositionForObject(const Coord3D *, Int, Int, const Object *);	// 0x002e909f N:ledger
	Bool IsPointOnWall(Int, Bool);	// 0x002e940f N:ledger
	Bool IsWaterCell(Int, Int);	// 0x002e9897 N:ledger
	Bool IsCliffCell(const Coord3D *pos, Int layer);	// 0x002e98c6 (the map spells the position Int; its getCell call takes a Coord3D pointer)
	Int isBlockedGateObstacleCell(Int, Int);	// 0x002e98ea N:ledger
	Int IsNonPinchedCliffCell(Int, Int);	// 0x002e9919 N:ledger
	Bool IsImpassableCell(Int, Int);	// 0x002e9948 N:ledger
	Bool IsBuildRestrictedCell(const Coord3D *, Bool, Bool, Int);	// 0x002e996e N:ledger
	void GetCellType(Int, void *, void *, void *, Int);	// 0x002e99bd N:ledger
	Bool CircleClipsTallBuilding(const Coord3D *, const Coord3D *, Real, UnsignedInt, Coord3D *);	// 0x002e9be5 N:ledger
	Bool checkForMovement(Object *, TCheckMovementInfo &);	// 0x002ea34a N:ledger
	// checkForMovement's test of one cell (the map's placeholder name): false when a unit in the cell blocks the move.
	// lastUnitID skips a unit met before. Retail never calls it: both footprint walks expand it while the small inline
	// isWallLayer in the same code stays a call, and a plain inline stays a call in the second walk under /O1.
	// checkForMovement carries the body written out.
	// evidence: uncalled copy 0x002EA0BA; expanded at 0x002EA34A and 0x002EA658 (pathfinder); no call reaches the copy
	__forceinline Bool rva002EA0BA(Object *obj, PathfindCell *cell, TCheckMovementInfo &info, ObjectID *lastUnitID);
	// (map placeholder name) checkForMovement for a footprint moved from prevCell; the cells both cover get only the
	// terrain tests.
	Bool rva002EA658(Object *obj, TCheckMovementInfo &info, const ICoord2D *prevCell);
	// (map placeholder name) a bridge layer's +0x3C value as a Real, 0 for any other layer (GetWallHeight asks it).
	Real rva002E7482(Int layer);
	// (map placeholder name) whether obj's footprint at its position is free for it: on the map, no bridge-impassable
	// or obstacle cell, and no other unit present or with its goal there (for a heavy melee hitter, no other heavy
	// melee hitter that is both).
	Bool rva002ED313(Object *obj);
	// (map placeholder name) whether the two positions fall in the same cell for obj's footprint.
	Bool rva002EE49B(Object *obj, Coord3D a, Coord3D b);
	// The cell under obj's footprint on its layer (the map's placeholder names Rva002EDF44 / Rva002EDF7C); the
	// second also returns the cell's coordinates.
	PathfindCell *getCellForObject(Object *obj);
	PathfindCell *getCellForObject(Object *obj, ICoord2D *cell);
	// (map placeholder name) the layer an object at pos stands on: a bridge layer with areas whose height is within
	// 25 of pos, else the ground cell's layer.
	PathfindLayerEnum rva002ED236(Object *obj, Coord3D pos);
	Bool queueForPath(ObjectID);	// 0x002ebd31 N:ledger
	Bool QueueForCollisionResponsePath(ObjectID);	// 0x002ebd65 N:ledger
	Int _GetOverlapUnits(Object *, const Coord3D *, Int *);	// 0x002ec8c3 N:ledger
	Int GetOverlapGoalUnits(Object *, const Coord3D *, Int *);	// 0x002ec9e1 N:ledger
	Int CountOverlapHordeGoalUnits(Object *, const Coord3D *);	// 0x002ecaff N:ledger
	Bool isSameCell(Object *obj, Coord3D a, Coord3D b);	// whether both points fall in one pathfind cell for the object (map placeholder name)
	Bool IsGroundLineOnly(const Coord3D *, const Coord3D *);	// 0x002ed219 N:ledger
	Bool adjustToMeleeDestination(Object *, const LocomotorSet &, Coord3D *);	// 0x002ed7f7 N:ledger
	Bool AdjustToNearestGroundCell(Coord3D *);	// 0x002edcf7 N:ledger
	Bool AdjustToNearestValidCell(Coord3D *);	// 0x002edda9 N:ledger
	Int AdjustGroundPathPosition(const Coord3D *, Coord3D *);	// 0x002edfbd N:ledger
	void PrependCells(Path *, const Coord3D *, PathfindCell *, Bool);	// 0x002ee1c7 N:ledger
	Bool IsValidObjectMovement(Object *, const Coord3D *, const Coord3D *);	// 0x002ee64a N:ledger
	Bool getClosestPointOnLand(const Coord3D *, Object *, Coord3D *);	// 0x002ee7ee N:ledger
	Bool IsGroundPathPassable(const Coord3D *, PathfindLayerEnum, const Coord3D *, Int);	// 0x002ef663 N:ledger
	Real GetWallHeight(PathfindLayerEnum, const Coord3D *, Coord3D *);	// 0x002ef68c N:ledger
	Path * BuildGroundPath(const Coord3D *, PathfindCell *, Bool, Int);	// 0x002ef908 N:ledger
	Bool CheckDestination(Object *, Int, Int, PathfindLayerEnum, Int, Bool, Int *, Bool);	// 0x002f00e9 N:ledger
	Bool checkDestination(Object *obj, Int cellX, Int cellY, PathfindLayerEnum layer, Int radius, Bool centerInCell);	// 0x002f1c25 (the ledger spells it bfmeWrapE6E90 over void pointers)
	Path * BuildActualPath(Object *, Int, const Coord3D *, PathfindCell *, Bool, Bool, Bool);	// 0x002f0596 N:ledger
	Bool IsValidHordeMemberRegularMovement(Object *, const Coord3D *, const Coord3D *, const Coord3D *);	// 0x002f06a3 N:ledger
	void UpdateLayer(Object *, PathfindLayerEnum);	// 0x002f11a1 N:ledger
	Int _GetAdjacentUnits(Object *, const Coord3D *, Int *);	// 0x002f133c N:ledger
	// (Zero Hour's isLinePassable; the ledger spells the object and surfaces void *) machineFlag keeps machines off the
	// test's 0x02 flag.
	Bool IsLinePassable(Object *obj, Int acceptableSurfaces, PathfindLayerEnum layer, const Coord3D *startWorld, const Coord3D *endWorld, Bool considerTransient, Bool allowPinched, Bool machineFlag);
	Bool IsLineBlocked(Object *obj, Int acceptableSurfaces, PathfindLayerEnum layer, const Coord3D *startWorld, const Coord3D *endWorld);	// (the ledger spells the object and surfaces void *)
	Bool IsLinePassableForOptimize(Object *obj, Int acceptableSurfaces, PathfindLayerEnum layer, const Coord3D *startWorld, const Coord3D *endWorld, Bool considerTransient);	// (the ledger spells the object, surfaces and flag void *)
	Bool IsHordeMeleeLinePassable(Object *obj, Int acceptableSurfaces, PathfindLayerEnum layer, const Coord3D *startWorld, const Coord3D *endWorld);	// (the ledger spells the object and surfaces void *)
	unsigned char bfmeWrapE6E90(void *, void *, void *, void *, void *, void *);	// 0x002f1c25 N:ledger
	Bool adjustToPossibleDestination(Object *, const LocomotorSet &, Coord3D *);	// 0x002f287a N:ledger
	void SnapClosestGoalPosition(Object *, Coord3D *);	// 0x002f2b88 N:ledger
	Bool findMeleeEngagementLocation(Object *obj, const Weapon *weapon, const LocomotorSet &locoSet, Coord3D *goal, Object *victim);	// AIAttackFireDuringApproachState::computePath logs it as FindMeleeEngagmentLocation
	Bool CanApproachToTarget(Object *obj, const Coord3D *targetPos, Weapon *weapon, Bool flag);	// 0x002fa2dc N:ledger
	void setIgnoreObstacleID(ObjectID objID);	// Zero Hour's name: stores m_ignoreObstacleID (out of line, an identical-code fold)
	Bool isAttackViewBlockedByObstacle(const Object *, const Coord3D &, const Object *, const Coord3D &);	// 0x002f314a N:ledger
	Path * GetAircraftPath(const Object *, const Coord3D *);	// 0x002f3971 N:ledger
	Bool isViewBlockedByObstacle(const Object *, const Object *);	// 0x002f3b6b N:ledger
	Bool isAttackViewBlockedByObstacle(const Object *, const Coord3D *);	// 0x002f3b9c N:ledger
	// (Zero Hour's adjustTargetDestination) the cell nearest the object's own from which the weapon reaches the
	// victim (iterateCircular2 over TargetDestinationTest); the map spells the victim, its position and the
	// weapon as int and the result position as const.
	Bool AdjustTargetDestination(Object *obj, Object *victim, const Coord3D *victimPos, Weapon *weapon, Coord3D *dest);
	// The test the target search runs per cell: a destination the object fits in whose cell centre is within
	// the weapon's range of the victim (then stored in dest).
	Bool CheckForTarget(Object *obj, Int cellX, Int cellY, Weapon *weapon, Object *victim, const Coord3D *victimPos, Int radius, Bool centerInCell, Coord3D *dest);
	Bool MoveAllies(Object *, Path *, Bool);	// 0x002f3c09 N:ledger
	void AddToOpenList(PathfindCell *);	// 0x002f436f N:ledger
	Int rva002F0A72(PathfindCell *cell, PathfindCell *goalCell);	// (map placeholder name) the estimated cost from the cell to the goal through the search's remaining waypoints
	Bool QuickDoesPathExistToStructure(Object *, const Coord3D *, Object *, Int);	// 0x002f4b33 N:ledger
	void CheckChangeLayers(PathfindCell *, Object *);	// 0x002f4e54 N:ledger
	// (Zero Hour's processHierarchicalCell) the hierarchical search's step from scanCell to its neighbour in the delta
	// direction.
	void processHierarchicalCell(const ICoord2D &scanCell, const ICoord2D &delta, PathfindCell *parentCell, PathfindCell *goalCell, UnsignedShort parentZone, UnsignedShort *examinedZones, Int &numExZones, Int profile, Int &cellCount);
	Bool CheckForAdjust(Object *, const LocomotorSet &, Bool, Int, Int, PathfindLayerEnum, Int, Bool, Coord3D *, const Coord3D *, Real, Int *, Int);	// 0x002f52a7 N:ledger
	// The melee horde variant of CheckForAdjust (the ledger's placeholder name): the cell must not be a cliff,
	// must lie in the logical extent for a human player and pass the destination test rva002E9EA7, and unless
	// the object flies, may not be more than 50 above or below originalZ and must be reachable.
	Bool rva002F57E6(Object *obj, const LocomotorSet &locomotorSet, Bool isHuman, Int cellX, Int cellY, PathfindLayerEnum layer, Int radius, Bool center, Coord3D *dest, Real originalZ, Int *allyCount);
	Bool rva002E9EA7(Object *obj, Int cellX, Int cellY, PathfindLayerEnum layer, Int radius, Bool center, Int *allyCount);	// (map placeholder name) a destination test with the allies in the way counted
	Int CheckPathCost(Object *, const LocomotorSet &, const Coord3D *, const Coord3D *);	// 0x002f5c7a N:ledger
	// The extra cost of stepping from parentCell onto the cell at newCellCoord for obj's footprint (radius, and the
	// radius plus one for a centred footprint); the ledger spells the coordinates as a placeholder struct.
	Int CalcExtraCosts(Object *obj, PathfindCell *parentCell, ICoord2D *newCellCoord, Int radius, Int radiusHigh, Bool checkUnits);
	Int CalcCollisionFreeExtraCosts(Object *obj, PathfindCell *parentCell, ICoord2D *newCellCoord, PathfindLayerEnum layer, Int radius, Int radiusHigh, Bool checkUnits);
	Path * GetHordeUnitPath(Object *, const Coord3D *);	// 0x002f6075 N:ledger
	Int MoveAlliesAwayFromDestination(Object *, const Coord3D *, const Coord3D *);	// 0x002f714b N:ledger
	Int ExamineNeighboringCellsForSidewaysAttack(PathfindCell *, const ICoord2D *, Int, const LocomotorSet &, Bool, Bool, Int, ICoord2D *, Object *, Int);	// 0x002f8b00 N:ledger
	// (Zero Hour's examineNeighboringCells) puts the parent's neighbours on the open list; returns the cells examined.
	Int examineNeighboringCells(PathfindCell *parentCell, PathfindCell *goalCell, const LocomotorSet &locomotorSet, Bool isHumanPlayer, Bool centerInCell, Int radius, ICoord2D *startCellNdx, Object *obj, Int attackDistance);
	Path * FindGroundPath(Object *, const Coord3D *, const Coord3D *, Int);	// 0x002f95f6 N:ledger
	Path * GetMoveAwayFromPath(Object *, Object *, Path *, Object *, Path *);	// 0x002f9dba N:ledger
	Bool AdjustHordeMeleeDestination(Object *obj, const LocomotorSet &locomotorSet, Coord3D *dest);	// (the map spells the locomotor set void *)
	Path * FindClosestPath(Object *, const LocomotorSet &, const Coord3D *, Coord3D *, Bool, Real, Bool);	// 0x002fa3f1 N:ledger
	Path * PatchPath(Object *, const LocomotorSet &, Path *, Bool);	// 0x002fb558 N:ledger
	Path * FindSafePath(Object *, const LocomotorSet &, const Coord3D *, const Coord3D *, const Coord3D *, Real);	// 0x002fb997 N:ledger
	Path * InternalFindPath(Object *, const LocomotorSet &, const Coord3D *, const Coord3D *, HierarchicalPath *, Bool *);	// 0x002fbbeb N:ledger
	void TightenPath(Object *, const LocomotorSet &, Coord3D *, const Coord3D *);	// 0x002fc95e N:ledger
	Path * FindPath(Object *, const LocomotorSet &, const Coord3D *, const Coord3D *, Bool *);	// 0x002fd344 N:ledger
	static void classifyMapCell(Int, Int, PathfindCell *);	// 0x0052e11a N:ledger
	void setTriggerAreaFlag18(PolygonTrigger *area, Bool set);
	void classifyFence(Object *fenceObject, Bool insertFence);
	Bool classifyWallMapCell(Int x, Int y, PathfindCell *cell, PolygonTrigger *polygon, Int layer, Bool insert);
	void rva0052E914(Int i, Int j, PathfindCell *cell, Bridge *bridge, Bool update, PathfindCell *otherCell, Real otherHeight);
	void updateBridge(Bridge *bridge, Bool update);
	void updateLayersAndBridges();
	PathfindLayerEnum getLayerForPosition(Object *obj, Coord3D pos);
	void ClassifyWall(Object *, Bool);	// 0x0052f63f N:ledger

protected:
	Path * internal_findHierarchicalPath(Bool, Int, Object *, const Coord3D *, const Coord3D *, Bool, Bool, Coord3D *);	// 0x002f71a6 N:ledger
	Path * FindHierarchicalPath(Bool, const LocomotorSet &, Object *, const Coord3D *, const Coord3D *, Bool);	// 0x002f83a3 N:ledger
	Path * FindClosestHierarchicalPath(Bool, const LocomotorSet &, Object *, const Coord3D *, const Coord3D *, Bool, Coord3D *);	// 0x002f83ce N:ledger

public:
	Pathfinder();						// 0x002F6E22
	virtual ~Pathfinder();					// 0x002F213F
	virtual Path *FindAttackPath(Object *obj, const LocomotorSet &locomotorSet, const Coord3D *from, Object *victim, const Coord3D *victimPos, const Weapon *weapon, Bool, Bool *);	// slot 2, 0x002FAD13
	virtual Path *FindAttackPathSideways(Object *obj, const LocomotorSet &locomotorSet, const Coord3D *from, Object *victim, const Coord3D *victimPos, const Weapon *weapon);	// slot 3, 0x002FC9B1
	virtual Path *FindCollisionFreeQuickPath(Object *obj, const Coord3D *to, PathNode *);	// slot 6, 0x002F64DD
	const char *name() const;							// 0x002F21EB (the map files the slot-2 body under this name)
	PathfindCell *getCell(PathfindLayerEnum layer, const Coord3D *pos);	// inline below (the map types it with a placeholder return)
	void Rva0052F2EC();					// 0x0052F2EC (map placeholder name; ForceMapRecalculation's work)
	// (map placeholder name) classifies one ground cell against a bridge being added (insert) or removed;
	// otherCell and height are the cell and height of a bridge layer the bridge connects to.
	void rva0052E914(Int i, Int j, PathfindCell *cell, Bridge *theBridge, Bool insert, PathfindCell *otherCell, Real height);

	// World position to grid cell (0x002E7875, cdecl: every line walk's
	// Coord3D form calls it with centerInCell true and passes the result on).
	static ICoord2D *worldToCell(ICoord2D *cell, Bool centerInCell, const Coord3D *pos);
	ICoord2D worldToCellClamped(Bool centerInCell, const Coord3D *pos);	// the cell under pos, clamped to m_extent
	ICoord2D worldToCellInExtent(Bool centerInCell, const Coord3D *pos);	// the cell under pos; x is -1 when it lies outside m_extent
	Locomotor *ChooseBestLocomotorForPosition(PathfindLayerEnum layer, LocomotorSet *locomotorSet, const Coord3D *pos);	// (Zero Hour's chooseBestLocomotorForPosition) the set's first locomotor that can enter the cell's type
	PathfindCell *getClampedCell(PathfindLayerEnum layer, const Coord3D *pos);	// the cell under pos, clamped to m_extent
	PathfindCell *peekOpenList();				// the cheapest open cell without taking it off (NULL when the list is empty)
	Int getOverlapUnits(Object *obj, Int *units);	// _GetOverlapUnits at the object's own position
	Int getAdjacentUnits(Object *obj, Int *units);	// _GetAdjacentUnits at the object's own position
	// (Zero Hour's clearCellForDiameter) the diameter of clear cells around the cell, or 0: a square of
	// the diameter (corners cut above a radius of 1) must hold only cells the crusher level may enter;
	// unless exact, a smaller square is tried in turn.
	Int clearCellForDiameter(UnsignedInt crusher, Int cellX, Int cellY, PathfindLayerEnum layer, Int pathDiameter, Bool exact);
	// An object's footprint in cells (Zero Hour's getRadiusAndCenter family; static, cdecl in retail).
	static Int getObjectPathDiameter(const Object *obj);	// 1 to 2*max+1 cells (max 4 for monsters, hordes and ships, else 2); the template's PathfindDiameter overrides the geometry
	static Bool isOddPathDiameter(const Object *obj);		// the footprint has a centre cell
	static void getRadiusAndCenter(const Object *obj, Int &iRadius, Bool &center);	// (Zero Hour name) half the diameter and whether it is odd
	static void getRadiusLowAndHigh(const Object *obj, Int &radiusLow, Int &radiusHigh);	// the diameter split into its lower and upper halves
	static ICoord2D *worldToCellForObject(ICoord2D *cell, const Object *obj, const Coord3D *pos);	// worldToCell centred for the object's footprint
	ICoord2D worldToCellInExtentForObject(const Object *obj, const Coord3D *pos);
	static Coord3D cellToWorldForObject(const Object *obj, Int cellX, Int cellY, PathfindLayerEnum layer);
	static Coord3D cellToWorldForObject(const Object *obj, const ICoord2D &cell, PathfindLayerEnum layer);
	void updateZones();					// reclassifies changed layers first, then lets the zone manager recalculate
	void rva0052F294();					// (map placeholder name) reclassifies the bridge and wall layers and clears both layer-change flags
	Bool validMovementPosition(const PathfindMoveCheck *check, PathfindCell *cell);	// 0x002E6DC4 (Zero Hour's role; the map files it under a placeholder class, but every caller passes the Pathfinder in ecx)

	// Line walks (Zero Hour names; see the callback structs above). The
	// Coord3D form converts both ends with worldToCell (0x002F0C78 and its
	// copies, 63 bytes each); the cell form is the Bresenham walk (0x002EEF16
	// and its copies, 256 bytes each), calling getCell for each cell and
	// ending on the first nonzero cellCallback result.
	template <class Callback>
	Int iterateCellsAlongLine(const Coord3D *startWorld, const Coord3D *endWorld, PathfindLayerEnum layer, Callback *callback);
	template <class Callback>
	Int iterateCellsAlongLine(const ICoord2D *start, const ICoord2D *end, PathfindLayerEnum layer, Callback *callback);

	// Spiral search (retail logs it as "IterateCircular1"): tests the centre, then square rings around it
	// until maxCells cells were visited, keeping the passing cell nearest the centre; the test object's
	// test(x, y) decides. Each instantiation is a 700-byte COMDAT calling its test out of line.
	template <class Func>
	Bool iterateCircular1(const ICoord2D *center, Int maxCells, ICoord2D *found, Func *func);
	// The same spiral without the found cell or the per-cell log lines ("IterateCircular2"): only whether a cell passed.
	template <class Func>
	Bool iterateCircular2(const ICoord2D *center, Int maxCells, Func *func);

protected:
	virtual void loadPostProcess() {}			// Snapshot slot 1 (folded 0x000B3FD0)
	virtual const char *GetSnapshotName() const;		// Snapshot slot 2, 0x002F21EB

public:
	virtual void xfer(Xfer *xfer);				// Snapshot slot 3, 0x002F21F9 (public: the ledger's name is UAE)

public:
	Bool m_isMapReady;					// +0x08 (donor name; reset clears it first, the queue waits for it)
	PathfindCell *m_blockOfMapCells;			// +0x0C (donor name; NewMap's cell block, reset deletes it as an array of cells)
	PathfindCell **m_map;					// +0x10 (donor name; column pointers into the block)
	IRegion2D m_extent;					// +0x14 cell bounds, inclusive (getCell)
	IRegion2D m_logicalExtent;				// +0x24 (Zero Hour name; reset zeroes it after m_extent, the save transfers it,
								// ProcessPathfindQueue sets it from the terrain extent)
	PathfindCellInfo *m_closedList;				// +0x34 (Zero Hour name; cleanOpenAndClosedLists releases it)
	Bool m_isTunneling;					// +0x38 (Zero Hour name; the CRC transfers it after m_isMapReady, as Zero Hour's)
	Int m_cumulativeCellsAllocated;				// +0x3C (Zero Hour name; the CRC's last word in Zero Hour; cleaning the lists adds both counts)
	Int m_cumulativeOpenCellsReleased;			// +0x40 cleaning the lists adds the open list's count (ProcessPathfindQueue zeroes the three)
	Int m_cumulativeClosedCellsReleased;			// +0x44 cleaning the lists adds the closed list's count
	ObjectID m_ignoreObstacleID;				// +0x48 (donor name; IsValidObjectMovement saves and restores it)
	Coord3D m_debugPathPosition;				// +0x4C (donor name; SetDebugPathPosition)
	Path *m_debugPath;					// +0x58 (donor name; SetDebugPath replaces it)
	Bridge *m_bridgeList;					// +0x5C (provisional; IsPointOnRamp walks it, ClassifyWall pushes wall bridges on it, reset deletes it)
	PathfindLayer m_layers[LAYER_LAST + 1];			// +0x60
	PathfindZoneManager m_zoneManager;			// +0x460 (0x1BA54 bytes)
	Bool m_layersChangedByAdd;				// +0x1BEB4 set when ClassifyWall or adding an object changes the layers; the queue then reclassifies them
	Bool m_layersChangedByRemove;				// +0x1BEB5 set when removing an object changes the layers; cleared with the one above
	Bool m_sidewaysAttackPath;				// +0x1BEB6 true while FindAttackPathSideways builds its path (BuildActualPath reads it)
	Int m_numWallLayers;					// +0x1BEB8 (Zero Hour's m_numWallPieces role): ClassifyWall gives wall n the layer 17 + n
	Real m_wallLayerHeights[MAX_WALL_LAYERS];		// +0x1BEBC each wall layer's height (Zero Hour's m_wallHeight, one per wall)
	AsciiString m_wallLayerNames[MAX_WALL_LAYERS];		// +0x1BFBC the wall object's template name, one per wall layer
	PolygonTrigger *m_wallLayerAreas[MAX_WALL_LAYERS];	// +0x1C0BC area lists linked through m_nextLayerArea; reset deletes them
	Int m_unk0x1C1BC;					// +0x1C1BC saved after the set below, zeroed by reset
	_STL::set<ObjectID> m_unk0x1C1C0;			// +0x1C1C0 saved as a set of object IDs, cleared by reset
	_STL::vector<PathfindWaypointCell> m_waypointCells;	// +0x1C1CC the waypoints of the current search (CheckChangeLayers pops the last one when its waypoint is reached)
	Int m_unk0x1C1D8;					// +0x1C1D8 zeroed by the ctor and by each path search
	Int m_unk0x1C1DC;					// +0x1C1DC zeroed by the ctor and by each path search
	PathfindRequestRing m_pathfindRequests;			// +0x1C1E0 (queueForPath)
	PathfindRequestRing m_collisionResponseRequests;	// +0x1C9E8 (QueueForCollisionResponsePath; the queue serves it first)
	_STL::priority_queue<PathfindCell *, _STL::vector<PathfindCell *>, PathfindCellCostCompare> m_openList;	// +0x1D1F0 (Zero Hour name; a heap on the info's total cost here)
};
inline TightenPathStruct::TightenPathStruct(Pathfinder *pathfinder, Object *obj, const LocomotorSet &locomotorSet, PathfindLayerEnum layer, const Coord3D &goal) :
	m_pathfinder(pathfinder), m_obj(obj), m_locomotorSet(&locomotorSet), m_layer(layer), m_goal(goal), m_destPos(0.0f, 0.0f, 0.0f)
{
	Pathfinder::getRadiusAndCenter(m_obj, m_radius, m_centerInCell);
	m_found = false;
}

// The cell under pos, NULL outside the map (Zero Hour's getCell for a position). Inline: retail keeps its
// select-any copy at the start of Locomotor.cpp's object, and the searches calling it keep the address of a local
// position private across the call, as across a call whose body the compiler knows.
inline PathfindCell *Pathfinder::getCell(PathfindLayerEnum layer, const Coord3D *pos)
{
	ICoord2D cell = worldToCellInExtent(true, pos);
	return cell.x < 0 ? NULL : getCell(layer, cell.x, cell.y);
}

// SIZE 0x1D200
typedef char PathfinderSize[(sizeof(Pathfinder) == 0x1D200) ? 1 : -1];



typedef char PathfinderLayersOffset[(offsetof(Pathfinder, m_layers) == 0x60) ? 1 : -1];
typedef char PathfinderZoneManagerOffset[(offsetof(Pathfinder, m_zoneManager) == 0x460) ? 1 : -1];
typedef char PathfinderStringsOffset[(offsetof(Pathfinder, m_wallLayerNames) == 0x1BFBC) ? 1 : -1];
typedef char PathfinderFlagsOffset[(offsetof(Pathfinder, m_layersChangedByAdd) == 0x1BEB4) ? 1 : -1];
typedef char PathfinderOpenListOffset[(offsetof(Pathfinder, m_openList) == 0x1D1F0) ? 1 : -1];
typedef char PathfinderRequestsOffset[(offsetof(Pathfinder, m_pathfindRequests) == 0x1C1E0) ? 1 : -1];
