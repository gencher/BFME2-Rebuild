// ResourceEntryCollector.h: the collector of terrain-resource feedback entries (positions with a
// radius and a colour) the build placement feedback draws.
//
// Target facts: one instance lives in InGameUI.cpp's .bss (with a dynamic initializer
// and terminator); InGameUI's constructor, placeBuildAvailable and
// handleBuildPlacements empty it through clear, which empties the entry list
// at +4. Its vtable's slot 0 adds an entry for an object by id; addEntry is
// out of line. The layout past the list is not recovered.
#pragma once
#ifndef BFME2_RESOURCEENTRYCOLLECTOR_H
#define BFME2_RESOURCEENTRYCOLLECTOR_H

#include "Common/GameType.h"

class Coord3D;

class ResourceEntryCollector
{
public:
	virtual void addObjectEntry(ObjectID id, Real radius, Bool show);
	void addEntry(const Coord3D *pos, Real radius, Int color);
	void clear();
};

extern ResourceEntryCollector TheResourceEntryCollector;

#endif
