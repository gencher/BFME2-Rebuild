// DRAFT: only the members the written rows touch are declared; the allocation size and the secondary bases are unresolved.
#pragma once
#include "Common/Snapshot.h"

class Xfer;

class LivingWorldScoreKeeper : public Snapshot {
public:
	// The per-turn counters that are saved with the keeper.
	class PerTurnStats : public Snapshot {
	public:
		virtual void loadPostProcess() {}
		virtual const char *GetSnapshotName() const;
		virtual void xfer(Xfer *xfer);

		short m_4;
		short m_6;
		short m_8;
	};

protected:
	virtual const char *GetSnapshotName() const;
};
