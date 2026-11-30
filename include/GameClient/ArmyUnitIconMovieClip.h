#pragma once

#include "GameClient/ArmyMemberIconMovieClip.h"

namespace StrategicHUD
{
// Adds four upgrade icon slots and a rank display to the member icon clip.
class ArmyUnitIconMovieClip : public ArmyMemberIconMovieClip
{
public:
	ArmyUnitIconMovieClip(AptMovieClipFrame *frame);
	virtual void DoUpdate();

	void SetUpgradeIconImage(int index, const Image *image);
	void OnUpgradeIconRollOver(const char *iconIndexText);
	void OnUpgradeIconRollOut(const char *iconIndexText);

private:
	enum { UPGRADE_ICON_COUNT = 4 };

	AptCommandMapAdder m_commands;                       // +0x1C
	AptCallbackAdders m_callbacks;                       // +0x28
	int m_rank;                                          // +0x34
	bool m_upgradeOverlayShown;                          // +0x38
	bool m_flag39;                                       // +0x39
	bool m_flag3A;                                       // +0x3A
	const Image *m_upgradeImages[UPGRADE_ICON_COUNT];    // +0x3C
	int m_currentUpgradeIcon;                            // +0x4C
};

typedef char ArmyUnitIconMovieClip_size[(sizeof(ArmyUnitIconMovieClip) == 0x50) ? 1 : -1];
}
