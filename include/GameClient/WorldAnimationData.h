// WorldAnimationData: one 2D animation that InGameUI plays at a world position.
// Retail layout (addWorldAnimation, 0x1C bytes): the animation instance, the world
// position, the logic frame it expires on, the options, and the Z rise per second.
#pragma once
#ifndef BFME2_WORLDANIMATIONDATA_H
#define BFME2_WORLDANIMATIONDATA_H

#include "Common/GameType.h"
#include "Common/Coord3D.h"
#include "GameClient/WorldAnimationOptions.h"

class Anim2D;

class WorldAnimationData
{
public:
	WorldAnimationData()
	{
		m_anim = 0;
		m_worldPos.zero();
		m_expireFrame = 0;
		m_options = (WorldAnimationOptions)0;
		m_zRisePerSecond = 0.0f;
	}
	~WorldAnimationData() { }

	Anim2D *m_anim;							// +0x00 the animation instance
	Coord3D m_worldPos;						// +0x04 position in the world
	UnsignedInt m_expireFrame;				// +0x10 logic frame it expires on
	WorldAnimationOptions m_options;		// +0x14
	Real m_zRisePerSecond;					// +0x18 Z units to rise per second
};
// SIZE 0x1C

#endif
