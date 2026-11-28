// AsciiStringRef.h: the pieces of a string concatenation expression that know how to write themselves out.
// Target facts: AsciiStringRef is one pointer to an AsciiString; write copies the string's characters to the
// buffer and returns the length (INI.cpp). AsciiStringPlusString is such a reference followed by a second one
// (its write appends the second after the first).
#pragma once
#ifndef BFME2_ASCIISTRINGREF_H
#define BFME2_ASCIISTRINGREF_H

#include "Common/AsciiString.h"

class UnicodeString;

struct AsciiStringRef
{
	int write(char *dst);			// 0x0002C5B1

	const AsciiString *m_string;	// 0x00
};

// A character run: pointer and length. Its write copies the characters and returns the length.
struct AsciiTextRef
{
	// User-provided so the run is returned through a hidden pointer, as retail's makeStringRef does.
	AsciiTextRef() {}
	int write(char *dst);			// 0x000B44F0
	operator UnicodeString();		// 0x00234788 (widens the run into a string)
	int convertToWideBuffer(unsigned short *dst);	// 0x002343AB (widens the run into dst, returns the character count)

	const char *m_text;				// 0x00
	int m_length;					// 0x04
};

struct AsciiStringPlusString : AsciiStringRef
{
	int write(char *dst);			// 0x000BBD1C

	AsciiStringRef m_second;		// 0x04
};


#endif
