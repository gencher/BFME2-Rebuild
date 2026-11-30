// RandomSoundSelectorClientBehavior.h: the client behavior that rolls a random selection value for its drawable's sounds.
// Target facts: the constructor stores two tables (this class's at +0x0 and a three-slot interface table at +0xC),
// then the selection roll at +0x10 (Real, starts at 0) and the frame of the last roll at +0x14 (the logic frame, or 0
// without a game logic). The three members this view declares are the ones the xfer transfers, in order.
#pragma once
#ifndef BFME2_RANDOM_SOUND_SELECTOR_CLIENT_BEHAVIOR_H
#define BFME2_RANDOM_SOUND_SELECTOR_CLIENT_BEHAVIOR_H

#include "Common/GameType.h"
#include "GameLogic/Module/ClientBehaviorModule.h"

class Thing;
class ModuleData;
class Xfer;

// The interface subobject at +0x0C. Its table has three slots; only the last (the selected value getter) is declared,
// the two before it take argument types that are not recovered yet.
class SelectedValueInterface
{
public:
	virtual bool getSelectedValue(UnsignedInt *value) = 0;
};

class RandomSoundSelectorClientBehavior : public ClientBehaviorModule, public SelectedValueInterface
{
public:
	RandomSoundSelectorClientBehavior(Thing *thing, const ModuleData *moduleData);
	virtual NameKeyType getModuleNameKey() const;

protected:
	virtual void xfer(Xfer *xfer);

private:
	void reroll();
	Real m_randomSelection;			// +0x10
	UnsignedInt m_lastFrame;		// +0x14
};

#endif
