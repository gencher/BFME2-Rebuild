// BaseTemplateLibrary.h: the skirmish AI base templates (TheBaseTemplateLibrary).
#pragma once
#ifndef BFME2_BASETEMPLATELIBRARY_H
#define BFME2_BASETEMPLATELIBRARY_H

#include "Common/GameType.h"
#include "Common/SubsystemInterface.h"


class BaseTemplateLibrary : public SubsystemInterface
{
public:
	BaseTemplateLibrary();
	virtual ~BaseTemplateLibrary();

	virtual void init();
	virtual void reset();
	virtual void update();

private:
	UnsignedByte m_unk0x0C[0x34 - 0x0C];	// not recovered yet
};

extern BaseTemplateLibrary *TheBaseTemplateLibrary;

#endif
