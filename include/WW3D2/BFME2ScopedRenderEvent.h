// BFME2ScopedRenderEvent.h: a named profiling marker around one part of a frame (W3DDisplay's frame names its
// shadow, reflection, view and interface passes, all in the "Frame" category). The constructor (a COMDAT,
// 0x00117CF0) copies the name into the first 0x100 bytes and the category into the next 0x40, then opens the
// event; the destructor (0x00117DA0) closes it.
#pragma once
#ifndef BFME2_BFME2SCOPEDRENDEREVENT_H
#define BFME2_BFME2SCOPEDRENDEREVENT_H

class BFME2ScopedRenderEvent
{
public:
	BFME2ScopedRenderEvent(const char *name, const char *category, unsigned int flags);
	~BFME2ScopedRenderEvent();

private:
	char m_name[0x100];			// +0x000
	char m_category[0x40];		// +0x100
};

typedef char BFME2ScopedRenderEventSize[(sizeof(BFME2ScopedRenderEvent) == 0x140) ? 1 : -1];

#endif
