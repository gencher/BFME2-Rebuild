// VersionBlockParser.h: the records the build-information block parser keeps (the block is the "||VER1|..." text the
// build stamps into the executable; the parser splits it into key/value records).
#pragma once
#ifndef BFME2_VERSIONBLOCKPARSER_H
#define BFME2_VERSIONBLOCKPARSER_H

#include "Common/GameType.h"

// A growable character buffer: start of the storage, end of the text, end of the storage.
struct VersionBlockString
{
	~VersionBlockString() { delete m_start; }

	char *m_start;
	char *m_finish;
	char *m_endOfStorage;
};

// One parsed key/value record (0x18 bytes).
struct VersionBlockEntry
{
	VersionBlockString m_key;
	VersionBlockString m_value;
};

void destroyVersionRecords(VersionBlockEntry *first, VersionBlockEntry *last);

#endif
