#pragma once
#ifndef BFME2_LIVINGWORLDPLAYER_H
#define BFME2_LIVINGWORLDPLAYER_H

#include "Common/AsciiString.h"
#include "Common/RGBColor.h"
#include "Common/Snapshot.h"
#include "Common/UpgradeMaskType.h"
#include "Common/Vector.h"
#include "GameLogic/LivingWorldAI.h"

// One revival-unit record: 0xD8 bytes, the id at +0xAC. Its name is not recovered.
struct RevivalUnitRecord
{
	unsigned char m_unk0x00[0xAC];
	int m_id;				// +0xAC
	unsigned char m_unk0xB0[0xD4 - 0xB0];
	AsciiString m_name;			// +0xD4 (compared by 0x002E199E)
};

class LivingWorldArmy;
class LivingWorldRegion;
class ThingTemplate;
class UpgradeTemplate;
// A Snapshot (deleting destructor in slot 0, which LivingWorldLogic's ::delete calls with flag 0).
class LivingWorldPlayer : public Snapshot
{
public:
	virtual ~LivingWorldPlayer();
	virtual void loadPostProcess();
	virtual void xfer(Xfer *xfer);
	void AddUpgrade(UpgradeTemplate *upgrade, bool persistentOnly);
	int rva002E0C2B();	// 0x002E0C2B: the player's money-scaling level in percent (Player::ScaleMoney 0x002A9E36)
	void RemoveUpgrade(UpgradeTemplate *upgrade);
	void SetColorIndex(int colorIndex);
	bool rva002E12F3(int id);				// 0x002E12F3: true when a revival record carries the id
	int getID() const { return m_id; }
	int GetNumRegionsOwned();				// 0x002E1001: regions whose owner id is this player's id
	int rva002E199E(const ThingTemplate *unitTemplate);
	bool rva0020E312(const LivingWorldPlayer *other) const;	// 0x0020E312: the negation of rva002E071E
	bool rva002E071E(const LivingWorldPlayer *other) const;	// 0x002E071E
	bool rva002E0B30();					// 0x002E0B30 (LivingWorldLogic::rva002B4B83 calls it for each player)
	LivingWorldArmy *findArmy(int id);			// 0x002E0A9F: the m_armies entry whose +0x20 id matches (LivingWorldLogic::findPlayerArmy 0x002B488E asks each player)
	void removeArmy(LivingWorldArmy *army);		// 0x002E10BD: erase it from m_armies, then GameLogic::rva0023D007(army +0x78)
	void rva002E10BD(LivingWorldArmy *army);		// 0x002E10BD (LivingWorldLogic::destroyArmy 0x002B5B55 passes the army being destroyed)
	void deleteArmies();					// removes each army's summary from the game logic, deletes the armies
	void MarkUnitsForUpgrades(LivingWorldRegion *region);	// LivingWorldLogic::AutoMarkUnitsForUpgrades passes each owned region
	Bool hasArmyInTransit();				// one of the player's armies is still moving
	Bool isAlliedWith(Int playerID);				// the player with that id is this player's ally
	// The player has sent its orders for the turn phase (always true for kind 2). Called, not expanded
	// (UpdateTurnPhase 0x002BD6B0); its copy is 0x002B2405.
	Int hasSubmittedOrders() const { return m_ordersSubmitted != 0 || m_kind == 2; }
	void setOrdersSubmitted(Int submitted) { m_ordersSubmitted = submitted; }
	// How the player wants a battle decided: the human player's own choice (+0x2B4), the AI's for kind 1, else 3.
	Int GetConflictResolveType();
	void setConflictResolveType(Int type) { m_conflictResolveType = type; }
	Bool isEliminated() const { return m_isEliminated; }
	Bool isAIPlayer() const { return m_kind == 1; }		// kind 1 plays through its LivingWorldAI (+0x4C)
	_STL::vector<LivingWorldArmy *> &getArmies() { return m_armies; }

protected:
	virtual const char *GetSnapshotName() const;

private:
	unsigned char m_unk0x04[0x14 - 0x04];			// +0x04 the player observer list, not yet declared
	int m_id;						// +0x14 (the player id)
	friend class LivingWorldLogic;
	friend class LivingWorldArmy;
	friend class LivingWorldBattle;
	friend class LivingWorldRegion;
	unsigned char m_unk0x18[0x20 - 0x18];		// +0x18 not yet recovered
	AsciiString m_name;					// +0x20: LivingWorldLogic::findPlayer(const AsciiString &) 0x002B6AEC compares it
	unsigned char m_unk0x24[0x2C - 0x24];		// +0x24 not yet recovered
	AsciiString m_homeRegionName;				// +0x2C, the region the map centres on for this player
	unsigned char m_unk0x30[0x34 - 0x30];		// +0x30 not yet recovered
	int m_team;						// +0x34: the key LivingWorldLogic collects into a set (0x002B693F, 0x002B69A6)
	unsigned char m_unk0x38[0x44 - 0x38];		// +0x38 not yet recovered
	int m_kind;						// +0x44: 0 for a human player (LivingWorldLogic::getNumHumanPlayers 0x002B5256 counts those)
	unsigned char m_unk0x48[0x4C - 0x48];		// +0x48 not yet recovered
	LivingWorldAI m_ai;					// +0x4C, the computer player's orders (kind 1)
	int m_colorIndex;					// +0x180 index into the multiplayer colour list
	RGBColor m_livingWorldColor;				// +0x184
	RGBColor m_color;					// +0x190
	RGBColor m_livingWorldBannerColor;			// +0x19C
	_STL::vector<RevivalUnitRecord> m_revivalUnits;		// +0x1A8
	unsigned char m_unk0x1B4[0x1B8 - 0x1B4];		// +0x1B4 not yet recovered
	_STL::vector<LivingWorldArmy *> m_armies;		// +0x1B8 (findArmy 0x002E0A9F, rva002E0B30 0x002E0B30, removeArmy 0x002E10BD)
	unsigned char m_unk0x1C4[0x1D8 - 0x1C4];		// +0x1C4 not yet recovered
	// The constructor clears all 0x80 bytes, and AddUpgrade indexes by UpgradeTemplate::getMaskIndex.
	UpgradeMaskType m_upgradeMask;
	unsigned char m_unk0x258[0x284 - 0x258];
public:
	// Percentages Object::initObject turns into the player's War of the Ring attribute modifier.
	Int m_unk0x284;						// +0x284
	Int m_unk0x288;						// +0x288
	Int m_unk0x28C;						// +0x28C
private:
	unsigned char m_unk0x290[0x2B4 - 0x290];
	Int m_conflictResolveType;				// +0x2B4: the constructor clears it with the three ints after it; xfer saves it
	unsigned char m_unk0x2B8[0x2C4 - 0x2B8];
	Int m_ordersSubmitted;					// +0x2C4: the AI sets it once its orders are in; UpdateTurnPhase clears it when the phase advances
	unsigned char m_unk0x2C8[0x3C4 - 0x2C8];
	// getNumHumanPlayers includes eliminated players only when requested.
	bool m_isEliminated;
};

#endif
