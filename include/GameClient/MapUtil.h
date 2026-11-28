// MapUtil.h: the map-list and start-position helpers (GameClient/MapUtil). Only the functions a
// written body calls are declared; signatures are the map's decorated names.
#pragma once
#ifndef BFME2_MAPUTIL_H
#define BFME2_MAPUTIL_H

#include "Common/GameType.h"
#include "Common/AsciiString.h"
#include "Common/ICoord2D.h"
#include "Common/Region3D.h"
#include <list>

class GameInfo;
class GameWindow;
class MapMetaData;
class Image;
class Coord3D;

// Where the supply and tech markers of the shown map sit inside its preview window.
struct SupplyAndTechImageLocations
{
	_STL::list<ICoord2D> m_techPosList;
	_STL::list<ICoord2D> m_supplyPosList;
};
extern SupplyAndTechImageLocations TheSupplyAndTechImageLocations;

void findDrawPositions(Int startX, Int startY, Int width, Int height, Region3D extent, ICoord2D *ul, ICoord2D *lr);
void positionAdditionalImages(MapMetaData *mmd, GameWindow *mapWindow, bool force);
void positionStartSpotControls(GameWindow *button, GameWindow *mapWindow, Coord3D *pos, MapMetaData *mmd, GameWindow *buttonMapStartPositions[]);
Image *getMapPreviewImage(AsciiString mapName);

void positionStartSpots(AsciiString mapName, GameWindow **buttonMapStartPositions, GameWindow *mapWindow, GameWindow *extra);
void positionStartSpots(GameInfo *myGame, GameWindow **buttonMapStartPositions, GameWindow *mapWindow, GameWindow *extra);

Bool Rva00300E42Check(GameInfo *game);										// map-transfer eligibility check
bool isValidMap(AsciiString mapName, bool isMultiplayer);

// Orders the map list by player count, then by display name.
struct MapSortByPlayers
{
	bool operator()(MapMetaData *left, MapMetaData *right) const;
};

// Orders the map list by file name.
struct MapSortByFileName
{
	bool operator()(MapMetaData *left, MapMetaData *right) const;
};

#endif
