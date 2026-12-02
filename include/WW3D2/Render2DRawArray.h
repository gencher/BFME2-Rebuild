// Render2DRawArray.h: the growable raw arrays Render2DClass keeps its geometry in. Each holds a data pointer, a capacity,
// the count of elements in use and the growth step (16 bytes).
#pragma once
#ifndef BFME2_RENDER2DRAWARRAY_H
#define BFME2_RENDER2DRAWARRAY_H

#include <stdlib.h>
#include "WWMath/Vector2.h"
#include "WWMath/Vector3.h"

// One 44-byte vertex element (Render2DClass::Add_Tri fills the position, the colour and the texture coordinates).
struct BfmeRenderVertex
{
	Vector3 Position;				// +0x00
	unsigned char m_unk0C[12];		// +0x0C
	unsigned long Diffuse;			// +0x18
	Vector2 UV;						// +0x1C
	unsigned char m_unk24[8];		// +0x24
};

// Two 16-bit vertex indices: Render2DClass::Add_Quad writes a pair at once, Add_Tri one index at a time.
union Render2DIndexPair
{
	unsigned long Pair;
	unsigned short Index[2];
};

class Render2DRawArray
{
public:
	Render2DRawArray();
	~Render2DRawArray() { free(Data); }
	BfmeRenderVertex &operator[](unsigned int index);
	void Reset_Active() { Count = 0; }

private:
	BfmeRenderVertex *Data;		// +0x0
	unsigned int Size;			// +0x4
	unsigned int Count;			// +0x8
	unsigned int GrowthStep;	// +0xC
};

// The 16-bit index array that goes with the vertices.
class Render2DIndexArray
{
public:
	~Render2DIndexArray() { free(Data); }
	void Reset_Active() { Count = 0; }
	unsigned short *At(unsigned int index);	// the index at the position, or the first past the active count

private:
	unsigned short *Data;		// +0x0
	unsigned int Size;			// +0x4
	unsigned int Count;			// +0x8
	unsigned int GrowthStep;	// +0xC
};

#endif
