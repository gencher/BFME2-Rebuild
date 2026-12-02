// MineshaftPortalNetworkManager.h: the subsystem that groups the mineshaft portals of each player into a network.
// Target facts: the constructor builds SubsystemInterface (+0x0), Snapshot (+0xC) and a map from a player index to
// that player's list of portals (+0x10). The primary table has the subsystem's 14 slots, of which the destructor,
// init (an empty body), reset and update are this class's own; the Snapshot table adds an empty loadPostProcess,
// GetSnapshotName and xfer.
#pragma once
#ifndef BFME2_MINESHAFTPORTALNETWORKMANAGER_H
#define BFME2_MINESHAFTPORTALNETWORKMANAGER_H

#include <map>
#include <vector>
#include "Common/GameType.h"
#include "Common/Snapshot.h"
#include "Common/SubsystemInterface.h"

class Player;
class Waypoint;
class Xfer;

class MineshaftPortalNetworkManager : public SubsystemInterface, public Snapshot
{
public:
	MineshaftPortalNetworkManager();
	virtual ~MineshaftPortalNetworkManager();
	virtual void init() {}
	virtual void reset();
	virtual void update();

	Bool hasUsableNetwork(Player *player);
	void addWaypoint(Waypoint *waypoint, Player *player);

protected:
	virtual void loadPostProcess() {}
	virtual const char *GetSnapshotName() const;
	virtual void xfer(Xfer *xfer);

private:
	_STL::map<Int, _STL::vector<Int> *> m_networks;	// +0x10
};

extern MineshaftPortalNetworkManager *TheMineshaftPortalNetworkManager;

#endif
