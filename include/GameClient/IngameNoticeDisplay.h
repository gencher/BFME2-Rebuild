// IngameNoticeDisplay.h: the in-game notice display subsystem InGameUI owns (InGameUI's
// constructor creates it; InGameUI::update calls its update every frame).
//
// Its vftable has SubsystemInterface's shape: slot 2 is SubsystemInterface's
// loadIniFilesFromLegend and slots 3-8 and 11 are its inline bodies; init (slot 1),
// reset (slot 9) and update (slot 10) are its own. The layout is not recovered.
#pragma once
#ifndef BFME2_INGAMENOTICEDISPLAY_H
#define BFME2_INGAMENOTICEDISPLAY_H

#include "Common/SubsystemInterface.h"

class IngameNoticeDisplay : public SubsystemInterface
{
public:
	IngameNoticeDisplay();
	virtual ~IngameNoticeDisplay();

	virtual void init();
	virtual void reset();
	virtual void update();
};

#endif
