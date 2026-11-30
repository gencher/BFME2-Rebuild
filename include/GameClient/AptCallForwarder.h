// AptCallForwarder.h: a one-slot Apt callback object that hands its three arguments to a plain
// function stored in the object.
//
// Target facts: the object holds its table pointer at +0, an unidentified word at +4 and the
// C function it forwards to at +8; its only virtual calls that function with the three arguments
// unchanged and cleans them off the stack itself (cdecl).
#pragma once
#ifndef BFME2_APTCALLFORWARDER_H
#define BFME2_APTCALLFORWARDER_H

#include <stddef.h>

class AptCallForwarder
{
public:
	virtual void call(int first, int second, int third);

	int m_unk0x04;
	void (__cdecl *m_function)(int first, int second, int third);	// +0x08
};
typedef char AptCallForwarderFunctionOffset[offsetof(AptCallForwarder, m_function) == 0x08 ? 1 : -1];

#endif
