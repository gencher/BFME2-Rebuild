// Win32LocalFileSystem.h: the disk file system of the Win32 build (vftable 0x0087A9A8). The narrow-string entry points
// convert their paths to UTF-16 and dispatch to the wide-string virtuals that follow them in the table.
#pragma once
#ifndef BFME2_WIN32LOCALFILESYSTEM_H
#define BFME2_WIN32LOCALFILESYSTEM_H

#include "Common/FileNameList.h"

class File;
struct FileInfo;

// Converts UTF-8 text to UTF-16 (cdecl; returns the number of characters written).
int BFME2Utf8ToWide(const char *source, int sourceLength, unsigned short *dest, int destLength);

// Converts UTF-16 text to UTF-8 (cdecl; returns the number of bytes written).
int BFME2WideToUtf8(const unsigned short *source, int sourceLength, char *dest, int destLength);

// The slots every disk file system implements (the table's first fifteen entries).
class Win32LocalFileSystemBase
{
public:
	virtual ~Win32LocalFileSystemBase() {}
	virtual void slot1() {}
	virtual File *openFile(const unsigned short *filename, int access, int bufferSize) = 0;
	virtual File *M7F3(const char *filename, int access, int bufferSize) = 0;
	virtual bool Virt10(unsigned short *filename) = 0;
	virtual bool M831(const char *filename) = 0;
	virtual void getFileListInDirectory(const char *directory, const char *search, const char *filter, const char *extra, FileNameList *list, bool recursive) = 0;
	virtual void getFileListInDirectory(const UnicodeString &currentDirectory, const UnicodeString &originalDirectory, const UnicodeString &searchName, UnicodeFileNameList &filenameList, bool searchSubdirectories) const = 0;
	virtual void slot8() = 0;
	virtual int Virt24(unsigned short *filename, FileInfo *info) = 0;
	virtual int M948(const char *filename, FileInfo *info) = 0;
	virtual void slot11() = 0;
	virtual void slot12() = 0;
	virtual void slot13() {}
	virtual void slot14() {}
};

class Win32LocalFileSystem : public Win32LocalFileSystemBase
{
public:
	virtual ~Win32LocalFileSystem();
	virtual File *openFile(const unsigned short *filename, int access, int bufferSize);
	virtual File *M7F3(const char *filename, int access, int bufferSize);
	virtual bool Virt10(unsigned short *filename);
	virtual bool M831(const char *filename);
	virtual void getFileListInDirectory(const char *directory, const char *search, const char *filter, const char *extra, FileNameList *list, bool recursive);
	virtual void getFileListInDirectory(const UnicodeString &currentDirectory, const UnicodeString &originalDirectory, const UnicodeString &searchName, UnicodeFileNameList &filenameList, bool searchSubdirectories) const;
	virtual void slot8();
	virtual int Virt24(unsigned short *filename, FileInfo *info);
	virtual int M948(const char *filename, FileInfo *info);
	virtual void slot11();
	virtual void slot12();
	virtual void getFileListInDirectory(unsigned short *directory, unsigned short *search, unsigned short *filter, unsigned short *extra, FileNameList *list, bool recursive);	// slot 15 (+0x3C)
};

#endif
