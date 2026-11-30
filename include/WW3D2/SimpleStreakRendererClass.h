// SimpleStreakRendererClass.h: the shared streak renderer set-up (only the static init W3DDisplay::init calls is
// declared; 0x00129303 takes GlobalData's UseShadowMapping).
#pragma once
#ifndef BFME2_SIMPLESTREAKRENDERERCLASS_H
#define BFME2_SIMPLESTREAKRENDERERCLASS_H

class SimpleStreakRendererClass
{
public:
	static void Init(bool useShadowMapping);		// 0x00129303
};

#endif
