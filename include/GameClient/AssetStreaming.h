// AssetStreaming.h: the asset-streaming subsystem and the deferred device-release pump that the long loading loops
// service between steps (GameLogic's player and object setup, GameClient::update).
// W3DDisplay::init creates the subsystem (a SubsystemInterface that owns an AssetManagerImpl); GameEngine::update
// and the loading loops call its update(). WW3D2's texture.cpp defines bfmeReleaseQueuedDeviceInterfaces.
#pragma once
#ifndef BFME2_ASSETSTREAMING_H
#define BFME2_ASSETSTREAMING_H

#include "Common/SubsystemInterface.h"

extern SubsystemInterface *TheAssetStreaming;

void bfmeReleaseQueuedDeviceInterfaces(void);

#endif
