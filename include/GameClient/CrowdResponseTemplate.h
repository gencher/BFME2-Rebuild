// CrowdResponseTemplate.h: one named CrowdResponse block of the INI files. Its thresholds map a unit count to
// the response data used from that count upwards.
#pragma once
#ifndef BFME2_CROWDRESPONSETEMPLATE_H
#define BFME2_CROWDRESPONSETEMPLATE_H

#include "Common/AsciiString.h"
#include "Common/INI.h"
#include "Common/INI/FieldParse.h"
#include "Common/StlMap.h"

class CrowdResponseTemplate
{
public:
	void parseFromINI(INI *ini);	// 0x00415C56

	static const FieldParse s_fieldParseTable[];

private:
	AsciiString m_name;				// +0x00
	Int m_unk04;					// +0x04
	_STL::map<Int, Int> m_thresholds;	// +0x08
};

#endif
