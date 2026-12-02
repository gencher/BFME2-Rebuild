// PathfindCell.h: one pathfinding grid cell (WorldBuilder: pathfinder\pathfinder_cell.h,
// unit Pathfinder/pathfinder_cell.cpp).
// Target facts (retail game.dat):
// - SIZE 0x10: PathfindLayer::getCell 0x00366626 indexes a column as y*0x10, and
//   PathfindLayer's reset 0x003667D4 runs `delete []` (vector deleting dtor
//   0x002E70E8) on the cell block, so the class has a destructor.
// - +0x00 the per-search info block (SetParentCell 0x0052DAC4, SetOpen 0x0052DAE9,
//   StartPathfind 0x0052DA95 and IsObstaclePresent 0x002E6C23 all go through it).
// - +0x04 a word zeroed and +0x08 a 16-bit field set to 0xFFFF by 0x0052DED3.
// - Ctor 0x0052DFF2: no info block, then 0x0052DED3.
// - +0x0C a 32-bit bitfield: the cell type in bits 0..3 (getCell rejects type 5;
//   IsObstaclePresent tests type 4), the layer in bits 4..9, bit 16 pinched
//   (setPinched 0x0052E0FC), the top byte kept by 0x0052DED3. Bits 10..15 and
//   17..22 are not named yet (each of 17, 18, 21 and 22 is read as its own one-bit field: the
//   movement test shifts each down and tests bit 0).
#pragma once
#ifndef BFME2_PATHFINDCELL_H
#define BFME2_PATHFINDCELL_H

#include <stddef.h>
#include "Common/GameType.h"
#include "Common/ICoord2D.h"

class Xfer;
class PathfindCell;
class Object;
class Waypoint;

template <class T, int BLOCK_SIZE> class ObjectPoolClass;

// The per-search block a cell borrows (Zero Hour's PathfindCellInfo). Only the
// obstacle ID is placed so far: IsObstaclePresent 0x002E6C23 and the zone-change
// walk callback 0x002E7261 read +0x28, which is Zero Hour's m_obstacleID offset.
// One entry of a per-cell object list: next link at +0x00, the object at +0x08 (DoXfer 0x0052D84C walks them).
// 16 bytes from a pool of 1024-link blocks (its allocator takes 0x4004-byte blocks). The goal manager's cell
// visitor fills a link: the owner's earlier cell at +0x04 and the cell at +0x0C.
struct PathfindCellObjectLink
{
	PathfindCellObjectLink *m_next;					// +0x00
	PathfindCell *m_ownerNextCell;					// +0x04 the cell the owner registered before this one
	Object *m_object;								// +0x08
	PathfindCell *m_cell;							// +0x0C the cell whose list holds the link
	static ObjectPoolClass<PathfindCellObjectLink, 1024> s_pool;	// the links' pool (zeroed .bss beside the info free list)
};

