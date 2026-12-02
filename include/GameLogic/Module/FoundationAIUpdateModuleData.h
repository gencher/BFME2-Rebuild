// FoundationAIUpdateModuleData.h: the INI data of FoundationAIUpdate. SIZE 0x10.
// Target facts: ModuleFactory's 0x002534C2 allocates 0x10 bytes and builds it inline
// (table 0x00C4ED70, +0x08 = 0.0f, +0x0C = 0; the COMDAT constructor 0x0025349C has the
// same body); buildFieldParse 0x002534B1 adds the table VA 0x00BF00A0:
// RepairHealthPercentPerSecond (parsePercentToReal, +0x08) and BuildVariation (parseInt,
// +0x0C). CastleBehaviorModuleData derives from it: its constructor 0x0039A027 stores
// +0x08 and +0x0C before its own table pointer, and its buildFieldParse 0x0039ABC5 adds
// VA 0x00BF00A0 first.
#pragma once
#ifndef BFME2_FOUNDATIONAIUPDATEMODULEDATA_H
#define BFME2_FOUNDATIONAIUPDATEMODULEDATA_H

#include <stddef.h>
#include "Common/GameType.h"
#include "GameLogic/Module/ModuleData.h"

class FoundationAIUpdateModuleData : public ModuleData
{
public:
	FoundationAIUpdateModuleData() : m_repairHealthPercentPerSecond(0.0f), m_buildVariation(0) {}

	Real m_repairHealthPercentPerSecond;		// +0x08 RepairHealthPercentPerSecond
	Int m_buildVariation;						// +0x0C BuildVariation
};
// SIZE 0x10
typedef char FoundationAIUpdateModuleData_size[(sizeof(FoundationAIUpdateModuleData) == 0x10) ? 1 : -1];

#endif
