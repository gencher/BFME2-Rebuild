#pragma once
#ifndef BFME2_ORNAMENTDATA_H
#define BFME2_ORNAMENTDATA_H

#include "Common/OpacityEnvelope.h"

// The 0x28-byte opacity envelope a draw module's INI block fills in (the Envelope field).
struct OrnamentData : public OpacityEnvelope
{
	OrnamentData *init() throw();
	void clearTimes() { m_unk0x0C = 0; m_state = 0; }
};

#endif
