// SplineService.h: the spline service GameEngine::init registers as TheSplineService. Retail's subsystem has
// no members and every slot it declares is empty; GameEngine::init constructs it inline.
#pragma once
#ifndef BFME2_SPLINESERVICE_H
#define BFME2_SPLINESERVICE_H

#include "Common/SubsystemInterface.h"

class SplineService : public SubsystemInterface
{
public:
	SplineService() {}
	virtual ~SplineService() {}

	virtual void init() {}
	virtual void reset() {}
	virtual void update() {}
};

extern SplineService *TheSplineService;

#endif
