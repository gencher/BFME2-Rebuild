// Watchdog.h: frame heartbeat watchdog worker thread.
#pragma once
#ifndef BFME2_WATCHDOG_H
#define BFME2_WATCHDOG_H

#include <stddef.h>
#include <windows.h>
#include "Common/GameType.h"
#include "WWLib/thread.h"
#include "WWLib/mutex.h"

template <class T>
class OwnedLockPtr
{
public:
	OwnedLockPtr() : m_ptr(0) {}
	~OwnedLockPtr();
	void set(T *ptr);
	void clear();
private:
	T *m_ptr;
};

class Watchdog : public ThreadClass
{
public:
	Watchdog(Int intervalSec, Int warnSec, Int hangSec);
	virtual ~Watchdog();
	virtual void Execute();
	virtual void Thread_Function();
	virtual void reportWatchdog();

	void stop();
	void lock();
	void unlock();
	void pause();
	void heartbeat();
	void resume();

	UnsignedInt m_mainThreadID;
	Int m_lastHeartbeatTime;
	Int m_timeoutSec;			// +0x58 how long the main thread may go without a heartbeat (at least 1)
	Int m_previousWarning;		// +0x5C
	Int m_warningInterval;		// +0x60
	Int m_warningDelay;			// +0x64
	Int m_nextWarning;			// +0x68
	Int m_pauseCount;
	CRITICAL_SECTION m_criticalSection;
	MutexClass m_mutex;
	OwnedLockPtr<MutexClass::LockClass> m_ownedLock;	// +0x90
};

Watchdog *createWatchdog(Int intervalSec, Int warnSec, Int hangSec);

// Keeps a watchdog paused for a scope. GameLogic::startNewGame 0x00248558, GameLogic::clearGameData
// 0x00376E92 and GameState's saveGame 0x002DD38D and doLoadGame 0x002DD91A build one on theBfmeDfe6e4:
// the constructor 0x0023D46F stores the watchdog and pauses it (pause 0x00225476) when there is one,
// and the destructor, expanded at every site, resumes it (resume 0x00225699).
class WatchdogPauseScope
{
public:
	WatchdogPauseScope(Watchdog *watchdog) : m_watchdog(watchdog)
	{
		if (watchdog)
			watchdog->pause();
	}
	~WatchdogPauseScope()
	{
		if (m_watchdog)
			m_watchdog->resume();
	}

private:
	Watchdog *m_watchdog;
};

// The scope the same four functions build right after their WatchdogPauseScope. Its constructor and
// destructor are out of line and empty in retail: the calls land on the folded empty bodies 0x0047A6A9
// (RealRange's constructor) and 0x004B3FD0 (Region2D's destructor). The name describes the use only.
class LongOperationScope
{
public:
	LongOperationScope();
	~LongOperationScope();
};

extern Watchdog *theBfmeDfe6e4;

typedef char WatchdogSize[(sizeof(Watchdog) == 0x94) ? 1 : -1];
typedef char WatchdogThreadIDOffset[(offsetof(Watchdog, m_mainThreadID) == 0x50) ? 1 : -1];
typedef char WatchdogPauseOffset[(offsetof(Watchdog, m_pauseCount) == 0x6C) ? 1 : -1];
typedef char WatchdogCritSecOffset[(offsetof(Watchdog, m_criticalSection) == 0x70) ? 1 : -1];
typedef char WatchdogMutexOffset[(offsetof(Watchdog, m_mutex) == 0x88) ? 1 : -1];

#endif
