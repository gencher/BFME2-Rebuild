// PlayerAITypeSet.h: the set of player AI types the engine registers at start-up.
// Target facts (retail game.dat): the constructor 0x0022E156 runs SubsystemInterface's constructor, stores vftable
// 0x007E77B0 and builds an STLport vector header at +0xC (the engine allocates 0x18 bytes for it); the deleting
// destructor 0x0022E1A0 and the destructor 0x0022E1BC are out of line.
#pragma once
#ifndef BFME2_COMMON_PLAYERAITYPESET_H
#define BFME2_COMMON_PLAYERAITYPESET_H

#include <vector>
#include "Common/SubsystemInterface.h"

class PlayerAIType;

class PlayerAITypeSet : public SubsystemInterface
{
public:
	PlayerAITypeSet();					// 0x0022E156
	virtual ~PlayerAITypeSet();			// 0x0022E1BC

	virtual void init() {}
	virtual void reset() {}
	virtual void update() {}

protected:
	std::vector<PlayerAIType *> m_types;	// +0x0C
};

extern PlayerAITypeSet *ThePlayerAITypeSet;

#endif
