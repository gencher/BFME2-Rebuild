// BooleanBitmapSet.h: a growable set of bit flags with a one-bit-per-word summary
// level, enumerated through a cursor (the PathfindZoneManager's equivalence sets).
#pragma once
#ifndef BFME2_BOOLEANBITMAPSET_H
#define BFME2_BOOLEANBITMAPSET_H

class BooleanBitmapSet
{
public:
	BooleanBitmapSet(int numBits);			// 0x00530F47
	~BooleanBitmapSet() { release(); }		// inline: the unwinding calls the release below
	void release();							// 0x00530FAE: frees both arrays

	void SetBit(int bit);
	bool DoEnum(int *out);

private:
	unsigned int m_numBitsDiv32;		// +0x00, word count of the bit array
	unsigned int *m_bits;				// +0x04
	unsigned int *m_summaryBits;		// +0x08, one bit per word of m_bits
	unsigned int m_curBitDiv32;			// +0x0C, enumeration cursor (word)
	unsigned int m_curBit;				// +0x10, enumeration cursor (bit)
};

#endif
