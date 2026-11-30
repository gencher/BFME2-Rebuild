#pragma once
#ifndef BFME2_HORSE_HORDE_CONTAIN_H
#define BFME2_HORSE_HORDE_CONTAIN_H

#include <stddef.h>
#include "Common/GameType.h"
#include "GameLogic/Module/HordeContain.h"

class Thing;
class Object;
class Coord3D;
class ModuleData;
class Xfer;

// Horse formations use the shared horde layout.
class HorseHordeContain : public HordeContain
{
public:
	HorseHordeContain(Thing *thing, const ModuleData *moduleData);
	static Module *friend_newModuleInstance(Thing *thing, const ModuleData *moduleData);
	virtual NameKeyType getModuleNameKey() const;
	virtual ~HorseHordeContain();
	virtual void returnToFormation(Bool flag);
	virtual void hordeSlot15();
	virtual void rva00472235() {}
	virtual void slot42(const Object *obj) { HordeContain::slot42(obj); }
	virtual Bool isPassengerAllowedToFire() const { return false; }
	virtual void updateMemberSlots();
	virtual void updateMemberPosition(Object *unit, const Coord3D *position, Real, Bool);
	// The retail table adds four primary slots after HordeContain's 39.
	virtual void horseSlot39(Int) {}	// the shared one-argument empty body
	virtual void attackVictim(Object *victim);	// forwards to attackTargetNow with a zero argument
	virtual Bool horseSlot41(Int) { return false; }	// the shared `xor al,al; ret 4` body
	virtual void moveToPosition(const Coord3D *position, Int commandSource);	// forwards to the object AI's move command

protected:
	virtual const char *GetSnapshotName() const;
	virtual void xfer(Xfer *xfer);

};
typedef char HorseHordeContain_size[(sizeof(HorseHordeContain) == 0x30C) ? 1 : -1];

#endif
