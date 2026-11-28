// Render2DClass.h: WW3D2's 2D screen-space batch renderer (the object W3DDisplay keeps at +0x168).
// Only the members that retail callers reach are declared; the instance layout is not recovered here.
#pragma once
#ifndef BFME2_RENDER2DCLASS_H
#define BFME2_RENDER2DCLASS_H

class RectClass;

class Render2DClass
{
public:
	void Set_Coordinate_Range(const RectClass &range);	// 0x001188C0
};

#endif
