// ExperienceCurve.h: the per-level experience scale an ExperienceTracker keeps (the 0x14-byte object
// at tracker +0x2C).
//
// Target facts: the object is a Snapshot (retail table 0x00C1AD60, xfer in slot 3) built by 0x0039AE30
// from its owning tracker. It holds the owner at +4, the current scale at +8 (1.0 when built), the base
// level at +0xC (1 when built) and at +0x10 the table of scales per level, which the retail lookup
// 0x0039B145 reads (1.0 when the table is empty). 0x0039B1E2 sets the base level and re-reads the scale.
#pragma once
#ifndef BFME2_EXPERIENCECURVE_H
#define BFME2_EXPERIENCECURVE_H

#include "Common/GameType.h"
#include "Common/Snapshot.h"
#include "Common/Vector.h"

class ExperienceTracker;

class ExperienceCurve : public Snapshot
{
public:
	Real at(Int level) const;												// 0x0039B145: the scale for a level; 1.0 when the table is empty
	void update(Int level);													// 0x0039B1E2

protected:
	const ExperienceTracker *m_owner;										// +0x04
	Real m_scale;															// +0x08
	Int m_baseLevel;														// +0x0C
	const _STL::vector<Real> *m_scales;										// +0x10
};
typedef char ExperienceCurveSizeCheck[sizeof(ExperienceCurve) == 0x14 ? 1 : -1];

#endif
