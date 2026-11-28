// Portions derived from Command & Conquer Generals and Command & Conquer Generals Zero Hour, (c) Electronic Arts Inc., GPL-3.0-or-later; see LICENSE and NOTICE.
#pragma once
#include "GameClient/Win32Mouse.h"

class Image;
class CameraClass;
class SurfaceClass;

// Mouse that draws its cursor through W3D and Direct3D (Zero Hour W3DMouse).
class W3DMouse : public Win32Mouse
{
public:
	enum { MAX_2D_CURSOR_ANIM_FRAMES = 21 };

	W3DMouse();
	virtual ~W3DMouse();
	virtual void init();
	virtual void setCursor(MouseCursor cursor);
	virtual void setRedrawMode(RedrawMode mode);

private:
	MouseCursor m_currentD3DCursor;
	SurfaceClass *m_currentD3DSurface[MAX_2D_CURSOR_ANIM_FRAMES];
	ICoord2D m_currentHotSpot;
	int m_currentFrames;
	float m_currentAnimFrame;
	int m_currentD3DFrame;
	int m_lastAnimTime;
	float m_currentFMS;
	bool m_drawing;
	CameraClass *m_camera;
	MouseCursor m_currentW3DCursor;
	MouseCursor m_currentPolygonCursor;

	void initPolygonAssets();
	void freePolygonAssets();
	void setCursorDirection(MouseCursor cursor);

	static Image *cursorImages[NUM_MOUSE_CURSORS];
};
