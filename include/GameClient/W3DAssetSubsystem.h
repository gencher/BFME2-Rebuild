// W3DAssetSubsystem.h: the 16-byte subsystem W3DDisplay::init creates after the render device (the global at
// VA 0x00E099F8). Its constructor (a COMDAT, 0x0061EEE0) builds the SubsystemInterface, installs the table
// 0x00C7C5C0 and allocates the 0x200-byte object it keeps at +0xC; update (slot 10, 0x0061EF80) forwards to that
// object. The callers of the global run its update and then release the queued device interfaces. The name is a
// role name; the retail binary carries none.
#pragma once
#ifndef BFME2_W3DASSETSUBSYSTEM_H
#define BFME2_W3DASSETSUBSYSTEM_H

#include "Common/SubsystemInterface.h"

class W3DAssetSubsystemImpl;

class W3DAssetSubsystem : public SubsystemInterface
{
public:
	W3DAssetSubsystem();
	virtual void init();
	virtual void reset();
	virtual void update();

private:
	W3DAssetSubsystemImpl *m_impl;				// +0x0C the 0x200-byte object update forwards to
};

typedef char W3DAssetSubsystemSize[(sizeof(W3DAssetSubsystem) == 0x10) ? 1 : -1];

extern W3DAssetSubsystem *TheW3DAssetSubsystem;

#endif
