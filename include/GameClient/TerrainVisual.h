// TerrainVisual.h: the client-side terrain subsystem (TheTerrainVisual).
// Target facts: TerrainLogic::loadMap calls slot 4 of its table (offset 0x10) once the map's
// chunks are parsed, passing the map name, the chunk stream and the three water area sets TerrainLogic owns.
#pragma once
#ifndef BFME2_GAMECLIENT_TERRAINVISUAL_H
#define BFME2_GAMECLIENT_TERRAINVISUAL_H

#include "Common/AsciiString.h"
#include "Common/GameType.h"
#include "GameLogic/Map/AreaSet.h"

class ChunkInputStream;
class Coord3D;
class Drawable;
class Object;
struct RGBColor;
class TerrainType;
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
	virtual void slot5() = 0;						// slot 5
	virtual void getTerrainColorAt(Real x, Real y, RGBColor *color) = 0;		// slot 6
	virtual TerrainType *getTerrainTile(Real x, Real y) = 0;					// slot 7
	virtual Bool intersectTerrain(Coord3D *rayStart, Coord3D *rayEnd, Coord3D *result) = 0;	// slot 8
	virtual void slot9() = 0;						// slot 9
	virtual void addFactionBib(Object *object, Bool highlight, Real extra) = 0;	// slot 10
	virtual void slot11() = 0;						// slot 11
	virtual void addFactionBibDrawable(Drawable *drawable, Bool highlight, Real extra) = 0;	// slot 12
	virtual void removeFactionBibDrawable(Drawable *drawable) = 0;	// slot 13 (Zero Hour's order: InGameUI::destroyPlacementIcons passes each placement drawable)
	virtual void removeAllBibs() = 0;				// slot 14
};

extern TerrainVisual *TheTerrainVisual;

#endif
