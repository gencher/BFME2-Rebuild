// MineshaftPortalBehaviour: the MineshaftPortalBehaviour update module. SIZE 0x3C: UpdateModule (0x20), a byte gap at
// +0x20 (interface table pointers and bytes xfer does not touch), then the two Bools that xfer (0x00373A0F) saves at
// +0x38 and +0x39. The constructor (0x00373096) runs UpdateModule's constructor and installs the tables. xfer also
// makes transfers this view cannot place: reads through slots 10, 4 and 8, a Char and an UnsignedInt at the
// misaligned +0x39.
#pragma once
#ifndef BFME2_MINESHAFT_PORTAL_BEHAVIOUR_H
#define BFME2_MINESHAFT_PORTAL_BEHAVIOUR_H

#include <stddef.h>
#include "Common/GameType.h"
#include <vector>
#include "GameLogic/Module/CreateModule.h"
#include "GameLogic/Module/UpdateModule.h"

class Thing;
class ModuleData;
class Xfer;

// UpdateModule ends at 0x20; this class's members follow it.
typedef char MineshaftPortalBehaviour_base_size[(sizeof(UpdateModule) == 0x20) ? 1 : -1];

// The one-slot interface at +0x20.
class MineshaftPortalStartInterface
{
public:
	virtual void Start(Int arg) = 0;
};

// The create interface at +0x24 together with the portal's own state, which follows it.
class MineshaftPortalState : public CreateModuleInterface
{
public:
	MineshaftPortalState() : m_unk0x34(0), m_unk0x38(false), m_unk0x39(true) {}
	virtual void onCreate() {}
	virtual void onBuildComplete();
	virtual void vslot02() {}
	virtual Bool shouldDoOnBuildComplete() const { return true; }

	_STL::vector<Int> m_pending;                   // +0x28
	Int m_unk0x34;                                 // +0x34
	Bool m_unk0x38;                                // +0x38; xfer Bool
	Bool m_unk0x39;                                // +0x39; xfer Bool
};

class MineshaftPortalBehaviour : public UpdateModule, public MineshaftPortalStartInterface, public MineshaftPortalState
{
public:
	MineshaftPortalBehaviour(Thing *thing, const ModuleData *moduleData);
	static Module *friend_newModuleInstance(Thing *thing, const ModuleData *moduleData);
	virtual NameKeyType getModuleNameKey() const;
	virtual UpdateSleepTime update();		// UpdateModuleInterface slot 0 (pure in UpdateModule)
	virtual void xfer(Xfer *xfer);
	virtual void Start(Int arg);

protected:
	virtual const char *GetSnapshotName() const;
};
// SIZE 0x3C
typedef char MineshaftPortalBehaviour_size[(sizeof(MineshaftPortalBehaviour) == 0x3C) ? 1 : -1];
typedef char MineshaftPortalBehaviour_off_m_unk0x38[(offsetof(MineshaftPortalBehaviour, m_unk0x38) == 0x38) ? 1 : -1];
typedef char MineshaftPortalBehaviour_off_m_unk0x39[(offsetof(MineshaftPortalBehaviour, m_unk0x39) == 0x39) ? 1 : -1];

#endif
