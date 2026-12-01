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
void *Rva0043CCC2Get();	// the store's state, created on first use; InGameUI::init calls it
void Rva0043CCC7Set();		// marks the store for a reset (its byte at +4); InGameUI::reset calls it

// 0x0043D467 (SpellStore.cpp, map placeholder): GameLogic's new-game step 0x00248278 calls it after the control bar setup.
void rva0043D467();

#endif
