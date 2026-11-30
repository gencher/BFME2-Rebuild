// Portions derived from Command & Conquer Generals and Command & Conquer Generals Zero Hour, (c) Electronic Arts Inc., GPL-3.0-or-later; see LICENSE and NOTICE.
// Credits.h: the scrolling credits subsystem (Zero Hour's GameClient/Credits.h).
//
// Target facts (retail, object O005B72A5):
// - CreditsManager's constructor 0x005B776E builds the SubsystemInterface, both lists (+0x0C, +0x14), then sets
//   the scroll rate and frame step to 1 (+0x18, +0x1C), scroll-down false (+0x20), the three colours to -1
//   (+0x24..+0x2C), the current style to CREDIT_STYLE_NORMAL (+0x30), finished false (+0x34), the frame count 0
//   (+0x38), the blank height 10 (+0x3C) and the display size 0 (+0x40, +0x44).
// - Its virtual table follows SubsystemInterface's: slot 1 init 0x005B7426, slot 2 0x005B736E, slot 9 reset
//   0x005B7437, slot 10 update 0x005B78A4; the other slots keep the base bodies (this build has no getFieldParse
//   override).
// - CreditsLine: update 0x005B78A4 reads the style at +0x00, the two strings at +0x04/+0x08, the display strings at
//   +0x10/+0x14, the position at +0x18, the height at +0x20 and the colour at +0x24.
#pragma once
#ifndef BFME2_CREDITS_H
#define BFME2_CREDITS_H

#include <list>
#include "Common/GameType.h"
#include "Common/AsciiString.h"
#include "Common/UnicodeString.h"
#include "Common/ICoord2D.h"
#include "Common/Coord2D.h"
#include "Common/SubsystemInterface.h"
#include "GameClient/DisplayStringManager.h"
#include "Common/INI/FieldParse.h"

class DisplayString;
class INI;
struct FieldParse;

enum
{
	CREDIT_STYLE_TITLE = 0,
	CREDIT_STYLE_POSITION,
	CREDIT_STYLE_NORMAL,
	CREDIT_STYLE_COLUMN,
	CREDIT_STYLE_BLANK,
	MAX_CREDIT_STYLES
};

enum { CREDIT_SPACE_OFFSET = 2 };

class CreditsLine
{
public:
	CreditsLine()
	{
		m_useSecond = FALSE;
		m_done = FALSE;
		m_style = CREDIT_STYLE_BLANK;
		m_displayString = NULL;
		m_secondDisplayString = NULL;
		m_pos.x = 0;
		m_pos.y = 0;
		m_height = 0;
		m_color = 0;
	}

	~CreditsLine()
	{
		if (m_displayString)
			TheDisplayStringManager->freeDisplayString(m_displayString);
		if (m_secondDisplayString)
			TheDisplayStringManager->freeDisplayString(m_secondDisplayString);

		m_displayString = NULL;
		m_secondDisplayString = NULL;
	}

	Int m_style;								// +0x00
	UnicodeString m_text;						// +0x04
	UnicodeString m_secondText;					// +0x08
	Bool m_useSecond;							// +0x0C
	Bool m_done;								// +0x0D

	DisplayString *m_displayString;				// +0x10
	DisplayString *m_secondDisplayString;		// +0x14
	ICoord2D m_pos;								// +0x18
	Int m_height;								// +0x20
	Int m_color;								// +0x24
};

class CreditsManager : public SubsystemInterface
{
public:
	virtual Bool loadIniFilesFromLegend();		// slot 2
	virtual void update();						// slot 10

	static const FieldParse m_creditsFieldParseTable[];

	static void parseBlank(INI *ini, void *instance, void *store, const void *userData);	// 0x005B7DF9
	void addText(AsciiString text);				// 0x005B7E02
	void draw(const Coord2D *origin, const Coord2D *size);

private:
	UnicodeString getUnicodeString(AsciiString str);	// 0x005B76AC

	typedef _STL::list<CreditsLine *> CreditsLineList;
	CreditsLineList m_creditLineList;			// +0x0C
	CreditsLineList::iterator m_creditLineListIt;	// +0x10
	CreditsLineList m_displayedCreditLineList;	// +0x14

	Int m_scrollRate;							// +0x18 pixels per step
	Int m_scrollRatePerFrames;					// +0x1C frames per step
	Bool m_scrollDown;							// +0x20
	Int m_titleColor;							// +0x24
	Int m_positionColor;						// +0x28
	Int m_normalColor;							// +0x2C
	Int m_currentStyle;							// +0x30
	Bool m_isFinished;							// +0x34
	Int m_framesSinceStarted;					// +0x38
	Int m_normalFontHeight;						// +0x3C
	Int m_displayWidth;							// +0x40
	Int m_displayHeight;						// +0x44
};

extern CreditsManager *TheCredits;

#endif
