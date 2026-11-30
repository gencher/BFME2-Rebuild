// PersistentStorageDefs.h: the player statistics record GameSpy's persistent storage hands the lobby (Zero Hour's PSPlayerStats
// by role, GPL-3.0-or-later; the layout is retail's and not evidenced past its size).
// Portions derived from Command & Conquer Generals Zero Hour, (c) Electronic Arts Inc., GPL-3.0-or-later; see LICENSE and NOTICE.
// Target facts (code RVAs): SIZE 0x548: GameSpyInfo's constructor 0x00385FE1 builds one at +0x84 through 0x0055621F (its argument
// is 0) and its reset 0x00385D25 clears it through 0x00552CB8.
#pragma once
#ifndef BFME2_PERSISTENTSTORAGEDEFS_H
#define BFME2_PERSISTENTSTORAGEDEFS_H

#include "Common/GameType.h"

class PSPlayerStats
{
public:
	PSPlayerStats(Int playerID = 0);			// 0x0055621F
	PSPlayerStats(const PSPlayerStats &that);	// 0x0038630B (a COMDAT: the id and +4, then the three per-mode records at +8, +0x1B0 and +0x340 through their own copy constructors)
	~PSPlayerStats();							// out of line (GameSpyInfo's constructor registers it for unwinding, so it releases strings)
	void reset();								// 0x00552CB8 (the map spells it on a placeholder class)
	Int getID() const { return m_id; }			// inline (AptOnlineCustomMatch::ProcessGameSpyResponses 0x005A2DB7 reads +0 in place)

	Int m_id;									// +0x00 (the profile id the constructor takes)
	unsigned char m_unk0x04[0x544];				// +0x04
};
typedef char PSPlayerStatsSize[(sizeof(PSPlayerStats) == 0x548) ? 1 : -1];

void HandlePersistentStorageResponses(void);	// 0x005BDAC1 (Zero Hour's PersistentStorageDefs.h declares it)

#endif
