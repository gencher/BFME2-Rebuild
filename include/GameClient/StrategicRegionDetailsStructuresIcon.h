// StrategicRegionDetailsStructuresIcon.h: one structure slot of the strategic map's region details page.
//
// Target facts: an icon holds the page it belongs to at +0x10 and its slot index at +0x14. The page keeps
// the region it shows at +0xC. The icon's plot is the slot's entry in the region's plot vector.
#pragma once
#ifndef BFME2_STRATEGICREGIONDETAILSSTRUCTURESICON_H
#define BFME2_STRATEGICREGIONDETAILSSTRUCTURESICON_H

#include "Common/GameType.h"
#include "GameLogic/LivingWorldBuildPlot.h"

class LivingWorldRegion;

namespace StrategicInGameUI {
namespace RegionDetailsStructuresPage {
namespace Impl {

// The page object an icon points back to (only the region it shows is recovered).
struct IconOwner
{
	UnsignedByte m_unk0x00[0x0C];
	LivingWorldRegion *m_region;										// +0x0C
};

class Icon
{
public:
	virtual void OnRegionDetailsStructuresIconSlotRightClicked(Int slot);

private:
	LivingWorldBuildPlot *getBuildPlot();									// 0x005E228D

	UnsignedByte m_unk0x04[0x0C];
	IconOwner *m_owner;													// +0x10
	Int m_index;															// +0x14
};

} // namespace Impl
} // namespace RegionDetailsStructuresPage
} // namespace StrategicInGameUI

#endif
