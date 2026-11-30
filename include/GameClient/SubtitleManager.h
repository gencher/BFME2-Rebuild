// SubTitleManager.h: the list of timed subtitle lines a movie window plays (W3DDisplay::slot28 starts one).
// Target facts (retail game.dat): the manager keeps a vector of entry pointers at +0x14; an entry carries its
// colour at +0x8 and its displayed flag at +0x20. An out-of-range index is a debug crash (the three accessors
// share one shape).
#pragma once
#ifndef BFME2_SUBTITLEMANAGER_H
#define BFME2_SUBTITLEMANAGER_H

#include <vector>

struct SubTitleEntry
{
	char m_pad0x00[8];
	unsigned int m_color;		// +0x08
	char m_pad0x0C[0x14];
	bool m_displayed;			// +0x20
};

class SubTitleManager
{
public:
	bool HasBeenDisplayed(int index);			// 0x000468AD
	void SetDisplayedStats(int index);			// 0x00046973
	unsigned int GetColor(int index);			// 0x000469CB

private:
	int getCount() const { return m_list.size(); }

	char m_pad0x00[0x14];
	_STL::vector<SubTitleEntry *> m_list;		// +0x14
};

#endif
