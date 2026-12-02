// LightPointSystem.h: a player's light point account (Player +0x318). SIZE 0x14; Snapshot is its only base.
// Its table holds the deleting destructor, the shared empty loadPostProcess, GetSnapshotName (the literal
// "LightPointSystem") and xfer. The constructor zeroes +0x4 and builds the vector at +0x8; Player's
// constructor calls it and unwinds through the protected destructor. Player::getLightPoints reads +0x4.
#pragma once
#ifndef BFME2_COMMON_LIGHTPOINTSYSTEM_H
#define BFME2_COMMON_LIGHTPOINTSYSTEM_H

#include "Common/GameType.h"
#include "Common/Snapshot.h"
#include "Common/Vector.h"

class Player;
class Xfer;

class LightPointSystem : public Snapshot
{
	friend class Player;
public:
	LightPointSystem() throw();
protected:
	virtual ~LightPointSystem();
	virtual void loadPostProcess() {}
	virtual const char *GetSnapshotName() const;
	virtual void xfer(Xfer *xfer);
public:
	Int m_lightPoints;				// +0x4
	_STL::vector<Int> m_unk0x8;			// +0x8
};
typedef char LightPointSystem_size[(sizeof(LightPointSystem) == 0x14) ? 1 : -1];

#endif
