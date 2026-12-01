// CastleBehaviorModuleData.h: the INI data of CastleBehavior. SIZE 0x78.
// Target facts: ModuleFactory registers the module with operator new 0x78 and
// constructor RVA 0x0039A027; buildFieldParse RVA 0x0039ABC5 adds VA 0x00BF00A0
// (FoundationAIUpdateModuleData's table) and then VA 0x00C1ABA0, whose 23 entries
// name every member below. The constructor stores +0x08/+0x0C before the table
// pointer, the shape of an inlined base constructor. +0x50, +0x5C and +0x68 are
// filled by the parsers at 0x0039A4FC (PreBuiltList: a name and an index),
// 0x0039A565 (FactionDecal: two names and a Real) and 0x0039981E
// (CastleToUnpackForFaction: a side's name key, a template name and two counts).
#pragma once
#ifndef BFME2_CASTLE_BEHAVIOR_MODULE_DATA_H
#define BFME2_CASTLE_BEHAVIOR_MODULE_DATA_H

#include <stddef.h>
#include "Common/GameType.h"
#include "Common/AsciiString.h"
#include "Common/Vector.h"
#include "GameLogic/Module/FoundationAIUpdateModuleData.h"
#include "GameLogic/ObjectFilter.h"
#include <map>

class INI;
class MultiIniFieldParse;
class FXList;
class Player;
class Coord3D;
class ThingTemplate;
class Object;
enum LegalBuildCode;

// One PreBuiltList entry: a template and the foundation index it goes to. No constructor: the
// parser 0x0039A4FC nulls only the name of its local. Its implicit destructor is the folded
// `jmp releaseBuffer` 0x0048BA39.
struct CastlePreBuiltEntry
{
	AsciiString m_templateName;		// 0x0
	Int m_foundationIndex;			// 0x4
};
// SIZE 0x8

// One FactionDecal entry: the faction's name, the decal it gets and its value.
struct CastleFactionDecal
{
	AsciiString m_factionName;		// 0x0
	AsciiString m_decalName;		// 0x4
	Real m_value;					// 0x8
};
// SIZE 0xC

// One CastleToUnpackForFaction entry: the castle template a side unpacks, what it costs
// (CastleBehavior 0x00396B25 withdraws it) and a count limit (0x003970E7 compares the
// player's count with it).
struct CastleUnpackForFaction
{
	CastleUnpackForFaction() : m_cost(0), m_maxCount(0) {}

	AsciiString m_templateName;		// 0x0
	UnsignedInt m_cost;				// 0x4
	UnsignedInt m_maxCount;			// 0x8
};
// SIZE 0xC

class CastleBehaviorModuleData : public FoundationAIUpdateModuleData
{
public:
	CastleBehaviorModuleData();
	// The destructor 0x0039A1CA is the implicit one: it stores no table pointer of its own on entry,
	// as compiler-generated destructors do not.
	static void buildFieldParse(MultiIniFieldParse &parse);
	static ModuleData *friend_newModuleData(INI *ini);

	// Table 0x00C1A858 differs from ModuleData's in two slots: 5 is the shared `mov al,1; ret`
	// and 27 the shared `mov eax,ecx; ret`.
	virtual Bool slot05() const { return true; }
	virtual const void *slot27() const { return this; }

	// 0x00396A5C: the name key of the castle template this side unpacks (CastleToUnpackForFaction),
	// or of "kq" when the side has no entry or there is no player.
	NameKeyType getCastleTemplateKey(Player *player) const;
	// The INI parsers of the three lists: 0x0039A4FC (PreBuiltList), 0x0039A565 (FactionDecal)
	// and 0x0039981E (CastleToUnpackForFaction: a side's name, a template name and up to two counts).
	static void parsePreBuiltList(INI *ini, void *instance, void *store, const void *userData);
	static void parseFactionDecal(INI *ini, void *instance, void *store, const void *userData);
	static void parseCastleToUnpackForFaction(INI *ini, void *instance, void *store, const void *userData);
	// TheBuildAssistant's isLocationLegalToBuild with option 0x100 added and no player.
	// CastleBehavior::buildCastleStructure calls it with ecx = its module data and the callee pops
	// five arguments, so it is a member of the module data that does not use this.
	LegalBuildCode isLocationLegalToBuild(const Coord3D *pos, const ThingTemplate *tmpl, Real angle,
		UnsignedInt options, Object *builder) const;

	AsciiString m_preBuiltPlyr;								// +0x10 PreBuiltPlyr
	AsciiString m_decalName;								// +0x14 DecalName
	Real m_decalSize;										// +0x18 DecalSize
	Real m_fadeTime;										// +0x1C FadeTime
	Real m_unpackDelayTime;									// +0x20 UnpackDelayTime
	Real m_buildTime;										// +0x24 BuildTime
	Real m_scanDistance;									// +0x28 ScanDistance
	Real m_maxCastleRadius;									// +0x2C MaxCastleRadius
	ObjectFilter m_filterValidOwnedEntries;					// +0x30 FilterValidOwnedEntries
	ObjectFilter m_filterCrew;								// +0x34 FilterCrew
	UnsignedInt m_crewPrepareTime;							// +0x38 CrewPrepareTime (frames)
	Bool m_instantUnpack;									// +0x3C InstantUnpack
	Bool m_keepDeathKillsEverything;						// +0x3D KeepDeathKillsEverything
	Bool m_summoned;										// +0x3E Summoned
	UnsignedInt m_crewPrepareInterval;						// +0x40 CrewPrepareInterval (frames)
	const FXList *m_crewPrepareFX;							// +0x44 CrewPrepareFX
	const FXList *m_crewReleaseFX;							// +0x48 CrewReleaseFX
	Int m_evaEnemyCastleSightedEvent;						// +0x4C EvaEnemyCastleSightedEvent
	_STL::vector<CastlePreBuiltEntry> m_preBuiltList;		// +0x50 PreBuiltList
	_STL::vector<CastleFactionDecal> m_factionDecal;		// +0x5C FactionDecal
	_STL::map<NameKeyType, CastleUnpackForFaction> m_castleToUnpackForFaction;	// +0x68 CastleToUnpackForFaction, by the side's name key
	Bool m_disableStructureRotation;						// +0x74 DisableStructureRotation
	Bool m_transferFoundationHealthToCastleUponUnpack;		// +0x75 TransferFoundationHealthToCastleUponUnpack
};
// SIZE 0x78
typedef char CastleBehaviorModuleData_size[(sizeof(CastleBehaviorModuleData) == 0x78) ? 1 : -1];
typedef char CastleBehaviorModuleData_off_preBuiltPlyr[(offsetof(CastleBehaviorModuleData, m_preBuiltPlyr) == 0x10) ? 1 : -1];
typedef char CastleBehaviorModuleData_off_crewPrepareFX[(offsetof(CastleBehaviorModuleData, m_crewPrepareFX) == 0x44) ? 1 : -1];
typedef char CastleBehaviorModuleData_off_factionDecal[(offsetof(CastleBehaviorModuleData, m_factionDecal) == 0x5C) ? 1 : -1];

#endif
