// PathfindZoneManager.h: the pathfinder's zone bookkeeping (Pathfinder +0x460; unit
// Pathfinder/pathfinder_zonemanager.cpp).
// Target facts (retail game.dat):
// - Ctor 0x00532361: a member at +0 sized by 0x5DC0, 0xFA1 dwords zeroed from
//   +0x1770C, an array of 0x14 elements of 0x38 bytes at +0x1B594 (ctor 0x00531FBE,
//   dtor 0x00531FCF), members at +0x1B9F4, two BooleanBitmapSets at +0x1BA08 and
//   +0x1BA1C, then +0x1BA30 = false, +0x1BA31 = true, zero +0x1BA34/+0x1BA38 and the
//   ICoord2D +0x1BA3C. SIZE 0x1BA54 (embedded in Pathfinder at +0x460; the region at +0x1BA44 is its last member).
// - The zone blocks: +0x1BA38 is an array of column pointers, each column an array of
//   0x44-byte blocks; +0x1BA3C/+0x1BA40 are the block counts in x and y. A block covers
//   16x16 cells (IsPassable 0x00531512 and MarkDirty 0x00531431 divide by 16).
//   Block +0x34 is the passable byte IsPassable returns; +0x35 the block's dirty byte.
// - +0x1BA30: set by both MarkDirty forms and 0x00531481 (the manager is dirty).
// - +0x0C: one packed CellType per zone (CouldBeInEquivSet and InEquivSet index it by zone).
// The other members before +0x1BA30 are not recovered yet.
#pragma once
#ifndef BFME2_PATHFINDZONEMANAGER_H
#define BFME2_PATHFINDZONEMANAGER_H

#include <stddef.h>
#include <new>
#include "Common/GameType.h"
#include "Common/ICoord2D.h"
#include "Common/IRegion2D.h"
#include "Common/BooleanBitmapSet.h"

class Xfer;
class PathfindCell;
class PathfindLayer;
struct PathfindMoveCheck;

// One 16x16-cell zone block (0x44 bytes: IsPassable steps y by 0x44; the map's
// placeholder class Rva00531132). +0 counts the portal IDs held from +4 (at most 12:
// setPortal 0x00531132 stops adding at 12). Method names are provisional.
class ZoneBlock
{
public:
	enum { MAX_PORTALS = 12 };

	void setPortal(Bool add, Int portalID);					// 0x00531132
	Int getPortal(Int index);								// 0x0053117F

	Int m_numPortals;							// +0x00
	Int m_portals[MAX_PORTALS];					// +0x04
	UnsignedByte m_passable;					// +0x34, IsPassable's answer (an unsigned char: IsPassable and setPassable pass it through)
	Bool m_dirty;								// +0x35, set by MarkDirty
	UnsignedByte m_unk0x36[0x0E];				// +0x36
};

typedef char ZoneBlockSize[(sizeof(ZoneBlock) == 0x44) ? 1 : -1];

// What a locomotor asks of the zone grid (GetCollapseIndex reads the surface mask at +0 and
// the flag byte at +0x0C; the words between are not recovered).
struct PathfindZoneParams
{
	Int m_acceptableSurfaces;					// +0x00, bit mask of passable surface kinds
	UnsignedInt m_unk0x04;						// +0x04
	UnsignedInt m_unk0x08;						// +0x08
	Bool m_0C;									// +0x0C
};

// The pool of zone ids at the start of the manager: capacity and the free-chain heads/ends
// (four words) and the chain table the ids link through. The manager derives from it.
class PathfindZoneIdPool
{
public:
	PathfindZoneIdPool(UnsignedShort capacity) { init(capacity); }
	~PathfindZoneIdPool() { delete [] m_table; }

	PathfindZoneIdPool &init(UnsignedShort capacity);	// 0x00531D08

	UnsignedShort m_capacity;					// +0x00
	UnsignedShort m_first;						// +0x02
	UnsignedShort m_second;						// +0x04
	UnsignedShort m_end;						// +0x06
	UnsignedShort *m_table;						// +0x08
};

// A union-find set over the zone ids (0x14 bytes): the parent, rank, next and last arrays of one
// equivalence relation.
class ZoneUnionFind
{
public:
	ZoneUnionFind &init(UnsignedShort capacity);		// 0x00531A44
	void release();										// 0x00531A93: frees the four arrays

	UnsignedShort m_capacity;					// +0x00
	UnsignedShort m_first;						// +0x02
	UnsignedShort *m_parents;					// +0x04
	UnsignedByte *m_ranks;						// +0x08
	UnsignedShort *m_next;						// +0x0C
	UnsignedShort *m_last;						// +0x10
};

// What the manager keeps per equivalence level: a union-find sized for every zone id.
class ZoneEquivalencySet : public ZoneUnionFind
{
public:
	ZoneEquivalencySet() { init(24000); }
	~ZoneEquivalencySet() { release(); }
};

// The zone buckets: one chain head per zone and a count (0x3E88 bytes).
class ZoneBucketTable
{
public:
	ZoneBucketTable() : m_count(0)
	{
		for (Int i = 0; i < 4001; ++i)
			m_heads[i] = 0;
	}
	~ZoneBucketTable() { release(); }

	void release();								// 0x005320C1: clears the table and frees its node list

	UnsignedInt m_heads[4001];
	UnsignedInt m_count;
};

// The bitmap of zones whose equivalence data changed. Retail builds it through an inline forwarding
// constructor (the this-pointer is formed before the argument is pushed, as in ZoneEquivalencySet's),
// unlike the plain BooleanBitmapSet beside it; the derived type is inferred from that code shape only.
class ZoneDirtyBitmap : public BooleanBitmapSet
{
public:
	ZoneDirtyBitmap(Int numBits) : BooleanBitmapSet(numBits) {}
};

