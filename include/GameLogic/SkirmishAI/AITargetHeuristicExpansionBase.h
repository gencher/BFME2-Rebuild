#pragma once

#include "Common/AsciiString.h"
#include "Draft/Rva005CB22A.h"

class Waypoint;

// Scores expansion sites for the skirmish AI. The constructor passes kind 3 to its base and
// installs the three-slot table: deleting destructor, findBestTarget and clear.
class AITargetHeuristicExpansionBase : public Rva005CB22A
{
public:
	AITargetHeuristicExpansionBase();
	virtual ~AITargetHeuristicExpansionBase();
	virtual void findBestTarget(AITarget *target, Player *player, int flags);
	virtual void clear();

	Bool wantsToExpand(Player *player);

	Int m_unk0x08;
};

// Walks the terrain logic's waypoint list for the waypoint with the given name.
Waypoint *getWaypointByName(AsciiString name);
