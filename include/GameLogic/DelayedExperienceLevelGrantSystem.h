// DelayedExperienceLevelGrantSystem.h: queues experience-level grants that are applied on the next logic update.
// Target facts: SubsystemInterface at +0, Snapshot at +0x0C, the pending grants at +0x10 (a list of 12-byte records:
// object, grant and level) and the loading flag at +0x14. reset clears the flag then the list; the constructor
// and destructor build and tear down the list in place.
#pragma once
#ifndef BFME2_DELAYEDEXPERIENCELEVELGRANTSYSTEM_H
#define BFME2_DELAYEDEXPERIENCELEVELGRANTSYSTEM_H

#include "Common/SubsystemInterface.h"
#include "Common/Snapshot.h"
#include "Common/StlList.h"

class ExperienceLevel;

struct DelayedExperienceLevelGrant
{
	int m_object;				// +0x00 object id
	int m_grant;				// +0x04
	ExperienceLevel *m_level;	// +0x08
};
// SIZE 0xC

class DelayedExperienceLevelGrantSystem : public SubsystemInterface, public Snapshot
{
public:
	DelayedExperienceLevelGrantSystem();
	virtual ~DelayedExperienceLevelGrantSystem();
	virtual void init();
	virtual void reset();
	virtual void update();
protected:
	virtual void loadPostProcess();
	virtual const char *GetSnapshotName() const;
	virtual void xfer(Xfer *xfer);

	_STL::list<DelayedExperienceLevelGrant> m_grants;	// +0x10
	bool m_isLoading;									// +0x14 set while a save loads; no grants are queued then
};
// SIZE 0x18
typedef char DelayedExperienceLevelGrantSystemSize[(sizeof(DelayedExperienceLevelGrantSystem) == 0x18) ? 1 : -1];

extern DelayedExperienceLevelGrantSystem *TheDelayedExperienceLevelGrantSystem;

#endif
