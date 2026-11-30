// AssetInit.h: the asset manager start-up W3DDisplay::init runs once the render device exists.
#pragma once
#ifndef BFME2_ASSETINIT_H
#define BFME2_ASSETINIT_H

#include "Common/AsciiString.h"

// Starts the asset manager on the mod directory and the mod archive (assetinit.cpp, 0x0012CFA0).
bool InitializeAssetManager(AsciiString modDirectory, AsciiString modArchive, bool useMod);

// assetmanager.cpp 0x0061F150; W3DDisplay::init calls it with 0 when the command line asks for it.
void bfmeClearReceiverFlag(int flag);

#endif
