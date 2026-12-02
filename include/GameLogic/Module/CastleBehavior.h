// CastleBehavior.h: the module that owns a castle plot's structure, its packed
// state and the objects built inside it. SIZE 0xAC (CastleBehavior::friend_newModuleInstance 0x0024AA5E allocates 0xAC).
// Target facts: ctor 0x003983D4 runs FoundationAIUpdate's ctor, then the
// CreateModuleInterface at +0x30 (pure table 0x0084EF80), then its own five tables
// (primary 0x0081A780, the dtor 0x0039857D restores them). Members follow that
// dtor's teardown: five vectors at +0x50/+0x5C/+0x68/+0x74/+0x80, the set at
// +0x8C, the AsciiString at +0x98 and the map at +0xA0. onCapture 0x00396A17 is
// slot 9 of the primary table, getCampDiameter 0x00396E92 reads the module
// data's camp-diameter vector at +0x5C.
// Member names: canUnpack 0x00395F57 logs "m_needInstantBuild=%d, m_currentState=%d,
// checkTimer=%d, m_timer=%g" from +0x3C, +0x34 and +0x40. registerOwnedObject 0x003986EF
// sorts each new object by its template's KindOf: CASTLE_KEEP into +0x38, BASE_DEFENSE_FOUNDATION
// into +0x74, BASE_FOUNDATION or WALL_UPGRADE into +0x50, objects both module-data filters
// (FilterValidOwnedEntries, FilterCrew) accept into +0x68 and the rest into +0x5C; it moves
// +0x4C onto the keep's paid build cost. unpack 0x00399959 stores the frame in +0x48 and the
// nearest living-world army ID in +0x9C; DoXfer 0x003994C5 transfers +0x9C through
// XferLivingWorldArmyID.
#pragma once
#ifndef BFME2_CASTLEBEHAVIOR_H
#define BFME2_CASTLEBEHAVIOR_H

#include <stddef.h>
#include "Common/GameType.h"
#include "Common/AsciiString.h"
#include "Common/Vector.h"
#include <set>
#include <map>
#include "GameLogic/Module/FoundationAIUpdate.h"
#include "GameLogic/Module/CreateModule.h"
#include "GameLogic/Module/CastleBehaviorModuleData.h"

class Thing;
class ModuleData;
class Player;
class Object;
class DamageInfo;
class PolygonTrigger;
class BuildListInfo;
class UpgradeTemplate;

class ObjectTypes;
class ModelConditionFlags;

class CastleBehavior : public FoundationAIUpdate, public CreateModuleInterface
{
public:
	CastleBehavior(Thing *thing, const ModuleData *moduleData);
	virtual ~CastleBehavior();

	virtual CreateModuleInterface *getCreate() { return this; }

	// CreateModuleInterface at +0x30 (table 0x0081A680).
	virtual void onCreate();
	virtual void onBuildComplete();
	virtual void vslot02() {}
	virtual Bool shouldDoOnBuildComplete() const { return true; }

	virtual void onCapture(Player *oldPlayer, Player *newPlayer);
	virtual NameKeyType getModuleNameKey() const;

	Real getCampDiameter(const Player *player);
	// The ledger spells the result void *: the army key of the owner's nearest object that has a living world army ID,
	// or NULL.
	void *GetArmyIDFromClosestObject();
	// Behavior slot 45 resolves the loaded side at the owner position.
	virtual void mapLoadPostProcess(const Dict *properties);
	// Snapshot slot 1 at 0x003956E8 also removes the owner from the pathfinder when the castle state at +0x34 is nonzero.
	virtual void loadPostProcess();
	virtual UpdateSleepTime update();
	virtual void slot46(Int armyID);	// BehaviorModuleInterface slot 46 (0x00397791): the living-world army ID, also set on every owned object

	// BehaviorModuleInterface slot 46 (the table stored at +0xC): stores the living-world army ID at +0x9C and passes
	// it to the keep and every owned object.
	virtual void slot46(Int armyID);

	void registerOwnedObject(Object *object);
	void teleportStragglersFromWallToGround(Bool filter);
	Int apply(Int (__cdecl *check)(Object *, Int), Int argument);
	void rva00398E4A(DamageInfo *damageInfo);	// Records the frame for every player in the damage's source mask (+0xA0)
	static NameKeyType rva0003955DA();
	static Module *rva000395708(Object *object);	// The object's CastleMemberBehavior

