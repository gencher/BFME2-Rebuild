// ModelConditionSoundSelectorClientBehavior.h: the client behavior that picks a sound selection from the drawable's
// model condition. SIZE 0x10.
// Target facts: the constructor stores the shared interface table at +0x0C, then its own table at +0x0 and its
// three-slot interface table at +0x0C. ModuleFactory news 0x10 bytes for it.
#pragma once
#ifndef BFME2_MODEL_CONDITION_SOUND_SELECTOR_CLIENT_BEHAVIOR_H
#define BFME2_MODEL_CONDITION_SOUND_SELECTOR_CLIENT_BEHAVIOR_H

#include "Common/GameType.h"
#include "GameLogic/Module/ClientBehaviorModule.h"
#include "GameLogic/Module/SelectedValueInterface.h"

class Thing;
class ModuleData;

class ModelConditionSoundSelectorClientBehavior : public ClientBehaviorModule, public SelectedValueInterface
{
public:
	ModelConditionSoundSelectorClientBehavior(Thing *thing, const ModuleData *moduleData);
	static Module *friend_newModuleInstance(Thing *thing, const ModuleData *moduleData);
	virtual NameKeyType getModuleNameKey() const;
	virtual bool getSelectedValue(UnsignedInt *value);
	const char *name() const;
};
// SIZE 0x10
typedef char ModelConditionSoundSelectorClientBehavior_size[(sizeof(ModelConditionSoundSelectorClientBehavior) == 0x10) ? 1 : -1];

#endif
