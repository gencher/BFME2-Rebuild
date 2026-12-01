// LargeGroupAudio.h: the large-group audio subsystem (TheLargeGroupAudio): a SubsystemInterface with a Snapshot base at +0xC.
//
// Target facts (retail game.dat): the constructor 0x0020DD59 installs the primary table 0x007E40A0 (the
// SubsystemInterface slots, slot 5 being 0x0020D7AC) and the Snapshot table 0x007E4090, whose slot 2 is
// GetSnapshotName 0x0020DDF5 (reached through a thunk that subtracts 0xC). The members follow the Snapshot
// base: three vectors at +0x10, +0x1C and +0x28 (removeOverrides 0x0020DEB0 walks the last two and assigns
// the first from the second), a holder pointer at +0x34 and the reload latch byte at +0x39 that slot 5
// clears and reports. Allocation size 0x40.
#pragma once
#ifndef BFME2_LARGEGROUPAUDIO_H
#define BFME2_LARGEGROUPAUDIO_H

#include <stddef.h>
#include "Common/GameType.h"
#include "Common/SubsystemInterface.h"
#include "Common/Snapshot.h"

class LargeGroupAudio : public SubsystemInterface, public Snapshot
{
public:
	virtual Bool vslot05();										// SubsystemInterface slot 5 (the ledger spelling), 0x0020D7AC
	void resetGroups();											// updates every group element and clears the +0x38 flag (GameLogic's map load)

protected:
	virtual const char *GetSnapshotName() const;				// Snapshot slot 2, 0x0020DDF5

public:
	UnsignedByte m_gap0x10[0x29];								// +0x10, the three vectors and the +0x34 holder (not yet typed)
	Bool m_reloadLatch;											// +0x39
};
typedef char LargeGroupAudio_off_m_reloadLatch[(offsetof(LargeGroupAudio, m_reloadLatch) == 0x39) ? 1 : -1];

extern LargeGroupAudio *TheLargeGroupAudio;

#endif
