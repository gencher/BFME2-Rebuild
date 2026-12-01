// FormationAssistant.h: the formation helper subsystem (TheFormationAssistant, created by the game engine's
// subsystem list under that name).
// Target facts: the engine allocates 0x38 bytes for it; the constructor runs SubsystemInterface's, clears
// +0x0C, zeroes the 16 bytes at +0x10, builds the member at +0x20, stores four floats at +0x24 .. +0x30
// and clears the byte at +0x34. ScriptConditions reads that byte for PLAYER_ISSUED_FORMATION_ORDER.
// Only the fields with a known reader are named.
#pragma once
#ifndef BFME2_FORMATIONASSISTANT_H
#define BFME2_FORMATIONASSISTANT_H

#include "Common/SubsystemInterface.h"

class FormationAssistant : public SubsystemInterface
{
public:
	Int m_unk0x0C;							// +0x0C
	UnsignedByte m_unk0x10[0x10];			// +0x10
	UnsignedByte m_unk0x20[0x14];			// +0x20
	Bool m_playerIssuedFormationOrder;		// +0x34
};
// SIZE 0x38
typedef char FormationAssistantSize[(sizeof(FormationAssistant) == 0x38) ? 1 : -1];

extern FormationAssistant *TheFormationAssistant;

#endif