	// The pack and unpack commands (Object::doCommandButton) ask these first.
	Bool rva0039718B(Player *player);	// the player owns the castle and can afford its unpack cost
	Bool rva00395686(Player *player, ThingTemplate *castleTemplate);	// the player owns the castle and can afford the template

	void playEvaEventsForCastlePacking();
	Bool checkForAutoPack();
	Object *buildCastleStructure(BuildListInfo *info, Bool flag);

	// The +0x80 vector's clear: retail calls it as a member on this (0x00397E50),
	// unlink-then-delete per entry. Its row belongs to a placeholder class.
	void clearPackedList();

	Bool rva003977F6(ObjectTypes *types);		// Does any owned or packed object's template belong to the list
	void rva0039792B();						// Adds the owned and packed objects to the pathfinder map
	void rva00395EB8(Object *object);			// Releases a crew member: no producer, enabled, status bits 3, 0x4F and 5 cleared
	void rva00395F0B(Object *object);			// Holds a crew member: the castle owner as producer, disabled, status bits 3 and 0x4F set
	Bool rva003962E7(Int playerIndex, Int);	// Has a player other than playerIndex damaged the castle (+0xA0)
	Object *rva00397429(const AsciiString &templateName);	// The nearest object of that template
	void rva00397B03(ObjectStatusTypes status, Bool set);	// Sets a status on the keep and the +0x5C structures

	// Unpacking: the state is 4 once the castle stands (0x0039567C, the command button and
	// message handlers ask it); 0x00395686 asks whether the player owns the plot and can pay
	// for the template, 0x0039561F and 0x00396B25 withdraw the template's or the side's
	// default castle's price and remember it in +0x4C.
	Bool isUnpacked() const;
	Bool canPlayerUnpackTemplate(Player *player, const ThingTemplate *tmpl);
	Int chargeUnpackCost(const ThingTemplate *tmpl);
	void chargeDefaultUnpackCost();
	Real getUnpackReadyPercent() const;		// 0x00395A82: how far the unpack delay has run while packed
	Real getMaxCastleRadius() const;		// 0x00395A60: MaxCastleRadius, 0 without module data
	NameKeyType getCastleTemplateKey();		// 0x00396B0D: the module data's key for the controlling player

	// The castle's dynamic trigger areas (+0x80).
	Int getNumPackTriggers() const { return m_packTriggers.size(); }	// out-of-line copy 0x003959A3
	PolygonTrigger *getPackTrigger(UnsignedInt index);					// 0x00395E53: NULL past the end
	void makeTriggerName(AsciiString *name, Int index);				// 0x00395E19: "Dynamic_<template>_of_id_<id>_at_index_<index>"

	const CastleBehaviorModuleData *getCastleModuleData() const { return (const CastleBehaviorModuleData *)getModuleData(); }

	// canUnpack 0x00395F57 logs "::canUnpack()"; the CAMP log lines name isPlayerAllowedToCapture 0x00397EAC
	// and isPlayerAllowedToPackOrUnpack 0x00397F45.
	Bool canUnpack(Bool checkTimer);
	Bool isPlayerAllowedToCapture(Player *player, Int reason);
	Bool isPlayerAllowedToPackOrUnpack(Player *player, Int reason);
	Bool hasCastleForPlayerSide(Player *player, Int);	// 0x003973EB: the side has a CastleToUnpackForFaction entry
	Int getUnpackCost(Player *player);					// 0x003970E7: the side's cost, 99999999 under the entry's count limit
	Bool canPlayerAffordUnpack(Player *player);			// 0x0039718B
	void initiateUnpack(Bool instant, const ThingTemplate *tmpl);
	Object *createOwnedObject(const ThingTemplate *tmpl);	// 0x0039947A: builds through the foundation interface and registers it

	// Foundations: whether a foundation (a defense one for an FS_BASE_DEFENSE template) is free while
	// unpacked (0x003971BF), and how many hold a structure (0x00397238, 0x0039727A, 0x003972BC).
	Bool hasFreeFoundation(const ThingTemplate *tmpl);
	Int countBuiltFoundations();
	Int countBuiltDefenseFoundations();
	Int countAllBuiltFoundations();
	void setArmyIDOnObjects(_STL::vector<ObjectID> *ids, Int armyID);	// 0x00397756

	// The +0x80 triggers' callbacks: an object entering gets INSIDE_CASTLE and joins +0x8C, one leaving
	// (0x00396E4A) loses both.
	void onTriggerExited(Object *object);

