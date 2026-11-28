// AssetList.h: the set of assets a draw, FX or object creation list reports for preloading. SIZE 0x14.
// Target facts: its constructor (0x0006D577) and an empty destructor are out of line; the module data builds two in an array.
#pragma once
#ifndef BFME2_ASSETLIST_H
#define BFME2_ASSETLIST_H

#include "Common/GameType.h"

class AssetList
{
public:
	AssetList();
	~AssetList();

private:
	Byte m_unk0x00[0x14];
};
typedef char AssetListSize[(sizeof(AssetList) == 0x14) ? 1 : -1];

#endif
