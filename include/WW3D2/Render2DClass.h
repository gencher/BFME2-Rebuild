// Render2DClass.h: WW3D2's 2D screen-space batch renderer (the object W3DDisplay keeps at +0x168).
// Only the members that retail callers reach are declared; the instance layout is not recovered here.
#pragma once
#ifndef BFME2_RENDER2DCLASS_H
#define BFME2_RENDER2DCLASS_H

#include <vector>
#include "WW3D2/Render2DBatch.h"
#include "WW3D2/Render2DRawArray.h"

class RectClass;
class Vector2;

class Render2DClass
{
public:
	~Render2DClass();	// 0x00119D00
	void Reset();	// 0x00119F00
	void Set_Coordinate_Range(const RectClass &range);	// 0x001188C0
	void Enable_Texturing(bool b) { m_texturing = b; }	// retail writes the byte inline
	void Add_Quad(const RectClass &rect, unsigned long color = 0xFFFFFFFF);
	void Add_Tri(const Vector2 &v0, const Vector2 &v1, const Vector2 &v2, const Vector2 &uv0, const Vector2 &uv1, const Vector2 &uv2, unsigned long color = 0xFFFFFFFF);	// 0x00045708
	void Add_Line(const Vector2 &p0, const Vector2 &p1, float width = 1.0f, unsigned long color = 0xFFFFFFFF);	// 0x00042A4D
	void Add_Outline(const RectClass &rect, float width = 1.0f, unsigned long color = 0xFFFFFFFF);	// 0x0011C1C0

private:
	char m_pad0x00[0x14];
	Render2DRawArray ArrayA;						// +0x14: the vertices
	Render2DIndexArray ArrayB;						// +0x24: the indices
	_STL::vector<BfmeRender2DBatch> Batches;		// +0x34
	TextureClass Texture;							// +0x40
	int CurrentBatch;								// +0x44: -1 while a texture is set and no batch holds it, else 0
	bool m_texturing;		// +0x48 (the constructor stores 1)
};

#endif
