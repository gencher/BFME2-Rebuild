// AptWindowFactories.h: the functions that create the Apt windows (0x002D1E55 - 0x002D2235). Each window class answers its own from
// getWindowFactory, and the window manager calls it when a movie needs that window.
#pragma once
#ifndef BFME2_APTWINDOWFACTORIES_H
#define BFME2_APTWINDOWFACTORIES_H

#include "GameClient/GameWindow.h"

GameWindow *__stdcall createAptGameWindow(GameWindowCreationData *creationData);
GameWindow *__stdcall createAptCampaignReviewWindow(GameWindowCreationData *creationData);
GameWindow *__stdcall createAptDisconnectScreenWindow(GameWindowCreationData *creationData);
GameWindow *__stdcall createAptCreateAHeroWindow(GameWindowCreationData *creationData);
GameWindow *__stdcall createAptInGameChatWindow(GameWindowCreationData *creationData);
GameWindow *__stdcall createAptLanLobbyWindow(GameWindowCreationData *creationData);
GameWindow *__stdcall createAptMainMenuWindow(GameWindowCreationData *creationData);
GameWindow *__stdcall createAptPlayerStatusWindow(GameWindowCreationData *creationData);
GameWindow *__stdcall createAptOnlineShellWindow(GameWindowCreationData *creationData);
GameWindow *__stdcall createAptOptionsWindow(GameWindowCreationData *creationData);
GameWindow *__stdcall createAptQuitMenuWindow(GameWindowCreationData *creationData);
GameWindow *__stdcall createAptSaveLoadWindow(GameWindowCreationData *creationData);
GameWindow *__stdcall createAptScoreScreenWindow(GameWindowCreationData *creationData);
GameWindow *__stdcall createAptTimeLineWindow(GameWindowCreationData *creationData);
GameWindow *__stdcall createAptCampaignMenuWindow(GameWindowCreationData *creationData);
GameWindow *__stdcall createAptSkirmishWindow(GameWindowCreationData *creationData);
GameWindow *__stdcall createAptStrategicPlayerStatusWindow(GameWindowCreationData *creationData);

#endif
