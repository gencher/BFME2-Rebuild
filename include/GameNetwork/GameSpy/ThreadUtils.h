// ThreadUtils.h: the GameSpy threads' string helpers (Zero Hour's GameSpy/ThreadUtils.h).
// Portions derived from Command & Conquer Generals Zero Hour, (c) Electronic Arts Inc., GPL-3.0-or-later; see LICENSE and NOTICE.
// Target facts: WideCharStringToMultiByte 0x003289AC returns an STLport string through the hidden return slot
// (GameLogic 0x0023F52C builds the buddy status location with it).
#pragma once
#ifndef BFME2_THREADUTILS_H
#define BFME2_THREADUTILS_H

#include <string>
#include "Common/GameType.h"

_STL::string WideCharStringToMultiByte(const WideChar *orig);

#endif
