// Portions derived from Command & Conquer Generals and Command & Conquer Generals Zero Hour, (c) Electronic Arts Inc., GPL-3.0-or-later; see LICENSE and NOTICE.
#pragma once
#include "GameClient/Win32Mouse.h"
#include "GameClient/BfmeResetTextureRef.h"
#include "WW3D2/SurfaceClass.h"
#include "WWLib/mutex.h"

class Image;
class CameraClass;
class RenderObjClass;
class HAnimClass;

// Mouse that draws its cursor through W3D and Direct3D (Zero Hour W3DMouse).
class W3DMouse : public Win32Mouse
{
public:
	enum { MAX_2D_CURSOR_ANIM_FRAMES = 21 };

	W3DMouse();
	virtual ~W3DMouse();
	virtual void init();
	virtual void reset() { Win32Mouse::reset(); }	// slot 9: the five-byte tail jump at 0x00099109 to Win32Mouse::reset
	virtual void draw();							// slot 12: 0x000992B0
	virtual void setCursor(MouseCursor cursor);
	virtual void setRedrawMode(RedrawMode mode);

private:
	MouseCursor m_currentD3DCursor;
	SurfaceClass m_currentD3DSurface[MAX_2D_CURSOR_ANIM_FRAMES];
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
	void setCursorDirection(MouseCursor cursor);			// 0x0009910E
	bool releaseD3DCursorTextures(MouseCursor cursor);		// 0x00098F52
	bool loadD3DCursorTextures(MouseCursor cursor);			// 0x000999CE
	void freeD3DAssets();						// 0x00098FF1
	void initW3DAssets();						// 0x00099B6F

	static bool isThread;						// VA 0x00DE4B30
	static CriticalSectionClass mutex;				// VA 0x00DE4B34
	static BfmeResetTextureRef cursorTextures[NUM_MOUSE_CURSORS][MAX_2D_CURSOR_ANIM_FRAMES];
	static RenderObjClass *cursorModels[NUM_MOUSE_CURSORS];
	static HAnimClass *cursorAnims[NUM_MOUSE_CURSORS];
	static Image *cursorImages[NUM_MOUSE_CURSORS];
};
