// Portions derived from Command & Conquer Generals and Command & Conquer Generals Zero Hour, (c) Electronic Arts Inc., GPL-3.0-or-later; see LICENSE and NOTICE.
// INIStatsRecord.h: the diagnostic CSV writer the INI stats helper uses for Thing statistics.
#pragma once
#ifndef BFME2_INISTATSRECORD_H
#define BFME2_INISTATSRECORD_H

#include <stdio.h>
#include "Common/AsciiString.h"

// One row of the stats CSV: the Thing's name, class, draw module, tag, model, geometry and texture figures.
struct INIStatsRow
{
	AsciiString m_00;
	AsciiString m_04;
	AsciiString m_08;
	AsciiString m_0C;
	AsciiString m_10;
	int m_14;
	int m_18;
	AsciiString m_1C;
	AsciiString m_20;
	int m_24;
	AsciiString m_28;
	int m_2C;
	int m_30;
	int m_34;
	int m_38;
	AsciiString m_3C;
	int m_40;
	AsciiString m_44;
};

class INIStatsRecord : public INIStatsRow
{
public:
	INIStatsRecord(const char *filename);
	~INIStatsRecord();
	void bfmeDump1191();
	void reset();

	FILE *m_file;
};

#endif
