// TerrainResourceClaimDecal.h: a handle to a shared, named decal resource (the INI TerrainResourceClaimDecal).
//
// Target facts: InGameUI keeps one at +0x58C; its constructor allocates the 0x28-byte
// ResourceEntryOwner (its constructor is passed the handle) and stores it in the handle's one
// pointer; the destructor deletes it. INI::parseTerrainResourceClaimDecal
// parses a name and hands it to setName, which forwards to
// ResourceEntryOwner::setName; TerrainResourceClientBehavior calls release.
#pragma once
#ifndef BFME2_TERRAINRESOURCECLAIMDECAL_H
#define BFME2_TERRAINRESOURCECLAIMDECAL_H

class AsciiString;
class ResourceEntryOwner;

class TerrainResourceClaimDecal
{
public:
	TerrainResourceClaimDecal();
	~TerrainResourceClaimDecal();

	void setName(const AsciiString &name);
	void release();

private:
	ResourceEntryOwner *m_owner;
};

#endif
