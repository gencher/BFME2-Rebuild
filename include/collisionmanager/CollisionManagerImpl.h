// CollisionManagerImpl.h: the collision library's per-world manager. Only the update entry point and the
// passes it runs are declared; the layout between the data list head and the busy flag is not recovered.
#pragma once
#ifndef BFME2_COLLISIONMANAGERIMPL_H
#define BFME2_COLLISIONMANAGERIMPL_H

#include "Common/GameType.h"
#include "collisionmanager/CollisionManager.h"

class CollisionManagerImpl
{
public:
	void Update();		// 0x0075A490: runs the three passes while the manager has data, flagged busy meanwhile
	void bfmeOneCGD();	// 0x00758D10 (first pass; the ledger spelling)
	static void UpdateSort();	// 0x00759600 (works on the shared collision state; takes no this)
	void bfmeTwoCGD();	// 0x00758DE0 (last pass; the ledger spelling)

private:
	CollisionManager::Data *m_first;	// +0x0000 head of the manager's data list
	UnsignedByte m_unk04[0xC069];		// +0x0004 not yet recovered
	Bool m_busy;				// +0xC06D set while Update runs its passes
};

typedef char CollisionManagerImplLayout[(sizeof(CollisionManagerImpl) >= 0xC06E) ? 1 : -1];

#endif
