// BannerUI.h: the in-game banner subsystem (TheBannerUI).
//
// Its vftable has SubsystemInterface's shape: slot 2 is SubsystemInterface's
// loadIniFilesFromLegend and slots 3-8 and 11 are its inline bodies; init (slot 1),
// reset (slot 9) and update (slot 10) are its own. InGameUI::update calls update
// through TheBannerUI. InGameUI::init allocates 0x44 bytes and calls the out-of-line
// constructor (a hash_map at +0x0C, then more members); the layout past the base is not recovered.
#pragma once
#ifndef BFME2_BANNERUI_H
#define BFME2_BANNERUI_H

#include "Common/SubsystemInterface.h"

class BannerUI : public SubsystemInterface
{
public:
	BannerUI();
	virtual void init();
	virtual void reset();
	virtual void update();

private:
	unsigned char m_unrecovered0C[0x44 - 0x0C];
};
typedef char BannerUISizeCheck[sizeof(BannerUI) == 0x44 ? 1 : -1];

extern BannerUI *TheBannerUI;

#endif