class PathfindZoneManager : public PathfindZoneIdPool
{
public:
	// One zone cell, packed in a dword (the DoXfer at 0x00531978 writes the fields in this order).
	struct CellType
	{
		UnsignedInt type : 3;
		UnsignedInt id : 6;
		UnsignedInt secondary : 6;
		UnsignedInt m_unk15 : 1;
		UnsignedInt m_unk16 : 1;
		UnsignedInt m_unk17 : 2;
		UnsignedInt bridge : 1;
		UnsignedInt m_unk20 : 12;
	};

	enum { MAX_ZONES = 24000 };

	PathfindZoneManager();	// 0x00532361
	~PathfindZoneManager();	// out of line: Pathfinder's dtor calls it
	void reset();			// (Zero Hour name) Pathfinder::reset calls it after the layers' resets
	void DoXfer(Xfer *xfer);	// Pathfinder::xfer's CRC pass ends with it
	void Update(PathfindCell **map, PathfindLayer *layers, const IRegion2D &extent);	// recalculates the zones when dirty

	static Int GetCollapseIndex(const PathfindZoneParams &par);	// 0x0053123A
	Bool CouldBeInEquivSet(UnsignedInt equivalent, UnsignedInt zone);	// 0x00531757
	Bool InEquivSet(UnsignedInt equivalent, UnsignedInt first, UnsignedInt second);	// 0x005317D7

	enum { ZONE_BLOCK_SIZE = 16 };	// cells per block side

	UnsignedByte IsPassable(Int cellX, Int cellY);			// 0x00531512
	void MarkDirty(IRegion2D *cells);
	void MarkDirty(Int cellX, Int cellY);					// 0x00531431
	void clearPassableFlags();								// 0x005312BE (provisional name): every block's passable byte = false
	void markAllDirty();									// 0x00531481 (provisional name): the manager and every block dirty
	void markZonesDirty();									// 0x0052E112 (donor name)
	void setAllPassable();									// 0x00531300 (provisional name): every block's passable byte = true
	void setPassable(Int cellX, Int cellY, UnsignedByte passable);	// 0x005314C6 (provisional name)
	void setPortal(Int cellX, Int cellY, Bool add, Int portalID);	// 0x0053155E (provisional name): the block's setPortal
	Bool hasPortals(Int cellX, Int cellY);					// 0x005315C8 (provisional name): the block holds a portal
	Int GetPortal(Int cellX, Int cellY, Int index);			// 0x0053161A
	UnsignedShort rva00532041(Int profile, Int cellX, Int cellY, PathfindCell **map);	// (map placeholder name) the effective zone of the cell for the profile
	Bool rva005318DB(Int profile, PathfindCell *from, PathfindCell *to);	// (map placeholder name) whether the profile can step between the two cells' zones
	UnsignedShort rva0053241F(const PathfindMoveCheck *check, UnsignedShort zone);	// (map placeholder name) the zone that stands for zone under the movement test (FindGroundPath compares two)

	CellType m_cells[MAX_ZONES];				// +0x0C, one packed cell per zone
	ZoneBucketTable m_zoneBuckets;				// +0x1770C
	ZoneEquivalencySet m_equivalencySets[8][7];	// +0x1B594
	ZoneEquivalencySet m_extraEquivalencySet;	// +0x1B9F4
	ZoneDirtyBitmap m_dirtyZones;				// +0x1BA08
	BooleanBitmapSet m_pendingZones;			// +0x1BA1C
	Bool m_dirty;								// +0x1BA30
	Bool m_needToCalculateZones;				// +0x1BA31, true after construction; markZonesDirty 0x0052E112 sets it (donor name)
	UnsignedInt m_unk0x1BA34;					// +0x1BA34
	ZoneBlock **m_zoneBlocks;					// +0x1BA38, columns
	ICoord2D m_zoneBlockExtent;					// +0x1BA3C, block counts
	IRegion2D m_globalBounds;					// +0x1BA44, the cell bounds the blocks cover: the block allocation copies its
												// argument here before sizing the blocks from it (Zero Hour's
												// allocateBlocks(globalBounds)); the reset zeroes it, DoXfer transfers it and
												// the zone updates clip to it
};
// SIZE 0x1BA54: Pathfinder +0x460 holds the manager and its first own member follows at +0x1BEB4.
typedef char PathfindZoneManagerSize[(sizeof(PathfindZoneManager) == 0x1BA54) ? 1 : -1];

typedef char PathfindZoneManager_size_CellType[(sizeof(PathfindZoneManager::CellType) == 4) ? 1 : -1];
typedef char PathfindZoneManager_off_m_cells[(offsetof(PathfindZoneManager, m_cells) == 0x0C) ? 1 : -1];
typedef char PathfindZoneManager_off_m_zoneBuckets[(offsetof(PathfindZoneManager, m_zoneBuckets) == 0x1770C) ? 1 : -1];
typedef char PathfindZoneManager_off_m_dirtyZones[(offsetof(PathfindZoneManager, m_dirtyZones) == 0x1BA08) ? 1 : -1];
typedef char PathfindZoneManager_off_m_dirty[(offsetof(PathfindZoneManager, m_dirty) == 0x1BA30) ? 1 : -1];
typedef char PathfindZoneManager_off_m_zoneBlockExtent[(offsetof(PathfindZoneManager, m_zoneBlockExtent) == 0x1BA3C) ? 1 : -1];

#endif
