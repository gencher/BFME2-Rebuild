// TimingLog.h: BFME2's form of Zero Hour's DO_UNIT_TIMINGS benchmark (GameLogic.cpp's g_UT_* globals and
// unitTimings' statics), gathered in one static object, TheTimingLog (VA 0x00DFE7A8, SIZE 0x98).
// Two command-line switches that take a name turn it on: 0x003B9E58 stores the single unit to time (+0x04)
// and sets +0x00 (and windowed mode, no shell map); 0x003B9EC4 stores the side to time (+0x08).
// GameLogic opens the "TimingLog<date>-<time>.csv" file (open 0x0023D494), runs one benchmark step each logic
// frame (update 0x002431CB) and AIUpdateInterface::aiDoCommand ignores commands while it is on.
// Layout: the constructor 0x0023DBF9 (+0x2C is the only byte it leaves alone: padding before the 8-byte
// counters), the destructor 0x0023DBC3 (the two strings), write 0x0023C641 and close 0x0023C629 (the file at
// +0x18). The member order and names are Zero Hour's: g_UT_gotUnit, g_UT_curThing, g_UT_startTiming,
// g_UT_timingLog, then unitTimings' statics settleFrames, timeFrames, unitTypes, veryFirstTime, startTime64,
// endTime64, freq64, drawCallTotal, mode, the times and the draw call averages.
#pragma once
#ifndef BFME2_TIMINGLOG_H
#define BFME2_TIMINGLOG_H

#include <stdio.h>
#include "Common/GameType.h"
#include "Common/AsciiString.h"

class ThingTemplate;

class TimingLog
{
public:
	TimingLog() : m_enabled(FALSE), m_gotUnit(FALSE), m_curThing(NULL), m_startTiming(FALSE), m_timingLog(NULL),
		m_settleFrames(0), m_timeFrames(0), m_unitTypes(0), m_veryFirstTime(FALSE), m_startTime64(0), m_endTime64(0),
		m_freq64(0), m_drawCallTotal(0), m_mode(0), m_timeAll(0.0), m_timeAllNoAnim(0.0), m_unk0x60(0.0),
		m_timeNoPart(0.0), m_timeNoSpawn(0.0), m_timeLogic(0.0), m_timeLogicNoAnim(0.0), m_drawCallAll(0.0f),
		m_drawCallNoPart(0.0f), m_drawCallNoSpawn(0.0f), m_drawCallLogic(0.0f)
	{
	}

	void close()								// 0x0023C629
	{
		if (m_timingLog)
		{
			fclose(m_timingLog);
			m_timingLog = NULL;
		}
	}
	void write(const char *text)				// 0x0023C641
	{
		if (m_timingLog)
		{
			fputs(text, m_timingLog);
			fflush(m_timingLog);
		}
	}
	Bool isTiming() const { return m_startTiming; }
	void open();								// 0x0023D494: starts the benchmark and opens the log file
	void update();								// 0x002431CB: one benchmark step (GameLogic's first update phase)

	Bool m_enabled;								// +0x00 a timing switch was given
	AsciiString m_singleUnit;					// +0x04 the one template to time (empty: all)
	AsciiString m_side;							// +0x08 the side whose templates are timed (empty: all)
	Bool m_gotUnit;								// +0x0C
	const ThingTemplate *m_curThing;			// +0x10
	Bool m_startTiming;							// +0x14
	FILE *m_timingLog;							// +0x18
	Int m_settleFrames;							// +0x1C
	Int m_timeFrames;							// +0x20
	Int m_unitTypes;							// +0x24 0 infantry, 1 machine, 2 cavalry, 3 monster, 4 structure, 5 other
	Bool m_veryFirstTime;						// +0x28
	__int64 m_startTime64;						// +0x30
	__int64 m_endTime64;						// +0x38
	__int64 m_freq64;							// +0x40
	Int m_drawCallTotal;						// +0x48
	Int m_mode;									// +0x4C 0 logic, 4 all, 3 all without animation, 1 no particles, 2 no spawn
	double m_timeAll;							// +0x50
	double m_timeAllNoAnim;						// +0x58
	double m_unk0x60;							// +0x60 (only the constructor touches it)
	double m_timeNoPart;						// +0x68
	double m_timeNoSpawn;						// +0x70
	double m_timeLogic;							// +0x78
	double m_timeLogicNoAnim;					// +0x80 (only the constructor touches it)
	Real m_drawCallAll;							// +0x88
	Real m_drawCallNoPart;						// +0x8C
	Real m_drawCallNoSpawn;						// +0x90
	Real m_drawCallLogic;						// +0x94
};
// SIZE 0x98
typedef char TimingLogSize[(sizeof(TimingLog) == 0x98) ? 1 : -1];

extern TimingLog TheTimingLog;

#endif
