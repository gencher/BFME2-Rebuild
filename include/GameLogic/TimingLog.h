// TimingLog.h: the timing log GameLogic.cpp keeps in a static object (the ledger's placeholder class). Two
// command-line switches that take a file name turn it on (they also run windowed without the shell map);
// GameLogic opens a "TimingLog...csv" file for it and updates it every frame while it is on, and
// AIUpdateInterface::aiDoCommand ignores commands while it is on.
#pragma once
#ifndef BFME2_TIMINGLOG_H
#define BFME2_TIMINGLOG_H

#include "Common/GameType.h"

class Rva0023C641
{
public:
	Bool m_enabled;		// +0x00, cleared by the constructor; the other members are not yet declared
};

extern Rva0023C641 TheTimingLog;

#endif