class PathfindCellInfo
{
public:
	PathfindCellInfo();								// 0x0052DB99 (the map files it under a placeholder class)
	void unlink();									// (inline below) leaves the list the info sits in
	void linkInto(PathfindCellInfo **head);			// 0x0052DBA4: pushes the info on the front of the list at head
	void releaseInto(PathfindCellInfo **head);		// 0x0052DD41: leaves its list, joins the list at head and counts one info fewer in use (the ledger files it under a placeholder class)
	void init(PathfindCell *cell, const ICoord2D &pos);	// (inline below) starts the info for a cell at pos
	static PathfindCellInfo *getACellInfo(PathfindCellInfo **list, PathfindCell *cell, const ICoord2D &pos);	// (Zero Hour's name) takes the first info off the list and starts it for the cell
	static void allocateCellInfos();				// (Zero Hour's name) puts a block of 256 new infos on the free list
	static PathfindCellInfo *s_freeList;			// the list a cell's info returns to when the cell is destroyed
	static Int s_infosInUse;						// the count releaseInto lowers
	ICoord2D m_pos;									// +0x00 the cell's coordinates (DoXfer transfers it first)
	PathfindCellInfo *m_pathParent;					// +0x08
	Waypoint *m_waypoint;							// +0x0C the waypoint link the search reached the cell by (PathfindCell::set stores it; init clears it)
	UnsignedShort m_totalCost;						// +0x10
	UnsignedShort m_costSoFar;						// +0x12
	PathfindCellObjectLink *m_objectLists[5];		// +0x14 five object lists (Zero Hour keeps unit IDs here)
	ObjectID m_obstacleID;							// +0x28
	// The flag word after the obstacle ID: SetOpen sets and clears bit 3; PutOnClosedList tests and
	// sets bit 4 and RemoveFromClosedList clears it. Zero Hour has the same pair one bit higher.
	UnsignedInt m_flag0 : 1;						// +0x2C bit 0
	UnsignedInt m_flag1 : 1;						// +0x2C bit 1
	UnsignedInt m_flag2 : 1;						// +0x2C bit 2
	UnsignedInt m_open : 1;							// +0x2C bit 3
	UnsignedInt m_closed : 1;						// +0x2C bit 4
	UnsignedInt m_unkFlags5 : 27;					// +0x2C bits 5..31
	PathfindCell *m_cell;							// +0x30 the cell this info belongs to
	PathfindCellInfo *m_next;						// +0x34 the next info in the list
	PathfindCellInfo **m_prevLink;					// +0x38 the link that points at this info (the previous info's m_next, or the list head)
};

// Header inlines: retail keeps their uncalled copies at the start of the pathfinder unit, and getACellInfo
// keeps the info in esi across unlink and init, which a compiler that sees an out-of-line definition in the same
// unit does not do.
inline void PathfindCellInfo::unlink()
{
	if (m_prevLink)
	{
		*m_prevLink = m_next;
		if (m_next)
			m_next->m_prevLink = m_prevLink;
		m_prevLink = NULL;
		m_next = NULL;
	}
}

// No parent or waypoint, zero costs, empty object lists, no obstacle and all flags clear; one more info in use.
inline void PathfindCellInfo::init(PathfindCell *cell, const ICoord2D &pos)
{
	m_cell = cell;
	m_pos = pos;
	m_pathParent = NULL;
	m_waypoint = NULL;
	m_totalCost = 0;
	m_costSoFar = 0;
	for (Int i = 0; i < 5; i++)
		m_objectLists[i] = NULL;
	m_obstacleID = INVALID_ID;
	m_flag0 = 0;
	m_flag1 = 0;
	m_flag2 = 0;
	m_open = 0;
	m_closed = 0;
	s_infosInUse++;
}

class PathfindCell
{
public:
	// The setters that report a change (each returns false when the field already holds the value): the cell
	// type, the layer the cell connects to (bits 10..15, Zero Hour's connect layer) and the cell's layer
	// (bits 4..9). The map files the two layer setters under a placeholder class.
	Bool SetType_Dirty(Int type);							// 0x0052DA1C
	Bool setConnectLayer(Int layer);
	Bool setLayer(Int layer);

	// Cell types (Zero Hour's values; IS_IMPASSABLE 0x002E7569 takes the enum,
	// IsObstaclePresent 0x002E6C23 tests CELL_OBSTACLE, the fling walk 0x002E85AD
	// stops on CELL_CLIFF, CELL_OBSTACLE and CELL_BRIDGE_IMPASSABLE).
	enum CellType
	{
		CELL_CLEAR = 0x00,
		CELL_WATER = 0x01,
		CELL_CLIFF = 0x02,
		CELL_RUBBLE = 0x03,
		CELL_OBSTACLE = 0x04,
		CELL_BRIDGE_IMPASSABLE = 0x05,
		CELL_IMPASSABLE = 0x06,
		CELL_WATER_7 = 0x07			// BFME 2 only: IsWaterCell 0x002E9897 counts it with CELL_WATER (no name yet)
	};

