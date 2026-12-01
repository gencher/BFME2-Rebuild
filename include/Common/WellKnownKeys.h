// WellKnownKeys.h: further Zero Hour WellKnownKeys the game-setup code reads (the rest are declared in
// StaticNameKey.h). GameLogic::CreateMPPlayers sets them in each player's side Dict.
#pragma once
#ifndef BFME2_WELLKNOWNKEYS_H
#define BFME2_WELLKNOWNKEYS_H

#include "Common/StaticNameKey.h"

extern const StaticNameKey TheKey_playerIsSkirmish;
extern const StaticNameKey TheKey_skirmishDifficulty;
extern const StaticNameKey TheKey_playerStartMoney;
extern StaticNameKey TheKey_playerAIType;

#endif
