// BfmeStringTailRecord180.h: a 180-byte record the scripted model draw module keeps in a vector.
// Target facts (BfmeStringTailRecord180 constructor): a string at +0x00, a model vector at +0x10 and two
// ModelConditionFlags at +0x1C and +0x68. Its destructor releases the vector and then the string.
#pragma once
#ifndef BFME2_BFMESTRINGTAILRECORD180_H
#define BFME2_BFMESTRINGTAILRECORD180_H

#include <vector>
#include "Common/GameType.h"
#include "Common/AsciiString.h"
#include "Common/ModelConditionFlags.h"
#include "Common/Coord3D.h"
#include "GameLogic/Module/WeightedModel.h"

class INI;

struct BfmeStringTailRecord180
{
	BfmeStringTailRecord180();

	AsciiString m_name;						// 0x00 the bone name
	Coord3D m_offset;						// 0x04
	std::vector<WeightedModel> m_models;	// 0x10
	ModelConditionFlags m_conditionFlags;	// 0x1C
	ModelConditionFlags m_unk0x68;			// 0x68
};
// The AttachModel block's reader helper: the block's condition flags (all, then the positive set).
void parseModelConditionFlags(INI *ini, ModelConditionFlags *all, ModelConditionFlags *positive);	// 0x000B62D4

typedef char BfmeStringTailRecord180Size[(sizeof(BfmeStringTailRecord180) == 0xB4) ? 1 : -1];

// Retail keeps this vector's push_back out of line (one shared body); the body is not instantiated per user.
namespace _STL {
template <> void vector<BfmeStringTailRecord180>::push_back(const BfmeStringTailRecord180 &__x);
}

#endif
