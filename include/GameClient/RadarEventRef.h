// Portions derived from Command & Conquer Generals and Command & Conquer Generals Zero Hour, (c) Electronic Arts Inc., GPL-3.0-or-later; see LICENSE and NOTICE.
// RadarEventRef.h: a reference-counted radar event (the marker the radar draws for an event).
//
// Target facts (retail game.dat 1.06, RVAs): release 0x002D335B counts the reference at +4 down and, when it reaches
// zero, tail-calls the object's second virtual function (no arguments) through its table at +0.
#pragma once
#ifndef BFME2_RADAREVENTREF_H
#define BFME2_RADAREVENTREF_H

class RadarEventRef
{
public:
	virtual ~RadarEventRef();
	virtual void destroy() = 0;

	void release();

protected:
	int m_refCount;		// +0x04
};

#endif
