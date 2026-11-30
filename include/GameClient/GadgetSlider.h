// GadgetSlider.h: the slider gadget's free-function interface, declared from the
// names retail's own map carries (decorated names demangled; every one is a plain
// cdecl function that takes the window first). The per-gadget data struct lives in
// the window's instance data, so none of it is exposed here. Each
// declaration's comment is its retail RVA. Evidence: map identities only; the data
// layouts behind them are recovered with the functions that use them.
#pragma once
#ifndef BFME2_GADGETSLIDER_H
#define BFME2_GADGETSLIDER_H

#include "GameClient/GameWindow.h"
#include "GameClient/GadgetPushButton.h"

// The slider's user data (GameWindow::winGetUserData): the minimum, the maximum and the current position are
// established by GadgetSliderGetMinMax 0x0051822B and GadgetSliderGetPosition 0x00518246; the rest is not recovered.
struct SliderData
{
	int m_minVal;		// +0x00
	int m_maxVal;		// +0x04
	int m_unk0x08;		// +0x08
	int m_position;		// +0x0C
};

class AsciiString;
class UnicodeString;
class GameFont;
class Image;

int GadgetSliderGetEnabledColor(GameWindow *);	// 0x0009FCCC
int GadgetSliderGetEnabledBorderColor(GameWindow *);	// 0x0009FCD4
int GadgetSliderGetDisabledColor(GameWindow *);	// 0x0009FD08
int GadgetSliderGetDisabledBorderColor(GameWindow *);	// 0x0009FD13
int GadgetSliderGetHiliteColor(GameWindow *);	// 0x0009FD4A
int GadgetSliderGetHiliteBorderColor(GameWindow *);	// 0x0009FD55
WindowMsgHandledType GadgetVerticalSliderInput(GameWindow *, unsigned int, unsigned int, unsigned int);	// 0x00321620
WindowMsgHandledType GadgetVerticalSliderSystem(GameWindow *, unsigned int, unsigned int, unsigned int);	// 0x003218B0
WindowMsgHandledType GadgetHorizontalSliderInput(GameWindow *, unsigned int, unsigned int, unsigned int);	// 0x00321B50
WindowMsgHandledType GadgetHorizontalSliderSystem(GameWindow *, unsigned int, unsigned int, unsigned int);	// 0x00321E5C
int GadgetSliderGetEnabledSelectedThumbBorderColor(GameWindow *);	// 0x00323D86
int GadgetSliderGetDisabledSelectedThumbBorderColor(GameWindow *);	// 0x00323DB4
int GadgetSliderGetHiliteSelectedThumbBorderColor(GameWindow *);	// 0x00323DE8
void GadgetSliderGetMinMax(GameWindow *, int *, int *);	// 0x0051822B
int GadgetSliderGetPosition(GameWindow *);	// 0x00518246

// Zero Hour's inline draw-state setters (the gadget's own images and colours by draw-record index).
// GameWindowManager::assignDefaultGadgetLook expands them in place.
inline void GadgetSliderSetEnabledImageLeft( GameWindow *g, const Image *left ) { g->winSetEnabledImage( 0, left ); }
inline void GadgetSliderSetEnabledImageTop( GameWindow *g, const Image *left ) { g->winSetEnabledImage( 0, left ); }
inline void GadgetSliderSetEnabledImageRight( GameWindow *g, const Image *right ) { g->winSetEnabledImage( 1, right ); }
inline void GadgetSliderSetEnabledImageBottom( GameWindow *g, const Image *right ) { g->winSetEnabledImage( 1, right ); }
inline void GadgetSliderSetEnabledImageCenter( GameWindow *g, const Image *center ) { g->winSetEnabledImage( 2, center ); }
inline void GadgetSliderSetEnabledImageSmallCenter( GameWindow *g, const Image *smallCenter ) { g->winSetEnabledImage( 3, smallCenter ); }
inline void GadgetSliderSetEnabledColor( GameWindow *g, int color ) { g->winSetEnabledColor( 0, color ); }
inline void GadgetSliderSetEnabledBorderColor( GameWindow *g, int color ) { g->winSetEnabledBorderColor( 0, color ); }
inline void GadgetSliderSetDisabledImageLeft( GameWindow *g, const Image *left ) { g->winSetDisabledImage( 0, left ); }
inline void GadgetSliderSetDisabledImageTop( GameWindow *g, const Image *left ) { g->winSetDisabledImage( 0, left ); }
inline void GadgetSliderSetDisabledImageRight( GameWindow *g, const Image *right ) { g->winSetDisabledImage( 1, right ); }
inline void GadgetSliderSetDisabledImageBottom( GameWindow *g, const Image *right ) { g->winSetDisabledImage( 1, right ); }
inline void GadgetSliderSetDisabledImageCenter( GameWindow *g, const Image *center ) { g->winSetDisabledImage( 2, center ); }
inline void GadgetSliderSetDisabledImageSmallCenter( GameWindow *g, const Image *smallCenter ) { g->winSetDisabledImage( 3, smallCenter ); }
inline void GadgetSliderSetDisabledColor( GameWindow *g, int color ) { g->winSetDisabledColor( 0, color ); }
inline void GadgetSliderSetDisabledBorderColor( GameWindow *g, int color ) { g->winSetDisabledBorderColor( 0, color ); }
inline void GadgetSliderSetHiliteImageLeft( GameWindow *g, const Image *left ) { g->winSetHiliteImage( 0, left ); }
inline void GadgetSliderSetHiliteImageTop( GameWindow *g, const Image *left ) { g->winSetHiliteImage( 0, left ); }
inline void GadgetSliderSetHiliteImageRight( GameWindow *g, const Image *right ) { g->winSetHiliteImage( 1, right ); }
inline void GadgetSliderSetHiliteImageBottom( GameWindow *g, const Image *right ) { g->winSetHiliteImage( 1, right ); }
inline void GadgetSliderSetHiliteImageCenter( GameWindow *g, const Image *center ) { g->winSetHiliteImage( 2, center ); }
inline void GadgetSliderSetHiliteImageSmallCenter( GameWindow *g, const Image *smallCenter ) { g->winSetHiliteImage( 3, smallCenter ); }
inline void GadgetSliderSetHiliteColor( GameWindow *g, int color ) { g->winSetHiliteColor( 0, color ); }
inline void GadgetSliderSetHiliteBorderColor( GameWindow *g, int color ) { g->winSetHiliteBorderColor( 0, color ); }

