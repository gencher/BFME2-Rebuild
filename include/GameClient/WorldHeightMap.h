// Portions derived from Command & Conquer Generals and Command & Conquer Generals Zero Hour, (c) Electronic Arts Inc., GPL-3.0-or-later; see LICENSE and NOTICE.
// WorldHeightMap.h: terrain height grid and cell flip-state storage.
#pragma once
#ifndef BFME2_WORLDHEIGHTMAP_H
#define BFME2_WORLDHEIGHTMAP_H

#include <stddef.h>
#include <vector>
#include "Common/GameType.h"
#include "Common/ICoord2D.h"
#include "Common/AsciiString.h"
#include "WWLib/RefCountClass.h"

// World units per height-map cell along X and Y (Zero Hour keeps it in MapObject.h).
#define MAP_XY_FACTOR (10.0f)
// World units per height step (16-bit samples).
#define MAP_HEIGHT_SCALE (MAP_XY_FACTOR / 256.0f)

struct DataChunkInfo;
class ChunkInputStream;
class StandingWaterArea;
class RiverArea;
class StandingWaveArea;
template <class AREA> class AreaSet;
class DataChunkInput;
class TileData;

// One terrain texture class: the run of tiles it owns and its name (retail record stride 0x28).
struct TXTextureClass
{
	Int firstTile;
	Int numTiles;
	Int width;
	Int isBlendEdgeTile;
	AsciiString name;
	unsigned char m_unk0x14[0x14];
};
typedef char TXTextureClassSize[(sizeof(TXTextureClass) == 0x28) ? 1 : -1];

struct TargaHeader
{
	UnsignedByte idLength;
	UnsignedByte colorMapType;
	UnsignedByte imageType;
	UnsignedByte colorMapSpecification[5];
	UnsignedShort xOrigin;
	UnsignedShort yOrigin;
	UnsignedShort width;
	UnsignedShort height;
	UnsignedByte pixelDepth;
	UnsignedByte descriptor;
};

class InputStream
{
public:
	virtual Int read(UnsignedByte *buffer, Int numBytes) = 0;
};

class WorldHeightMap : public RefCountClass
{
public:
	WorldHeightMap();
	WorldHeightMap(ChunkInputStream *stream, AreaSet<StandingWaterArea> *standingWater, AreaSet<RiverArea> *rivers, AreaSet<StandingWaveArea> *waves);	// 0x000B0C38
	virtual ~WorldHeightMap();
	virtual bool parseBlendTileData(DataChunkInput &file, DataChunkInfo *info);
	static Int countTiles(InputStream *stream, Bool *halfTile = 0);

	UnsignedShort getHeight(Int xIndex, Int yIndex) const;
	void setHeight(Int xIndex, Int yIndex, UnsignedShort height);
	Bool getFlipState(Int xIndex, Int yIndex) const;
	Bool setDrawOrg(Int xOrg, Int yOrg);	// 0x000AC40D
	AsciiString getTerrainNameAt(Real x, Real y);	// 0x000AEC4E
	void getUVForNdx(Int tileNdx, Real *minU, Real *minV, Real *maxU, Real *maxV, Bool fullTile);
	static Bool ParseWorldDictDataChunk(DataChunkInput &file, DataChunkInfo *info, void *userData);

	Int getXExtent() const { return m_width; }
	Int getYExtent() const { return m_height; }
	Int getBorderSize() const { return m_borderSize; }
	Int getDataSize() const { return m_dataSize; }
	UnsignedShort *getDataPtr() const { return m_data; }

	// The height sample with each index pinned to the map (Zero Hour's BaseHeightMapRenderObjClass::getClipHeight).
	UnsignedShort getClipHeight(Int x, Int y)
	{
		if (x < 0)
			x = 0;
		else if (x >= m_width)
			x = m_width - 1;
		if (y < 0)
			y = 0;
		else if (y >= m_height)
			y = m_height - 1;
		return m_data[x + y * m_width];
	}

	Int m_width;
	Int m_height;
	Int m_borderSize;
	std::vector<ICoord2D> m_boundaries;
	Int m_dataSize;
	UnsignedShort *m_data;
	std::vector<UnsignedByte> m_cellFlipState;
	Int m_flipStateWidth;
	unsigned char m_unk0x38[0x60];
	Short *m_tileNdxes;				// +0x98 tile index of every height cell (four cells pack into one tile)
	unsigned char m_unk0x9C[0x14];
	TileData *m_sourceTiles[1024];	// +0xB0 the tile bitmap of every texture-class tile
	unsigned char m_unk0x10B0[0x7018];
	Int m_numTextureClasses;		// +0x80C8
	unsigned char m_unk0x80CC[4];
	TXTextureClass m_textureClasses[256];	// +0x80D0
	unsigned char m_unk0xA8D0[0x7804];
	Int m_terrainTexHeight;			// +0x120D4 height of the terrain texture
	unsigned char m_unk0x120D8[8];
	Int m_drawOriginX;				// +0x120E0
	Int m_drawOriginY;				// +0x120E4
	Int m_drawWidthX;				// +0x120E8
	Int m_drawHeightY;				// +0x120EC
};

typedef char WorldHeightMapWidthOffset[(offsetof(WorldHeightMap, m_width) == 0x08) ? 1 : -1];
typedef char WorldHeightMapBorderOffset[(offsetof(WorldHeightMap, m_borderSize) == 0x10) ? 1 : -1];
typedef char WorldHeightMapDataSizeOffset[(offsetof(WorldHeightMap, m_dataSize) == 0x20) ? 1 : -1];
typedef char WorldHeightMapDataOffset[(offsetof(WorldHeightMap, m_data) == 0x24) ? 1 : -1];
typedef char WorldHeightMapDrawOriginOffset[(offsetof(WorldHeightMap, m_drawOriginX) == 0x120E0) ? 1 : -1];
typedef char WorldHeightMapTileNdxOffset[(offsetof(WorldHeightMap, m_tileNdxes) == 0x98) ? 1 : -1];
typedef char WorldHeightMapSourceTilesOffset[(offsetof(WorldHeightMap, m_sourceTiles) == 0xB0) ? 1 : -1];
typedef char WorldHeightMapTexHeightOffset[(offsetof(WorldHeightMap, m_terrainTexHeight) == 0x120D4) ? 1 : -1];
typedef char WorldHeightMapTexClassOffset[(offsetof(WorldHeightMap, m_textureClasses) == 0x80D0) ? 1 : -1];
typedef char WorldHeightMapFlipWidthOffset[(offsetof(WorldHeightMap, m_flipStateWidth) == 0x34) ? 1 : -1];

#endif
