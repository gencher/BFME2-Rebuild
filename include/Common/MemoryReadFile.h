// MemoryReadFile.h: a File over a memory buffer. Only the members GameLogic's CRC code uses are declared.
// Target facts: read 0x006020F0, seek 0x00602136 and readEntireAndClose 0x00602167 are its own slots; MemoryWriteFile
// (constructor 0x00602316) derives from it (its table keeps MemoryReadFile::seek), and the deep-CRC log GameLogic
// keeps per frame is one (bfmeMake_009CB5F0 0x006023C1 creates it). bfmeTakeEC 0x006021A4 hands the buffer to the
// caller, stores its size and empties the file (GameLogic frees the buffer with freeBlock).
#pragma once
#ifndef BFME2_MEMORYREADFILE_H
#define BFME2_MEMORYREADFILE_H

#include "Common/File.h"

class MemoryReadFile : public File
{
public:
	char *bfmeTakeEC(Int *size);	// 0x006021A4 (the map's name)
};

#endif
