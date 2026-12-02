// StaticNameKey: a name key interned on first use (a key at +0 and the name pointer at +4).
// Target facts: key() 0x00148F5E (the map spells it ?key@StaticNameKey@@QBE?AW4NameKeyType@@XZ) is called with
// the object as `this` and no argument; PlayerList::newGame 0x002A8008 calls it on the five name keys below and
// passes the result to Dict::getAsciiString / getBool. SIZE 8.
#pragma once
#ifndef BFME2_STATICNAMEKEY_H
#define BFME2_STATICNAMEKEY_H

#include "Common/GameType.h"

class StaticNameKey
{
public:
	StaticNameKey(const char *p) : m_key(NAMEKEY_INVALID), m_name(p) {}	// Zero Hour's
	NameKeyType key() const;			// 0x00148F5E
	inline operator NameKeyType() const { return key(); }	// Zero Hour's: lets a StaticNameKey stand for its NameKeyType

private:
	NameKeyType m_key;					// +0x00
	const char *m_name;					// +0x04
};
// SIZE 0x8

// Retail's static name keys (VA 0x00DBDE24, 0x00DBDE2C, 0x00DBDE4C, 0x00DBDE54, 0x00DBDE8C). The map types
// playerIsHuman, playerEnemies and playerAllies as a placeholder class and the other two as const StaticNameKey.
extern const StaticNameKey TheKey_playerName;			// 0x00DBDE24
extern StaticNameKey TheKey_playerIsHuman;				// 0x00DBDE2C
extern StaticNameKey TheKey_playerEnemies;				// 0x00DBDE4C
extern StaticNameKey TheKey_playerAllies;				// 0x00DBDE54
extern const StaticNameKey TheKey_multiplayerIsLocal;	// 0x00DBDE8C
extern const StaticNameKey TheKey_InitialCameraPosition;	// 0x00DBDF24 (the waypoint the camera starts on; GameLogic 0x00248278)
extern StaticNameKey TheKey_weather;					// 0x00DBDEB4 (WorldHeightMap::ParseWorldDictDataChunk)
extern const StaticNameKey TheKey_cameraYawAngle;		// the world dictionary's saved camera yaw (GameClient::xfer)
extern const StaticNameKey TheKey_playerColor;			// 0x00DBDE64 (Player::setColorsFromDict 0x002A9ACC)
extern const StaticNameKey TheKey_playerNightColor;		// 0x00DBDE6C
// Named by the name pointers of their static records (Zero Hour's WellKnownKeys); the observer side 0x0023E0C7 uses them.
extern const StaticNameKey TheKey_playerDisplayName;		// 0x00DBDE3C
extern const StaticNameKey TheKey_playerFaction;			// 0x00DBDE44
extern const StaticNameKey TheKey_multiplayerStartIndex;	// 0x00DBDE7C
extern const StaticNameKey TheKey_teamName;				// 0x00DBD9F4
extern const StaticNameKey TheKey_teamOwner;				// 0x00DBD9FC
extern const StaticNameKey TheKey_teamIsSingleton;		// 0x00DBDA04
// Team template keys, named by their records' name strings (Zero Hour's WellKnownKeys); TeamTemplateInfo::loadFromDict reads them.
extern const StaticNameKey TheKey_teamUnitType1;
extern const StaticNameKey TheKey_teamUnitMinCount1;
extern const StaticNameKey TheKey_teamUnitMaxCount1;
extern const StaticNameKey TheKey_teamUnitExperienceLevel1;
extern const StaticNameKey TheKey_teamUnitUpgradeList1;
extern const StaticNameKey TheKey_teamUnitType2;
extern const StaticNameKey TheKey_teamUnitMinCount2;
extern const StaticNameKey TheKey_teamUnitMaxCount2;
extern const StaticNameKey TheKey_teamUnitExperienceLevel2;
extern const StaticNameKey TheKey_teamUnitUpgradeList2;
extern const StaticNameKey TheKey_teamUnitType3;
extern const StaticNameKey TheKey_teamUnitMinCount3;
extern const StaticNameKey TheKey_teamUnitMaxCount3;
extern const StaticNameKey TheKey_teamUnitExperienceLevel3;
extern const StaticNameKey TheKey_teamUnitUpgradeList3;
extern const StaticNameKey TheKey_teamUnitType4;
extern const StaticNameKey TheKey_teamUnitMinCount4;
extern const StaticNameKey TheKey_teamUnitMaxCount4;
extern const StaticNameKey TheKey_teamUnitExperienceLevel4;
extern const StaticNameKey TheKey_teamUnitUpgradeList4;
extern const StaticNameKey TheKey_teamUnitType5;
extern const StaticNameKey TheKey_teamUnitMinCount5;
extern const StaticNameKey TheKey_teamUnitMaxCount5;
extern const StaticNameKey TheKey_teamUnitExperienceLevel5;
extern const StaticNameKey TheKey_teamUnitUpgradeList5;
extern const StaticNameKey TheKey_teamUnitType6;
extern const StaticNameKey TheKey_teamUnitMinCount6;
extern const StaticNameKey TheKey_teamUnitMaxCount6;
extern const StaticNameKey TheKey_teamUnitExperienceLevel6;
extern const StaticNameKey TheKey_teamUnitUpgradeList6;
extern const StaticNameKey TheKey_teamUnitType7;
extern const StaticNameKey TheKey_teamUnitMinCount7;
extern const StaticNameKey TheKey_teamUnitMaxCount7;
extern const StaticNameKey TheKey_teamUnitExperienceLevel7;
extern const StaticNameKey TheKey_teamUnitUpgradeList7;
extern const StaticNameKey TheKey_teamHome;
extern const StaticNameKey TheKey_teamOnCreateScript;
extern const StaticNameKey TheKey_teamOnIdleScript;
extern const StaticNameKey TheKey_teamEventsList;
extern const StaticNameKey TheKey_teamInitialIdleSeconds;
extern const StaticNameKey TheKey_teamOnUnitDestroyedScript;
extern const StaticNameKey TheKey_teamOnDestroyedScript;
extern const StaticNameKey TheKey_teamDestroyedThreshold;
extern const StaticNameKey TheKey_teamEnemySightedScript;
extern const StaticNameKey TheKey_teamAllClearScript;
extern const StaticNameKey TheKey_teamAutoReinforce;
extern const StaticNameKey TheKey_teamIsAIRecruitable;
extern const StaticNameKey TheKey_teamIsBaseDefense;
extern const StaticNameKey TheKey_teamIsPerimeterDefense;
extern const StaticNameKey TheKey_teamAggressiveness;
extern const StaticNameKey TheKey_teamTransportsReturn;
extern const StaticNameKey TheKey_teamAvoidThreats;
extern const StaticNameKey TheKey_teamAttackCommonTarget;
extern const StaticNameKey TheKey_teamMaxInstances;
extern const StaticNameKey TheKey_teamProductionCondition;
extern const StaticNameKey TheKey_teamProductionPriority;
extern const StaticNameKey TheKey_teamProductionPrioritySuccessIncrease;
extern const StaticNameKey TheKey_teamProductionPriorityFailureDecrease;
extern const StaticNameKey TheKey_teamTransport;
extern const StaticNameKey TheKey_teamReinforcementOrigin;
extern const StaticNameKey TheKey_teamStartsFull;
extern const StaticNameKey TheKey_teamTransportsExit;
extern const StaticNameKey TheKey_teamVeterancy;
extern const StaticNameKey TheKey_teamExecutesActionsOnCreate;
extern const StaticNameKey TheKey_teamGenericScriptHook;
extern const StaticNameKey TheKey_teamType;
extern StaticNameKey TheKey_playerHandicap;
extern const StaticNameKey TheKey_playerIsPreorder;
extern StaticNameKey TheKey_livingWorldPlayerID;

