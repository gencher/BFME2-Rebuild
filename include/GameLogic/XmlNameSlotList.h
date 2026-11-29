// XmlNameSlotList.h: the pull parser the Lua script engine reads its XML files with. Only the
// accessors the script engine calls are declared; the parser's own fields are not recovered.
#pragma once
#ifndef BFME2_XMLNAMESLOTLIST_H
#define BFME2_XMLNAMESLOTLIST_H

class XmlNameSlotList
{
public:
	int count();								// number of name slots read from the current element (the field at +0x28)
	const char *tagAt(int index);				// 0x00542909: the tag text of a slot, or null outside the list
	const char *nameAt(int index);				// 0x00542924: the name text of a slot, or null outside the list
	int finish();								// 0x00542890: reads on to the end of the element: 0 at the end of the file, 1 for a nested element, 2 when the element closed
};

#endif
