// LargeGroupAudioAudioMap.h: one AudioMap block of a LargeGroupAudio definition. SIZE 0xF8.
// The constructor takes the block name by value, runs Overridable's inline constructor, stores the class table (one
// slot, the deleting destructor) and builds the name, the key-pair vector, two ModelConditionFlags and two 128-bit
// masks. The destructor deletes every key pair, frees the vector and releases the name.
#pragma once
#ifndef BFME2_LARGEGROUPAUDIOAUDIOMAP_H
#define BFME2_LARGEGROUPAUDIOAUDIOMAP_H

#include <stddef.h>
#include <bitset>
#include <vector>
#include "Common/AsciiString.h"
#include "Common/ModelConditionFlags.h"
#include "Common/Overridable.h"

class LargeGroupAudioSoundKeyPair;

class LargeGroupAudioAudioMap : public Overridable
{
public:
	LargeGroupAudioAudioMap(AsciiString name);
	virtual ~LargeGroupAudioAudioMap();

	Real m_unk0x10;
	Real m_unk0x14;
	AsciiString m_name;
	_STL::vector<LargeGroupAudioSoundKeyPair *> m_soundKeyPairs;
	ModelConditionFlags m_unk0x28;
	ModelConditionFlags m_unk0x74;
	_STL::bitset<128> m_unk0xC0;
	_STL::bitset<128> m_unk0xD0;
	UnsignedShort m_startThreshold;
	UnsignedShort m_stopThreshold;
	UnsignedByte m_unk0xE4;
	UnsignedByte m_unk0xE5;
	Real m_unk0xE8;
	Real m_unk0xEC;
	Real m_unk0xF0;
	Real m_unk0xF4;
};
// SIZE 0xF8

typedef char LargeGroupAudioAudioMap_size[(sizeof(LargeGroupAudioAudioMap) == 0xF8) ? 1 : -1];
typedef char LargeGroupAudioAudioMap_off_m_name[(offsetof(LargeGroupAudioAudioMap, m_name) == 0x18) ? 1 : -1];
typedef char LargeGroupAudioAudioMap_off_m_unk0xC0[(offsetof(LargeGroupAudioAudioMap, m_unk0xC0) == 0xC0) ? 1 : -1];
typedef char LargeGroupAudioAudioMap_off_m_startThreshold[(offsetof(LargeGroupAudioAudioMap, m_startThreshold) == 0xE0) ? 1 : -1];

#endif