// Zero Hour's slider thumb setters: the thumb is the slider's child push button.
inline void GadgetSliderSetEnabledThumbImage( GameWindow *g, const Image *image )
{
	GameWindow *thumb = g->winGetChild();
	if( thumb )
		GadgetButtonSetEnabledImage_Rva002C0433( thumb, image );
}
inline void GadgetSliderSetEnabledThumbColor( GameWindow *g, int color )
{
	GameWindow *thumb = g->winGetChild();
	if( thumb )
		GadgetButtonSetEnabledColor( thumb, color );
}
inline void GadgetSliderSetEnabledThumbBorderColor( GameWindow *g, int color )
{
	GameWindow *thumb = g->winGetChild();
	if( thumb )
		GadgetButtonSetEnabledBorderColor( thumb, color );
}
inline void GadgetSliderSetEnabledSelectedThumbImage( GameWindow *g, const Image *image )
{
	GameWindow *thumb = g->winGetChild();
	if( thumb )
		GadgetButtonSetEnabledImage123_Rva002C045D( thumb, image );
}
inline void GadgetSliderSetEnabledSelectedThumbColor( GameWindow *g, int color )
{
	GameWindow *thumb = g->winGetChild();
	if( thumb )
		GadgetButtonSetEnabledSelectedColor( thumb, color );
}
inline void GadgetSliderSetEnabledSelectedThumbBorderColor( GameWindow *g, int color )
{
	GameWindow *thumb = g->winGetChild();
	if( thumb )
		GadgetButtonSetEnabledSelectedBorderColor( thumb, color );
}
inline void GadgetSliderSetDisabledThumbImage( GameWindow *g, const Image *image )
{
	GameWindow *thumb = g->winGetChild();
	if( thumb )
		GadgetButtonSetDisabledImage_Rva002C0487( thumb, image );
}
inline void GadgetSliderSetDisabledThumbColor( GameWindow *g, int color )
{
	GameWindow *thumb = g->winGetChild();
	if( thumb )
		GadgetButtonSetDisabledColor( thumb, color );
}
inline void GadgetSliderSetDisabledThumbBorderColor( GameWindow *g, int color )
{
	GameWindow *thumb = g->winGetChild();
	if( thumb )
		GadgetButtonSetDisabledBorderColor( thumb, color );
}
inline void GadgetSliderSetDisabledSelectedThumbImage( GameWindow *g, const Image *image )
{
	GameWindow *thumb = g->winGetChild();
	if( thumb )
		GadgetButtonSetDisabledImage123_Rva002C04B1( thumb, image );
}
inline void GadgetSliderSetDisabledSelectedThumbColor( GameWindow *g, int color )
{
	GameWindow *thumb = g->winGetChild();
	if( thumb )
		GadgetButtonSetDisabledSelectedColor( thumb, color );
}
inline void GadgetSliderSetDisabledSelectedThumbBorderColor( GameWindow *g, int color )
{
	GameWindow *thumb = g->winGetChild();
	if( thumb )
		GadgetButtonSetDisabledSelectedBorderColor( thumb, color );
}
inline void GadgetSliderSetHiliteThumbImage( GameWindow *g, const Image *image )
{
	GameWindow *thumb = g->winGetChild();
	if( thumb )
		GadgetButtonSetHiliteImage_Rva002C04DB( thumb, image );
}
inline void GadgetSliderSetHiliteThumbColor( GameWindow *g, int color )
{
	GameWindow *thumb = g->winGetChild();
	if( thumb )
		GadgetButtonSetHiliteColor( thumb, color );
}
inline void GadgetSliderSetHiliteThumbBorderColor( GameWindow *g, int color )
{
	GameWindow *thumb = g->winGetChild();
	if( thumb )
		GadgetButtonSetHiliteBorderColor( thumb, color );
}
inline void GadgetSliderSetHiliteSelectedThumbImage( GameWindow *g, const Image *image )
{
	GameWindow *thumb = g->winGetChild();
	if( thumb )
		GadgetButtonSetHiliteImage123_Rva002C0505( thumb, image );
}
inline void GadgetSliderSetHiliteSelectedThumbColor( GameWindow *g, int color )
{
	GameWindow *thumb = g->winGetChild();
	if( thumb )
		GadgetButtonSetHiliteSelectedColor( thumb, color );
}
inline void GadgetSliderSetHiliteSelectedThumbBorderColor( GameWindow *g, int color )
{
	GameWindow *thumb = g->winGetChild();
	if( thumb )
		GadgetButtonSetHiliteSelectedBorderColor( thumb, color );
}

#endif
