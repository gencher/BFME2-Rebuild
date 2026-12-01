// LightPointSystem.h: the light point levels (TheLightPointSystem).
#pragma once
#ifndef BFME2_LIGHTPOINTSYSTEM_H
#define BFME2_LIGHTPOINTSYSTEM_H

#include "Common/GameType.h"
#include "Common/SubsystemInterface.h"


class LightPointSystem : public SubsystemInterface
{
public:
	LightPointSystem();
	virtual ~LightPointSystem();

	virtual void init();
	virtual void reset();
	virtual void update();

private:
	UnsignedByte m_unk0x0C[0x18 - 0x0C];	// not recovered yet
};

extern LightPointSystem *TheLightPointSystem;

#endif
