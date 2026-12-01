// The horde's formation and movement configuration extends the transport data.
// Target facts: the constructor is 0x00475C9A, the destructor 0x00475942 and the field table
// s_hordeContainFieldTable (buildFieldParse 0x00475927 adds it after TransportContainModuleData's). Offsets and
// types below are the table entries' (the parse function stores the type: parseBool -> Bool, parseReal -> Real,
// parseDurationUnsignedInt -> UnsignedInt, parseAsciiStringVector -> vector<AsciiString>, ...); names are the
// INI tokens. The constructor's stores give the defaults and the containers (vectors, the list, the two sets).
#pragma once

#include <stddef.h>
#include <list>
#include <set>
#include <vector>
#include "Common/Coord2D.h"
#include "Common/Rva002390CB.h"
#include "GameLogic/Module/TransportContainModuleData.h"

class HordeContainSplitEntry;
class HordeContainUnitSlot;
class HordeMeleeBehaviorFactory;

// One Position of a RankInfo line (16 bytes): the member's offset in the formation, then the rank and the
// position index of the member it follows ("Leader <rank> <index>"; -1 without a Leader token).
struct HordeContainRankPosition
{
	Coord2D m_pos;			// +0x0
	Int m_leaderRank;		// +0x8
	Int m_leaderIndex;		// +0xC
};

// One RankInfo line (parseRankInfo 0x0047414D news 0x38 bytes; the constructor is 0x0046F12A, the map's
// ??0HordeContainRankInfo, and the destructor 0x004703E0). findRankInfo (0x00469294) finds the entry whose rank
// matches, 0x0046AF12 hands its unit type to ThingFactory::findTemplate.
class HordeContainRankInfo
{
public:
	HordeContainRankInfo();

	Int m_rank;										// +0x00 RankNumber
	AsciiString m_unitType;							// +0x04 UnitType
	_STL::vector<HordeContainRankPosition> m_positions;	// +0x08 Position (one per token)
	WeaponSetFlags m_grantedWeaponCondition;		// +0x14 GrantedWeaponCondition (0x002C8C06, BitFlags<104>)
	WeaponSetFlags m_revokedWeaponCondition;		// +0x24 RevokedWeaponCondition
	Bool m_hasWeaponConditions;						// +0x34 set by either condition token
};
typedef char HordeContainRankInfo_size[(sizeof(HordeContainRankInfo) == 0x38) ? 1 : -1];

// One ComboHorde line ("Target:<name> Result:<name> [InitiateVoice:<sound>]"; parseHordeContainComboHorde
// 0x0046F39E news 0x10 bytes, constructor 0x00469D50, destructor 0x00469D86).
class HordeContainComboHorde
{
public:
	AsciiString m_target;			// +0x0 Target
	AsciiString m_result;			// +0x4 Result
	Rva002390CB m_initiateVoice;	// +0x8 InitiateVoice
};
typedef char HordeContainComboHorde_size[(sizeof(HordeContainComboHorde) == 0x10) ? 1 : -1];

class HordeContainModuleData : public TransportContainModuleData
{
public:
	HordeContainModuleData();
	virtual ~HordeContainModuleData();

	virtual const HordeContainModuleData *getHordeModuleData() const { return this; }
	static void buildFieldParse(MultiIniFieldParse &parse);
	static ModuleData *friend_newModuleData(INI *ini);
	static void parseRankInfo(INI *ini, void *instance, void *store, const void *userData);			// 0x0047414D
	static void parseMeleeBehavior(INI *ini, void *instance, void *store, const void *userData);	// 0x004691B7
	HordeContainRankInfo *findRankInfo(Int rank) const;	// 0x00469294

