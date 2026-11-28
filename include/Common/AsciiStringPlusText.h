// AsciiStringPlusText.h: the deferred concatenation `AsciiString + "text"` returns.
// operator+ is out of line and builds the result in the caller's slot; callers convert
// it in place without copying it, so the type has a user-declared constructor.
#pragma once
#ifndef BFME2_ASCIISTRINGPLUSTEXT_H
#define BFME2_ASCIISTRINGPLUSTEXT_H

#include "Common/AsciiString.h"
#include "Common/AsciiStringRef.h"

class UnicodeString;

// The left string is the AsciiStringRef base (its write copies the characters); the text run follows.
struct AsciiStringPlusText : AsciiStringRef
{
	AsciiStringPlusText(const AsciiString &left, const char *right);

	int length() const;
	int write(char *buffer);		// 0x000BBD41
	operator AsciiString();
	operator UnicodeString();

	AsciiTextRef m_right;			// 0x04 the text and its length
};

AsciiStringPlusText operator+(const AsciiString &left, const char *right);

#endif
