// ArmySummaryDescription.h: the army summary's description categories. The summary text lists an army's units under
// category names ("Archers"), and the category table in the game's data gives each one a Name, a PluralName and a
// Filter selecting the units it counts.
#pragma once
#ifndef BFME2_ARMYSUMMARYDESCRIPTION_H
#define BFME2_ARMYSUMMARYDESCRIPTION_H

#include "Common/AsciiString.h"
#include "GameLogic/ObjectFilter.h"

// One category record (0xC bytes), read field by field from the data table.
class ArmySummaryCategory
{
public:
	ArmySummaryCategory();
	~ArmySummaryCategory();

	AsciiString m_name;				// +0x0 Name
	AsciiString m_pluralName;		// +0x4 PluralName
	ObjectFilter m_filter;			// +0x8 Filter
};
typedef char ArmySummaryCategorySize[(sizeof(ArmySummaryCategory) == 0xC) ? 1 : -1];

#endif
