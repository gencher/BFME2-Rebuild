// AssetList.h: the set of assets a draw, FX or object creation list reports for preloading. SIZE 0x14.
// Target facts: retail never calls the constructor's out-of-line copy (0x0006D577): GameLogic's map
// load expands it in place (the set's constructor, then +0x0C = 0 and +0x10 = 1) and destroys the set
// directly, and the module data reaches the copy only through the vector constructor iterator.
#pragma once
#ifndef BFME2_ASSETLIST_H
#define BFME2_ASSETLIST_H

#include <set>
#include "Common/GameType.h"

// What the list holds is not recovered: one pointer-sized key per asset (the set's destructor is the
// one retail shares among the pointer sets, 0x0006BF2A, and AssetList::operator<< 0x000BBDC0 inserts
// through that family's insert_unique).
struct AssetRecord;

class AssetList
{
public:
	AssetList() : m_unk0x0C(0), m_unk0x10(true) {}
	// Declared out of line as before. Retail's map load destroys the set directly, which says the
	// original destructor was inline; written inline here, W3DScriptedModelDraw's uncalled copy of
	// the set's destructor is paired with that unit's own set row and the module data's constructor
	// and destructor lose their match (judge question, see the commit).
	~AssetList();

	_STL::set<AssetRecord *> m_assets;		// +0x00
	Int m_unk0x0C;							// +0x0C
	Bool m_unk0x10;							// +0x10
};
typedef char AssetListSize[(sizeof(AssetList) == 0x14) ? 1 : -1];

// The load mode the asset gatherers take next to an AssetList (ScriptEngine 0x00205358, Script::GetAssetList
// 0x003B3836). GameLogic's new-game steps keep it as a one-byte local cleared to zero (0x00248278).
struct AssetLoadMode
{
	AssetLoadMode() : m_unk0x00(FALSE) {}
	Bool m_unk0x00;
};

// The asset manager's receiver steps through the list (G0061ED80.cpp; the map types the list as an int).
void bfmeStepReceiverRecord(Int assets);
// The asset manager's receiver merges the list's keys (0x0061F010, G0061ED80.cpp; the map types the list as an int).
void bfmeMergeReceiverKeys(Int assets);
// 0x0061F090 (G0061ED80.cpp, map placeholder): the asset receiver's progress in percent, 100 when there is none.
UnsignedInt rva0061F090();

#endif
