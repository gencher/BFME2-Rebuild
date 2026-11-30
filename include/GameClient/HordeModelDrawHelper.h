// HordeModelDrawHelper.h: the 0x28-byte bookkeeping object the horde model draw manager builds: a map of
// record lists keyed by int, a list of small records and two int vectors.
#pragma once
#ifndef BFME2_HORDE_MODEL_DRAW_HELPER_H
#define BFME2_HORDE_MODEL_DRAW_HELPER_H

#include <list>
#include <map>
#include <vector>
#include "Common/GameType.h"

struct HordeModelRecord
{
	Byte m_unrecovered[0x80];
};

struct HordeModelListValue
{
	Byte m_unrecovered[0x0C];
};

class HordeModelDrawHelper
{
public:
	HordeModelDrawHelper();

private:
	_STL::map<Int, _STL::vector<HordeModelRecord> > m_records;		// +0x00
	_STL::list<HordeModelListValue> m_values;						// +0x0C
	_STL::vector<Int> m_first;										// +0x10
	_STL::vector<Int> m_second;										// +0x1C
};
// SIZE 0x28
typedef char HordeModelDrawHelperSize[(sizeof(HordeModelDrawHelper) == 0x28) ? 1 : -1];

#endif
