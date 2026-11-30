// VideoSubtitleManager.h: the per-video subtitle list built from a video's INI
// subtitle block.
// Target facts: the constructor stores the entry factory first, the label
// lookup second, copies the video name into the third word, default-constructs
// the fourth (a string), zeroes the count and the entry vector, sets the
// current frame to the largest int, zeroes the fifteen per-line words and the
// trailing flag byte. addSubtitle passes the fourth word's address and the
// count to the factory and pushes the result onto the vector. The INI field
// table of the class parses "SubTitle" through parseSubtitleText into the
// entry vector, which calls the label lookup with the label token and a
// UnicodeString * and hands that UnicodeString to addSubtitle.
#pragma once
#ifndef BFME2_VIDEOSUBTITLEMANAGER_H
#define BFME2_VIDEOSUBTITLEMANAGER_H

#include <vector>
#include "Common/AsciiString.h"
#include "Common/UnicodeString.h"
#include "GameClient/VideoPlayer.h"

class SubtitleEntry;

typedef bool (__cdecl *SubtitleLabelLookup)(const char *label, UnicodeString *text);

class SubtitleManager
{
public:
	enum { MAX_SUBTITLE_LINES = 15 };

	int getStartFrame(int index) const;
	void draw(int frame, float x, float y, float width, float height);	// 0x00688350: hands the frame and the area to every entry
	void addSubtitle(const UnicodeString &text, unsigned int color, int style, int alignment, int line,
		int startFrame, int endFrame);

	VideoPlayerSubtitleFactory m_createEntry;
	SubtitleLabelLookup m_lookupLabel;
	AsciiString m_videoName;
	AsciiString m_secondaryName;
	int m_count;
	std::vector<SubtitleEntry *> m_entries;
	int m_currentFrame;
	SubtitleEntry *m_lineEntries[MAX_SUBTITLE_LINES];
	bool m_dirty;
};
typedef char SubtitleManagerSizeCheck[sizeof(SubtitleManager) == 100 ? 1 : -1];

#endif
