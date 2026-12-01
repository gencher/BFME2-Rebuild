// LivingWorldRegionDistances.h: the War of the Ring AI's table of shortest-path distances between regions.
//
// The table maps a region id to that region's distances (the AI's region-distance builder fills it once, for the
// regions it may use, from the region graph's shortest paths). LivingWorldLogic empties it whenever a game is
// loaded (loadPostProcess 0x002BC5D3, xfer 0x002BC653) so the builder runs again.
// A record holds two trees (0x18 bytes; its destructor 0x002B82D5 destroys +0x0C, then +0x00). Their element types
// follow the builder's inserts (0x005020CC); retail emits two different tree instantiations for them (erase bodies
// 0x002B44DC and 0x002B4509), so one key or comparison type is still unrecovered.
#pragma once
#ifndef BFME2_LIVINGWORLDREGIONDISTANCES_H
#define BFME2_LIVINGWORLDREGIONDISTANCES_H

#include <map>
#include "Common/GameType.h"

struct LivingWorldRegionDistances
{
	_STL::multimap<Int, Int> m_regionsByDistance;	// +0x00: distance -> region id
	_STL::map<Int, Int> m_distanceByRegion;		// +0x0C: region id -> distance
};

typedef _STL::map<Int, LivingWorldRegionDistances> LivingWorldRegionDistanceTable;

extern LivingWorldRegionDistanceTable TheLivingWorldRegionDistances;

// Fills the table when it is empty (0x005020CC).
void buildLivingWorldRegionDistances();

#endif
