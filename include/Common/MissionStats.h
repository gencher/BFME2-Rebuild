// MissionStats.h: a player's per-mission battle tallies (Player +0x1CC). SIZE 0xAC.
// Player's constructor calls the out-of-line constructor, which leaves the counters untouched; Player's
// destructor resets the table inline like Energy and Money (the Snapshot destructor body).
#pragma once
#ifndef BFME2_MISSIONSTATS_H
#define BFME2_MISSIONSTATS_H

#include "Common/GameType.h"
#include "Common/Snapshot.h"

class Xfer;

class MissionStats : public Snapshot
{
public:
	MissionStats();
protected:
	virtual void loadPostProcess();
	virtual const char *GetSnapshotName() const;
	virtual void xfer(Xfer *xfer);
public:
	Int m_unk0x4[0x2A];				// +0x4 per-category kill and loss tallies
};
typedef char MissionStats_size[(sizeof(MissionStats) == 0xAC) ? 1 : -1];

#endif
