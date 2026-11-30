// W3DAptComponentColorPicker.h: the Apt color picker panel. SIZE 0x80.
//
// Target facts: AptComponent (0x8) then the AptCallbackHost at +0x08 (0x58 bytes), whose table
// pointer is a one-slot adjustor table (deleting destructor thunk and destructor). The members
// start at +0x60.
#pragma once
#ifndef BFME2_W3DAPTCOMPONENTCOLORPICKER_H
#define BFME2_W3DAPTCOMPONENTCOLORPICKER_H

#include <stddef.h>
#include "Common/AsciiString.h"
#include "Common/Coord2D.h"
#include "GameClient/AptCallbackHost.h"
#include "GameClient/AptComponent.h"

class W3DAptComponentColorPicker : public AptComponent, public AptCallbackHost
{
public:
	W3DAptComponentColorPicker();
	virtual ~W3DAptComponentColorPicker();
	virtual void Init(const AsciiString &name, const char *path);
	virtual void Render(int x, int y, int width, int height);

	void ExternFunc(int, char *text, bool quiet);

private:
	int m_unk0x60;
	AsciiString m_unk0x64;
	Coord2D m_unk0x68;
	int m_unk0x70;
	bool m_unk0x74;
	bool m_unk0x75;
	int m_unk0x78;
	int m_unk0x7C;
};
typedef char W3DAptComponentColorPicker_size[(sizeof(W3DAptComponentColorPicker) == 0x80) ? 1 : -1];

#endif
