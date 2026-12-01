// W3DDebugDisplay.h: the native debug text display W3DDisplay::init creates (0x130 bytes; its constructor is a COMDAT,
// 0x0007517F). init (0x000747E5) and setFont (0x000748DF) are out of line; the font cell size is written inline
// (Zero Hour's setFontWidth/setFontHeight: +0x20 and +0x24). The rest of the layout is not recovered.
#pragma once
#ifndef BFME2_W3DDEBUGDISPLAY_H
#define BFME2_W3DDEBUGDISPLAY_H

#include "Common/GameType.h"

class GameFont;

// The interface the debug display callbacks draw through. Slot order is W3DDebugDisplay's table (slot 0 the destructor);
// the names are Zero Hour's DebugDisplayInterface where the slot's shape agrees.
class Coord3D;
class DebugDisplayInterface
{
public:
	virtual ~DebugDisplayInterface() {}
	virtual void slot1();												// slot 1
	virtual void print(const char *text);								// slot 2
	virtual void setCursorPos(Int x, Int y);							// slot 3
	virtual Int getCursorXPos();										// slot 4
	virtual Int getCursorYPos();										// slot 5
	virtual Int getWidth();											// slot 6
	virtual Int getHeight();											// slot 7
	virtual void setTextColor(Int color);								// slot 8
	virtual void setRightMargin(Int rightPos);							// slot 9
	virtual void reset();												// slot 10
	virtual void addLine(const Coord3D *start, const Coord3D *end, Int color, UnsignedByte flag, Int value);	// slot 11: a world-space line (W3DView's terrain normals)
};

class W3DDebugDisplay : public DebugDisplayInterface
{
public:
	W3DDebugDisplay();
	void init();								// 0x000747E5
	void setFont(GameFont *font);				// 0x000748DF
	void setFontWidth(int width) { m_fontWidth = width; }
	void setFontHeight(int height) { m_fontHeight = height; }

private:
	unsigned char m_unk0x04[0x1C];				// +0x04
	int m_fontWidth;							// +0x20
	int m_fontHeight;							// +0x24
	unsigned char m_unk0x28[0x108];			// +0x28
};

typedef char W3DDebugDisplaySize[(sizeof(W3DDebugDisplay) == 0x130) ? 1 : -1];

#endif
