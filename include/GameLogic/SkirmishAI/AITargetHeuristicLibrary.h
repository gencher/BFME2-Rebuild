// AITargetHeuristicLibrary.h: the AI target heuristics (TheAITargetHeuristicLibrary).
#pragma once
#ifndef BFME2_AITARGETHEURISTICLIBRARY_H
#define BFME2_AITARGETHEURISTICLIBRARY_H

#include "Common/GameType.h"
#include "Common/SubsystemInterface.h"


class AITargetHeuristicLibrary : public SubsystemInterface
{
public:
	AITargetHeuristicLibrary();
	virtual ~AITargetHeuristicLibrary();

	virtual void init();
	virtual void reset();
	virtual void update();

private:
	UnsignedByte m_unk0x0C[0x18 - 0x0C];	// not recovered yet
};

extern AITargetHeuristicLibrary *TheAITargetHeuristicLibrary;

#endif
