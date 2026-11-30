// The spell store's per-player state, saved and loaded through the snapshot interface.
#pragma once
#ifndef BFME2_SPELLSTORE_H
#define BFME2_SPELLSTORE_H

#include "Common/Snapshot.h"

class Xfer;

class SpellStore : public Snapshot
{
protected:
	virtual void loadPostProcess();
	virtual const char *GetSnapshotName() const;
	virtual void xfer(Xfer *xfer);

private:
	bool m_unk0x04;
};

#endif
