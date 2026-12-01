// LivingWorldAutoResolveSession.h: one battle being auto-resolved on the War of the Ring map. LivingWorldLogic
// owns the running session; update ends it once Update reports completion.
#pragma once
#ifndef BFME2_LIVINGWORLDAUTORESOLVESESSION_H
#define BFME2_LIVINGWORLDAUTORESOLVESESSION_H

class LivingWorldBattle;
class LivingWorldLogic;

class LivingWorldAutoResolveSession
{
public:
	LivingWorldAutoResolveSession(LivingWorldLogic *logic, LivingWorldBattle *battle);
	~LivingWorldAutoResolveSession();
	int Update();				// 1 once the battle is resolved

private:
	LivingWorldLogic *m_logic;		// +0x00
	LivingWorldBattle *m_battle;		// +0x04
	// +0x08 an array of per-side records, +0x0C the resolver, +0x10 and +0x1C two vectors of ints; not yet declared
	unsigned char m_unk0x08[0x28 - 0x08];
};
// SIZE 0x28 (StartAutoResolveBattle allocates it)

#endif
