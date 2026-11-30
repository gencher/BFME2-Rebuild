// GettingBuiltBehavior.h: the module that builds a structure up while its workers construct it (SIZE 0x44 so far
// as the constructor shows: the UpdateModule base ends at +0x20, the GettingBuiltBehaviorInterface table sits at +0x20
// and the members follow from +0x24).
// Only the members whose bodies are written are declared; the rest of the class waits for its rows.
#pragma once
#ifndef BFME2_GETTINGBUILTBEHAVIOR_H
#define BFME2_GETTINGBUILTBEHAVIOR_H

#include "GameLogic/Module/UpdateModule.h"

class GettingBuiltBehavior : public UpdateModule
{
public:
	virtual NameKeyType getModuleNameKey() const;	// Module slot 4, 0x004543EB
};

#endif
