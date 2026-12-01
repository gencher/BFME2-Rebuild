// AerialPathfinder.h: the pathfinder of flying units (TheAerialPathfinder).
#pragma once
#ifndef BFME2_AERIALPATHFINDER_H
#define BFME2_AERIALPATHFINDER_H

#include "Common/GameType.h"
#include "Common/SubsystemInterface.h"


class AerialPathfinder : public SubsystemInterface
{
public:
	AerialPathfinder();
	virtual ~AerialPathfinder();

	virtual void init();
	virtual void reset();
	virtual void update();

private:
	UnsignedByte m_unk0x0C[0x14 - 0x0C];	// not recovered yet
};

extern AerialPathfinder *TheAerialPathfinder;

#endif
