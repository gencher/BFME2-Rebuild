// DRAFT: LivingWorldManager, from its constructor and its three retail vtables
// (SubsystemInterface part, Snapshot part at +0xC, LivingWorldObserver part at +0x10).
// Members after the map info are added as the functions that use them are written.
#pragma once
#ifndef BFME2_LIVING_WORLD_MANAGER_H
#define BFME2_LIVING_WORLD_MANAGER_H

#include <stddef.h>
#include <map>
#include "Common/SubsystemInterface.h"
#include "Common/Snapshot.h"
#include "Draft/LivingWorldMapInfo.h"
#include "GameLogic/LivingWorldObservers.h"

class INI;
class Coord2D;
class Xfer;
class LivingWorldLogic;
class LivingWorldEyeTower;
class LivingWorldRegionEffectsManager;


class LivingWorldManager : public SubsystemInterface, public Snapshot, public LivingWorldObserver
{
public:
	LivingWorldManager();
	virtual ~LivingWorldManager();

	virtual void init();
	virtual void reset();
	virtual void update();
	virtual void loadPostProcess();				// Snapshot slot 1
	virtual const char *GetSnapshotName() const;	// Snapshot slot 2
	virtual void xfer(Xfer *xfer);				// Snapshot slot 3

	bool rva00210DC9();
	void rva00211FA8();	// 0x00211FA8 (GameLogic::LivingWorldTacticalBattleComplete outside a War of the Ring game)
	void attachLogic(LivingWorldLogic *logic);		// stores the logic and joins its LivingWorldObserver list
	void removeBeacon(int id);
	void CreateBeaconObject(Int id, const Coord2D *position, Int type);	// 0x00213171 (LivingWorldLogic::loadCampaignState passes type 2 for a movie beacon)
	void rva00211075();
	int rva002122D4(int key);
	int rva002122FD(const AsciiString &name);

	LivingWorldMapInfo m_mapInfo; // +0x14, filled by parseLivingWorldMapInfoDefinition
	unsigned char m_unk0x204[0x268 - 0x204]; // +0x204 not recovered
	LivingWorldRegionEffectsManager *m_regionEffectsManager; // +0x268
	unsigned char m_unk0x26C[0x2B4 - 0x26C]; // +0x26C not recovered
	_STL::map<int, int> m_keyValues; // +0x2B4, looked up by name key
	bool m_flag2C0; // +0x2C0 cleared by init and reset, set on entering the map
	LivingWorldEyeTower *m_eyeTower; // +0x2C4
	unsigned char m_unk0x2C8[0x2D8 - 0x2C8]; // +0x2C8 not recovered (GameEngine::init allocates 0x2D8 bytes)
};
typedef char LivingWorldManager_off_m_mapInfo[(offsetof(LivingWorldManager, m_mapInfo) == 0x14) ? 1 : -1];
typedef char LivingWorldManager_off_m_regionEffectsManager[(offsetof(LivingWorldManager, m_regionEffectsManager) == 0x268) ? 1 : -1];
typedef char LivingWorldManager_off_m_keyValues[(offsetof(LivingWorldManager, m_keyValues) == 0x2B4) ? 1 : -1];
typedef char LivingWorldManager_off_m_flag2C0[(offsetof(LivingWorldManager, m_flag2C0) == 0x2C0) ? 1 : -1];
typedef char LivingWorldManager_off_m_eyeTower[(offsetof(LivingWorldManager, m_eyeTower) == 0x2C4) ? 1 : -1];

extern LivingWorldManager *TheLivingWorldManager;
extern const FieldParse LivingWorldMapInfoFields[];

void parseLivingWorldMapInfoDefinition(INI *ini);

#endif
