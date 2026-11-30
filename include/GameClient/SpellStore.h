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

// The purchase-science store's free functions (SpellStore.cpp; the map spells them as placeholders).
bool Rva0043C99AGet();		// whether the store exists and is open (its byte at +0x2A1); callers test the low byte
void Rva0043D15FUpdate();	// updates the store when it exists

#endif
