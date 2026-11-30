// LivingWorldObservers.h: the listener interfaces of the War of the Ring logic and the two global registries.
//
// Every interface is a table of empty virtual callbacks (the retail bodies fold into the shared `ret 4`, `ret 8`
// and `ret 0xC` stubs) with no virtual destructor; the inline destructor only restores the table. The ledger
// numbers the interfaces by the order in which LivingWorldScoreKeeper derives from them and spells unnamed
// callbacks eventN_M (interface N, slot M); the names below follow that scheme where no better name is attested.
//  0 LivingWorldTurnObserver (its own header)   LivingWorldLogic list at +0x1C
//  1 LivingWorldBuildingObserver                global registry TheLivingWorldBuildingObservers
//  2 LivingWorldAutoResolveEventObserver        LivingWorldLogic list at +0x2C
//  3 LivingWorldRTSEventObserver                LivingWorldLogic list at +0x3C
//  4 LivingWorldRegionObserver                  global registry TheLivingWorldRegionObservers
//  5 LivingWorldPlayerObserver                  each LivingWorldPlayer's list at +0x04
//  6 LivingWorldLogicObserver                   LivingWorldLogic list at +0x4C
// LivingWorldLogic's other lists: +0x5C RegionAwardDisputeObserver (the strategic UI's resolve-battles behaviour
// registers there), +0x6C LivingWorldRetreatObserver, +0x7C LivingWorldObserver (LivingWorldManager registers
// its observer base there).
#pragma once
#ifndef BFME2_LIVINGWORLDOBSERVERS_H
#define BFME2_LIVINGWORLDOBSERVERS_H

#include "Common/GameType.h"
#include "GameLogic/ListenerList.h"
#include "GameLogic/LivingWorldTurnObserver.h"

class LivingWorldBattle;
class LivingWorldBuilding;
class LivingWorldLogic;
class LivingWorldPlayer;
class LivingWorldRegion;
class RegionAwardDispute;
struct LivingWorldEvaEvent;

// Interface 1: four callbacks taking one, one, one and two arguments.
class LivingWorldBuildingObserver
{
public:
	virtual void event1_0(LivingWorldBuilding *building) {}
	virtual void event1_1(LivingWorldBuilding *building) {}
	virtual void event1_2(LivingWorldBuilding *building) {}
	virtual void event1_3(const LivingWorldBuilding *building, Int arg) {}
	~LivingWorldBuildingObserver() {}
};

// Interface 2: three callbacks with three arguments each, posted by the auto-resolve session.
class LivingWorldAutoResolveEventObserver
{
public:
	virtual void event2_0(LivingWorldLogic *logic, LivingWorldBattle *battle, Int arg) {}
	virtual void event2_1(LivingWorldLogic *logic, LivingWorldBattle *battle, Int arg) {}
	virtual void OnLivingWorldAutoResolveBattleCompleted(LivingWorldLogic *logic, LivingWorldBattle *battle, Int arg) {}
	~LivingWorldAutoResolveEventObserver() {}
};

// Interface 3: two callbacks; slot 1 is posted when a tactical (RTS) battle completes.
class LivingWorldRTSEventObserver
{
public:
	virtual void event3_0(LivingWorldLogic *logic, Int arg) {}
	virtual void event3_1(LivingWorldLogic *logic, LivingWorldBattle *battle) {}
	~LivingWorldRTSEventObserver() {}
};

// Interface 4: four callbacks taking three, three, two and two arguments.
class LivingWorldRegionObserver
{
public:
	virtual void OnRegionChangedOwnership(LivingWorldRegion *region, Int oldOwnerID, Int newOwnerID) {}
	virtual void event4_1(LivingWorldRegion *region, Int arg1, Int arg2) {}
	virtual void event4_2(LivingWorldRegion *region, Int arg) {}
	virtual void event4_3(LivingWorldRegion *region, Int arg) {}
	~LivingWorldRegionObserver() {}
};

// Interface 5: slot 0 reports a defeated player, slot 1 a region the player unified, slot 2 an announcement.
class LivingWorldPlayerObserver
{
public:
	virtual void event5_0(const LivingWorldPlayer *player) {}
	virtual void event5_1(const LivingWorldPlayer *player, LivingWorldRegion *region, LivingWorldRegion *other) {}
	virtual void event5_2(const LivingWorldPlayer *player, const LivingWorldEvaEvent *event, LivingWorldRegion *region) {}
	virtual void event5_3(const LivingWorldPlayer *player) {}
	~LivingWorldPlayerObserver() {}
};

// Interface 6: two one-argument callbacks; slot 1 is posted when the campaign game ends.
class LivingWorldLogicObserver
{
public:
	virtual void event6_0(LivingWorldLogic *logic) {}
	virtual void event6_1(LivingWorldLogic *logic) {}
	~LivingWorldLogicObserver() {}
};

// Posted (slot 0) when LivingWorldLogic files a new region award dispute.
class RegionAwardDisputeObserver
{
public:
	virtual void onRegionAwardDispute(LivingWorldLogic *logic, RegionAwardDispute *dispute) {}
	~RegionAwardDisputeObserver() {}
};

// Posted (slot 0) when a player's armies retreat out of a battle.
class LivingWorldRetreatObserver
{
public:
	virtual void onArmiesRetreated(LivingWorldLogic *logic, LivingWorldPlayer *player, LivingWorldBattle *battle) {}
	~LivingWorldRetreatObserver() {}
};

// Receives War of the Ring events; the base body is empty.
class LivingWorldObserver
{
public:
	virtual void onLivingWorldEvent(int event, int arg1, int arg2, int arg3);
};

extern ListenerList<LivingWorldBuildingObserver> TheLivingWorldBuildingObservers;
extern ListenerList<LivingWorldRegionObserver> TheLivingWorldRegionObservers;

#endif
