#pragma once

#include "Common/AsciiString.h"
#include "Common/UnicodeString.h"

namespace StrategicHUD
{
// Write the name of the structure shown at one movie level into the HUD's text field; the name is the
// clip's AsciiString, whose text selects the field.
void SetBuildingNameString(int level, AsciiString *name, const UnicodeString &text);

// The structures panel of the region details HUD. The constructor installs a five-slot table (the
// deleting destructor and four empty slots) and allocates the 0x50-byte Impl, which it fills from the
// level, the clip name and two more words.
class RegionDetailsStructuresMovieClip
{
public:
	class Impl;

	RegionDetailsStructuresMovieClip(int level, const AsciiString &name, int iconSlotCount, int arg);
	virtual ~RegionDetailsStructuresMovieClip();
	virtual void vslot1() {}
	virtual void vslot2() {}
	virtual void vslot3() {}
	virtual void vslot4() {}

private:
	Impl *m_impl;
};

// The panel's state; only its size is established so far.
class RegionDetailsStructuresMovieClip::Impl
{
public:
	Impl(RegionDetailsStructuresMovieClip *owner, int level, const AsciiString &name, int iconSlotCount, int arg);

private:
	unsigned char m_unknown[0x50];
};

typedef char RegionDetailsStructuresMovieClip_size[(sizeof(RegionDetailsStructuresMovieClip) == 8) ? 1 : -1];
typedef char RegionDetailsStructuresMovieClip_Impl_size[(sizeof(RegionDetailsStructuresMovieClip::Impl) == 0x50) ? 1 : -1];
}
