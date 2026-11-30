// AptInGameSpellBookInterface.h: the in-game spell book panel's implementation object (Impl).
// Target facts (retail game.dat, RVAs): the 24 spell slots are 0x14 bytes each, from +0x50 (OnButtonPressed 0x0052A3AA
// reads the button pointer at the start of a slot); only the members the written rows touch are declared.
#pragma once
#ifndef BFME2_APTINGAMESPELLBOOKINTERFACE_H
#define BFME2_APTINGAMESPELLBOOKINTERFACE_H

#include "Common/AsciiString.h"

class CommandButton;

class AptInGameSpellBookInterface
{
public:
	class Impl
	{
	public:
		enum { SLOT_COUNT = 24 };

		void OnButtonPressed(const char *param);
		static AsciiString GetButtonImageTargetName(int slotNum);

	private:
		struct Slot
		{
			const CommandButton *m_button;		// +0x00
			unsigned char m_unk0x04[0x10];
		};

		unsigned char m_unk0x00[0x50];
		Slot m_slots[SLOT_COUNT];				// +0x50
	};
};

#endif
