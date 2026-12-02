// BfmeRecordOwner900.h: the 900-byte record one "SoundUpgrade" block of UpgradeSoundSelectorClientBehavior's
// INI data parses into (the ledger's own class name; the module data keeps a vector of them).
// Target facts (retail game.dat): the default constructor 0x004CB74C builds, in order, two 0x80-byte
// UpgradeMaskTypes (+0x00, +0x80), two string vectors (+0x100, +0x10C), two ModelConditionFlags (+0x118,
// +0x164), a table of 56 eight-byte sound records (+0x1B0, constructed by 0x00254FE4), a map keyed by Int
// (+0x370) and then clears the Int at +0x37C and the three bytes at +0x380..+0x382. The destructor 0x004CB6C9
// tears them down in reverse; the copy constructor is 0x004CB7EE. Size 0x384 (the module data's vector
// element stride; 0x004CBB54 reserves 0x384 bytes on the stack for one).
#pragma once
#ifndef BFME2_BFMERECORDOWNER900_H
#define BFME2_BFMERECORDOWNER900_H

#include <stddef.h>
#include <map>
#include <vector>
#include "Common/AsciiString.h"
#include "Common/GameType.h"
#include "Common/ModelConditionFlags.h"
#include "Common/Rva002390CB.h"
#include "Common/UpgradeMaskType.h"

// The 56 sound records of one block; its constructor is out of line in retail (0x00254FE4).
struct BfmeSoundRecordTable
{
	BfmeSoundRecordTable();											// 0x00254FE4
	Rva002390CB m_records[56];										// +0x00
};

// The value of the map at +0x370 (eight bytes).
struct BfmeRecordMapValue
{
	Int m_unk0x00;													// +0x00
	Int m_unk0x04;													// +0x04
};

class BfmeRecordOwner900
{
public:
	BfmeRecordOwner900();											// 0x004CB74C
	BfmeRecordOwner900(const BfmeRecordOwner900 &other);			// 0x004CB7EE
	~BfmeRecordOwner900();											// 0x004CB6C9

	UpgradeMaskType m_unk0x000;										// +0x000
	UpgradeMaskType m_unk0x080;										// +0x080
	_STL::vector<AsciiString> m_unk0x100;							// +0x100
	_STL::vector<AsciiString> m_unk0x10C;							// +0x10C
	ModelConditionFlags m_unk0x118;									// +0x118
	ModelConditionFlags m_unk0x164;									// +0x164
	BfmeSoundRecordTable m_unk0x1B0;								// +0x1B0
	_STL::map<Int, BfmeRecordMapValue> m_unk0x370;					// +0x370
	Int m_unk0x37C;													// +0x37C
	Bool m_unk0x380;												// +0x380
	Bool m_unk0x381;												// +0x381
	Bool m_unk0x382;												// +0x382
};
// SIZE 0x384
typedef char BfmeRecordOwner900_size[(sizeof(BfmeRecordOwner900) == 0x384) ? 1 : -1];
typedef char BfmeRecordOwner900_off_m_unk0x370[(offsetof(BfmeRecordOwner900, m_unk0x370) == 0x370) ? 1 : -1];

#endif
