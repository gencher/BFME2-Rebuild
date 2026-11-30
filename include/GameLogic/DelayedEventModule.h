// DelayedEventModule.h: the base of the timed campaign events LivingWorldLogic queues (audio, camera, spline
// camera, world text and region flash events; the save labels their kind "DelayedEventType"). A Snapshot;
// LivingWorldLogic destroys them through the virtual destructor in slot 0.
#pragma once
#ifndef BFME2_DELAYEDEVENTMODULE_H
#define BFME2_DELAYEDEVENTMODULE_H

#include "Common/Snapshot.h"

class DelayedEventModule : public Snapshot
{
public:
	virtual ~DelayedEventModule();
};

#endif
