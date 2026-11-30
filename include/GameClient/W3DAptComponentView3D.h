// W3DAptComponentView3D.h: the Apt panel that draws a small 3D scene (a camera, a scene and the render
// objects added to it).
//
// Target facts: the root (one-slot table) is followed by a base that holds one word at +4 and an
// AsciiString at +8 and declares five pure virtuals after its destructor; the panel fills them with
// six slots in all (destructor, scene setup, Render, AddRenderObj, SetLight and one more). The scene,
// camera and a third counted object follow at +0x0C, +0x10 and +0x18; a pair of counted objects sits at
// +0x20 and has its own out-of-line destructor.
#pragma once
#ifndef BFME2_W3DAPTCOMPONENTVIEW3D_H
#define BFME2_W3DAPTCOMPONENTVIEW3D_H

#include "Common/AsciiString.h"
#include "GameClient/AptComponent.h"
#include "WW3D2/CameraClass.h"
#include "WW3D2/RenderObjClass.h"
#include "WW3D2/SceneClass.h"

class AptView3DBase : public AptComponentRoot
{
public:
	virtual ~AptView3DBase() {}
	virtual void Setup() = 0;											// slot 1
	virtual void Render(int x, int y, int width, int height) = 0;		// slot 2
	virtual void AddRenderObj(unsigned int id, const AsciiString &name, const StringBase<char> &path) = 0;	// slot 3
	virtual void SetLight(int index, float red, float green, float blue) = 0;	// slot 4
	virtual void vslot5(int, const StringBase<char> &) = 0;				// slot 5

	int m_unk0x04;
	AsciiString m_unk0x08;
};

class W3DAptComponentView3D : public AptView3DBase
{
public:
	virtual ~W3DAptComponentView3D();
	virtual void Setup();
	virtual void Render(int x, int y, int width, int height);
	virtual void AddRenderObj(unsigned int id, const AsciiString &name, const StringBase<char> &path);
	virtual void SetLight(int index, float red, float green, float blue);
	virtual void vslot5(int, const StringBase<char> &) {}

	// A pair of counted objects with its own out-of-line destructor.
	class AnimInfo
	{
	public:
		~AnimInfo();

		RefCountClass *m_first;
		RefCountClass *m_second;
	};

	SceneClass *m_scene;			// +0x0C
	CameraClass *m_camera;			// +0x10
	int m_unk0x14;
	RenderObjClass *m_unk0x18;		// +0x18
	int m_unk0x1C;
	AnimInfo m_animInfo;			// +0x20
};

#endif
