#pragma once

#include <stddef.h>
#include "Common/AsciiString.h"
#include "Common/SubsystemInterface.h"

// Drives the War of the Ring cloud layer. Created through the game client's factory and
// published as TheCloudEffectManager.
class CloudEffectManager : public SubsystemInterface
{
public:
	virtual void vslot14();		// slot 14
	virtual Bool vslot15();		// slot 15
	virtual void vslot16();		// slot 16

	unsigned char m_unk0x0C[0x14];
	Bool m_active;				// +0x20
	unsigned char m_unk0x21[0x97];
	Int m_unk0xB8;				// the state setCloudEffectState tests before slot 16
};
typedef char CloudEffectManager_active_offset[(offsetof(CloudEffectManager, m_active) == 0x20) ? 1 : -1];
typedef char CloudEffectManager_b8_offset[(offsetof(CloudEffectManager, m_unk0xB8) == 0xB8) ? 1 : -1];

extern CloudEffectManager *TheCloudEffectManager;	// VA 0x00DFE1E4

void __stdcall setCloudEffectState(AsciiString text);
