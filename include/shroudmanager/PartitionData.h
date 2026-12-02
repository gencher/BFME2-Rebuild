#pragma once

#include "Common/GameType.h"
#include "Common/PlayerList.h"

class CellAndObjectIntersection;
class PartitionDirtyListOwner;
class ShroudGhostClient;
class ShroudObjectClient;

// The shroud status of a whole object or prop (Zero Hour's GameCommon.h list).
enum ObjectShroudStatus
{
	OBJECTSHROUD_INVALID,
	OBJECTSHROUD_CLEAR,
	OBJECTSHROUD_PARTIAL_CLEAR,
	OBJECTSHROUD_FOGGED,
	OBJECTSHROUD_SHROUDED,
	OBJECTSHROUD_INVALID_BUT_PREVIOUS_VALID
};

// The shroud manager's per-object state, called ShroudManager::Data in WorldBuilder.

class PartitionData
{
public:
	void makeDirty();
	void UpdateCellsTouched();
	void friend_updateCellsTouched();
	Char EverSeenByPlayer(Int playerIndex);
	ObjectShroudStatus getShroudedStatus(Int playerIndex);

private:
	friend class PartitionDirtyListOwner;

	PartitionDirtyListOwner *m_owner;
	ShroudObjectClient *m_object;
	ShroudGhostClient *m_ghost;
	PartitionData **m_prevLink;
	PartitionData *m_next;
	PartitionData **m_prevDirtyLink;
	PartitionData *m_nextDirty;
	CellAndObjectIntersection *m_coiArray;
	Int m_coiInUseCount;
	ObjectShroudStatus m_shroudedness[MAX_PLAYER_COUNT];
	ObjectShroudStatus m_shroudednessPrevious[MAX_PLAYER_COUNT];
	Char m_everSeen[MAX_PLAYER_COUNT];
	Byte m_revealState[0x40];
	Bool m_cellsDirty;
};

typedef char PartitionDataSize[(sizeof(PartitionData) == 0x11c) ? 1 : -1];

class PartitionDirtyListOwner
{
public:
	void prependDirtyModule(PartitionData *node);

private:
	Byte m_prefix[0x34];
	PartitionData *m_dirtyHead;
};
