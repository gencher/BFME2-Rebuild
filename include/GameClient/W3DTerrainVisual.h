// W3DTerrainVisual.h: the Direct3D terrain subsystem behind TheTerrainVisual. Only the members the ledger rows
// use are declared; the rest of the layout is not recovered.
#pragma once
#ifndef BFME2_W3DTERRAINVISUAL_H
#define BFME2_W3DTERRAINVISUAL_H

#include <stddef.h>
#include "Common/GameType.h"
#include "GameClient/TerrainVisual.h"

class BaseHeightMapRenderObjClass;
class WorldHeightMap;

class W3DTerrainVisual : public TerrainVisual
{
public:
	virtual TerrainType *getTerrainTile(Real x, Real y);
	virtual Bool intersectTerrain(Coord3D *rayStart, Coord3D *rayEnd, Coord3D *result);
	virtual void removeAllBibs();

protected:
	Byte m_unk0x10[4];								// 0x10 (0x04..0x0F is TerrainVisual's SubsystemInterface)
	BaseHeightMapRenderObjClass *m_terrainRenderObject;	// 0x14
	Byte m_unk0x18[4];								// 0x18
	WorldHeightMap *m_logicHeightMap;				// 0x1C
};
typedef char W3DTerrainVisualSize[(sizeof(W3DTerrainVisual) == 0x20) ? 1 : -1];

#endif
