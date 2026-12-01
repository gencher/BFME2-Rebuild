// MapPictureTexture.h: the texture handle the map preview pictures hold.
// A TextureBaseClass whose constructor registers a MapPreviewTextureAssetFactory for the picture file; Image::bfmeSetTexture
// takes it by reference.
#pragma once
#ifndef BFME2_MAPPICTURETEXTURE_H
#define BFME2_MAPPICTURETEXTURE_H

#include "WW3D2/TextureAsset.h"

class MapPreviewTextureAssetFactory : public TextureAsset::Factory
{
public:
	explicit MapPreviewTextureAssetFactory(const char *filename);
	virtual void PreLoad(void);
};

class MapPictureTexture : public TextureBaseClass
{
public:
	MapPictureTexture(const char *filename)
	{
		Set_Texture(new MapPreviewTextureAssetFactory(filename));
	}
	void Set_Texture(AssetFactoryBase *factory);
};

#endif
