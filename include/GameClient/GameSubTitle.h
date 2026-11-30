// GameSubTitle.h: a subtitle line that draws itself through display strings (a SubtitleEntry).
// Target facts (retail game.dat): vtable 0x007F63F8 holds the destructor (deleting 0x0025FF73), a
// slot-1 draw at 0x002600DC and a slot-2 setFont at 0x0025FCBA that passes the font on to each
// display string. The display strings sit at +0x24 and their count at +0x30; the object is 0x38 bytes
// (the creation function 0x002604D0 allocates 0x38). The destructor 0x0025FC61 hands every string
// back to TheDisplayStringManager through its slot 15 and clears the pointer, then runs the base.
#pragma once
#ifndef BFME2_GAMESUBTITLE_H
#define BFME2_GAMESUBTITLE_H

#include "Common/GameType.h"
#include "GameClient/SubtitleEntry.h"

class DisplayString;
class GameFont;

class GameSubTitle : public SubtitleEntry
{
public:
	virtual ~GameSubTitle();										// 0x0025FC61
	virtual void slot1(Int, void *, Real, Real, Real, Real);		// 0x002600DC
	virtual void setFont(GameFont *font);							// 0x0025FCBA
	static Int getXFromAlignment(Int alignment, Int textWidth, Int unused, Real low, Real high);	// 0x0025FF8F

	DisplayString *m_displayStrings[3];								// +0x24
	Int m_displayStringCount;										// +0x30
	UnsignedByte m_unk0x34[4];										// +0x34
};
// SIZE 0x38
typedef char GameSubTitle_size[(sizeof(GameSubTitle) == 0x38) ? 1 : -1];
typedef char GameSubTitle_off_m_displayStringCount[(offsetof(GameSubTitle, m_displayStringCount) == 0x30) ? 1 : -1];

#endif
