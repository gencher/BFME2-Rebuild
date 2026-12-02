// ScoredKillEvaAnnouncerController.h: the Eva announcements for scored kills (TheScoredKillEvaAnnouncerController).
// GameClient::xfer saves it after Eva through its Snapshot base at +0xC (a null-safe conversion), so it is a
// SubsystemInterface at +0 and a Snapshot at +0xC, like Eva.
#pragma once
#ifndef BFME2_SCOREDKILLEVAANNOUNCERCONTROLLER_H
#define BFME2_SCOREDKILLEVAANNOUNCERCONTROLLER_H

#include "Common/GameType.h"
#include "Common/SubsystemInterface.h"
#include "Common/Snapshot.h"

class Xfer;

class ScoredKillEvaAnnouncerController : public SubsystemInterface, public Snapshot
{
public:
	ScoredKillEvaAnnouncerController();
	virtual ~ScoredKillEvaAnnouncerController();

	virtual void init();
	virtual void reset();
	virtual void update();

protected:
	virtual void loadPostProcess();
	virtual const char *GetSnapshotName() const;
	virtual void xfer(Xfer *xfer);

private:
	UnsignedByte m_unk0x10[0x1C - 0x10];	// not recovered yet
};

extern ScoredKillEvaAnnouncerController *TheScoredKillEvaAnnouncerController;

#endif
