// TransportContainModuleData.h: the INI data of TransportContain. SIZE 0x18C.
// Target facts: ModuleFactory registers the module with operator new 0x18C and
// constructor RVA 0x00468301; buildFieldParse RVA 0x004689DF calls OpenContainModuleData::buildFieldParse, then adds VA 0x00C44648 at +0x0.
// Offsets are the table entries'; each type is what the entry's parse function stores
// (INI::parseReal -> Real, parseDurationUnsignedInt -> UnsignedInt, ...);
// names are the INI tokens. Byte gaps are bytes no table entry writes.
#pragma once
#ifndef BFME2_TRANSPORT_CONTAIN_MODULE_DATA_H
#define BFME2_TRANSPORT_CONTAIN_MODULE_DATA_H

#include <stddef.h>
#include <list>
#include <utility>
#include <vector>
#include "Common/GameType.h"
#include "GameLogic/Module/OpenContainModuleData.h"
#include "Common/AsciiString.h"
#include "Common/BitFlags.h"
#include "Common/Coord3D.h"
#include "GameLogic/ObjectFilter.h"

class INI;
class MultiIniFieldParse;

// Base OpenContainModuleData: the constructor calls its constructor on this. It ends at 0x98 (its own operator-new size);
// this class's members follow it.
typedef char TransportContainModuleData_base_size[(sizeof(OpenContainModuleData) == 0x98) ? 1 : -1];

// One element of TransportContainModuleData's vector at +0x180: the TransportContain constructor copies each entry's name.
struct TransportContainPayloadEntry
{
	AsciiString m_name;
	Int m_unk0x4;
	Int m_unk0x8;
};

class TransportContainModuleData : public OpenContainModuleData
{
public:
	TransportContainModuleData();
	static void buildFieldParse(MultiIniFieldParse &parse);
	static ModuleData *friend_newModuleData(INI *ini);

	Int m_slots;                                           // +0x98 Slots
	Real m_exitPitchRate;                                  // +0x9C ExitPitchRate; angular velocity
	AsciiString m_exitBone;                                // +0xA0 ExitBone
	std::list<std::pair<AsciiString, Int> > m_initialPayload;	// +0xA4 InitialPayload: name and count, appended by the field parser
	Real m_healthRegenPercentPerSec;                       // +0xA8 HealthRegen%PerSec
	UnsignedInt m_exitDelay;                               // +0xAC ExitDelay
	KindOfMaskType m_typeOneForWeaponSet;                  // +0xB0 TypeOneForWeaponSet
	KindOfMaskType m_typeTwoForWeaponSet;                  // +0xCC TypeTwoForWeaponSet
	KindOfMaskType m_typeOneForWeaponState;                // +0xE8 TypeOneForWeaponState
	KindOfMaskType m_typeTwoForWeaponState;                // +0x104 TypeTwoForWeaponState
	KindOfMaskType m_typeThreeForWeaponState;              // +0x120 TypeThreeForWeaponState
	Bool m_forceOrientationContainer;	// INI ForceOrientationContainer
	UnsignedByte m_unk0x13D;
	Bool m_scatterNearbyOnExit;                            // +0x13E ScatterNearbyOnExit
	Bool m_orientLikeContainerOnExit;                      // +0x13F OrientLikeContainerOnExit
	Bool m_goAggressiveOnExit;                             // +0x140 GoAggressiveOnExit
	Bool m_resetMoodCheckTimeOnExit;                       // +0x141 ResetMoodCheckTimeOnExit
	Bool m_destroyRidersWhoAreNotFreeToExit;               // +0x142 DestroyRidersWhoAreNotFreeToExit
	UnsignedByte m_unk0x143;
	Int m_unk0x144;
	Bool m_unk0x148;
	UnsignedByte m_unk0x149[3];
	Int m_unk0x14C;
	Bool m_unk0x150;
	UnsignedByte m_unk0x151[3];
	Int m_unk0x154;
	Coord3D m_unk0x158;
	Int m_unk0x164;
	ObjectFilter m_unk0x168;
	Bool m_unk0x16C;
	Bool m_unk0x16D;
	UnsignedByte m_unk0x16E[2];
	Real m_unk0x170;
	Real m_unk0x174;
	Bool m_unk0x178;
	UnsignedByte m_unk0x179[3];
	Real m_unk0x17C;
	std::vector<TransportContainPayloadEntry> m_unk0x180;	// +0x180 entries of 12 bytes starting with a name
};
// SIZE 0x18C
typedef char TransportContainModuleData_size[(sizeof(TransportContainModuleData) == 0x18C) ? 1 : -1];
typedef char TransportContainModuleData_off_m_slots[(offsetof(TransportContainModuleData, m_slots) == 0x98) ? 1 : -1];
typedef char TransportContainModuleData_off_m_exitPitchRate[(offsetof(TransportContainModuleData, m_exitPitchRate) == 0x9C) ? 1 : -1];
typedef char TransportContainModuleData_off_m_exitBone[(offsetof(TransportContainModuleData, m_exitBone) == 0xA0) ? 1 : -1];
typedef char TransportContainModuleData_off_m_scatterNearbyOnExit[(offsetof(TransportContainModuleData, m_scatterNearbyOnExit) == 0x13E) ? 1 : -1];
typedef char TransportContainModuleData_off_m_orientLikeContainerOnExit[(offsetof(TransportContainModuleData, m_orientLikeContainerOnExit) == 0x13F) ? 1 : -1];
typedef char TransportContainModuleData_off_m_goAggressiveOnExit[(offsetof(TransportContainModuleData, m_goAggressiveOnExit) == 0x140) ? 1 : -1];
typedef char TransportContainModuleData_off_m_resetMoodCheckTimeOnExit[(offsetof(TransportContainModuleData, m_resetMoodCheckTimeOnExit) == 0x141) ? 1 : -1];
typedef char TransportContainModuleData_off_m_destroyRidersWhoAreNotFreeToExit[(offsetof(TransportContainModuleData, m_destroyRidersWhoAreNotFreeToExit) == 0x142) ? 1 : -1];

#endif
