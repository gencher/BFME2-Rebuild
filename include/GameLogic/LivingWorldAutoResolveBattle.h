// LivingWorldAutoResolveBattle: the per-side unit lists of a campaign auto-resolve battle.
#pragma once
#ifndef BFME2_LIVINGWORLDAUTORESOLVEBATTLE_H
#define BFME2_LIVINGWORLDAUTORESOLVEBATTLE_H

#include <map>
#include "Common/Array.h"

// Receives one unit id at a time; returning false stops the enumeration.
struct AutoResolveUnitVisitor
{
	virtual bool visit(int unit) = 0;
};

class LivingWorldAutoResolveBattle
{
public:
	void enumerateCurrentUnits(int side, AutoResolveUnitVisitor *visitor);
	void enumerateReinforcementUnits(int side, int round, AutoResolveUnitVisitor *visitor);

private:
	int m_unk0x00[3];
	Array<int> m_currentUnits[2];	// +0x0C, one list per side
	_STL::map<int, Array<int> > m_reinforcements[2];	// +0x24, rounds to unit lists
};

#endif
