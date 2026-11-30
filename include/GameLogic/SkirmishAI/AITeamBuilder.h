// AITeamBuilder.h: the team half of a player's AI builder (the member at +0x90 of AIBuilder). Only the members the
// recovered methods touch are typed; the rest of the object is a gap.
#pragma once
#ifndef BFME2_AITEAMBUILDER_H
#define BFME2_AITEAMBUILDER_H

#include <stddef.h>
#include <vector>
#include "Common/GameType.h"

class Player;
class Team;
class TeamPrototype;

class AITeamBuilder
{
public:
	int getCurNumUnits(Team *team);		// counts the members that can attack or are heroes
	void registerTeamPrototype(TeamPrototype *prototype);	// remembers a prototype other than the player's default one

private:
	unsigned char m_unk0x00[0x08];
	_STL::vector<TeamPrototype *> m_prototypes;	// +0x08
	Player *m_player;	// +0x14
};

#endif
