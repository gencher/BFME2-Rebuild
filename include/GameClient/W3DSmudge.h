// Portions derived from Command & Conquer Generals Zero Hour, (c) Electronic Arts Inc., GPL-3.0-or-later; see LICENSE and NOTICE.
// W3DSmudge.h: the Direct3D smudge (heat haze) manager (Zero Hour's W3DSmudge.h). Target facts (retail game.dat):
// the constructor clears +0x24..+0x3C and stores the smudge colour +0x40; ReleaseResources releases the index
// buffer +0x34; ReAcquireResources stores the back buffer's width +0x38 and height +0x3C; render reads the colour.
// The vtable has SmudgeManager's five slots. SIZE 0x44.
#pragma once
#ifndef BFME2_W3DSMUDGE_H
#define BFME2_W3DSMUDGE_H

#include "GameClient/Smudge.h"

class SmudgeGroupClass;
class RenderInfoClass;
class DX8IndexBufferClass;
template <class T> class ShareBufferClass;

class W3DSmudgeManager : public SmudgeManager
{
public:
	W3DSmudgeManager(void);
	virtual ~W3DSmudgeManager();

	virtual void init(void);
	virtual void reset(void);
	virtual void ReleaseResources(void);
	virtual void ReAcquireResources(void);

	void render(RenderInfoClass &rinfo);
	Bool testHardwareSupport(void);		///< test if video card supports the effect.

private:
	SmudgeGroupClass *m_smudgeGroup;				///< the point group that contains all of the particles
	ShareBufferClass<Vector3> *m_posBuffer;			///< array of particle positions
	ShareBufferClass<unsigned int> *m_RGBABuffer;	///< array of particle color and alpha
	ShareBufferClass<float> *m_sizeBuffer;			///< array of particle sizes
	DX8IndexBufferClass *m_indexBuffer;
	Int m_backBufferWidth;
	Int m_backBufferHeight;
	UnsignedInt m_smudgeColor;						///< colour of the smudge vertices; each smudge's opacity supplies the alpha
};

// Draws the frame's smudges, clears them and records how many were visible (the tail of Zero Hour's doParticles).
void renderSmudges(RenderInfoClass &rinfo);

typedef char W3DSmudgeManagerSize[(sizeof(W3DSmudgeManager) == 0x44) ? 1 : -1];

#endif
