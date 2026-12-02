// ExperienceLevelStore.h: the subsystem that owns every experience-level list and scalar table.
//
// Layout facts, from the rows in ExperienceLevelSystem.cpp:
// - A level handle is two words: the list and a position in it (GetNextLevel walks the
//   position through the list's own links until the handle is valid or the list ends).
// - A list is an STLport list of ExperienceLevel; each node holds the level at +0x08 and the readers
//   (GetLevelRank, GetRequiredExperience and GetExperienceAwardForLevel)
//   follow the level's override chain before reading a field.
// - The store keeps a pointer at +0x0C to a NameKeyType keyed map of level lists
//   (FindExperienceLevelList keys it with the tracker's name key at +0x30), the scalar
//   tables as a vector at +0x14 and the default scalar table at +0x20
//   (FindExperienceScalarTableByName).
#pragma once
#ifndef BFME2_EXPERIENCELEVELSTORE_H
#define BFME2_EXPERIENCELEVELSTORE_H

#include <hash_map>
#include <list>
#include <vector>
#include "Common/GameType.h"
#include "Common/AsciiString.h"
#include "Common/STLTypedefs.h"
#include "Common/SubsystemInterface.h"
#include "GameLogic/ExperienceLevel.h"

class ExperienceTracker;

class ExperienceLevelList : public _STL::list<ExperienceLevel>
{
};

struct ExperienceLevelHandle
{
	ExperienceLevelHandle() {}
	ExperienceLevelHandle(ExperienceLevelList *list) : m_list(list) {}
	ExperienceLevelHandle(ExperienceLevelList *list, const ExperienceLevelList::iterator &iter) : m_list(list), m_iter(iter) {}

	ExperienceLevelList *m_list;						// 0x0
	ExperienceLevelList::iterator m_iter;				// 0x4
};

class ExperienceScalarTable
{
public:
	UnsignedByte m_unk0x00[0xC];						// 0x00
	AsciiString m_name;									// 0x0C
};

class ExperienceLevelStore : public SubsystemInterface
{
public:
	ExperienceLevelStore();
	virtual ~ExperienceLevelStore();
	virtual void init();
	virtual void reset();
	virtual void update();

	Int GetLevelRank(ExperienceLevelHandle levelHandle) const;
	Int GetRequiredExperience(ExperienceLevelHandle levelHandle) const;
	Int GetExperienceAwardForLevel(ExperienceLevelHandle levelHandle) const;
	Bool IsValid(ExperienceLevelHandle levelHandle) const;
	ExperienceLevelHandle GetNextLevel(ExperienceLevelHandle levelHandle) const;
	ExperienceScalarTable *FindExperienceScalarTableByName(const AsciiString &name) const;
	ExperienceLevelList *FindExperienceLevelList(const ExperienceTracker *tracker) const;
	ExperienceLevelHandle FindCurrentLevel(const ExperienceTracker *tracker) const;

protected:
	typedef _STL::hash_map<NameKeyType, ExperienceLevelList, rts::hash<NameKeyType>, _STL::equal_to<NameKeyType> > LevelListMap;

	LevelListMap *m_levelLists;							// 0x0C
	UnsignedInt m_unk0x10;								// 0x10
	_STL::vector<ExperienceScalarTable *> m_scalarTables;	// 0x14
	ExperienceScalarTable *m_defaultScalarTable;		// 0x20
	UnsignedByte m_unk0x24[0x34 - 0x24];				// GameEngine::init allocates 0x34 bytes
};

// GameEngine::init creates it under the subsystem name "TheExperienceLevelSystem" (the data ledger types it ExperienceLevelSystem).
extern ExperienceLevelStore *TheExperienceLevelSystem;

#endif
