// ThreadUtils.h: the GameSpy threads' string conversions (Zero Hour's ThreadUtils.h by role, GPL-3.0-or-later).
// Portions derived from Command & Conquer Generals Zero Hour, (c) Electronic Arts Inc., GPL-3.0-or-later; see LICENSE and NOTICE.
// Target facts (code RVAs): MultiByteToWideCharSingleLine is the COMDAT 0x003288E9 (the map's name, returning
// basic_string<unsigned short>); AptOnlineCustomMatch::ProcessGameSpyResponses 0x005A2DB7 converts the "PN" player names with it.
#pragma once
#ifndef BFME2_THREADUTILS_H
#define BFME2_THREADUTILS_H

#include <string>

_STL::wstring MultiByteToWideCharSingleLine(const char *orig);		// 0x003288E9

#endif
