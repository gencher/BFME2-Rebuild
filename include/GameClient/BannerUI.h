// BannerUI.h: the in-game banner subsystem (TheBannerUI).
//
// Its vftable has SubsystemInterface's shape: slot 2 is SubsystemInterface's
// loadIniFilesFromLegend and slots 3-8 and 11 are its inline bodies; init (slot 1),
// reset (slot 9) and update (slot 10) are its own. InGameUI::update calls update
// through TheBannerUI. The layout is not recovered.
#pragma once
#ifndef BFME2_BANNERUI_H
#define BFME2_BANNERUI_H

#include "Common/SubsystemInterface.h"

class BannerUI : public SubsystemInterface
{
public:
	virtual void init();
	virtual void reset();
	virtual void update();
};

extern BannerUI *TheBannerUI;

#endif
