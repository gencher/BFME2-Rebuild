// Render2DBatch.h: one draw batch of Render2DClass: a texture handle and four ranges of seven ints (0x74 bytes).
#pragma once
#ifndef BFME2_RENDER2DBATCH_H
#define BFME2_RENDER2DBATCH_H

#include "WW3D2/TextureBaseClass.h"

class BfmeRender2DBatch
{
public:
	BfmeRender2DBatch() {}
	BfmeRender2DBatch &operator=(const BfmeRender2DBatch &other);

	TextureClass Texture;	// +0x00
	int RangeA[7];			// +0x04
	int RangeB[7];			// +0x20
	int RangeC[7];			// +0x3C
	int RangeD[7];			// +0x58
};

typedef char BfmeRender2DBatch_size[(sizeof(BfmeRender2DBatch) == 0x74) ? 1 : -1];

#endif
