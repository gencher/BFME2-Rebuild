// MapObject.h: the objects a loaded map places in the world, kept in one singly linked list.
// Target facts: TerrainLogic::loadMap walks the list from the head and follows the link at
// +0x04; an entry is a waypoint when bit 2 of the flags at +0x44 is set.
#pragma once
#ifndef BFME2_COMMON_MAPOBJECT_H
#define BFME2_COMMON_MAPOBJECT_H

#include "Common/GameType.h"
#include "Common/Dict.h"
#include "Common/AsciiString.h"
#include "Common/Coord3D.h"

class ThingTemplate;
class DataChunkOutput;
class MapObject;

// The writer's filter: decides per map object whether it is saved.
class MapObjectWriterFilter
{
public:
	virtual ~MapObjectWriterFilter();
	virtual Bool shouldWrite(MapObject *object) = 0;	// slot 1
};

class MapObject
{
public:
	enum Flag
	{
		FLAG_IS_WAYPOINT = 0x00000004,
		FLAG_BRIDGE_POINT1 = 0x00000010,
		FLAG_BRIDGE_POINT2 = 0x00000020
	};

	MapObject *getNext() { return m_nextMapObject; }
	Bool getFlag(Int flag) const { return (m_objectFlags & flag) != 0; }
	const Coord3D *getLocation();
	const AsciiString &getName() const { return m_objectName; }
	Dict *getProperties() { return &m_properties; }
	Bool isWaypoint() { return (m_flags & FLAG_IS_WAYPOINT) != 0; }
	static MapObject *getFirstMapObject() { return *TheMapObjectListPtr; }
	void setLocation(const Coord3D *location);		// stores the position, then runs the follow-up below
	void bfmeAfterEOC();							// (the map has no better name)

	friend void bfmeWriteObjectsDataChunk(MapObject *objects, DataChunkOutput *output, MapObjectWriterFilter *filter);

	static Dict TheWorldDict;				// the world properties of the loaded map
	static MapObject **TheMapObjectListPtr;	// the singleton that owns the head of the list

private:
	unsigned char m_unk0x00[0x04];			// +0x00 (the class's table)
	MapObject *m_nextMapObject;				// +0x04
	Coord3D m_location;						// +0x08
	AsciiString m_objectName;				// +0x14
	ThingTemplate *m_thingTemplate;			// +0x18
	Real m_angle;							// +0x1C
	Int m_objectFlags;						// +0x20 (the flags the map file stores)
	Dict m_properties;						// +0x24
	unsigned char m_unk0x28[0x1C];			// +0x28
	UnsignedInt m_flags;					// +0x44
};


void bfmeWriteObjectsDataChunk(MapObject *objects, DataChunkOutput *output, MapObjectWriterFilter *filter);

#endif
