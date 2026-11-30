// LivingWorldVisual.h: the visual of one object on the living world map: its render object, its shadow
// and the render object used to pick it.
//
// Target facts: a polymorphic object (table pointer at +0), a word at +4, the primary render object at
// +8, the shadow at +0xC, the shadow type at +0x10 and the pickbox render object at +0x14. Only the
// destructor is declared of the table so far.
#pragma once
#ifndef BFME2_LIVINGWORLDVISUAL_H
#define BFME2_LIVINGWORLDVISUAL_H

#include "Common/AsciiString.h"
#include "WW3D2/RenderObjClass.h"
#include "WW3D2/Shadow.h"

class LivingWorldVisual
{
public:
	virtual ~LivingWorldVisual();

	void createShadow();
	RenderObjClass *createPickboxObject(const AsciiString *name);

protected:
	int m_unk0x04;
	RenderObjClass *m_primaryRObj;		// +0x08
	Shadow *m_shadow;					// +0x0C
	int m_shadowType;					// +0x10
	RenderObjClass *m_pickboxRObj;		// +0x14
};

#endif
