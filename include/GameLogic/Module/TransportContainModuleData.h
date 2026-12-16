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
#include "Common/KindOf.h"
#include "Common/Coord3D.h"
#include "GameLogic/ObjectFilter.h"

class INI;
class MultiIniFieldParse;
class WeaponTemplate;

// Base OpenContainModuleData: the constructor calls its constructor on this. It ends at 0x98 (its own operator-new size);
// this class's members follow it.
typedef char TransportContainModuleData_base_size[(sizeof(OpenContainModuleData) == 0x98) ? 1 : -1];

// One UpgradeCreationTrigger line: when the transport has the upgrade, it gets this many passengers of the template.
struct BfmeStringRecord00466E64
{
	AsciiString m_upgradeName;
	AsciiString m_passengerName;
	UnsignedInt m_count;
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
	Real m_healthRegenPercentPerSec;	// +0xA8 HealthRegen%PerSec
	UnsignedInt m_exitDelay;	// +0xAC ExitDelay
	KindOfMaskType m_typeOneForWeaponSet;	// +0xB0 TypeOneForWeaponSet
	KindOfMaskType m_typeTwoForWeaponSet;	// +0xCC TypeTwoForWeaponSet
	KindOfMaskType m_typeOneForWeaponState;	// +0xE8 TypeOneForWeaponState
	KindOfMaskType m_typeTwoForWeaponState;	// +0x104 TypeTwoForWeaponState
	KindOfMaskType m_typeThreeForWeaponState;	// +0x120 TypeThreeForWeaponState
	Bool m_forceOrientationContainer;	// INI ForceOrientationContainer
	Bool m_canGrabStructure;                               // +0x13D CanGrabStructure
	Bool m_scatterNearbyOnExit;                            // +0x13E ScatterNearbyOnExit
	Bool m_orientLikeContainerOnExit;                      // +0x13F OrientLikeContainerOnExit
	Bool m_goAggressiveOnExit;                             // +0x140 GoAggressiveOnExit
	Bool m_resetMoodCheckTimeOnExit;                       // +0x141 ResetMoodCheckTimeOnExit
	Bool m_destroyRidersWhoAreNotFreeToExit;               // +0x142 DestroyRidersWhoAreNotFreeToExit
	const WeaponTemplate *m_grabWeapon;                    // +0x144 GrabWeapon
	Bool m_fireGrabWeaponOnVictim;                         // +0x148 FireGrabWeaponOnVictim
	ModelConditionFlagType m_conditionForEntry;                       // +0x14C ConditionForEntry; an animation condition, -1 for none
	Bool m_shouldThrowOutPassengers;                       // +0x150 ShouldThrowOutPassengers
	UnsignedInt m_throwOutPassengersDelay;                 // +0x154 ThrowOutPassengersDelay; duration, frames
	Coord3D m_throwOutPassengersVelocity;                  // +0x158 ThrowOutPassengersVelocity
	const WeaponTemplate *m_throwOutPassengersLandingWarhead;	// +0x164 ThrowOutPassengersLandingWarhead
	ObjectFilter m_fadeFilter;                             // +0x168 FadeFilter
	Bool m_fadePassengerOnEnter;                           // +0x16C FadePassengerOnEnter
	Bool m_fadePassengerOnExit;                            // +0x16D FadePassengerOnExit
	Real m_enterFadeTime;                                  // +0x170 EnterFadeTime; milliseconds
	Real m_exitFadeTime;                                   // +0x174 ExitFadeTime; milliseconds
	Bool m_fadeReverse;                                    // +0x178 FadeReverse
	Real m_releaseSnappyness;                              // +0x17C ReleaseSnappyness
	_STL::vector<BfmeStringRecord00466E64> m_upgradeCreationTriggers;	// +0x180 UpgradeCreationTrigger, one entry a line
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
typedef char TransportContainModuleData_off_m_grabWeapon[(offsetof(TransportContainModuleData, m_grabWeapon) == 0x144) ? 1 : -1];
typedef char TransportContainModuleData_off_m_fadeFilter[(offsetof(TransportContainModuleData, m_fadeFilter) == 0x168) ? 1 : -1];
typedef char TransportContainModuleData_off_m_releaseSnappyness[(offsetof(TransportContainModuleData, m_releaseSnappyness) == 0x17C) ? 1 : -1];

#endif
