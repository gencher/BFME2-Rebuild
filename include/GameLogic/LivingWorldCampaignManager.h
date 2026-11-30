// LivingWorldCampaignManager.h: the War of the Ring campaign manager (TheCampaignManager). Only the members
// LivingWorldLogic uses are declared: the current campaign index at +0x10 and the campaign vector at +0x14.
#pragma once
#ifndef BFME2_LIVINGWORLDCAMPAIGNMANAGER_H
#define BFME2_LIVINGWORLDCAMPAIGNMANAGER_H

#include "Common/GameType.h"

class LivingWorldTutorial;

class LivingWorldCampaignManager
{
public:
	Bool hasTutorial();					// the current campaign has a tutorial and a War of the Ring game runs
	LivingWorldTutorial *getTutorial();			// the current campaign's tutorial, or 0
};

// The tutorial of a campaign: a list of tasks with a running flag.
class LivingWorldTutorial
{
public:
	void resetTasks();
};

extern LivingWorldCampaignManager *TheCampaignManager;

#endif
