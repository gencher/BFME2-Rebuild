// Apt tactical sidebar. The live owner allocates 0x154 bytes before
// constructor 0x2D57B6, which installs the table over AptCallbackHost.
#pragma once

#include <stddef.h>
#include "Common/AsciiString.h"
#include "Common/StlMap.h"
#include "Common/OwnedPtr.h"
#include "GameClient/AptCallbackHost.h"

class GameWindow;
class RadarWindowOverrideSource;
class Xfer;

// A point of the radar's drawing space, as the Apt render callbacks receive it.
struct PalantirPoint
{
	float x;
	float y;
};

// The panels the movie's sub-clips hand over once they have loaded (their classes are not recovered).
class PalantirHeroSelect;
class PalantirHelpBox;
class PalantirPlanningModeUI;

// What the sidebar draws its radar through: the owner's table, of which the sidebar uses slots 14 to 16.
class PalantirRadarHost
{
public:
	virtual void reservedSlot0() = 0;
	virtual void reservedSlot1() = 0;
	virtual void reservedSlot2() = 0;
	virtual void reservedSlot3() = 0;
	virtual void reservedSlot4() = 0;
	virtual void reservedSlot5() = 0;
	virtual void reservedSlot6() = 0;
	virtual void reservedSlot7() = 0;
	virtual void reservedSlot8() = 0;
	virtual void reservedSlot9() = 0;
	virtual void reservedSlot10() = 0;
	virtual void reservedSlot11() = 0;
	virtual void reservedSlot12() = 0;
	virtual void reservedSlot13() = 0;
	virtual void refreshRadar() = 0;
	virtual void drawLine(int x1, int y1, int x2, int y2) = 0;
	virtual void drawViewBox() = 0;
};

class AptPalantir : public AptCallbackHost
{
public:
	AptPalantir(PalantirRadarHost *owner, int level);
	virtual ~AptPalantir();

	void OnBttnSpellStore(const char *name);
	void OnBttnOptions(const char *name);
	void OnBttnObserveNextPlayer(const char *name);
	void OnBttnObservePriorPlayer(const char *name);
	void OnBttnMessenger(const char *name);
	void OnClosed(const char *name);	// 0x002D2FE3: hides the sidebar's Apt level and flags it closed
	void OnInitialized(const char *name);
	void OnHelpBoxUnloaded(const char *name);
	void OnHeroSelectUnloaded(const char *name);
	void OnPlanningModeUIUnloaded(const char *name);
	void PalantirMinLOD(int query, char *result, bool skip);
	void ClipRadar(const PalantirPoint *origin, const PalantirPoint *extent, void *unused3, void *unused4);
	void RenderRadarViewBox(const PalantirPoint *origin, const PalantirPoint *extent, void *unused3, void *unused4);
	void RenderGlobe(const PalantirPoint *from, const PalantirPoint *to, void *unused3, void *unused4);
	void update();
	void xfer(Xfer *xfer);

private:
	PalantirRadarHost *m_owner;  // +0x58, the radar drawing host
	int m_level;
	unsigned char m_pendingFlags;
	GameWindow *m_inputWindow;  // +0x64, released through the window manager
	int m_radarLeft;  // +0x68
	int m_radarTop;  // +0x6C
	int m_radarRight;  // +0x70
	int m_radarBottom;  // +0x74
	GameWindow *m_radarWindow;  // +0x78, updated by its window slot
	bool m_unk0x7C;
	bool m_unk0x7D;
	unsigned char m_unk0x7E;
	unsigned char m_unk0x7F;
	int m_unk0x80;
	int m_unk0x84;
	int m_unk0x88;
	unsigned char m_unrecovered8C[0x38];
	OwnedPtr<PalantirHeroSelect> m_heroSelect;  // +0xC4
	OwnedPtr<PalantirHelpBox> m_helpBox;  // +0xC8
	OwnedPtr<PalantirPlanningModeUI> m_planningModeUI;  // +0xCC
	unsigned char m_unrecoveredD0[0x14];
	bool m_unk0xE4;
	bool m_unk0xE5;
	int m_frameState;  // +0xE8, compared with ComputeFrameState
	unsigned char m_unrecoveredEC[0x0C];
	AsciiString m_displayedResourceText;  // +0xF8, lifetime and comparison at 0x2D6A03
	unsigned char m_unrecoveredFC[0x20];
	_STL::map<int, bool> m_flashStates;  // +0x11C, snapshot records are integer/boolean pairs
	bool m_unk0x128;
	unsigned char m_unrecovered129[0x27];
	bool m_unk0x150;

	friend struct AptPalantirLayout;
	friend class RadarWindowOverrideSource;
};

struct AptPalantirLayout
{
	typedef char Owner[offsetof(AptPalantir, m_owner) == 0x58 ? 1 : -1];
	typedef char Windows[offsetof(AptPalantir, m_radarWindow) == 0x78 ? 1 : -1];
	typedef char Flash[offsetof(AptPalantir, m_flashStates) == 0x11C ? 1 : -1];
	typedef char Size[sizeof(AptPalantir) == 0x154 ? 1 : -1];
};
