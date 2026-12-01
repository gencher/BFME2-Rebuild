// MapReaderWriterInfo.h: Zero Hour's map file streams. BFME 2's CachedFileInputStream reads the whole
// file into a buffer and serves the chunk reader from a memory stream over it.
// Target facts: the constructor stores the table 0x00BEDCB4 (four forwarders to the member stream at
// +0x10), builds the vector at +0x04 and zeroes the stream's pointers at +0x14..+0x1C; open 0x00308050
// loads the file into the vector and points the stream at it. SIZE 0x20 (GameLogic's map load).
#pragma once
#ifndef BFME2_MAPREADERWRITERINFO_H
#define BFME2_MAPREADERWRITERINFO_H

#include <vector>
#include "Common/GameType.h"
#include "Common/AsciiString.h"
#include "Common/ChunkInputStream.h"

class CachedFileInputStream : public ChunkInputStream
{
public:
	CachedFileInputStream();
	~CachedFileInputStream();
	Bool open(AsciiString path);	///< Returns true if open succeeded.
	virtual Int read(void *pData, Int numBytes);
	virtual UnsignedInt tell();
	virtual Bool absoluteSeek(UnsignedInt pos);
	virtual Bool eof();

protected:
	_STL::vector<char> m_buffer;		// +0x04
	unsigned char m_stream[0x10];		// +0x10 the memory stream over the buffer (its table, then three pointers)
};
typedef char CachedFileInputStreamSize[(sizeof(CachedFileInputStream) == 0x20) ? 1 : -1];

#endif