	_STL::vector<HordeContainRankInfo *> RankInfos;				// +0x18C RankInfo
	_STL::vector<HordeContainComboHorde *> ComboHordes;			// +0x198 ComboHorde
	_STL::vector<HordeContainSplitEntry *> SplitHordes;			// +0x1A4 SplitHorde (interface slot 127, 0x004698BC, tests it for empty)
	AsciiString AlternateFormation;								// +0x1B0 AlternateFormation
	_STL::list<Int> RanksThatStopAdvance;						// +0x1B4 RanksThatStopAdvance
	_STL::set<Int> RanksToReleaseWhenAttacking;					// +0x1B8 RanksToReleaseWhenAttacking
	_STL::set<Int> RanksToJustFreeWhenAttacking;				// +0x1C4 RanksToJustFreeWhenAttacking
	Coord2D RandomOffset;										// +0x1D0 RandomOffset
	Bool ThisFormationIsTheMainFormation;						// +0x1D8 ThisFormationIsTheMainFormation (default true)
	UnsignedInt BackUpMinDelayTime;								// +0x1DC BackUpMinDelayTime
	UnsignedInt BackUpMaxDelayTime;								// +0x1E0 BackUpMaxDelayTime
	Real BackUpMinDistance;										// +0x1E4 BackUpMinDistance
	Real BackUpMaxDistance;										// +0x1E8 BackUpMaxDistance
	Real BackupPercentage;										// +0x1EC BackupPercentage
	Real CowerRadius;											// +0x1F0 CowerRadius
	_STL::vector<AsciiString> LeadersAllowed;					// +0x1F4 LeadersAllowed
	Coord2D LeaderPosition;										// +0x200 LeaderPosition (the table parses it with parseCoord3D; the constructor zeroes two floats)
	Int LeaderRank;												// +0x208 LeaderRank
	_STL::vector<HordeContainUnitSlot *> BannerCarrierPositions;	// +0x20C BannerCarrierPosition
	_STL::vector<AsciiString> BannerCarriersAllowed;			// +0x218 BannerCarriersAllowed
	_STL::vector<AsciiString> AttributeModifiers;				// +0x224 AttributeModifiers (HordeContain 0x0046981C/0x00469851/0x00469886 hand them out)
	Bool IsPorcupineFormation;									// +0x230 IsPorcupineFormation
	Int ForcedLocomotorSet;										// +0x234 ForcedLocomotorSet (parseIndexList over the locomotor set names; default -1)
	Bool MachineAllowed;										// +0x238 MachineAllowed
	AsciiString MachineType;									// +0x23C MachineType
	Bool UseSlowHordeMovement;									// +0x240 UseSlowHordeMovement (default true)
	Real MeleeAttackLeashDistance;								// +0x244 MeleeAttackLeashDistance
	Int EvaEventLastMemberDeath;								// +0x248 EvaEventLastMemberDeath (Eva::parseEvaEventID; default -1)
	Bool RankSplit;												// +0x24C RankSplit
	Int SplitHordeNumber;										// +0x250 SplitHordeNumber
	Bool NotComboFormation;										// +0x254 NotComboFormation
	Bool UseMarchingAnims;										// +0x255 UseMarchingAnims
	HordeMeleeBehaviorFactory *MeleeBehavior;					// +0x258 MeleeBehavior (parseMeleeBehavior; the HordeContain constructor builds its melee object through it)
	Real FrontAngle;											// +0x25C FrontAngle
	UnsignedInt FlankedDelay;									// +0x260 FlankedDelay
	UnsignedInt FlankedDuration;								// +0x264 FlankedDuration
	UnsignedInt MinimumHordeSize;								// +0x268 MinimumHordeSize
	Real VisionRearOverride;									// +0x26C VisionRearOverride
	Real VisionSideOverride;									// +0x270 VisionSideOverride
};

