// TerrainVisual.h: the client-side terrain subsystem (TheTerrainVisual).
// Target facts: TerrainLogic::loadMap calls slot 4 of its table (offset 0x10) once the map's
// chunks are parsed, passing the map name, the chunk stream and the three water area sets TerrainLogic owns.
#pragma once
#ifndef BFME2_GAMECLIENT_TERRAINVISUAL_H
#define BFME2_GAMECLIENT_TERRAINVISUAL_H

#include "Common/AsciiString.h"
#include "Common/GameType.h"
#include "GameLogic/Map/AreaSet.h"
#include "Common/Snapshot.h"
#include "Common/SubsystemInterface.h"

class ChunkInputStream;
class Coord3D;
class Drawable;
class Object;
struct RGBColor;
class TerrainType;
class RiverArea;
class StandingWaterArea;
class StandingWaveArea;

// Bases as in Zero Hour (Snapshot at +0x00, SubsystemInterface at +0x04, SIZE 0x10 together): the primary
// table 0x00803910 starts with Snapshot's four slots (dtor 0x002DABBB, loadPostProcess, GetSnapshotName
// 0x002DAB5E, xfer 0x00306A9B), and W3DTerrainVisual's SubsystemInterface table 0x007C8068 holds init
// 0x00091AEA, reset 0x00091CA7 and update 0x00091D0D; TheTimingLog's update 0x002431CB resets the terrain
// through the +0x04 table (slot 9).
class TerrainVisual : public Snapshot, public SubsystemInterface
{
public:
	virtual ~TerrainVisual();						// slot 0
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
	virtual void removeBibHighlighting() = 0;		// slot 15: the render object's bib-highlight reset
	virtual void rva00091E19(int, float, int) = 0;	// slot 16
	virtual void rva00091E38() = 0;					// slot 17: per-frame tree and shrub buffer update (TerrainLogic::update calls it after the water list)
};

extern TerrainVisual *TheTerrainVisual;

#endif
