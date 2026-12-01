// LivingWorldCampaignManager.h: the Living World campaign manager. Only the campaign table is known so far.
#pragma once

#include "Common/GameType.h"

class LivingWorldCampaign;

class LivingWorldCampaignManager
{
public:
	LivingWorldCampaign *GetCampaign(Int index);

private:
	unsigned char m_unk0x00[0x14];
	LivingWorldCampaign **m_campaigns;	// +0x14 the campaign vector's first element
};
