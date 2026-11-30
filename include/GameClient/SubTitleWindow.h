// SubTitleWindow.h: the on-screen box that shows a movie's subtitle lines.
// Target facts (retail game.dat): no virtual functions, 0x6C bytes. The constructor 0x00260865 takes
// (font, left, bottom, box width, line count, two ints) and returns with `ret 0x1C`; it allocates two
// arrays of `count` display-string pointers (+0x34, +0x38), asks TheDisplayStringManager for one string per
// line and one title string (+0x00), measures a blank to get the line height (+0x30) and derives the ten
// floats at +0x44..+0x68 (the title bounds and the text area). Every window registers itself on the
// registry vector at 0x009FEA44 (its first two words are g_bfmeBegKA and g_bfmeEndKA); the destructor
// 0x00260A3C hands every string back, frees the array and removes the window from the registry.
#pragma once
#ifndef BFME2_SUBTITLEWINDOW_H
#define BFME2_SUBTITLEWINDOW_H

#include <stddef.h>
#include <vector>
#include "Common/GameType.h"
#include "Common/UnicodeString.h"

class DisplayString;
class GameFont;

// One text line the window keeps (8 bytes: the vector's element has a string destructor and a stride of 8).
struct SubTitleLine
{
	UnicodeString m_text;											// +0x00
	Int m_unk0x04;													// +0x04
};

class SubTitleWindow
{
public:
	SubTitleWindow(GameFont *font, Real left, Real bottom, Int boxWidth, Int lineCount, Int unk0x18, Int unk0x2C);	// 0x00260865
	~SubTitleWindow();												// 0x00260A3C

	DisplayString *m_title;											// +0x00
	GameFont *m_font;												// +0x04
	_STL::vector<SubTitleLine> m_unk0x08;							// +0x08
	Int m_unk0x14;													// +0x14
	Int m_unk0x18;													// +0x18
	Int m_unk0x1C;													// +0x1C
	Int m_boxWidth;													// +0x20
	Int m_lineCount;												// +0x24
	Int m_unk0x28;													// +0x28
	Int m_unk0x2C;													// +0x2C
	Int m_lineHeight;												// +0x30
	DisplayString **m_lineStrings;									// +0x34
	DisplayString **m_unk0x38;										// +0x38
	Int m_unk0x3C;													// +0x3C
	Int m_unk0x40;													// +0x40
	Real m_unk0x44;													// +0x44
	Real m_unk0x48;													// +0x48
	Real m_unk0x4C;													// +0x4C
	Real m_unk0x50;													// +0x50
	Real m_unk0x54;													// +0x54
	Real m_unk0x58;													// +0x58
	Real m_unk0x5C;													// +0x5C
	Real m_unk0x60;													// +0x60
	Real m_unk0x64;													// +0x64
	Real m_unk0x68;													// +0x68
};
// SIZE 0x6C
typedef char SubTitleWindow_size[(sizeof(SubTitleWindow) == 0x6C) ? 1 : -1];
typedef char SubTitleWindow_off_m_lineStrings[(offsetof(SubTitleWindow, m_lineStrings) == 0x34) ? 1 : -1];

// The registry the windows register on (the vector whose first two words the ledger names g_bfmeBegKA and
// g_bfmeEndKA).
extern _STL::vector<SubTitleWindow *> g_subTitleWindows;				// 0x009FEA44

#endif
