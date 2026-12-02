// LivingWorldStores.h: the INI stores of the War of the Ring game that GameEngine::init registers (their
// allocation sizes are the engine's; the members are not recovered yet).
#pragma once
#ifndef BFME2_LIVINGWORLDSTORES_H
#define BFME2_LIVINGWORLDSTORES_H

#include "Common/GameType.h"
#include "Common/SubsystemInterface.h"

// The auto-resolve armor definitions (TheLivingWorldAutoResolveArmorStore).
class LivingWorldAutoResolveArmorStore : public SubsystemInterface
{
public:
	LivingWorldAutoResolveArmorStore();
	virtual ~LivingWorldAutoResolveArmorStore();

	virtual void init();
	virtual void reset();
	virtual void update();

private:
	UnsignedByte m_unk0x0C[0x20 - 0x0C];	// not recovered yet
};
// The auto-resolve weapon definitions (TheLivingWorldAutoResolveWeaponStore).
class LivingWorldAutoResolveWeaponStore : public SubsystemInterface
{
public:
	LivingWorldAutoResolveWeaponStore();
	virtual ~LivingWorldAutoResolveWeaponStore();

	virtual void init();
	virtual void reset();
	virtual void update();

private:
	UnsignedByte m_unk0x0C[0x20 - 0x0C];	// not recovered yet
};
// The auto-resolve body definitions (TheLivingWorldAutoResolveBodyStore).
class LivingWorldAutoResolveBodyStore : public SubsystemInterface
{
public:
	LivingWorldAutoResolveBodyStore();
	virtual ~LivingWorldAutoResolveBodyStore();

	virtual void init();
	virtual void reset();
	virtual void update();

private:
	UnsignedByte m_unk0x0C[0x20 - 0x0C];	// not recovered yet
};
// The auto-resolve leadership definitions (TheLivingWorldAutoResolveLeadershipStore).
class LivingWorldAutoResolveLeadershipStore : public SubsystemInterface
{
public:
	LivingWorldAutoResolveLeadershipStore();
	virtual ~LivingWorldAutoResolveLeadershipStore();

	virtual void init();
	virtual void reset();
	virtual void update();

private:
	UnsignedByte m_unk0x0C[0x20 - 0x0C];	// not recovered yet
};
// The auto-resolve combat chains (TheLivingWorldAutoResolveCombatChainStore).
class LivingWorldAutoResolveCombatChainStore : public SubsystemInterface
{
public:
	LivingWorldAutoResolveCombatChainStore();
	virtual ~LivingWorldAutoResolveCombatChainStore();

	virtual void init();
	virtual void reset();
	virtual void update();

private:
	UnsignedByte m_unk0x0C[0x20 - 0x0C];	// not recovered yet
};
// The auto-resolve handicaps (TheLivingWorldAutoResolveHandicapStore).
class LivingWorldAutoResolveHandicapStore : public SubsystemInterface
{
public:
	LivingWorldAutoResolveHandicapStore();
	virtual ~LivingWorldAutoResolveHandicapStore();

	virtual void init();
	virtual void reset();
	virtual void update();

private:
	UnsignedByte m_unk0x0C[0x18 - 0x0C];	// not recovered yet
};
// The auto-resolve reinforcement schedules (TheLivingWorldAutoResolveReinforcementScheduleStore).
class LivingWorldAutoResolveReinforcementScheduleStore : public SubsystemInterface
{
public:
	LivingWorldAutoResolveReinforcementScheduleStore();
	virtual ~LivingWorldAutoResolveReinforcementScheduleStore();

	virtual void init();
	virtual void reset();
	virtual void update();

private:
	UnsignedByte m_unk0x0C[0x2C - 0x0C];	// not recovered yet
};
// The auto-resolve resource bonus schedules (TheLivingWorldAutoResolveResourceBonusScheduleStore).
class LivingWorldAutoResolveResourceBonusScheduleStore : public SubsystemInterface
{
public:
	LivingWorldAutoResolveResourceBonusScheduleStore();
	virtual ~LivingWorldAutoResolveResourceBonusScheduleStore();

	virtual void init();
	virtual void reset();
	virtual void update();

private:
	UnsignedByte m_unk0x0C[0x18 - 0x0C];	// not recovered yet
};
// The auto-resolve science purchase point bonus schedules (TheLivingWorldAutoResolveSciencePurchasePointBonusScheduleStore).
class LivingWorldAutoResolveSciencePurchasePointBonusScheduleStore : public SubsystemInterface
{
public:
	LivingWorldAutoResolveSciencePurchasePointBonusScheduleStore();
	virtual ~LivingWorldAutoResolveSciencePurchasePointBonusScheduleStore();

	virtual void init();
	virtual void reset();
	virtual void update();

private:
	UnsignedByte m_unk0x0C[0x18 - 0x0C];	// not recovered yet
};
// The living world player templates (TheLivingWorldPlayerTemplateStore).
class LivingWorldPlayerTemplateStore : public SubsystemInterface
{
public:
	LivingWorldPlayerTemplateStore();
	virtual ~LivingWorldPlayerTemplateStore();

	virtual void init();
	virtual void reset();
	virtual void update();

private:
	UnsignedByte m_unk0x0C[0x18 - 0x0C];	// not recovered yet
};
// The living world AI templates (TheLivingWorldAITemplateStore).
class LivingWorldAITemplateStore : public SubsystemInterface
{
public:
	LivingWorldAITemplateStore();
	virtual ~LivingWorldAITemplateStore();

	virtual void init();
	virtual void reset();
	virtual void update();

private:
	UnsignedByte m_unk0x0C[0x18 - 0x0C];	// not recovered yet
};
// The living world region effects managers (TheLivingWorldRegionEffectsManagerStore).
class LivingWorldRegionEffectsManagerStore : public SubsystemInterface
{
public:
	LivingWorldRegionEffectsManagerStore();
	virtual ~LivingWorldRegionEffectsManagerStore();

	virtual void init();
	virtual void reset();
	virtual void update();

private:
	UnsignedByte m_unk0x0C[0x20 - 0x0C];	// not recovered yet
};

extern LivingWorldAutoResolveArmorStore *TheLivingWorldAutoResolveArmorStore;
extern LivingWorldAutoResolveWeaponStore *TheLivingWorldAutoResolveWeaponStore;
extern LivingWorldAutoResolveBodyStore *TheLivingWorldAutoResolveBodyStore;
extern LivingWorldAutoResolveLeadershipStore *TheLivingWorldAutoResolveLeadershipStore;
extern LivingWorldAutoResolveCombatChainStore *TheLivingWorldAutoResolveCombatChainStore;
extern LivingWorldAutoResolveHandicapStore *TheLivingWorldAutoResolveHandicapStore;
extern LivingWorldAutoResolveReinforcementScheduleStore *TheLivingWorldAutoResolveReinforcementScheduleStore;
extern LivingWorldAutoResolveResourceBonusScheduleStore *TheLivingWorldAutoResolveResourceBonusScheduleStore;
extern LivingWorldAutoResolveSciencePurchasePointBonusScheduleStore *TheLivingWorldAutoResolveSciencePurchasePointBonusScheduleStore;
extern LivingWorldPlayerTemplateStore *TheLivingWorldPlayerTemplateStore;
extern LivingWorldAITemplateStore *TheLivingWorldAITemplateStore;
extern LivingWorldRegionEffectsManagerStore *TheLivingWorldRegionEffectsManagerStore;

#endif
