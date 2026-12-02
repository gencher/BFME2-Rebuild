#pragma once
#ifndef BFME2_A_O_D_HORDE_CONTAIN_H
#define BFME2_A_O_D_HORDE_CONTAIN_H

#include <stddef.h>
#include "Common/GameType.h"
#include "GameLogic/Module/HordeContain.h"
#include "Common/Coord3D.h"
#include "Common/Region2D.h"
#include <vector>

class Thing;
class ModuleData;
class Xfer;

// The tracked-unit snapshot extends the shared horde layout.
typedef char AODHordeContain_base_size[(sizeof(HordeContain) == 0x30C) ? 1 : -1];

// One 24-byte record of the formation's oscillation tables: five Reals and a flag.
struct HordeWaveOffset
{
	HordeWaveOffset() : m_a(0.0f), m_b(0.0f), m_c(0.0f), m_d(0.0f), m_e(0.0f), m_flag(false) {}
	~HordeWaveOffset() {}
	Real m_a, m_b, m_c, m_d, m_e;
	Bool m_flag;
};

class AODHordeContain : public HordeContain
{
public:
	AODHordeContain(Thing *thing, const ModuleData *moduleData);
	static Module *friend_newModuleInstance(Thing *thing, const ModuleData *moduleData);
	virtual NameKeyType getModuleNameKey() const;
	virtual ~AODHordeContain();
	virtual void onContaining(Object *obj, Bool wasSelected);			// ContainModuleInterface slot 22
	virtual Bool isPassengerAllowedToFire() const;
	virtual void rva00472235();
	virtual Coord3D getUnitsIntendedPosition(Object *unit, Real *angle);
	virtual void rva00474519(Int);										// slot 33, initOffsets
	virtual void updateMemberSlots();
	virtual void updateMemberPosition(Object *unit, const Coord3D *position, Real, Bool);
	virtual Bool rva00470B21();
	// The retail table adds four primary slots after HordeContain's 39.
	virtual void aodSlot39(Int);
	virtual void aodSlot40(Int);
	virtual Bool aodSlot41(Int);
	virtual void moveToPosition(const Coord3D *position, Int commandSource);

protected:
	virtual void loadPostProcess();
	virtual const char *GetSnapshotName() const;
	virtual void xfer(Xfer *xfer);

public:
	void refreshTrackedLargeUnit();
	_STL::vector<HordeWaveOffset> m_waves;
	ObjectID m_unk0x318;
	UnsignedInt m_unk0x31C;                        // +0x31C; xfer UnsignedInt
	Coord3D m_unk0x320;                            // +0x320; xfer Coord3D
	Real m_unk0x32C;
	Real m_unk0x330;
	Real m_unk0x334;                               // +0x334; xfer Real
	Region2D m_unk0x338[0x3C];
	Int m_unk0x6F8;
	HordeWaveOffset m_unk0x6FC[0x14];
	Int m_unk0x8DC;
};
typedef char AODHordeContain_size[(sizeof(AODHordeContain) == 0x8E0) ? 1 : -1];
typedef char AODHordeContain_off_m_unk0x318[(offsetof(AODHordeContain, m_unk0x318) == 0x318) ? 1 : -1];
typedef char AODHordeContain_off_m_unk0x31C[(offsetof(AODHordeContain, m_unk0x31C) == 0x31C) ? 1 : -1];
typedef char AODHordeContain_off_m_unk0x320[(offsetof(AODHordeContain, m_unk0x320) == 0x320) ? 1 : -1];
typedef char AODHordeContain_off_m_unk0x334[(offsetof(AODHordeContain, m_unk0x334) == 0x334) ? 1 : -1];

#endif
