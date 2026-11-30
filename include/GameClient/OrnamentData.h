#pragma once

#include "Common/GameType.h"

// The 0x28-byte timing envelope a draw module's INI block fills in (the Envelope field).
// Only the defaults its init sets are recovered; the members are named by offset.
struct OrnamentData
{
    OrnamentData *init() throw();
    void clearTimes() { m_i0C = 0; m_i24 = 0; }

    Real m_f00;
    Real m_f04;
    Real m_f08;
    Int m_i0C;
    Int m_i10;
    Int m_i14;
    Int m_i18;
    Int m_i1C;
    Int m_i20;
    Int m_i24;
};

typedef char OrnamentDataSize[(sizeof(OrnamentData) == 0x28) ? 1 : -1];
