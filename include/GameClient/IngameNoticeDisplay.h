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
#include "Common/GameType.h"

class UnicodeString;
class Coord2D;

class IngameNoticeDisplay : public SubsystemInterface
{
public:
	IngameNoticeDisplay();
	virtual ~IngameNoticeDisplay();

	virtual void init();
	virtual void reset();
	virtual void update();

	void Start(const UnicodeString &text, int duration);
	void setPosition(const Coord2D *pos, Real width);	// stores the position at +0x28 and the width at +0x30
	void resetPosition();							// restores both from their defaults

private:
	// InGameUI's constructor allocates 0x34 bytes. The constructor shows an owned
	// polymorphic pointer at +0x0C, a vector at +0x10, two pointers at +0x1C and +0x20,
	// and the position and width setPosition stores; their types are not recovered.
	unsigned char m_unrecovered0C[0x34 - 0x0C];
};
typedef char IngameNoticeDisplaySizeCheck[sizeof(IngameNoticeDisplay) == 0x34 ? 1 : -1];

#endif
