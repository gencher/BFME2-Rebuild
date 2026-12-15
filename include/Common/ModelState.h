// Portions derived from Command & Conquer Generals and Command & Conquer Generals Zero Hour, (c) Electronic Arts Inc., GPL-3.0-or-later; see LICENSE and NOTICE.
// ModelState.h: the model-condition bits, in their own header as in Zero Hour's
// Common/ModelState.h.
#pragma once
#ifndef BFME2_MODELSTATE_H
#define BFME2_MODELSTATE_H

// Model condition bits; named by number until recovered.
enum ModelConditionFlagType
{
	MODELCONDITION_INVALID = -1,
	// The game's ModelConditionFlag name table (0x009BAA98) has GARRISONED at 10;
	// CaveContain::onRemoving 0x004668DC clears it on the object it lets out.
	MODELCONDITION_GARRISONED = 10,
    MODELCONDITION_RUBBLE_RISE_START=59,
    MODELCONDITION_RUBBLE_RISE_DONE=60,
	MODELCONDITION_40 = 0x40,	// set on a horde with a sacrifice kill (BloodthirstyUpdate)
	MODELCONDITION_RIDERLESS = 297,	// DetachableRiderUpdate sets it when the rider is gone
	MODELCONDITION_DISGUISED = 300,	// set while SpecialDisguiseUpdate disguises the unit
	// WeaponFireSpecialAbilityUpdate's per-weapon conditions (WhichSpecialWeapon 1-6).
	MODELCONDITION_244 = 7 * 32 + 20,
	MODELCONDITION_245 = 7 * 32 + 21,
	MODELCONDITION_246 = 7 * 32 + 22,
	MODELCONDITION_588 = 18 * 32 + 12,
	MODELCONDITION_589 = 18 * 32 + 13,
	MODELCONDITION_590 = 18 * 32 + 14,
	// FireWeaponUpdate's HeroModeTrigger and ChargingModeTrigger tests (0x0048BEE8).
	MODELCONDITION_132 = 4 * 32 + 4,
	MODELCONDITION_220 = 6 * 32 + 28,
	// PhysicsBehavior's flight-completion conditions (0x00390FAF).
	MODELCONDITION_62 = 62,
	MODELCONDITION_72 = 72,
	MODELCONDITION_122 = 122,
	MODELCONDITION_127 = 127,
	MODELCONDITION_128 = 128,
	MODELCONDITION_163 = 163,
	// The name table's 144..148: WeaponSet::setWeaponLock 0x002C8AAE clears all five and sets
	// the locked slot's.
	MODELCONDITION_WEAPONLOCK_PRIMARY = 144,
	MODELCONDITION_WEAPONLOCK_SECONDARY,
	MODELCONDITION_WEAPONLOCK_TERTIARY,
	MODELCONDITION_WEAPONLOCK_QUATERNARY,
	MODELCONDITION_WEAPONLOCK_QUINARY
};

#endif
