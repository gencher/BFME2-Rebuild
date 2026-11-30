// SubtitleEntry.h: one timed subtitle line of a movie (SubtitleManager keeps them).
// Target facts (retail game.dat): the vtable (0x007F... slots 0..2) is the protected virtual destructor
// 0x006886F0 (deleting; its body 0x006885A0 is the 14-byte non-deleting destructor) and two pure slots
// that GameSubTitle overrides. The constructor 0x00688550 takes the text, the color and five ints. The
// entry is 0x24 bytes; GameSubTitle adds its display strings from +0x24.
#pragma once
#ifndef BFME2_SUBTITLEENTRY_H
#define BFME2_SUBTITLEENTRY_H

#include "Common/GameType.h"

class SubtitleEntry
{
protected:
	virtual ~SubtitleEntry();										// 0x006885A0

	UnsignedByte m_unk0x04[0x20];									// +0x04
};
// SIZE 0x24

#endif
