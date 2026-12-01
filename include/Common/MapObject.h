// MapObject.h: the objects a loaded map places in the world, kept in one singly linked list.
// Target facts: TerrainLogic::loadMap walks the list from the head and follows the link at
// +0x04; an entry is a waypoint when bit 2 of the flags at +0x44 is set.
#pragma once
#ifndef BFME2_COMMON_MAPOBJECT_H
#define BFME2_COMMON_MAPOBJECT_H

#include "Common/GameType.h"
#include "Common/Dict.h"

class MapObject
{
public:
	enum Flag
	{
		FLAG_IS_WAYPOINT = 0x00000004
	};

	MapObject *getNext() { return m_nextMapObject; }
	Bool isWaypoint() { return (m_flags & FLAG_IS_WAYPOINT) != 0; }
	static MapObject *getFirstMapObject() { return *TheMapObjectListPtr; }

	static Dict TheWorldDict;				// the world properties of the loaded map
	static MapObject **TheMapObjectListPtr;	// the singleton that owns the head of the list

private:
	unsigned char m_unk0x00[0x04];			// +0x00 (the class's table)
	MapObject *m_nextMapObject;				// +0x04
	unsigned char m_unk0x08[0x3C];			// +0x08
	UnsignedInt m_flags;					// +0x44
};

#endif
