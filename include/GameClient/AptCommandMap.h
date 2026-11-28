// AptCommandMap.h: the Apt command callbacks a movie's owner registers by name
// (AptCommandMapAdder::AddCommandMap), bound to a member function.
// - The callback object holds the AptRefTarget header, then the bound object and method;
//   its invoke calls the method on the object with the command's name.
// - DelegateDesc is the {object, method} pair, built in the caller's frame.
// - The handle AddCommandMap takes by value is built in its argument slot by an out-of-line
//   constructor taking the pair by reference: it allocates the callback, copies the pair and
//   takes a reference. Callers pass the pair through the inline by-value constructor around it.
// Names: the ledger spells the out-of-line constructor's class as a placeholder;
// AptCommandMapRef is a role name.
#pragma once
#ifndef BFME2_APTCOMMANDMAP_H
#define BFME2_APTCOMMANDMAP_H

#include "Apt/AptRef.h"

class AptCommandMap : public AptRefTarget
{
public:
	virtual void invoke(const char *name) = 0;
};

// The base of the classes whose member functions are bound as command callbacks.
class DelegateTarget
{
};

struct DelegateDesc
{
	typedef void (DelegateTarget::*Method)(const char *name);

	template <class T>
	DelegateDesc(T *object, void (T::*method)(const char *name))
		: m_object(object), m_method(static_cast<Method>(method))
	{
	}

	DelegateTarget *m_object;
	Method m_method;
};

class AptCommandMapRef
{
public:
	AptCommandMapRef(const DelegateDesc &desc);
	AptCommandMapRef(const AptCommandMapRef &other);
	~AptCommandMapRef();

private:
	AptCommandMap *m_ptr;
};

template <>
class AptRef<AptCommandMap> : public AptCommandMapRef
{
public:
	AptRef(DelegateDesc desc) : AptCommandMapRef(desc) {}
};

#endif
