// LivingWorldAutoResolveSession.h: one battle being auto-resolved on the War of the Ring map. LivingWorldLogic
// owns the running session; update ends it once Update reports completion.
#pragma once
#ifndef BFME2_LIVINGWORLDAUTORESOLVESESSION_H
#define BFME2_LIVINGWORLDAUTORESOLVESESSION_H

class LivingWorldLogic;

class LivingWorldAutoResolveSession
{
public:
	LivingWorldAutoResolveSession(LivingWorldLogic *logic, int battleIndex);
	~LivingWorldAutoResolveSession();
	int Update();
};

#endif
