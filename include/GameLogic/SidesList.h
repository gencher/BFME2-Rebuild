// The map's normal and skirmish sides and teams.
// The constructor at 0x0032EE24 builds SubsystemInterface at +0 and Snapshot
// at +0xC. It installs the primary table 0x0080DA98 and the secondary table
// 0x0080DA88. GameEngine's allocation at 0x0022E969 supplies 0x11B0 bytes.
#pragma once

#include "Common/Snapshot.h"
#include "Common/SubsystemInterface.h"
#include "GameLogic/SidesInfo.h"
#include "GameLogic/SidesListNotifier.h"
#include <list>
#include <vector>
#include <map>
#include "Common/NameKeyGenerator.h"

class DataChunkOutput;
class BuildListInfo;
class PolygonalArea;

// One 0x80-byte record of a faction's build list (contents not yet recovered).
struct FactionBuildEntry
{
	unsigned char m_unk00[0x80];
};

// An eight-byte record the second map's nested vectors hold (contents not yet recovered).
struct SidesListRecord8
{
	unsigned char m_unk00[8];
};

// A faction's two build lists (retail's 0x1C-byte slot of the sides list at +0xF80).
struct FactionBuildLists
{
	NameKeyType m_faction;								// +0x00
	_STL::vector<FactionBuildEntry> m_lists[2];			// +0x04, +0x10
};

class SidesList : public SubsystemInterface, public Snapshot, public SidesListNotifier
{
public:
	SidesList();								// 0x0032EE24
	virtual ~SidesList();
	virtual void init() {}						// Slot 1: bare ret at 0x000B3FD0.
	virtual void reset();						// Slot 9: 0x0032E53D tails to clear().
	virtual void update() {}					// Slot 10: bare ret at 0x000B3FD0.

	virtual const char *GetSnapshotName() const;	// Snapshot slot 2: 0x0032ED53.
	virtual void xfer(Xfer *xfer);				// Snapshot slot 3: 0x00329AEA.

	SidesInfo *getSideInfo(Int index);			// Null for an out-of-range index.
	SidesInfo *getSkirmishSideInfo(Int index);	// 0x002A98D1: null for an out-of-range index.
	Int getNumSides() const { return m_numSides; }
	void emptySides();
	void emptyTeams();
	void duplicateScripts(const SidesList &other);
	void writeScripts(DataChunkOutput &chunkWriter);	// 0x0032996E
	SidesInfo *findSideInfo(AsciiString name, Int *index = 0);
	SidesInfo *findSkirmishSideInfo(AsciiString name, Int *index = 0);
	Bool isPlayerDefaultTeam(TeamsInfo *t);
	Bool validateAllyEnemyList(const AsciiString &teamName, AsciiString &allies);
	void clear();
	void discardOverriddenScriptsAndTeams();
	void prepareForMP_or_Skirmish();	// Zero Hour's
	void addMusicScriptReference();
	Bool usesMusicScripts() const { return m_unk0xF7C; }	// the map load adds the music script reference while set
	void removeSide(Int index);
	void removeSideAndTeams(Int index);
	Int addSide(const Dict *d);					// 0x0032D076
	void addToFactionBuildListMap(NameKeyType faction, const FactionBuildEntry &entry, Int listType);	// 0x0032CDFE
	void addTeam(const Dict *d) { m_teamRec.addTeam(d); }	// inline: callers call TeamsInfoRec::addTeam on +0xF44
	Bool validateSides();						// 0x0032E02B
	// The castle build lists (CastleBehavior 0x003993F2, 0x00399370 and the CastleToUnpackForFaction
	// parser 0x0039981E call them; the map has address names): the index'th build list entry
	// and the index'th polygon area recorded under a castle template's name key, false past the
	// last; and the registration of a castle template's name.
	Bool rva0032BD25(NameKeyType key, Int index, BuildListInfo *info);	// 0x0032BD25
	Bool rva0032BD64(NameKeyType key, Int index, PolygonalArea *area);	// 0x0032BD64
	void rva0032C2FF(const AsciiString &templateName);					// 0x0032C2FF

private:
	virtual void loadPostProcess() {}			// Snapshot slot 1: bare ret at 0x000B3FD0.

	_STL::list<AsciiString> m_unk0x20;					// Typed list constructor 0x004EC36C.
	_STL::map<Int, _STL::vector<FactionBuildEntry> > m_unk0x24;	// Map constructed by 0x00413727, purpose unrecovered.
	_STL::map<Int, _STL::vector<_STL::vector<SidesListRecord8> > > m_unk0x30;	// Second map constructed by 0x00413727.
public:
	Int m_numSides;								// +0x3C, emptied by emptySides.
	SidesInfo m_sides[20];							// +0x40
	Int m_numSkirmishSides;						// +0x7C0
	SidesInfo m_skirmishSides[20];					// +0x7C4
	TeamsInfoRec m_teamRec;						// +0xF44, emptied by emptyTeams.
	TeamsInfoRec m_skirmishTeamsRec;				// +0xF60, also emptied by emptyTeams.
private:
	Bool m_unk0xF7C;								// Constructor initializes it to true.
	FactionBuildLists m_factionBuildLists[20];		// +0xF80, ctor 0x0032C19D.
};

typedef char SidesListSize[(sizeof(SidesList) == 0x11B0) ? 1 : -1];
typedef char SidesListSidesOffset[(offsetof(SidesList, m_sides) == 0x40) ? 1 : -1];
typedef char SidesListTeamsOffset[(offsetof(SidesList, m_teamRec) == 0xF44) ? 1 : -1];

extern SidesList *TheSidesList;					// 0x00E01D58

