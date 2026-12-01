// CollisionManager.h: the collision library's manager class (WorldBuilder's CollisionManager, with its
// per-object CollisionManager::Data; the ledger names ?UpdateCoord@Data@CollisionManager@@ at 0x00758590).
// Only what game code calls is declared; the layout stays the library's (Object holds a Data * at +0x4CC).
// The manager itself (TheCollisionManager, VA 0x00DFE754) is a subsystem:
//  - SIZE 0x14: GameLogic::init 0x00243EE7 allocates 0x14 and calls the constructor 0x00758250, which
//    builds SubsystemInterface at +0, stores the tables 0x00CF33A8 (+0, 14 slots) and 0x00CF3398
//    (+0xC, Snapshot) and news the 0xC070-byte implementation into +0x10.
//  - Subsystem slots: 0 deleting dtor 0x00758390, 1 init and 9 reset an empty body (0x0069E440),
//    10 update 0x007581E0 (CollisionManagerImpl::Update on +0x10 inside a profile range).
//    Snapshot slots: 1 the empty body, 2 GetSnapshotName 0x00758300, 3 xfer (folded with
//    PartitionManager's 0x00625530).
//  - GameLogic's destructor 0x00243BA0 deletes it through slot 0 and reset 0x002442A4 calls slot 9.
#pragma once
#ifndef BFME2_COLLISIONMANAGER_H
#define BFME2_COLLISIONMANAGER_H

#include "Common/GameType.h"
#include "Common/SubsystemInterface.h"
#include "Common/Snapshot.h"

class CollisionManagerImpl;
class Xfer;

class CollisionManager : public SubsystemInterface, public Snapshot
{
public:
	CollisionManager();			// 0x00758250
	virtual ~CollisionManager();		// deleting 0x00758390
	virtual void init();			// slot 1, the empty body 0x0069E440
	virtual void reset();			// slot 9, the empty body 0x0069E440
	virtual void update();			// slot 10, 0x007581E0
	void rva00758210();			// 0x00758210: forwards to the implementation (GameLogic::init calls it after setName)

protected:
	virtual void loadPostProcess();			// Snapshot slot 1, the empty body 0x0069E440
	virtual const char *GetSnapshotName() const;	// Snapshot slot 2, 0x00758300
	virtual void xfer(Xfer *xfer);			// Snapshot slot 3

public:
	class Data
	{
	public:
		// 0x007584C0 (map placeholder ?init@Rva009A2350): links the data into its manager's dirty list once
		// (+0x10 / +0x14 against the manager's +8), the shape of the shroud data's makeDirty 0x0073A0F0.
		// Object::setGeometryInfoZ 0x0028ABFC and Object::setTeam 0x00298AE4 call it.
		void makeDirty();

		// Takes the data out of the dirty list it is on, if any.
		void unlinkDirty();

	private:
		UnsignedInt m_pad00[4];	// +0x00..+0x0F, not yet recovered
		Data **m_prevLink;	// +0x10 the pointer that points at this data in the dirty list
		Data *m_nextDirty;	// +0x14
	};

private:
	CollisionManagerImpl *m_impl;	// +0x10
};
// SIZE 0x14

extern CollisionManager *TheCollisionManager;

#endif
