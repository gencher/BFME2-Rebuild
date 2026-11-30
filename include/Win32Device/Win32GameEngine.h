// Win32GameEngine.h: the Windows game engine (TheGameEngine's concrete class; Zero Hour's Win32GameEngine.h).
// Target facts: GameEngine's table is replaced by one that adds the Win32 overrides; the constructor stores the
// SetErrorMode result at +0x60, directly after GameEngine's 0x60 bytes, and the destructor restores it.
#pragma once
#ifndef BFME2_WIN32GAMEENGINE_H
#define BFME2_WIN32GAMEENGINE_H

#include "Common/GameEngine.h"

// The main window handle, set by the window setup.
extern void *ApplicationHWnd;

class Win32GameEngine : public GameEngine
{
public:
	Win32GameEngine();
	virtual ~Win32GameEngine();

	virtual void update();

private:
	UINT m_previousErrorMode;				// +0x60
};

#endif
