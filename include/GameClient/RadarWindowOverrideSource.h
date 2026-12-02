#pragma once
// RadarWindowOverrideSource: what the game's radar window lookups consult before falling back to
// "ControlBar.wnd:LeftHUD" (Radar::newMap 0x002D7B6B, ControlBar::reset and update test the global too).
// Only the two accessors the map names are declared; the layout is not recovered (both read the
// record at +0x10: hasOverrideWindow 0x002D35D6 tests its flags byte at +0x60 against 7, the window
// is its pointer at +0x64). TheRadarWindowOverrideSource's VA is 0x00DFF028.
// It is a subsystem: the object's vftable has SubsystemInterface's shape (slot 2 is its
// loadIniFilesFromLegend, slots 3-8 and 11 its inline bodies), and InGameUI::update calls
// update (slot 10) through the global.
#include "Common/GameType.h"
#include "Common/SubsystemInterface.h"
class GameWindow;
class AsciiString;
class AptPalantir;

class RadarWindowOverrideSource : public SubsystemInterface
{
public:
	bool hasOverrideWindow() const;
	GameWindow *getOverrideWindow() const;
	// The script actions' forwarders (ScriptActions 0x003BD270..0x003BD459: each calls one of these through TheRadarWindowOverrideSource;
	// the map spells them on one placeholder class each). Names are roles from the callers (the control-bar buttons they flash).
	void rva002D55EF();	// 0x002D55EF (GameLogic 0x0023F52C calls it when a new game, not a loaded one, starts)
	void setPlanningModeEnabled(unsigned char enable);	// 0x002D37BD (map: ?SetPlanningModeEnabled@Palantir@@QAEXE@Z)
	void flashSpellStoreButton(Int frames);	// 0x002D381D
	void flashObjectivesButton(Int frames);	// 0x002D382E
	void flashPlanningModeButton(Int frames);	// 0x002D383F
	void flashHeroSelectButton(Int slot, Int frames);	// 0x002D36AE
	void flashSelectBuilderButton(Int frames);	// 0x002D36C3 (the map types its parameter void *)
	void playAlertMovie(const AsciiString *movie, Int value);	// 0x002D4341: opens the named movie in the override window's playback

private:
	unsigned char m_unrecovered0C[0x10 - 0xC];
	AptPalantir *m_palantir;	// +0x10 the tactical sidebar; hasOverrideWindow tests its pending flags
};

extern RadarWindowOverrideSource *theRadarWindowOverrideSource;

void __stdcall playRadarAlertMovie(const AsciiString *movie);	// 0x0029ACE3: forwards to TheRadarWindowOverrideSource's playAlertMovie when it exists
