#pragma once
#ifndef BFME2_REGIONBONUSINFO_H
#define BFME2_REGIONBONUSINFO_H

#include "Common/GameType.h"
#include "Common/Snapshot.h"

class Xfer;

class RegionBonusInfo : public Snapshot
{
public:
	// The inline constructor 0x0020E42C stores the table and clears the six counters.
	RegionBonusInfo() : m_resourceBonus(0), m_armyBonus(0), m_legendaryBonus(0), m_attackBonus(0), m_defenseBonus(0), m_experienceBonus(0) {}

protected:
	virtual void loadPostProcess() {}
	virtual const char *GetSnapshotName() const;
	virtual void xfer(Xfer *xfer);

public:
	Int m_resourceBonus;
	Int m_armyBonus;
	Int m_legendaryBonus;
	Int m_attackBonus;
	Int m_defenseBonus;
	Int m_experienceBonus;
};

typedef char RegionBonusInfoSize[(sizeof(RegionBonusInfo) == 0x1C) ? 1 : -1];

struct RegionBonusNameEntry
{
	const char *name;
	Int value;
};

#endif
