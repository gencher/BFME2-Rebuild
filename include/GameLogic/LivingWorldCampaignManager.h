// LivingWorldCampaignManager.h: the War of the Ring campaign manager (TheCampaignManager). Only the members
// LivingWorldLogic uses are declared: the current campaign index at +0x10 and the campaign vector at +0x14.
#pragma once
#ifndef BFME2_LIVINGWORLDCAMPAIGNMANAGER_H
#define BFME2_LIVINGWORLDCAMPAIGNMANAGER_H

#include "Common/GameType.h"
#include "Common/Snapshot.h"
#include "Common/SubsystemInterface.h"
#include "Common/Vector.h"

class AsciiString;
class LivingWorldCampaign;
class LivingWorldPlayer;
class SpawnArmy;
class Xfer;
class ArmySummaryEntry;
class LivingWorldBuilding;
class LivingWorldBuildPlot;
class LivingWorldArmy;
class LivingWorldRegion;
class LivingWorldTutorial;

class LivingWorldCampaignManager : public SubsystemInterface, public Snapshot
{
public:
	LivingWorldCampaignManager();
	virtual ~LivingWorldCampaignManager();
	virtual void init();
	virtual void reset();
	virtual void update();
	virtual void loadPostProcess();				// Snapshot slot 1
	virtual const char *GetSnapshotName() const;
	virtual void xfer(Xfer *xfer);				// Snapshot slot 3
	Bool hasTutorial();					// the current campaign has a tutorial and a War of the Ring game runs
	LivingWorldTutorial *getTutorial();			// the current campaign's tutorial, or 0
	Bool advanceCampaignAct();				// enters the current campaign's next act; false past the last one
	LivingWorldCampaign *GetCampaign(Int index);
	SpawnArmy *UseGenericSpawnArmyForPlayer(const AsciiString &armyName, const LivingWorldPlayer *player);	// asks the current campaign

	Int m_currentCampaign;					// +0x10, index into m_campaigns
	_STL::vector<LivingWorldCampaign *> m_campaigns;	// +0x14
	unsigned char m_unk0x20[0x2C - 0x20];
	Bool m_evilCampaign;					// +0x2C, the current campaign is played on the evil side
};

// The tutorial of a campaign: a list of tasks with a running flag. While a tutorial runs, LivingWorldLogic asks it
// (through its table) before an army or one of its troops may act.
class LivingWorldTutorial
{
public:
	virtual ~LivingWorldTutorial();
	virtual Bool isArmySelectable(LivingWorldArmy *army);
	virtual Bool canDisbandArmyMember(ArmySummaryEntry *entry);
	virtual Bool canExchangeArmyMembers(LivingWorldArmy *army, LivingWorldArmy *other);
	virtual Bool canArmyEnterRegion(LivingWorldArmy *army, LivingWorldRegion *region);
	virtual Bool canOrderArmy(LivingWorldArmy *army);
	virtual Bool canBuildOnPlot(LivingWorldBuildPlot *plot);
	virtual Bool canOrderBuilding(LivingWorldBuilding *building);

	void resetTasks();
	Bool canEndPhase();
};

extern LivingWorldCampaignManager *TheCampaignManager;

#endif