	// 0x003979FB: clears and sets model conditions on the keep and the +0x5C structures, refreshes their drawables
	// and tells their CastleMemberBehavior (for its build sound).
	void clearAndSetModelConditionFlags(const ModelConditionFlags &clearFlags, const ModelConditionFlags &setFlags);
	// 0x00397D0A: frees the crew (+0x68) from the castle, killing them or ending their enraged and lifetime updates
	// (with CrewReleaseFX), then empties the list.
	void releaseCrew(Bool killCrew);
	// Building on the foundations: 0x00397FEB on one foundation (unless it holds a structure, or its member's
	// structure stands and force is off), 0x003980BF on the index'th (or, for -2, the first that takes it),
	// 0x0039815B on the closest (mode 0) or farthest (mode 1) free one.
	static Object *buildOnFoundation(ObjectID keepID, ObjectID foundationID, const ThingTemplate *tmpl, Bool force);
	Object *buildOnFoundationIndex(const ThingTemplate *tmpl, Int index, Bool force);
	Object *buildOnClosestFoundation(const ThingTemplate *tmpl, const Coord3D *pos, Int mode);

	// The state machine update 0x0039AA0E runs: 0 packed (instant unpack, capture by the players
	// nearby: 0x00398E9A), 1 unpack requested, 2 unpacking (FadeTime), 3 building (BuildTime),
	// 4 unpacked (auto pack, else the crew: 0x00398BC7), 5 packing (then 0x0039A7D6, which logs
	// "Packed(aka:DIE)").
	void unpack(Bool instant);
	// Builds and registers every structure of the side's castle build list (SidesList); unpack runs it with
	// the controlling player's score keeper off for a castle nobody produced.
	void buildStructuresFromBuildList(Bool instant);
	// One dynamic trigger area per polygon of the castle template's list (SidesList); xfer rebuilds them on load.
	void createPackTriggers();
	Bool checkForInstantUnPack();
	void initiatePack();
	void pack();
	void updateCapture();
	void updateCrew();
	void moveObjectsAwayFrom(Object *object);	// 0x0039A270: orders the units around the object out of its footprint
	// Whether the ID is the keep's, an object inside the castle (+0x8C), a structure's or a crew member's
	// (Weapon asks it).
	Bool isPartOfCastle(ObjectID id);

protected:
	virtual const char *GetSnapshotName() const;
	virtual void xfer(Xfer *xfer);

public:
	Int m_currentState;							// 0x34 (canUnpack's log: m_currentState)
	ObjectID m_castleKeepID;					// 0x38 the CASTLE_KEEP object
	Bool m_needInstantBuild;					// 0x3C (canUnpack's log: m_needInstantBuild)
	Bool m_keepLost;							// 0x3D the keep is gone, dead or unbuilt (checkForAutoPack 0x003975B7; true at construction)
	Real m_timer;								// 0x40 (canUnpack's log: m_timer)
	Bool m_44;									// 0x44 set by a WALK_ON_TOP_OF_WALL structure
	UnsignedInt m_unpackFrame;					// 0x48 the frame unpack ran
	Real m_paidBuildCost;						// 0x4C moved onto the keep's paid build cost
	_STL::vector<ObjectID> m_foundationIDs;		// 0x50 BASE_FOUNDATION and WALL_UPGRADE objects
	_STL::vector<ObjectID> m_structureIDs;		// 0x5C the other structures
	_STL::vector<ObjectID> m_crewIDs;			// 0x68 objects the crew filters accept
	_STL::vector<ObjectID> m_defenseFoundationIDs;	// 0x74 BASE_DEFENSE_FOUNDATION objects
	_STL::vector<PolygonTrigger *> m_packTriggers;	// 0x80
	_STL::set<ObjectID> m_objectsInside;		// 0x8C objects inside the castle's triggers
	AsciiString m_unpackTemplateName;			// 0x98 the template initiateUnpack asked for
	Int m_livingWorldArmyID;					// 0x9C
	_STL::map<Int, UnsignedInt> m_lastDamageFrames;	// 0xA0 frame of each player's last damage, by player index
};
// SIZE 0xAC
typedef char CastleBehavior_size[(sizeof(CastleBehavior) == 0xAC) ? 1 : -1];
typedef char CastleBehavior_off_currentState[(offsetof(CastleBehavior, m_currentState) == 0x34) ? 1 : -1];
typedef char CastleBehavior_off_lastDamageFrames[(offsetof(CastleBehavior, m_lastDamageFrames) == 0xA0) ? 1 : -1];

#endif
