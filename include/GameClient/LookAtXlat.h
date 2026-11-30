// LookAtXlat.h: the camera look-at message translator (Zero Hour's LookAtTranslator, which the ledger spells BfmeOwnVVD).
// Target facts: the table adds the deleting destructor as slot 1 and the right-button scroll anchor getter as slot 2
// behind translateGameMessage; the constructor builds the eight saved view locations in place and publishes the
// object through TheLookAtTranslator. SIZE 0x158.
#pragma once
#ifndef BFME2_LOOKATXLAT_H
#define BFME2_LOOKATXLAT_H

#include "Common/GameMessageTranslator.h"
#include "Common/ICoord2D.h"
#include "GameClient/View.h"

class LookAtTranslator : public GameMessageTranslator
{
public:
	LookAtTranslator();
	virtual GameMessageDisposition translateGameMessage(const GameMessage *message);	// slot 0
	virtual ~LookAtTranslator();														// slot 1
	virtual const ICoord2D *getRMBScrollAnchor();										// slot 2

private:
	enum { MAX_VIEW_LOCS = 8 };
	ICoord2D m_anchor;						// +0x04
	ICoord2D m_originalAnchor;				// +0x0C
	ICoord2D m_currentPos;					// +0x14
	bool m_isScrolling;						// +0x1C
	ICoord2D m_unk0x20;						// +0x20
	ICoord2D m_unk0x28;						// +0x28
	ICoord2D m_unk0x30;						// +0x30
	bool m_unk0x38;							// +0x38
	bool m_unk0x39;							// +0x39
	bool m_unk0x3A;							// +0x3A
	bool m_unk0x3B;							// +0x3B
	bool m_unk0x3C;							// +0x3C
	int m_unk0x40;							// +0x40
	int m_unk0x44;							// +0x44
	ViewLocation m_viewLocation[MAX_VIEW_LOCS];	// +0x48
	int m_unk0x148;							// +0x148
	int m_unk0x14C;							// +0x14C
	int m_unk0x150;							// +0x150
	bool m_unk0x154;						// +0x154
	bool m_unk0x155;						// +0x155
	bool m_unk0x156;						// +0x156
	bool m_unk0x157;						// +0x157
};
// SIZE 0x158
typedef char LookAtTranslatorSize[(sizeof(LookAtTranslator) == 0x158) ? 1 : -1];

extern LookAtTranslator *TheLookAtTranslator;	// retail 0x00E03214

#endif
