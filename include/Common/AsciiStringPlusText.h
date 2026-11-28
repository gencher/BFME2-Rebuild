// AsciiStringPlusText.h: the deferred concatenation `AsciiString + "text"` returns.
// operator+ is out of line and builds the result in the caller's slot; callers convert
// it in place without copying it, so the type has a user-declared constructor.
#pragma once
#ifndef BFME2_ASCIISTRINGPLUSTEXT_H
#define BFME2_ASCIISTRINGPLUSTEXT_H

#include "Common/AsciiString.h"

class UnicodeString;

struct AsciiStringPlusText
{
	AsciiStringPlusText(const AsciiString &left, const char *right);

	int length() const;
	int write(char *buffer);
	operator AsciiString();
	operator UnicodeString();

	const AsciiString *m_left;
	const char *m_right;
	int m_length;
};

AsciiStringPlusText operator+(const AsciiString &left, const char *right);

#endif
