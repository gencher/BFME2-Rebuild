// AptFunctionTarget.h: a reference-counted Apt object that wraps a plain function taking four ints.
//
// Target facts: the retail table has the deleting destructor at slot 0 and the call at slot 1,
// which pushes its four arguments and calls the function stored at +8 through the object
// itself (cdecl). The base is AptRefTarget (count at +4).
#pragma once
#ifndef BFME2_APTFUNCTIONTARGET_H
#define BFME2_APTFUNCTIONTARGET_H

#include "Apt/AptRef.h"

class AptFunctionTarget : public AptRefTarget
{
public:
	virtual void call(int first, int second, int third, int fourth);		// slot 1

	void (__cdecl *m_function)(int, int, int, int);							// +0x08
};

#endif
