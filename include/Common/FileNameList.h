// FileNameList.h: the sets of file names the directory enumerators fill. Case-insensitive on the name, so one
// spelling of a file is kept (Zero Hour's FilenameList, a set ordered by rts::less_than_nocase).
#pragma once
#ifndef BFME2_FILENAMELIST_H
#define BFME2_FILENAMELIST_H

#include <set>
#include "Common/AsciiString.h"
#include "Common/UnicodeString.h"

namespace rts
{

template <class T>
struct less_than_nocase;

template <>
struct less_than_nocase<AsciiString>
{
	bool operator()(const AsciiString &a, const AsciiString &b) const { return a.compareNoCase(b) < 0; }
};

template <>
struct less_than_nocase<UnicodeString>
{
	bool operator()(const UnicodeString &a, const UnicodeString &b) const { return a.compareNoCase(b) < 0; }
};

} // namespace rts

typedef _STL::set<AsciiString, rts::less_than_nocase<AsciiString> > FileNameList;
typedef _STL::set<UnicodeString, rts::less_than_nocase<UnicodeString> > UnicodeFileNameList;

#endif
