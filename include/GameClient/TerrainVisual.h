// TerrainVisual.h: the client-side terrain subsystem (TheTerrainVisual).
// Target facts: TerrainLogic::loadMap calls slot 4 of its table (offset 0x10) once the map's
// chunks are parsed, passing the map name, the chunk stream and the three water area sets TerrainLogic owns.
#pragma once
#ifndef BFME2_GAMECLIENT_TERRAINVISUAL_H
#define BFME2_GAMECLIENT_TERRAINVISUAL_H

#include "Common/AsciiString.h"
#include "GameLogic/Map/AreaSet.h"

class ChunkInputStream;
class RiverArea;
class StandingWaterArea;
class StandingWaveArea;

class TerrainVisual
{
public:
	virtual ~TerrainVisual();						// slot 0
	virtual void slot1() = 0;						// slot 1
	virtual void slot2() = 0;						// slot 2
	virtual void slot3() = 0;						// slot 3
	virtual Bool load(const AsciiString &filename, ChunkInputStream *stream,
		AreaSet<StandingWaterArea> *standingWater, AreaSet<RiverArea> *rivers,
		AreaSet<StandingWaveArea> *standingWaves) = 0;	// slot 4 (W3DTerrainVisual::load)
};

extern TerrainVisual *TheTerrainVisual;

#endif
