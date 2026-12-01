// OwnedPtr.h: a single-owner pointer cell. The constructors store in place; the
// destructor, clear and reset are out of line, one copy per pointee type, next to the owner's code
// (their bodies are in Common/OwnedPtrImpl.h, which a unit includes once its pointee types are complete).
#pragma once
#ifndef BFME2_OWNEDPTR_H
#define BFME2_OWNEDPTR_H

template <class T>
class OwnedPtr
{
public:
	OwnedPtr() : m_ptr(0) {}
	explicit OwnedPtr(T *ptr) : m_ptr(ptr) {}
	~OwnedPtr();
	void reset(T *ptr);
	void clear();
	T *get() const { return m_ptr; }

private:
	T *m_ptr;
};

#endif
