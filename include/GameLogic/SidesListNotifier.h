// SidesListNotifier: the listener list SidesList keeps at +0x10 (SIZE 0x10).
// Target facts: dispatch 0x0032AE25 and dispatchIndexed 0x0032AE92 walk the listener vector (begin +0x00,
// end +0x04) while a LatchRestore<unsigned int> holds the walk index at +0x0C, so a listener that posts again
// re-enters the walk where it left off. Each listener is called through the posted member pointer with the
// posted owner (and the side index for the indexed form).
#pragma once
#ifndef BFME2_SIDESLISTNOTIFIER_H
#define BFME2_SIDESLISTNOTIFIER_H

#include "Common/GameType.h"
#include "Common/Vector.h"

class SidesList;

class SidesListListener
{
public:
	virtual void notify00(SidesList *owner) = 0;
	virtual void notify04(SidesList *owner) = 0;
	virtual void notify08(SidesList *owner, Int index) = 0;
};

class SidesListNotifier
{
public:
	struct Post
	{
		void (SidesListListener::*callback)(SidesList *owner);
		SidesList *owner;
	};
	struct PostIndexed
	{
		void (SidesListListener::*callback)(SidesList *owner, Int index);
		SidesList *owner;
		Int index;
	};

	void dispatch(const Post *post);
	void dispatchIndexed(const PostIndexed *post);
	void post(void (SidesListListener::*callback)(SidesList *owner, Int index), SidesList *owner, Int index);

private:
	_STL::vector<SidesListListener *> m_listeners;			// +0x00
	UnsignedInt m_walkIndex;								// +0x0C
};
typedef char SidesListNotifierSize[(sizeof(SidesListNotifier) == 0x10) ? 1 : -1];

#endif
