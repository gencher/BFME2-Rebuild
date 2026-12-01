// StancesStore.h: the stance definitions (TheStancesStore).
#pragma once
#ifndef BFME2_STANCESSTORE_H
#define BFME2_STANCESSTORE_H

#include "Common/GameType.h"
#include "Common/SubsystemInterface.h"


class StancesStore : public SubsystemInterface
{
public:
	StancesStore();
	virtual ~StancesStore();

	virtual void init();
	virtual void reset();
	virtual void update();

private:
	UnsignedByte m_unk0x0C[0x18 - 0x0C];	// not recovered yet
};

extern StancesStore *TheStancesStore;

#endif
