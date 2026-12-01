// ListenerList.h: a vector of listener pointers that posts a member-function call to every listener.
//
// Layout (SIZE 0x10): the vector at +0x00 and, at +0x0C, the index of the listener being called, -1 while no
// post runs. Retail keeps one folded copy of the constructor, of add and of remove for every instantiation.
// remove moves the running index back when an earlier entry goes and swaps the vector with an empty one once it
// is empty. A post builds the call on its frame (the member pointer, then the arguments) and hands it to the
// walk, which holds the running index in a LatchRestore so a listener that removes itself or posts again keeps
// the walk consistent. The four-argument walk calls its call object out of line.
// LivingWorldLogic derives from seven of these, one per listener interface.
#pragma once
#ifndef BFME2_LISTENERLIST_H
#define BFME2_LISTENERLIST_H

#include <algorithm>
#include "Common/GameType.h"
#include "Common/LatchRestore.h"
#include "Common/Vector.h"

template <class T>
class ListenerList
{
public:
	ListenerList();
	void add(T *listener);		// out of line: retail calls one folded copy, never an expansion
	void remove(T *listener);

	template <class A>
	struct Call1
	{
		void (T::*method)(A);
		A a;
		void operator()(T *listener) const { (listener->*method)(a); }
	};
	template <class A, class B>
	struct Call2
	{
		void (T::*method)(A, B);
		A a;
		B b;
		void operator()(T *listener) const { (listener->*method)(a, b); }
	};
	template <class A, class B, class C>
	struct Call3
	{
		void (T::*method)(A, B, C);
		A a;
		B b;
		C c;
		void operator()(T *listener) const { (listener->*method)(a, b, c); }
	};
	template <class A, class B, class C, class D>
	struct Call4
	{
		void (T::*method)(A, B, C, D);
		A a;
		B b;
		C c;
		D d;
		void operator()(T *listener) const { (listener->*method)(a, b, c, d); }
	};

	template <class A>
	void post(void (T::*method)(A), A a);
	template <class A, class B>
	void post(void (T::*method)(A, B), A a, B b);
	template <class A, class B, class C>
	void post(void (T::*method)(A, B, C), A a, B b, C c);
	template <class A, class B, class C, class D>
	void post(void (T::*method)(A, B, C, D), A a, B b, C c, D d);

	template <class F>
	void walk(const F &call);

private:
	_STL::vector<T *> m_listeners;		// +0x00
	UnsignedInt m_walkIndex;			// +0x0C
};

template <class T>
ListenerList<T>::ListenerList() : m_walkIndex((UnsignedInt)-1)
{
}

template <class T>
void ListenerList<T>::remove(T *listener)
{
	typename _STL::vector<T *>::iterator begin = m_listeners.begin();
	typename _STL::vector<T *>::iterator end = m_listeners.end();
	typename _STL::vector<T *>::iterator it = _STL::find(begin, end, listener);
	if (it == end)
		return;
	if (m_walkIndex != (UnsignedInt)-1 && (UnsignedInt)(it - begin) < m_walkIndex)
		--m_walkIndex;
	m_listeners.erase(it);
	if (m_listeners.empty())
	{
		_STL::vector<T *> empty;
		empty.swap(m_listeners);
	}
}

template <class T>
template <class F>
void ListenerList<T>::walk(const F &call)
{
	UnsignedInt i = 0;
	LatchRestore<UnsignedInt> latch(m_walkIndex, i);
	while (i < m_listeners.size())
	{
		m_walkIndex++;
		call(m_listeners[i]);
		i = m_walkIndex;
	}
}

template <class T>
template <class A>
void ListenerList<T>::post(void (T::*method)(A), A a)
{
	Call1<A> call;
	call.method = method;
	call.a = a;
	walk(call);
}

template <class T>
template <class A, class B>
void ListenerList<T>::post(void (T::*method)(A, B), A a, B b)
{
	Call2<A, B> call;
	call.method = method;
	call.a = a;
	call.b = b;
	walk(call);
}

template <class T>
template <class A, class B, class C>
void ListenerList<T>::post(void (T::*method)(A, B, C), A a, B b, C c)
{
	Call3<A, B, C> call;
	call.method = method;
	call.a = a;
	call.b = b;
	call.c = c;
	walk(call);
}

template <class T>
template <class A, class B, class C, class D>
void ListenerList<T>::post(void (T::*method)(A, B, C, D), A a, B b, C c, D d)
{
	Call4<A, B, C, D> call;
	call.method = method;
	call.a = a;
	call.b = b;
	call.c = c;
	call.d = d;
	walk(call);
}

#endif
