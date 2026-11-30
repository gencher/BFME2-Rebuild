// DelayedEventModule.h: the base of the timed campaign events LivingWorldLogic queues (audio, camera, spline
// camera, world text and region flash events; the save labels their kind "DelayedEventType"). A Snapshot;
// LivingWorldLogic destroys them through the virtual destructor in slot 0.
#pragma once
#ifndef BFME2_DELAYEDEVENTMODULE_H
#define BFME2_DELAYEDEVENTMODULE_H

#include "Common/GameType.h"
#include "Common/Snapshot.h"

class DelayedEventModule : public Snapshot
{
public:
	virtual ~DelayedEventModule();

	UnsignedInt m_framesLeft;		// +0x04, the delay in frames (at least one)
	Bool m_sequential;			// +0x08, waits in LivingWorldLogic's queue until the running events finish
};

#endif
