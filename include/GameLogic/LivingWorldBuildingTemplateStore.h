// LivingWorldBuildingTemplateStore.h: the table of building templates the living world loads from its INI.
//
// Target facts: the hash table of templates (name to template) starts at +0x10; its first entry is the
// fallback a load uses for a building whose template no longer exists.
#pragma once
#ifndef BFME2_LIVINGWORLDBUILDINGTEMPLATESTORE_H
#define BFME2_LIVINGWORLDBUILDINGTEMPLATESTORE_H

#include "Common/AsciiString.h"
#include "Common/SubsystemInterface.h"
#include "Common/STLTypedefs.h"
#include "Common/StlHashMap.h"
#include "GameLogic/LivingWorldBuildingTemplate.h"

class LivingWorldBuildingTemplateStore : public SubsystemInterface
{
public:
	LivingWorldBuildingTemplateStore();
	virtual ~LivingWorldBuildingTemplateStore();
	virtual void init();
	virtual void reset();
	virtual void update();

	typedef _STL::hash_map<AsciiString, LivingWorldBuildingTemplate, rts::hash<AsciiString>, _STL::equal_to<AsciiString> > TemplateMap;

	const LivingWorldBuildingTemplate *getEmergencyBackupTemplateForBadLoads();

private:
	UnsignedByte m_unk0x0C[4];
	TemplateMap m_templates;												// +0x10
	UnsignedByte m_unk0x24[0x38 - 0x24];									// +0x24, a member the constructor builds
};

extern LivingWorldBuildingTemplateStore *TheLivingWorldBuildingTemplateStore;

#endif