typedef char HordeContainModuleData_rank_infos_offset[(offsetof(HordeContainModuleData, RankInfos) == 0x18C) ? 1 : -1];
typedef char HordeContainModuleData_combo_hordes_offset[(offsetof(HordeContainModuleData, ComboHordes) == 0x198) ? 1 : -1];
typedef char HordeContainModuleData_split_hordes_offset[(offsetof(HordeContainModuleData, SplitHordes) == 0x1A4) ? 1 : -1];
typedef char check_size_HordeContainModuleData[sizeof(HordeContainModuleData)==0x274?1:-1];
typedef char check_HordeContainModuleData_AlternateFormation[offsetof(HordeContainModuleData,AlternateFormation)==0x1B0?1:-1];
typedef char check_HordeContainModuleData_RanksToReleaseWhenAttacking[offsetof(HordeContainModuleData,RanksToReleaseWhenAttacking)==0x1B8?1:-1];
typedef char check_HordeContainModuleData_RandomOffset[offsetof(HordeContainModuleData,RandomOffset)==0x1D0?1:-1];
typedef char check_HordeContainModuleData_ThisFormationIsTheMainFormation[offsetof(HordeContainModuleData,ThisFormationIsTheMainFormation)==0x1D8?1:-1];
typedef char check_HordeContainModuleData_BackUpMinDelayTime[offsetof(HordeContainModuleData,BackUpMinDelayTime)==0x1DC?1:-1];
typedef char check_HordeContainModuleData_CowerRadius[offsetof(HordeContainModuleData,CowerRadius)==0x1F0?1:-1];
typedef char check_HordeContainModuleData_LeadersAllowed[offsetof(HordeContainModuleData,LeadersAllowed)==0x1F4?1:-1];
typedef char check_HordeContainModuleData_LeaderPosition[offsetof(HordeContainModuleData,LeaderPosition)==0x200?1:-1];
typedef char check_HordeContainModuleData_LeaderRank[offsetof(HordeContainModuleData,LeaderRank)==0x208?1:-1];
typedef char check_HordeContainModuleData_BannerCarrierPositions[offsetof(HordeContainModuleData,BannerCarrierPositions)==0x20C?1:-1];
typedef char check_HordeContainModuleData_BannerCarriersAllowed[offsetof(HordeContainModuleData,BannerCarriersAllowed)==0x218?1:-1];
typedef char check_HordeContainModuleData_AttributeModifiers[offsetof(HordeContainModuleData,AttributeModifiers)==0x224?1:-1];
typedef char check_HordeContainModuleData_IsPorcupineFormation[offsetof(HordeContainModuleData,IsPorcupineFormation)==0x230?1:-1];
typedef char check_HordeContainModuleData_ForcedLocomotorSet[offsetof(HordeContainModuleData,ForcedLocomotorSet)==0x234?1:-1];
typedef char check_HordeContainModuleData_MachineAllowed[offsetof(HordeContainModuleData,MachineAllowed)==0x238?1:-1];
typedef char check_HordeContainModuleData_MachineType[offsetof(HordeContainModuleData,MachineType)==0x23C?1:-1];
typedef char check_HordeContainModuleData_UseSlowHordeMovement[offsetof(HordeContainModuleData,UseSlowHordeMovement)==0x240?1:-1];
typedef char check_HordeContainModuleData_MeleeAttackLeashDistance[offsetof(HordeContainModuleData,MeleeAttackLeashDistance)==0x244?1:-1];
typedef char check_HordeContainModuleData_EvaEventLastMemberDeath[offsetof(HordeContainModuleData,EvaEventLastMemberDeath)==0x248?1:-1];
typedef char check_HordeContainModuleData_RankSplit[offsetof(HordeContainModuleData,RankSplit)==0x24C?1:-1];
typedef char check_HordeContainModuleData_SplitHordeNumber[offsetof(HordeContainModuleData,SplitHordeNumber)==0x250?1:-1];
typedef char check_HordeContainModuleData_NotComboFormation[offsetof(HordeContainModuleData,NotComboFormation)==0x254?1:-1];
typedef char check_HordeContainModuleData_UseMarchingAnims[offsetof(HordeContainModuleData,UseMarchingAnims)==0x255?1:-1];
typedef char check_HordeContainModuleData_MeleeBehavior[offsetof(HordeContainModuleData,MeleeBehavior)==0x258?1:-1];
typedef char check_HordeContainModuleData_FrontAngle[offsetof(HordeContainModuleData,FrontAngle)==0x25C?1:-1];
typedef char check_HordeContainModuleData_FlankedDelay[offsetof(HordeContainModuleData,FlankedDelay)==0x260?1:-1];
typedef char check_HordeContainModuleData_FlankedDuration[offsetof(HordeContainModuleData,FlankedDuration)==0x264?1:-1];
typedef char check_HordeContainModuleData_MinimumHordeSize[offsetof(HordeContainModuleData,MinimumHordeSize)==0x268?1:-1];
typedef char check_HordeContainModuleData_VisionRearOverride[offsetof(HordeContainModuleData,VisionRearOverride)==0x26C?1:-1];
typedef char check_HordeContainModuleData_VisionSideOverride[offsetof(HordeContainModuleData,VisionSideOverride)==0x270?1:-1];
