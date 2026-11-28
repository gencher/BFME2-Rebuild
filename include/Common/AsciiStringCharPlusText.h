// Portions derived from Command & Conquer Generals and Command & Conquer Generals Zero Hour, (c) Electronic Arts Inc., GPL-3.0-or-later; see LICENSE and NOTICE.
// AsciiStringCharPlusText.h: the lazily joined pieces BFME 2 builds registry paths and window titles from: a string, one
// character and a counted run of text. Each piece knows its length and can write itself into a caller's buffer; the
// whole is turned into an AsciiString by the conversion operator. Layout (retail): AsciiStringRefWithChar is the string
// pointer at +0 and the character at +4; the run of text (pointer and length) follows at +8, so the object is 0x10 bytes.
#pragma once
#ifndef BFME2_ASCIISTRINGCHARPLUSTEXT_H
#define BFME2_ASCIISTRINGCHARPLUSTEXT_H

#include "Common/AsciiString.h"
#include "Common/AsciiStringRef.h"
#include "Common/AsciiStringPlusText.h"
#include "Common/UnicodeString.h"

// A pointer and a length over wide text: the right-hand piece of a joined wide string.
class WideTextRun
{
public:
	WideTextRun() {}
	explicit WideTextRun(const unsigned short *text);		// 0x002342D5
	int copyWchars(unsigned short *dst);			// 0x002342A7 (copies the run, returns its length)

	const unsigned short *m_text;				// +0x0
	int m_length;						// +0x4
};

// The run of text for a C string (0x002343F7).
AsciiTextRef makeStringRef(const char *text);

// The registry names the window title and registry paths are built from (0x0002F9E0, 0x0002FA20).
const char *GetRegistryGameName();
const char *GetRegistryInstallerRegPath();

// A string followed by one character.
struct AsciiStringRefWithChar
{
	AsciiStringRefWithChar() {}
	int write(char *dst);					// 0x0002C7A7

	const AsciiString *m_string;				// +0x0
	char m_char;						// +0x4
};

// A string, one character and a run of text.
struct AsciiStringCharPlusText : public AsciiStringRefWithChar
{
	int length() const;					// 0x002347EB
	int write(char *dst);					// 0x002349D8
	operator AsciiString();					// 0x00234CA6

	AsciiTextRef m_right;					// +0x8
};

const char *GetRegistryGameRegPath();				// 0x0002FA00

inline AsciiStringRefWithChar operator+(const AsciiString &left, char c)
{
	AsciiStringRefWithChar joined;
	joined.m_string = &left;
	joined.m_char = c;
	return joined;
}
AsciiStringCharPlusText operator+(const AsciiStringRefWithChar &left, const char *right);	// 0x00109CFD

// A narrow run and one wide character.
struct PairWithChar
{
	PairWithChar() {}
	AsciiTextRef m_first;					// +0x0
	unsigned short m_char;					// +0x8
};

// A narrow run, one wide character and a wide run.
struct TitleSegmentNode
{
	TitleSegmentNode() {}
	operator UnicodeString();				// 0x0023490C

	PairWithChar m_first;					// +0x0
	WideTextRun m_second;					// +0xC
};

// A narrow run followed by a wide one: the window title pieces.
struct WinMainTitlePair
{
	WinMainTitlePair() {}
	int convertTitlePair(unsigned short *dst);		// 0x00234828
	operator UnicodeString();				// 0x00234973

	AsciiTextRef m_first;					// +0x0
	WideTextRun m_second;					// +0x8
};

PairWithChar operator+(const AsciiTextRef &left, unsigned short c);				// 0x002342F7
TitleSegmentNode operator+(const PairWithChar &left, const unsigned short *right);		// 0x00513B5B
WinMainTitlePair operator+(const AsciiTextRef &left, const unsigned short *right);		// 0x00234324

typedef char AsciiStringCharPlusTextSize[(sizeof(AsciiStringCharPlusText) == 0x10) ? 1 : -1];

#endif
