// OwnedPtr.h: a single-owner pointer cell. The constructor nulls it in place; the
// destructor and reset are out of line, one copy per pointee type, next to the owner's code.
#pragma once
#ifndef BFME2_OWNEDPTR_H
#define BFME2_OWNEDPTR_H

template <class T>
class OwnedPtr
{
public:
	OwnedPtr() : m_ptr(0) {}
	~OwnedPtr();
	void reset(T *ptr);
	void clear();
	T *get() const { return m_ptr; }

private:
	T *m_ptr;
};

#endif
