// ArmyDefinitionManager.h: the skirmish AI army definitions (TheArmyDefinitionManager).
#pragma once
#ifndef BFME2_ARMYDEFINITIONMANAGER_H
#define BFME2_ARMYDEFINITIONMANAGER_H

#include "Common/GameType.h"
#include "Common/SubsystemInterface.h"


class ArmyDefinitionManager : public SubsystemInterface
{
public:
	ArmyDefinitionManager();
	virtual ~ArmyDefinitionManager();

	virtual void init();
	virtual void reset();
	virtual void update();

private:
	UnsignedByte m_unk0x0C[0x20 - 0x0C];	// not recovered yet
};

extern ArmyDefinitionManager *TheArmyDefinitionManager;

#endif
