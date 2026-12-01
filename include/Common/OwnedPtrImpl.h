// OwnedPtrImpl.h: the out-of-line members of OwnedPtr (Common/OwnedPtr.h). A unit that owns
// an OwnedPtr includes this once the pointee's class is complete, so that delete runs its destructor.
//
// Target facts (InGameUI.cpp's copies): the destructor and clear are one 26-byte body (take the
// pointer, null the cell, delete the old object): one for PlaceTerrainResourceClaimantFeedback,
// which InGameUI's destructor, its unwind funclets and placeBuildAvailable call, and one for
// InGameNotificationBoxMovieClip; StrategicHUD.cpp has one of the same shape. reset
// stores the new pointer only when it differs and then deletes the old object.
#pragma once
#ifndef BFME2_OWNEDPTRIMPL_H
#define BFME2_OWNEDPTRIMPL_H

#include "Common/OwnedPtr.h"

template <class T>
OwnedPtr<T>::~OwnedPtr()
{
	T *ptr = m_ptr;
	m_ptr = 0;
	delete ptr;
}

template <class T>
void OwnedPtr<T>::reset(T *ptr)
{
	if (ptr != m_ptr)
	{
		T *old = m_ptr;
		m_ptr = ptr;
		delete old;
	}
}

template <class T>
void OwnedPtr<T>::clear()
{
	T *ptr = m_ptr;
	m_ptr = 0;
	delete ptr;
}

#endif
