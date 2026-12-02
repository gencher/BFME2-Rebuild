// MissionObjectiveTracker.h: the mission objectives of the running game (TheMissionObjectiveTracker).
#pragma once
#ifndef BFME2_MISSIONOBJECTIVETRACKER_H
#define BFME2_MISSIONOBJECTIVETRACKER_H

#include "Common/GameType.h"
#include "Common/SubsystemInterface.h"


class MissionObjectiveTracker : public SubsystemInterface
{
public:
	MissionObjectiveTracker();
	virtual ~MissionObjectiveTracker();

	virtual void init();
	virtual void reset();
	virtual void update();

private:
	UnsignedByte m_unk0x0C[0x14 - 0x0C];	// not recovered yet
};

extern MissionObjectiveTracker *TheMissionObjectiveTracker;

#endif
