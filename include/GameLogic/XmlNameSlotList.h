// XmlNameSlotList.h: the pull parser the Lua script engine reads its XML files with. Only the
// accessors the script engine calls are declared; the parser's own fields are not recovered.
#pragma once
#ifndef BFME2_XMLNAMESLOTLIST_H
#define BFME2_XMLNAMESLOTLIST_H

class XmlNameSlotList
{
public:
	XmlNameSlotList(char *text, char *buffer, int bufferSize);	// 0x00542806: parses text, keeping the slot names in buffer
	~XmlNameSlotList();											// 0x0054288B
	char *getTail();							// the parser's read position: the text of the current tag
	int count();								// number of name slots read from the current element (the field at +0x28)
	const char *tagAt(int index);				// 0x00542909: the tag text of a slot, or null outside the list
	const char *nameAt(int index);				// 0x00542924: the name text of a slot, or null outside the list
	int finish();								// 0x00542890: reads on to the end of the element: 0 at the end of the file, 1 for a nested element, 2 when the element closed

private:
	unsigned char m_unk0x00[0x1B0];				// the read position (+0x00), the slot count (+0x28) and the 0x61-byte slots (+0x2C) are the only recovered parts
};

#endif