	~PathfindCell();
	// Zero Hour's obstacle pair (the map spells their arguments as placeholder structs): setTypeAsObstacle marks
	// the cell as the obstacle's, removeObstacle clears a rubble cell and releases the obstacle when it is the
	// one the cell records.
	Bool setTypeAsObstacle(Object *obstacle, Bool isFence, const ICoord2D *pos);
	Bool removeObstacle(Object *obstacle);
	Bool StartPathfind(Int unused);							// 0x0052DA95
	void SetParentCell(PathfindCell *parent);				// 0x0052DAC4
	void set(PathfindCell *parent, Waypoint *waypoint);		// the parent cell and the waypoint link that led here
	void SetOpen(Bool open);								// the info block's open bit
	void RemoveFromClosedList();							// leaves the closed list and clears the info block's closed bit
	Int CalcCostToHierGoal(PathfindCell *goal);
	Int CalcCostSoFar(const PathfindCell *parent);
	void PutOnClosedList(PathfindCellInfo **list);			// (the map spells the list as a placeholder class)
	static Int ReleaseClosedList(PathfindCellInfo *head);	// 0x0052DE9B

	UnsignedInt getType() const { return m_type; }
	UnsignedInt getLayer() const { return m_layer; }
	UnsignedInt getConnectLayer() const { return m_unkBits10; }
	ObjectID getObstacleID() const { return m_info ? m_info->m_obstacleID : INVALID_ID; }
	void setZone(UnsignedShort zone) { m_unk0x08 = zone; }
	Bool IsObstaclePresent(ObjectID objID) const;			// 0x002E6C23 (Zero Hour's isObstaclePresent)
	Bool getPinched() const { return m_pinched; }
	void setPinched(Bool pinched);							// 0x0052E0FC
	// The search state in the info block (Zero Hour's getOpen, getClosed and getParentCell; retail keeps
	// out-of-line copies of all three).
	Bool getOpen() const { return m_info ? m_info->m_open : false; }
	Bool getClosed() const { return m_info ? m_info->m_closed : false; }
	PathfindCell *getParentCell() const { return m_info ? m_info->m_pathParent ? m_info->m_pathParent->m_cell : NULL : NULL; }
	PathfindCell();											// 0x0052DFF2
	void rva0052DED3();										// 0x0052DED3, resets the cell then ReleaseInfo
	void ReleaseInfo();										// 0x0052DE5B
	void DoXfer(Xfer *xfer);								// 0x0052D84C

	PathfindCellInfo *m_info;						// +0x00
	Waypoint *m_waypoint;							// +0x04 the waypoint on this cell (CheckChangeLayers follows its links)
	UnsignedShort m_unk0x08;						// +0x08
	UnsignedShort m_unk0x0A;						// +0x0A
	UnsignedInt m_type : 4;							// +0x0C bits 0..3
	UnsignedInt m_layer : 6;						// +0x0C bits 4..9, the cell's PathfindLayerEnum: 0x0052DED3 resets it to 1 (ground), 0x002E8251 compares (word & 0x3F0) with 0x10, 0x002E7ED6 and 0x002ED01E read (word >> 4) & 0x3F
	UnsignedInt m_unkBits10 : 6;					// +0x0C bits 10..15 (0x0052DED3 clears them with the layer in one dword op)
	UnsignedInt m_pinched : 1;						// +0x0C bit 16
	UnsignedInt m_unkBit17 : 1;						// +0x0C bit 17 (the classifier's setter; movement checks with check +0x04 refuse it)
	UnsignedInt m_unkBit18 : 1;						// +0x0C bit 18 (movement checks with check +0x05 refuse it; GetCellType reports it)
	UnsignedInt m_unkBits19 : 2;					// +0x0C bits 19..20 (movement checks refuse a value above check +0x08)
	UnsignedInt m_unkBit21 : 1;						// +0x0C bit 21
	UnsignedInt m_unkBit22 : 1;						// +0x0C bit 22 (movement checks with check +0x0C refuse obstacle cells without it)
	UnsignedInt m_flag23 : 1;						// +0x0C bit 23 (setFlag23 0x0052E0CE)
	UnsignedInt m_unkBits24 : 8;					// +0x0C bits 24..31

