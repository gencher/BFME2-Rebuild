#pragma once

#include <map>
#include <vector>

#include "Common/ScienceInfo.h"
#include "Common/SubsystemInterface.h"

class Player;
class INI;
class ScienceQueryInterface;

// Uses the same subsystem lifetime and reload callbacks as the other INI stores.
class ScienceStore : public SubsystemInterface
{
public:
	ScienceStore() {}														// a COMDAT GameEngine::init calls
	virtual ~ScienceStore();
	virtual void init();
	virtual Bool attemptReload(Bool *needsRestart);
	virtual Bool attemptRefresh();
	virtual void reset();
	virtual void update() {}

	int getSciencePurchaseCost(ScienceType) const;
	ScienceType getScienceFromInternalName(const AsciiString &) const;
	AsciiString getInternalNameForScience(ScienceType) const;
	bool getNameAndDescription(ScienceType, UnicodeString &, UnicodeString &) const;
	bool playerHasRootPrereqsForScience(const Player *, ScienceType) const;
	bool playerHasPrereqsForScience(const ScienceQueryInterface *, ScienceType) const;
	// Checks purchase points after checking the prerequisites.
	bool rva001FF4D3(ScienceQueryInterface *, ScienceType) const;
	bool isScienceGrantable(ScienceType) const;
	bool isValidScience(ScienceType) const;
	ScienceType friend_lookupScience(const char *) const;
	static void friend_parseScienceDefinition(INI *ini);					// 0x001FFF3A

private:
	// findScienceInfo resolves each entry's override before testing its science key.
	_STL::vector<ScienceInfo *> m_sciences;									// +0x0C
	_STL::vector<ScienceInfo *> m_retiredSciences;							// +0x18 (retireScienceInfo)

	// Moves a record to the retired list (+0x18) and takes it out of m_sciences; the reload path of the parser uses it.
	void retireScienceInfo(ScienceInfo *info);								// 0x001FFA5A
	bool hasPrereqsMemoized(const Player *, ScienceType, _STL::map<ScienceType, bool> &) const;
	const ScienceInfo *findScienceInfo(ScienceType) const;
};

extern ScienceStore *TheScienceStore;

// Set by a successful attemptReload and cleared by attemptRefresh.
extern bool g_scienceReloaded;
