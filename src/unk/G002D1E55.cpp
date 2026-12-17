// cl: /O1 /EHs /EHc-
// Generated from the ledger; map snapshot c591f7146f88c8a8248ebb8ae22f0c978c22aed463db64e05ef57ff0dfae99cc
// object=G002D1E55 name-evidence=invented
// Extents and edges are hypotheses; byte verification alone does not establish original TU boundaries.
#include "GameClient/AptCampaignReview.h"
#include "GameClient/AptDisconnectScreen.h"
#include "GameClient/AptLanLobby.h"
#include "GameClient/AptCampaignMenu.h"
#include "GameClient/AptSaveLoad.h"
#include "GameClient/AptCreateAHero.h"
#include "GameClient/AptInGameChat.h"
#include "GameClient/AptMainMenu.h"
#include "GameClient/AptPlayerStatus.h"
#include "GameClient/AptOnlineShell.h"
#include "GameClient/AptOptions.h"
#include "GameClient/AptQuitMenu.h"
#include "GameClient/AptScoreScreen.h"
#include "GameClient/AptStrategicPlayerStatus.h"
#include "GameClient/AptSkirmish.h"
#include "GameClient/AptTimeLine.h"
#include "GameClient/AptWindowFactories.h"

extern int g_skirmishMode;

// FUNCTION: BFME2 0x002D1E55 size=58 name=?Rva002D1E55Create@@YGPAVRva0051268C@@PAX@Z evidence=?:placeholder tier=B hypothesis:mm1-gap-unit
GameWindow *__stdcall createAptGameWindow(GameWindowCreationData *creationData)
{
	return new _bfme_AptGameWindow(creationData);
}
// FUNCTION: BFME2 0x002D1E8F size=58 name=?Rva002D1E8FCreate@@YGPAVRva00512AC8@@PAX@Z evidence=?:placeholder tier=B hypothesis:mm1-gap-unit
GameWindow *__stdcall createAptCampaignReviewWindow(GameWindowCreationData *creationData)
{
	return new AptCampaignReview(creationData);
}

// FUNCTION: BFME2 0x002D1EC9 size=58 name=?createAptScreenObjectives@@YGPAXPAX@Z evidence=N:ledger tier=B hypothesis:mm1-gap-unit
GameWindow *__stdcall createAptDisconnectScreenWindow(GameWindowCreationData *creationData)
{
	return new AptDisconnectScreen(creationData);
}
// FUNCTION: BFME2 0x002D1F03 size=58 name=?Rva002D1F03Create@@YGPAVRva005142B0@@PAX@Z evidence=?:placeholder tier=B hypothesis:mm1-gap-unit
GameWindow *__stdcall createAptCreateAHeroWindow(GameWindowCreationData *creationData)
{
	return new AptCreateAHero(creationData);
}
// FUNCTION: BFME2 0x002D1F3D size=58 name=?Rva002D1F3DCreate@@YGPAVRva004E8B38@@PAX@Z evidence=?:placeholder tier=B hypothesis:mm1-gap-unit
GameWindow *__stdcall createAptInGameChatWindow(GameWindowCreationData *creationData)
{
	return new AptInGameChat(creationData);
}
// FUNCTION: BFME2 0x002D1F77 size=58 name=?Rva002D1F77Create@@YGPAVAptLanLobby@@PAX@Z evidence=?:placeholder tier=B hypothesis:mm1-gap-unit
GameWindow *__stdcall createAptLanLobbyWindow(GameWindowCreationData *creationData)
{
	return new AptLanLobby(creationData);
}
// FUNCTION: BFME2 0x002D1FB1 size=58 name=?Rva002D1FB1Create@@YGPAVRva00516211@@PAX@Z evidence=?:placeholder tier=B hypothesis:mm1-gap-unit
GameWindow *__stdcall createAptMainMenuWindow(GameWindowCreationData *creationData)
{
	return new AptMainMenu(creationData);
}
// FUNCTION: BFME2 0x002D1FEB size=58 name=?Rva002D1FEBCreate@@YGPAVRva004E4A45@@PAX@Z evidence=?:placeholder tier=B hypothesis:mm1-gap-unit
GameWindow *__stdcall createAptPlayerStatusWindow(GameWindowCreationData *creationData)
{
	return new AptPlayerStatus(creationData);
}
// FUNCTION: BFME2 0x002D2025 size=58 name=?Rva002D2025Create@@YGPAVRva005173F8@@PAX@Z evidence=?:placeholder tier=B hypothesis:mm1-gap-unit
GameWindow *__stdcall createAptOnlineShellWindow(GameWindowCreationData *creationData)
{
	return new AptOnlineShell(creationData);
}
// FUNCTION: BFME2 0x002D205F size=58 name=?Rva002D205FCreate@@YGPAVRva0051A78E@@PAX@Z evidence=?:placeholder tier=B hypothesis:mm1-gap-unit
GameWindow *__stdcall createAptOptionsWindow(GameWindowCreationData *creationData)
{
	return new AptOptions(creationData);
}
// FUNCTION: BFME2 0x002D2099 size=58 name=?Rva002D2099Create@@YGPAVRva0051BADF@@PAX@Z evidence=?:placeholder tier=B hypothesis:mm1-gap-unit
GameWindow *__stdcall createAptQuitMenuWindow(GameWindowCreationData *creationData)
{
	return new AptQuitMenu(creationData);
}
// FUNCTION: BFME2 0x002D20D3 size=58 name=?createAptScreenQuickMatchMenu@@YGPAXPAX@Z evidence=N:ledger tier=B hypothesis:mm1-gap-unit
GameWindow *__stdcall createAptSaveLoadWindow(GameWindowCreationData *creationData)
{
	return new AptSaveLoad(creationData);
}
// FUNCTION: BFME2 0x002D210D size=58 name=?Rva002D210DCreate@@YGPAVRva0051D1E6@@PAX@Z evidence=?:placeholder tier=B hypothesis:mm1-gap-unit
GameWindow *__stdcall createAptScoreScreenWindow(GameWindowCreationData *creationData)
{
	return new AptScoreScreen(creationData);
}
// FUNCTION: BFME2 0x002D2147 size=58 name=?Rva002D2147Create@@YGPAVRva005202C8@@PAX@Z evidence=?:placeholder tier=B hypothesis:mm1-gap-unit
GameWindow *__stdcall createAptTimeLineWindow(GameWindowCreationData *creationData)
{
	return new AptTimeLine(creationData);
}
// FUNCTION: BFME2 0x002D2181 size=58 name=?Rva002D2181Create@@YGPAVAptCampaignMenu@@PAX@Z evidence=?:placeholder tier=B hypothesis:mm1-gap-unit
GameWindow *__stdcall createAptCampaignMenuWindow(GameWindowCreationData *creationData)
{
	return new AptCampaignMenu(creationData);
}
// FUNCTION: BFME2 0x002D21BB size=64 name=?Rva002D21BBCreate@@YGPAVAptSkirmish@@PAX@Z evidence=?:placeholder tier=B hypothesis:mm1-gap-unit
GameWindow *__stdcall createAptSkirmishWindow(GameWindowCreationData *creationData)
{
	return new AptSkirmish(creationData, g_skirmishMode);
}
// FUNCTION: BFME2 0x002D21FB size=58 name=?Rva002D21FBCreate@@YGPAVRva00523825@@PAX@Z evidence=?:placeholder tier=B hypothesis:mm1-gap-unit
GameWindow *__stdcall createAptStrategicPlayerStatusWindow(GameWindowCreationData *creationData)
{
	return new AptStrategicPlayerStatus(creationData);
}
