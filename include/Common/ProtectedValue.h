// ProtectedValue.h: an integer kept encoded by the copy protection's hook functions. Setting it stores the
// encoded value; reading it decodes it again. The class and the hooks keep the map's spellings until their
// real names are known.
#pragma once
#ifndef BFME2_PROTECTEDVALUE_H
#define BFME2_PROTECTEDVALUE_H

#include "Common/GameType.h"

Int Rva0022CB5CHook(Int a, Int b);	// encodes
Int Rva0022CC0EHook(Int a, Int b);	// decodes

class Rva00077710Value
{
public:
	void rva0022D189(Int value);
	Int get() { return Rva0022CC0EHook(m_encoded, m_encoded); }

private:
	Int m_unk0x00;
	Int m_encoded;
};

#endif
