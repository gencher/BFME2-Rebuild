// Render2DClass.h: WW3D2's 2D screen-space batch renderer (the object W3DDisplay keeps at +0x168).
// Only the members that retail callers reach are declared; the instance layout is not recovered here.
#pragma once
#ifndef BFME2_RENDER2DCLASS_H
#define BFME2_RENDER2DCLASS_H

#include <vector>
#include "WW3D2/Render2DBatch.h"
#include "WW3D2/Render2DRawArray.h"
#include "WW3D2/TextureAsset.h"
#include "WWMath/Vector2.h"
#include "WWMath/Vector3.h"

#include "WWMath/RectClass.h"

class Render2DClass
{
public:
	~Render2DClass();	// 0x00119D00
	void Reset();	// 0x00119F00
	void Set_Coordinate_Range(const RectClass &range);	// 0x001188C0
	void Enable_Texturing(bool b) { m_texturing = b; }	// retail writes the byte inline
	void Set_Blend_Mode(int mode) { m_blendMode = mode; }	// retail writes the word inline
	void Set_Texture(const TextureAsset &tex)
	{
		if (Texture != tex) {
			Texture = tex;
			CurrentBatch = Texture.Has_Factory() ? -1 : 0;
		}
	}
	void Add_Quad(const RectClass &rect, unsigned long color = 0xFFFFFFFF);
	void Add_Quad(const RectClass &screen, const RectClass &uv, unsigned long color0, unsigned long color1, unsigned long color2, unsigned long color3);	// 0x00042719
	void Add_Tri(const Vector2 &v0, const Vector2 &v1, const Vector2 &v2, const Vector2 &uv0, const Vector2 &uv1, const Vector2 &uv2, unsigned long color = 0xFFFFFFFF);	// 0x00045708
	void Add_Line(const Vector2 &p0, const Vector2 &p1, float width = 1.0f, unsigned long color = 0xFFFFFFFF);	// 0x00042A4D
	void Add_Outline(const RectClass &rect, float width = 1.0f, unsigned long color = 0xFFFFFFFF);	// 0x0011C1C0

	// Screen coordinates to device coordinates (out-of-line copies 0x0004268C and 0x000426CA).
	void Convert_Vert(Vector3 &vert_out, const Vector2 &vert_in)
	{
		vert_out.X = vert_in.X * CoordinateScale.X + CoordinateOffset.X;
		vert_out.Y = vert_in.Y * CoordinateScale.Y + CoordinateOffset.Y;
		vert_out.Z = ZValue;
	}

	void Convert_Vert(Vector3 &vert_out, float x_in, float y_in)
	{
		vert_out.X = x_in * CoordinateScale.X + CoordinateOffset.X;
		vert_out.Y = y_in * CoordinateScale.Y + CoordinateOffset.Y;
		vert_out.Z = ZValue;
	}

	static float ZValue;								// the depth every 2D vertex gets
	static unsigned long (*ColorConverter)(unsigned long color);	// converts a vertex colour for the device (the identity by default)

	// The mask states the stencil helpers select (render2d.cpp keeps them in file statics).
	static void Reset_Mask_State();
	static void Set_Mask_Depth_Write_State();
	static void Set_Mask_Depth_Test_State();
	static void Set_Mask_Stencil_Write_State();
	static void Set_Mask_Stencil_Test_State();

private:
	BfmeRenderVertex *allocateGeometry(unsigned int vertexCount, unsigned int indexCount, Render2DIndexPair **indices, unsigned long *baseVertexPair);	// 0x0011BD80

	int m_blendMode;								// +0x00 (W3DDisplay's image draws select it per draw mode and restore 2)
	Vector2 CoordinateScale;						// +0x04
	Vector2 CoordinateOffset;						// +0x0C
	Render2DRawArray ArrayA;						// +0x14: the vertices
	Render2DIndexArray ArrayB;						// +0x24: the indices
	_STL::vector<BfmeRender2DBatch> Batches;		// +0x34
	TextureAsset Texture;							// +0x40
	int CurrentBatch;								// +0x44: -1 while a texture is set and no batch holds it, else 0
	bool m_texturing;		// +0x48 (the constructor stores 1)
};

inline void Render2DClass::Add_Quad(const RectClass &screen, const RectClass &uv, unsigned long color0, unsigned long color1, unsigned long color2, unsigned long color3)
{
	Render2DIndexPair *indices;
	unsigned long baseVertexPair;
	BfmeRenderVertex *vertices = allocateGeometry(4, 6, &indices, &baseVertexPair);

	Convert_Vert(vertices[0].Position, screen.Left, screen.Top);
	Convert_Vert(vertices[1].Position, screen.Left, screen.Bottom);
	Convert_Vert(vertices[2].Position, screen.Right, screen.Top);
	Convert_Vert(vertices[3].Position, screen.Right, screen.Bottom);

	vertices[0].UV.X = vertices[1].UV.X = uv.Left;
	vertices[2].UV.X = vertices[3].UV.X = uv.Right;
	vertices[0].UV.Y = vertices[2].UV.Y = uv.Top;
	vertices[1].UV.Y = vertices[3].UV.Y = uv.Bottom;

	vertices[0].Diffuse = ColorConverter(color0);
	vertices[1].Diffuse = ColorConverter(color2);
	vertices[2].Diffuse = ColorConverter(color1);
	vertices[3].Diffuse = ColorConverter(color3);

	indices[0].Pair = baseVertexPair + 0x10000;
	indices[1].Pair = baseVertexPair + 0x20002;
	indices[2].Pair = baseVertexPair + 0x30001;
}

#endif