// Map object property keys (Zero Hour's WellKnownKeys); Object::updateObjValuesFromMapProperties reads them.
extern const StaticNameKey TheKey_objectName;
extern const StaticNameKey TheKey_objectInitialHealth;
extern const StaticNameKey TheKey_objectPrototypeScale;
extern const StaticNameKey TheKey_objectMaxHPs;
extern const StaticNameKey TheKey_objectEnabled;
extern const StaticNameKey TheKey_objectIndestructible;
extern const StaticNameKey TheKey_objectUnsellable;
extern const StaticNameKey TheKey_objectTargetable;
extern const StaticNameKey TheKey_objectPowered;
extern const StaticNameKey TheKey_objectEventsList;
extern const StaticNameKey TheKey_objectAggressiveness;
extern const StaticNameKey TheKey_objectInitialStance;
extern const StaticNameKey TheKey_objectVisualRange;
extern const StaticNameKey TheKey_objectShroudClearingDistance;
extern const StaticNameKey TheKey_objectRecruitableAI;
extern const StaticNameKey TheKey_objectSelectable;
extern const StaticNameKey TheKey_objectTime;
extern const StaticNameKey TheKey_objectWeather;
extern const StaticNameKey TheKey_objectStoppingDistance;
extern const StaticNameKey TheKey_objectGrantUpgrade;
extern const StaticNameKey TheKey_objectExperienceLevel;

#endif
