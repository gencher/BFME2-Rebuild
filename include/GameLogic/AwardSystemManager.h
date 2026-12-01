// AwardSystemManager.h: the award system subsystem (the "Data\INI\AwardSystem.ini" loader).
//
// Target facts (retail game.dat): the primary table 0x00C392E0 (SubsystemInterface slots; slot 1 is init 0x0040AA73,
// the destructor slot 0x0040C0AB) is stored by the constructor 0x0040BF17 after SubsystemInterface's. Two
// 12-byte vectors follow the base at +0x0C and +0x18; the constructor records the instance in a global that init
// tests, and aborts when one already exists. Allocation size 0x24.
#pragma once
#ifndef BFME2_AWARDSYSTEMMANAGER_H
#define BFME2_AWARDSYSTEMMANAGER_H

#include "Common/GameType.h"
#include "Common/SubsystemInterface.h"

class AwardSystemManager : public SubsystemInterface
{
public:
	AwardSystemManager();
	virtual ~AwardSystemManager();
	virtual void init();										// slot 1, 0x0040AA73
	virtual void reset();
	virtual void update();

private:
	UnsignedByte m_unk0x0C[0x24 - 0x0C];							// two vectors (+0x0C, +0x18), built by the constructor
	static AwardSystemManager *s_instance;
};

extern AwardSystemManager *TheAwardSystem;						// the manager the "AwardSystem" block parses into

#endif
