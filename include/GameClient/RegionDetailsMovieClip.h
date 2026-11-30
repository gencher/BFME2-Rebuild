#pragma once

#include "Common/AsciiString.h"

// The page slot the Apt tab name selects (0 for an unknown name).
int PageIDToSlot(const char *path);

namespace StrategicHUD
{
class RegionDetailsPageClip;

// The region details HUD's tabbed page host. The owner is the movie clip object (a two-slot table past the
// deleting destructor); the Impl keeps the Apt level, the clip name, up to three page clips and the page
// and tab it is showing.
class RegionDetailsMovieClip
{
public:
	class Impl;

	virtual ~RegionDetailsMovieClip();
	virtual void vslot1() = 0;
	virtual void vslot2(int page) = 0;		// told which page is now current
};

class RegionDetailsMovieClip::Impl
{
public:
	void OnTabClicked(const char *path);
	void ShowPage(int page);
	void HidePage(int page);
	void SetTabsState(int page);
	void SetCurrentPage(int page);

	RegionDetailsMovieClip *m_owner;		// +0x00
	int m_level;							// +0x04
	AsciiString m_name;						// +0x08
	unsigned char m_unknown0C[0x10];		// +0x0C
	RegionDetailsPageClip *m_pages[3];		// +0x1C
	int m_currentPage;						// +0x28 (-1 while none is shown)
	int m_selectedTab;						// +0x2C
};
}
