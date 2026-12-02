// RandomSoundSelectorClientBehaviorModuleData.h: the INI data of RandomSoundSelectorClientBehavior. SIZE 0x1E0.
// Target facts: ModuleFactory registers the module with operator new 0x1E0 and constructor RVA 0x0025785C;
// buildFieldParse RVA 0x004CBC09 adds the table at VA 0x00C5F318. The constructor builds the 56 sound records at +0x8
// (out of line, 0x00254FE4) and the UnitSpecificSounds map at +0x1C8, then stores Chance (0.5), VoicePriority (0),
// the byte at +0x1DC (0) and RerollOnEveryFrame (1).
#pragma once
#ifndef BFME2_RANDOM_SOUND_SELECTOR_CLIENT_BEHAVIOR_MODULE_DATA_H
#define BFME2_RANDOM_SOUND_SELECTOR_CLIENT_BEHAVIOR_MODULE_DATA_H

#include <stddef.h>
#include <map>
#include "Common/GameType.h"
#include "GameLogic/Module/ModuleData.h"
#include "GameLogic/Module/BfmeRecordOwner900.h"

class INI;
class MultiIniFieldParse;

class RandomSoundSelectorClientBehaviorModuleData : public ModuleData
{
public:
	RandomSoundSelectorClientBehaviorModuleData();
	static void parseVoicePriority(INI *ini, void *instance, void *store, const void *userData);	// 0x004CBBD3
	static void buildFieldParse(MultiIniFieldParse &parse);
	static ModuleData *friend_newModuleData(INI *ini);

	BfmeSoundRecordTable m_voices;											// +0x08 (0x1C0 bytes)
	_STL::map<Int, BfmeRecordMapValue> m_unitSpecificSounds;				// +0x1C8 UnitSpecificSounds
	Real m_chance;															// +0x1D4 Chance
	Int m_voicePriority;													// +0x1D8 VoicePriority
	Bool m_unk0x1DC;														// +0x1DC
	Bool m_rerollOnEveryFrame;												// +0x1DD RerollOnEveryFrame
};
// SIZE 0x1E0
typedef char RandomSoundSelectorClientBehaviorModuleData_size[(sizeof(RandomSoundSelectorClientBehaviorModuleData) == 0x1E0) ? 1 : -1];
typedef char RandomSoundSelectorClientBehaviorModuleData_off_m_unitSpecificSounds[(offsetof(RandomSoundSelectorClientBehaviorModuleData, m_unitSpecificSounds) == 0x1C8) ? 1 : -1];
typedef char RandomSoundSelectorClientBehaviorModuleData_off_m_chance[(offsetof(RandomSoundSelectorClientBehaviorModuleData, m_chance) == 0x1D4) ? 1 : -1];

#endif
