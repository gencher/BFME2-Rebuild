// SingleSyncObjectLock.h: scoped lock on one SyncObject.
#pragma once
#ifndef BFME2_SINGLESYNCOBJECTLOCK_H
#define BFME2_SINGLESYNCOBJECTLOCK_H

#include "sys_util/Synchronization.h"

// Holds a SyncObject locked for a scope; the lock is dropped on destruction if it is still held.
class SingleSyncObjectLock
{
public:
	SingleSyncObjectLock(SyncObject *object, int stayUnlocked);
	~SingleSyncObjectLock();

private:
	SyncObject *m_object;						// +0x00
	bool m_locked;								// +0x04
};
// SIZE 0x8

#endif
