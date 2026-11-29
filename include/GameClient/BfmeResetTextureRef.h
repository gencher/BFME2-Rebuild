// Portions derived from Command & Conquer Generals and Command & Conquer Generals Zero Hour, (c) Electronic Arts Inc., GPL-3.0-or-later; see LICENSE and NOTICE.
// BfmeResetTextureRef.h: a one-pointer texture handle whose release is a plain out-of-line member (the ledger spells it
// BfmeResetTextureRef::clear, 0x0004D75B): when the pointer is set it releases the asset factory's reference
// (AssetFactoryBase::ReleaseRef 0x0061ED10) and zeroes the pointer. W3DMouse keeps one per cursor and animation frame in
// a 56 x 21 table, the default constructor is the trivial 0x00326BE6 (clear the pointer).
#pragma once
#ifndef BFME2_BFMERESETTEXTUREREF_H
#define BFME2_BFMERESETTEXTUREREF_H

#include "WW3D2/SurfaceClass.h"

class AssetFactoryBase;
class TextureAsset;

class BfmeResetTextureRef
{
public:
	BfmeResetTextureRef() : m_factory(0) {}
	void operator=(const TextureAsset &texture);		// 0x000424D0 (counts the new reference before dropping the old)
	void clear();					// 0x0004D75B
	SurfaceClass Get_Surface_Level();		// 0x00132D70 (level 0 of the texture's surfaces)
	void Release_Device_Resources();		// 0x00132CAD (a default-pool texture is released before the device resets)
	void Recreate_Device_Resources();		// 0x00132CD9 (and made again afterwards)
	bool isSet() const { return m_factory != 0; }

private:
	AssetFactoryBase *m_factory;			// +0x0
};

typedef char BfmeResetTextureRefSize[(sizeof(BfmeResetTextureRef) == 4) ? 1 : -1];

#endif
