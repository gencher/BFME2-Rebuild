// LivingWorldXfer.h: the save-game transfers of the War of the Ring ids and enumerated values. Each hands the
// value to Xfer::XferEnum (slot 37) under its type name, 4 bytes (the name literal is the evidence for each one).
#pragma once
#ifndef BFME2_LIVINGWORLDXFER_H
#define BFME2_LIVINGWORLDXFER_H

#include "Common/GameType.h"

class Xfer;

void XferLivingWorldArmyID(Xfer *xfer, Int *id);			// "LivingWorldArmyID", LivingWorldArmy.cpp
void XferLivingWorldBuildingID(Xfer *xfer, Int *id);			// "LivingWorldBuildingID"
void XferLivingWorldBuildPlotID(Xfer *xfer, Int *id);			// "LivingWorldBuildPlotID"
void XferLivingWorldSpawnArmyID(Xfer *xfer, Int *id);			// "LivingWorldSpawnArmyID"
void XferLivingWorldPlayerID(Xfer *xfer, Int *id);			// "LivingWorldPlayerID"
void XferLivingWorldRegionID(Xfer *xfer, Int *id);			// "LivingWorldRegionID", LivingWorldRegion.cpp
void XferGameDifficulty(Xfer *xfer, Int *difficulty);			// "GameDifficulty" (0x00305BEA)

// LivingWorldLogic.cpp's own: delayed event types, turn phases and delayed region victory flags.
void XferDelayedEventType(Xfer *xfer, Int *type);
void XferLivingWorldTurnPhase(Xfer *xfer, Int *phase);
void XferLivingWorldRegionVictoryFlags(Xfer *xfer, UnsignedInt *flags);

#endif
