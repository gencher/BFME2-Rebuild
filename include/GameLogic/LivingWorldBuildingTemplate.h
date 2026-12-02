#pragma once
#ifndef BFME2_LIVINGWORLDBUILDINGTEMPLATE_H
#define BFME2_LIVINGWORLDBUILDINGTEMPLATE_H

#include "Common/GameType.h"
#include "Common/AsciiString.h"
#include "Common/UnicodeString.h"
#include "Common/Vector.h"

// One building effect owned by a template; the building clones these.
class BuildingNuggetView
{
public:
    virtual ~BuildingNuggetView();
    virtual BuildingNuggetView *clone() const;
    virtual AsciiString getName() const;

    UnsignedByte m_unk0x04[8];
    Int commandPoints;
};

class LivingWorldBuildingTemplate
{
public:
	Int getBuildingType() const { return m_buildingType; }
    BuildingNuggetView *findNugget(const AsciiString &name) const;
    void appendDisplayCommandPointBonus(UnicodeString &description) const;

private:
	UnsignedByte m_unk0x00[0x2C];
	Int m_buildingType;
    _STL::vector<BuildingNuggetView *> m_nuggets;
};

#endif
