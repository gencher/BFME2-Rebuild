// MapUtil.h: the map-list and start-position helpers (GameClient/MapUtil). Only the functions a
// written body calls are declared; signatures are the map's decorated names.
#pragma once
#ifndef BFME2_MAPUTIL_H
#define BFME2_MAPUTIL_H

#include "Common/GameType.h"
#include "Common/AsciiString.h"
#include "Common/Coord3D.h"

class GameInfo;
class GameWindow;
class MapMetaData;
class Image;
struct Region3D;
struct ICoord2D;

void positionStartSpots(AsciiString mapName, GameWindow **buttonMapStartPositions, GameWindow *mapWindow, GameWindow *extra);
void positionStartSpots(GameInfo *myGame, GameWindow **buttonMapStartPositions, GameWindow *mapWindow, GameWindow *extra);

void findDrawPositions(Int startX, Int startY, Int width, Int height, Region3D extent, ICoord2D *ul, ICoord2D *lr);
void positionAdditionalImages(MapMetaData *mmd, GameWindow *mapWindow, Bool force);

Image *getMapPreviewImage(AsciiString mapName);
void positionStartSpotControls(GameWindow *button, GameWindow *mapWindow, Coord3D *pos, MapMetaData *mmd, GameWindow *buttonMapStartPositions[]);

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
