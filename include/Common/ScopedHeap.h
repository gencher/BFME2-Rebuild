// ScopedHeap.h: selects the allocation heap of the current thread for the lifetime of the object. The
// constructor keeps the thread's heap id (the heap TLS slot) and selects the given one; the destructor
// restores the old id. Both are no-ops before the heaps are initialized.
#pragma once
#ifndef BFME2_SCOPEDHEAP_H
#define BFME2_SCOPEDHEAP_H

class ScopedHeap
{
public:
	ScopedHeap(unsigned int heapId);
	~ScopedHeap();

private:
	unsigned int m_previousHeapId;
};

#endif
