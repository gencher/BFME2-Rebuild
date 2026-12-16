// ClickReactionBehavior: the ClickReactionBehavior update module. SIZE 0x2C: UpdateModule (0x20), the interface that
// BehaviorModule's slot 33 hands out at +0x20, and the two Ints at +0x24 and +0x28 that xfer
// (0x00459579) saves after the base's data. The constructor (0x0045961D) runs UpdateModule's constructor and installs
// the tables.
#pragma once
#ifndef BFME2_CLICK_REACTION_BEHAVIOR_H
#define BFME2_CLICK_REACTION_BEHAVIOR_H

#include <stddef.h>
#include "Common/GameType.h"
#include "GameLogic/Module/UpdateModule.h"

class Thing;
class ModuleData;
class Xfer;

// GameLogic::selectObject asks an object for this interface when a player selects it.
class ClickReactionBehaviorInterface
{
public:
	virtual ClickReactionBehaviorInterface *slot33() = 0;	// the same question as BehaviorModule's slot 33
	virtual void rva004596F9() = 0;						// 0x004596F9: the object was clicked
	virtual void rva00459864(Bool updateDrawable) = 0;	// 0x00459864: ends the reaction and clears its model conditions
};

// UpdateModule ends at 0x20; this class's members follow it.
typedef char ClickReactionBehavior_base_size[(sizeof(UpdateModule) == 0x20) ? 1 : -1];

class ClickReactionBehavior : public UpdateModule, public ClickReactionBehaviorInterface
{
public:
	ClickReactionBehavior(Thing *thing, const ModuleData *moduleData);
	static Module *friend_newModuleInstance(Thing *thing, const ModuleData *moduleData);
	virtual NameKeyType getModuleNameKey() const;
	virtual UpdateSleepTime update();		// UpdateModuleInterface slot 0 (pure in UpdateModule)
	virtual const char *GetSnapshotName() const;
	virtual ClickReactionBehaviorInterface *slot33() { return this; }	// 0x004543A9, folded
	virtual void rva004596F9();
	virtual void rva00459864(Bool updateDrawable);

protected:
	virtual void xfer(Xfer *xfer);

public:
	Int m_unk0x24;                                 // +0x24; xfer Int; rises with each click and falls by one a frame
	Int m_unk0x28;                                 // +0x28; xfer Int; frames left of the current reaction
protected:
	virtual void loadPostProcess() { UpdateModule::loadPostProcess(); }	// retail slot 1 0x00497805: a jmp to UpdateModule's
};
// SIZE 0x2C
typedef char ClickReactionBehavior_size[(sizeof(ClickReactionBehavior) == 0x2C) ? 1 : -1];
typedef char ClickReactionBehavior_off_m_unk0x24[(offsetof(ClickReactionBehavior, m_unk0x24) == 0x24) ? 1 : -1];
typedef char ClickReactionBehavior_off_m_unk0x28[(offsetof(ClickReactionBehavior, m_unk0x28) == 0x28) ? 1 : -1];

#endif
