// AISideBuildList.h: one side's build list (the AI data's SideInfo chain).
// Target facts: AISideBuildList::addInfo 0x002FD766 (43 bytes) takes the list
// head at +0x08. An empty list takes the new entry as its head; otherwise the
// entry is appended after the last one by following BuildListInfo's link at
// +0x2C, and the new entry's link is cleared.
#pragma once
#ifndef BFME2_AISIDEBUILDLIST_H
#define BFME2_AISIDEBUILDLIST_H

#include "Common/GameType.h"
#include "Common/AsciiString.h"

class BuildListInfo;

class AISideBuildList
{
public:
	virtual ~AISideBuildList();						// +0x00 vtable; ~TAiData 0x002FDF72 deletes the chain through slot 0
	void addInfo(BuildListInfo *info);

	AsciiString m_side;								// +0x04
protected:
	BuildListInfo *m_head;							// +0x08, first entry of the chain
public:
	AISideBuildList *m_next;						// +0x0C, the chain TAiData +0xF8 heads
};
typedef char AISideBuildList_size[(sizeof(AISideBuildList) == 0x10) ? 1 : -1];

#endif
