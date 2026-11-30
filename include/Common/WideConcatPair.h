// WideConcatPair.h: deferred concatenation of two wide strings. The operands are held by
// reference, and the pair copies their characters one after the other into a buffer.
#pragma once
#ifndef BFME2_WIDECONCATPAIR_H
#define BFME2_WIDECONCATPAIR_H

#include "Common/UnicodeString.h"

class BFME2WideStringRef
{
public:
	int copyPayloadTo(unsigned short *dst) const;	// the characters (no terminator); returns their count

	const UnicodeString *m_string;		// +0x00
};

class BFME2WideConcatPair
{
public:
	int totalLength() const;						// the characters of both operands
	int copyPayloads(unsigned short *dst) const;	// both operands in order; returns the total count

	BFME2WideStringRef m_first;			// +0x00
	BFME2WideStringRef m_second;		// +0x04
};

class BFME2WideConcatTriple : public BFME2WideConcatPair
{
public:
	int totalLength() const;
	int copyPayloads(unsigned short *dst) const;

	BFME2WideStringRef m_third;			// +0x08
};

#endif
