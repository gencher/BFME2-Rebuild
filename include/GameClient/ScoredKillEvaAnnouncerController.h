// ScoredKillEvaAnnouncerController.h: the Eva announcements for scored kills (TheScoredKillEvaAnnouncerController).
#pragma once
#ifndef BFME2_SCOREDKILLEVAANNOUNCERCONTROLLER_H
#define BFME2_SCOREDKILLEVAANNOUNCERCONTROLLER_H

#include "Common/GameType.h"
#include "Common/SubsystemInterface.h"


class ScoredKillEvaAnnouncerController : public SubsystemInterface
{
public:
	ScoredKillEvaAnnouncerController();
	virtual ~ScoredKillEvaAnnouncerController();

	virtual void init();
	virtual void reset();
	virtual void update();

private:
	UnsignedByte m_unk0x0C[0x1C - 0x0C];	// not recovered yet
};

extern ScoredKillEvaAnnouncerController *TheScoredKillEvaAnnouncerController;

#endif
