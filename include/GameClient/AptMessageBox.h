// The primary Apt message box uses the message movie's implementation pointer.
#pragma once

#include "GameClient/AptMessageBoxMovieClip.h"

class AptMessageBox : public AptMessageBoxMovieClip
{
public:
	AptMessageBox();
	virtual ~AptMessageBox();
	static bool isShown();	// 0x00437EDC: false without the global message box, else whether its movie has an implementation
};

typedef char AptMessageBoxSizeCheck[sizeof(AptMessageBox) == 0x08 ? 1 : -1];
