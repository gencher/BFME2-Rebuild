// LightPointSystem.h: the light point levels (TheLightPointSystem).
// The subsystem's class name is not evidenced. The name LightPointSystem belongs to the per-player account
// (Common/LightPointSystem.h, whose GetSnapshotName returns "LightPointSystem"), so the subsystem takes a
// store name, as TheExperienceLevelSystem holds an ExperienceLevelStore.
#pragma once
#ifndef BFME2_GAMELOGIC_LIGHTPOINTSYSTEM_H
#define BFME2_GAMELOGIC_LIGHTPOINTSYSTEM_H

#include "Common/GameType.h"
#include "Common/SubsystemInterface.h"


class LightPointLevelStore : public SubsystemInterface
{
public:
	LightPointLevelStore();
	virtual ~LightPointLevelStore();

	virtual void init();
	virtual void reset();
	virtual void update();

private:
	UnsignedByte m_unk0x0C[0x18 - 0x0C];	// not recovered yet
};

extern LightPointLevelStore *TheLightPointSystem;

#endif
