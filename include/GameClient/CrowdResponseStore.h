// CrowdResponseStore.h: the crowd response templates (TheCrowdResponseStore).
#pragma once
#ifndef BFME2_CROWDRESPONSESTORE_H
#define BFME2_CROWDRESPONSESTORE_H

#include "Common/GameType.h"
#include "Common/SubsystemInterface.h"


class CrowdResponseStore : public SubsystemInterface
{
public:
	CrowdResponseStore();
	virtual ~CrowdResponseStore();

	virtual void init();
	virtual void reset();
	virtual void update();

private:
	UnsignedByte m_unk0x0C[0x24 - 0x0C];	// not recovered yet
};

extern CrowdResponseStore *TheCrowdResponseStore;

#endif
