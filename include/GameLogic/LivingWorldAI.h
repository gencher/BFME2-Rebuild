// LivingWorldAI.h: the War of the Ring computer player's order logic, one per LivingWorldPlayer (at +0x4C).
// SIZE 0x134: the player's constructor builds it (0x004FB3F2) at +0x4C and starts its next member at +0x180.
#pragma once
#ifndef BFME2_LIVINGWORLDAI_H
#define BFME2_LIVINGWORLDAI_H

#include "Common/GameType.h"

class LivingWorldAI
{
public:
	LivingWorldAI();					// 0x004FB3F2
	void rva004FBB25(Int turnPhase);			// works out the AI player's orders for the phase; LivingWorldLogic::UpdateTurnPhase calls it
	void rva004FB7B2();					// carries out the AI player's orders when the phase advances (UpdateTurnPhase calls it)

private:
	unsigned char m_unk0x00[0x134];
};

typedef char LivingWorldAISizeCheck[sizeof(LivingWorldAI) == 0x134 ? 1 : -1];

#endif
