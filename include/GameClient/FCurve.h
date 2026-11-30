#pragma once

#include "Common/GameType.h"

// An animation easing curve: maps a progress value to a eased factor.
// The 0x2C-byte record is embedded in the objects that animate with it.
class FCurve
{
public:
	Real operator()(Real progress);

private:
	UnsignedByte m_unk0x00[0x2C];
};
typedef char FCurve_size[(sizeof(FCurve) == 0x2C) ? 1 : -1];
