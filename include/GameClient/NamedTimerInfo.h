#pragma once
// NamedTimerInfo: one named countdown the in-game UI tracks (InGameUI::addNamedTimer 0x002A5A50).
// Evidence (retail): the constructor 0x0029B8B0 stores the vtable pointer (VA 0x00BFD02C) and clears the two
// strings; the destructor 0x0029B8DD releases the UnicodeString at +8 (releaseBuffer<G> 0x00036E70), then the
// AsciiString at +4 (0x00036410); the table holds the destructor only. The rest of the object and its SIZE are
// not recovered here.
#include "Common/AsciiString.h"
#include "Common/UnicodeString.h"
#include "Common/GameType.h"

class DisplayString;

// InGameUI::addNamedTimer allocates 0x1C bytes and expands the constructor in place (vtable, then the two
// empty strings); retail also keeps an uncalled out-of-line copy. Member names are Zero Hour's.
class NamedTimerInfo {
public:
	NamedTimerInfo() {}
	virtual ~NamedTimerInfo();

	AsciiString m_timerName;		// +4
	UnicodeString m_timerText;		// +8 Zero Hour's displayLabel
	DisplayString *m_displayString;	// +0xC
	UnsignedInt m_timestamp;		// +0x10 addNamedTimer stores 0xFFFFFFFF
	Int m_color;					// +0x14 the normal colour (InGameUI +0x788)
	Bool m_isCountdown;				// +0x18
};
// SIZE 0x1C
