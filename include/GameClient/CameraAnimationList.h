// CameraAnimationList.h: the named camera animations (TheCameraAnimationList); ScriptActions looks an animation
// up by name to move the camera along it. GameEngine::init allocates it before the particle system.
#pragma once
#ifndef BFME2_CAMERAANIMATIONLIST_H
#define BFME2_CAMERAANIMATIONLIST_H

#include "Common/GameType.h"

class CameraAnimationList
{
public:
	CameraAnimationList();

private:
	UnsignedByte m_unk0x00[0x1C];	// a member at +0x00 and a vector at +0x10, not recovered yet
};

extern CameraAnimationList *TheCameraAnimationList;

#endif