	// BFME 2's flag setters, out of line in pathfinder_classify.cpp in this order; each returns false when the
	// bits already hold the value. Declaration order matters here: VC7.1 orders the calls of an ORed chain by a
	// key built from each callee's declaration position and its constant argument, and the bridge classifier
	// (rva0052E914) only reproduces retail's call order with these setters declared after everything above (and
	// with the two layer setters declared just after SetType_Dirty). Removing a declaration between the two
	// groups breaks that function's match.
	Bool rva0052E001(Bool set);								// bit 17
	Bool rva0052E0A1(Int value);							// bits 19..20
	Bool setFlag23(Bool set);								// 0x0052E0CE (provisional name): bit 23
	// The other bit setters (bits 18, 21 and 22), declared after the group above so its call order holds.
	Bool setFlag18(Bool set);
	void setFlag21(Bool set);
	Bool setFlag22(Bool set);
	// The wall classifier's cell type 8 (after CELL_WATER_7). Declared here rather than in CellType: a declaration
	// added between the two setter groups changes the bridge classifier's call order (see above).
	enum { CELL_WALL_EDGE = 0x08 };

	// Readers of the flag bits (inline: the movement test shifts each flag down and tests bit 0, the
	// shape of a Bool returned from a one-bit field). Declared after the setters above, which must stay last
	// among the out-of-line members.
	Bool getUnkBit17() const { return m_unkBit17; }
	Bool getUnkBit18() const { return m_unkBit18; }
	UnsignedInt getUnkBits19() const { return m_unkBits19; }
	Bool getUnkBit21() const { return m_unkBit21; }
	Bool getUnkBit22() const { return m_unkBit22; }
	Bool getFlag23() const { return m_flag23; }
	UnsignedShort getZone() const { return m_unk0x08; }	// (Zero Hour's getZone) the zone setZone stores

	// Whether units have their goal in the cell (the info block's first object list) or are present in it (the
	// fourth). Inline: the movement test expands both (as a Bool it tests); retail keeps their copies just before
	// the pathfinder unit.
	Bool hasGoalUnits() const { return m_info ? m_info->m_objectLists[0] != NULL : false; }
	Bool hasPresentUnits() const { return m_info ? m_info->m_objectLists[3] != NULL : false; }
	// The info block's flag bits 1 and 2 (inline; retail keeps the out-of-line copies).
	Bool getInfoFlag1() const { return m_info ? m_info->m_flag1 : 0; }
	Int getInfoFlag2() { return m_info ? m_info->m_flag2 : 0; }
	// (map placeholder name) whether a unit in the cell's fourth object list, other than the given one, is also on its first list.
	Bool rva0052DB11(Int ignore);

	// Zero Hour's info accessors (inline).
	Int getXIndex() const { return m_info->m_pos.x; }
	Int getYIndex() const { return m_info->m_pos.y; }
	UnsignedInt getCostSoFar() const { return m_info->m_costSoFar; }
	void setCostSoFar(UnsignedShort cost) { m_info->m_costSoFar = cost; }
	Int getTotalCost() const { return m_info->m_totalCost; }	// an Int: CheckPathCost returns it widened at once
	void setTotalCost(UnsignedShort cost) { m_info->m_totalCost = cost; }
	Waypoint *getWaypoint() const { return m_waypoint; }
	// Zero Hour's allocateInfo: a cell without an info takes one from the free list, filling the list first when it
	// is empty; a cell that has one forgets the waypoint link of the last search. Retail expands it at every call
	// while the small inlines next to it (getOpen, getClosed) stay calls, which only forced inlining reproduces.
	// evidence: uncalled copy 0x002E8B9B; expanded at 44 sites in the pathfinder unit's 18 search rows, in PathfinderPosGoalManager 0x004DD9E3 and in pathfinder_cell 0x0052DEEF
	__forceinline void allocateInfo(const ICoord2D &pos)
	{
		if (!m_info)
		{
			if (PathfindCellInfo::s_freeList == NULL)
				PathfindCellInfo::allocateCellInfos();
			m_info = PathfindCellInfo::getACellInfo(&PathfindCellInfo::s_freeList, this, pos);
		}
		else
		{
			m_info->m_waypoint = NULL;
		}
	}
};

typedef char PathfindCellSize[(sizeof(PathfindCell) == 0x10) ? 1 : -1];

#endif
