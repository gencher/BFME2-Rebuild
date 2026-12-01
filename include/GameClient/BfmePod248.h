// BfmePod248.h: one 0xF8-byte record of the scripted model draw module data.
// Target facts: the default constructor builds a string, a model condition set, a list and four vectors, a bone map
// keyed by name key and six vectors of 60-byte fixed objects (stepped 0x0C apart from +0xAC).
#pragma once
#ifndef BFME2_BFMEPOD248_H
#define BFME2_BFMEPOD248_H

#include <list>
#include <map>
#include <vector>
#include "Common/GameType.h"
#include "Common/AsciiString.h"
#include "Common/BitFlags.h"
#include "Common/BfmeFixedObject60.h"
#include "Common/NameKeyGenerator.h"
#include "GameClient/AnimConditionInfo.h"

// Record types the vectors hold; only their sizes are recovered.
struct BfmePod32 { Byte m_unk0x00[32]; };
struct BfmeAnimRecord24
{
	Byte m_unk0x00[0x10];
	AsciiString m_name;			// 0x10
	Int m_unk0x14;				// 0x14
};
struct BfmeAnimRefRecord24
{
	Byte m_unk0x00[0x10];
	AsciiString m_name;			// 0x10
	UnsignedInt m_unk0x14;		// 0x14
};
struct BfmeStringRecord12 { Byte m_unk0x00[12]; };
struct PristineBoneInfo { Byte m_unk0x00[0x34]; };

// Retail's copy constructor calls the vector's assignment out of line; its body is not instantiated per user.
namespace _STL {
template <> vector<BfmeFixedObject60> &vector<BfmeFixedObject60>::operator=(const vector<BfmeFixedObject60> &__x);
}

struct BfmePod248
{
	BfmePod248();
	BfmePod248(const BfmePod248 &src);
	~BfmePod248();

	AsciiString m_name;												// 0x00
	BitFlags<591> m_conditions;										// 0x04
	std::vector<AnimConditionAnimation> m_records;					// 0x50: the animations
	UnsignedInt m_unk0x5C;											// 0x5C
	UnsignedInt m_unk0x60;											// 0x60
	Bool m_unk0x64;													// 0x64
	UnsignedInt m_unk0x68;											// 0x68
	AsciiString m_label;											// 0x6C
	Int m_unk0x70;													// 0x70
	std::list<BfmePod32> m_list;									// 0x74
	std::vector<BfmeAnimRecord24> m_vector78;						// 0x78
	std::vector<BfmeAnimRefRecord24> m_vector84;						// 0x84
	std::vector<BfmeStringRecord12> m_vector90;						// 0x90
	Bool m_unk0x9C;													// 0x9C
	Bool m_unk0x9D;													// 0x9D
	std::map<NameKeyType, PristineBoneInfo> m_bones;				// 0xA0
	std::vector<BfmeFixedObject60> m_fixedObjects[6];				// 0xAC
	UnsignedByte m_validStuff;										// 0xF4: cached-state bits (8: the weapon barrels are found)
};
typedef char BfmePod248Size[(sizeof(BfmePod248) == 0xF8) ? 1 : -1];

#endif
