// Render2DRawArray.h: the growable raw arrays Render2DClass keeps its geometry in. Each holds a data pointer, a capacity,
// the count of elements in use and the growth step (16 bytes).
#pragma once
#ifndef BFME2_RENDER2DRAWARRAY_H
#define BFME2_RENDER2DRAWARRAY_H

#include <stdlib.h>

// One 44-byte vertex element; its members are not recovered.
struct BfmeRenderVertex
{
	unsigned char m_bytes[44];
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

private:
	unsigned short *Data;		// +0x0
	unsigned int Size;			// +0x4
	unsigned int Count;			// +0x8
	unsigned int GrowthStep;	// +0xC
};

#endif
