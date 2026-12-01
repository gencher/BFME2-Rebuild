// ExperienceTrackerAutoResolve.h: the experience tracker of a unit in an auto-resolved battle.
//
// Target facts: the retail table 0x00C766A4 has ExperienceTracker's layout: slot 0 the deleting
// destructor, slot 1 loadPostProcess (shared with ExperienceTracker), slot 3 xfer 0x005DB074,
// which writes the version byte and then runs ExperienceTracker::xfer.
#pragma once
#ifndef BFME2_EXPERIENCETRACKERAUTORESOLVE_H
#define BFME2_EXPERIENCETRACKERAUTORESOLVE_H

#include "GameLogic/ExperienceTracker.h"

class ExperienceTrackerAutoResolve : public ExperienceTracker
{
protected:
	virtual void xfer(Xfer *xfer);										// 0x005DB074
};

#endif
