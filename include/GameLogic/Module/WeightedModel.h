// WeightedModel.h: one Model line of an AttachModel block: a model name and the percent chance of choosing it.
// Target facts: the 8-byte element of the attach block's model vector (AttachModelStruct::parseModel appends one,
// parseAttachModel then fills the unspecified percentages so they total 100).
#pragma once
#ifndef BFME2_WEIGHTEDMODEL_H
#define BFME2_WEIGHTEDMODEL_H

#include <vector>
#include "Common/GameType.h"
#include "Common/AsciiString.h"

struct WeightedModel
{
	AsciiString m_name;		// 0x00
	Int m_probability;		// 0x04 percent, -1 when unspecified
};
typedef char WeightedModelSize[(sizeof(WeightedModel) == 8) ? 1 : -1];

// Retail keeps this vector's push_back out of line (one shared body); the body is not instantiated per user.
namespace _STL {
template <> void vector<WeightedModel>::push_back(const WeightedModel &__x);
}

#endif
