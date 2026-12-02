// StrategicHUD.h: the living-world map's HUD movie and its implementation.
// The implementation holds the movie level, its command callbacks and the panels the
// movie's sub-clips hand over as they load.
#pragma once
#ifndef BFME2_STRATEGICHUD_H
#define BFME2_STRATEGICHUD_H

#include "Common/OwnedPtr.h"
#include "Common/UnicodeString.h"
#include "GameClient/AptCallbackAdders.h"
#include "GameClient/AptCommandMap.h"

class UnicodeString;
class AptPlayer;

// Tells the movie clip of one level about a changed count: the player, the level, the clip's name, the
// event name and the value.
int Rva0052519DFire(AptPlayer *player, int level, const char *name, const char *event, int *value);

namespace StrategicHUD
{
	UnicodeString FormatNumTurnsString(int turns);

	class Palantir;
	class EndTurnButtonImpl;
	class StatsDisplayImpl;
	class ChecklistUIImpl;
	class SelectionDetailsUIImpl;
	class HelpBox;
	class LoadDialogFrame;
	class RadialMenuStage;
	class NewTurnIndicator;

	class HUD
	{
	public:
		class Impl;
	};

	// The battle prompt's army panel; only what its click callback touches is declared.
	class BattlePromptArmyPanelMovieClip : public AptRefTarget
	{
	public:
		class Impl;

		virtual void notifyClicked();	// slot 1
		virtual void notifyRollOver();	// slot 2
		virtual void notifyRollOut();	// slot 3
		virtual void notifyUnitIconRollOver(int index);	// slot 4
		virtual void notifyUnitIconRollOut(int index);	// slot 5
	};
}

class StrategicHUD::BattlePromptArmyPanelMovieClip::Impl : public DelegateTarget
{
public:
	void OnClicked(const char *path);
	void SetArmyNameString(const UnicodeString &text);
	void SetUnitIconCount(int count);
	void SetUnitIconString(int index, const char *kind, const UnicodeString &text);
	void OnUnitIconRollOver(const char *indexText);
	void OnUnitIconRollOut(const char *indexText);

	struct UnitIcon
	{
		UnitIcon() : m_image(0), m_count(-1) {}
		int m_image;
		int m_count;
	};

	BattlePromptArmyPanelMovieClip *m_owner;	// +0x00
	int m_level;
	AsciiString m_name;
	AptCommandMapAdder m_commandMaps;
	AptCallbackAdders m_assets;
	int m_state;
	int m_portrait;
	UnicodeString m_armyName;
	_STL::vector<UnitIcon> m_icons;				// +0x30
	bool m_selected;
	bool m_mouseOver;
};

class StrategicHUD::HUD::Impl : public DelegateTarget
{
public:
	Impl(int owner, unsigned int level);
	~Impl();

	void OnInitialized(const char *);
	void OnClosed(const char *);
	void OnChecklistLoaded(const char *name);
	void OnChecklistUnloaded(const char *name);
	void OnEndTurnButtonLoaded(const char *name);
	void OnEndTurnButtonUnloaded(const char *name);
	void OnHelpBoxLoaded(const char *name);
	void OnHelpBoxUnloaded(const char *name);
	void OnLoadDialogFrameLoaded(const char *name);
	void OnLoadDialogFrameUnloaded(const char *name);
	void OnNewTurnIndicatorLoaded(const char *name);
	void OnNewTurnIndicatorUnloaded(const char *name);
	void OnPalantirLoaded(const char *name);
	void OnPalantirUnloaded(const char *name);
	void OnRadialMenuStageLoaded(const char *name);
	void OnRadialMenuStageUnloaded(const char *name);
	void OnSelectionDetailsLoaded(const char *name);
	void OnSelectionDetailsUnloaded(const char *name);
	void OnStatsDisplayLoaded(const char *name);
	void OnStatsDisplayUnloaded(const char *name);

private:
	int m_owner;
	unsigned int m_level;				// the movie's level, "_level%u"
	int m_state;
	AptCommandMapAdder m_commandMaps;
	OwnedPtr<HelpBox> m_helpBox;
	OwnedPtr<LoadDialogFrame> m_loadDialogFrame;
	OwnedPtr<RadialMenuStage> m_radialMenuStage;
	OwnedPtr<Palantir> m_palantir;
	OwnedPtr<EndTurnButtonImpl> m_endTurnButton;
	OwnedPtr<StatsDisplayImpl> m_statsDisplay;
	OwnedPtr<ChecklistUIImpl> m_checklist;
	OwnedPtr<SelectionDetailsUIImpl> m_selectionDetails;
	OwnedPtr<NewTurnIndicator> m_newTurnIndicator;
};

#endif
