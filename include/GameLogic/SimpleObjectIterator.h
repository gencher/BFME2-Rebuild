#pragma once

#include "Common/GameType.h"

// Zero Hour's iteration orders; the sort below takes one.
enum IterOrderType
{
    ITER_FASTEST,
    ITER_SORTED_NEAR_TO_FAR,
    ITER_SORTED_FAR_TO_NEAR,
    ITER_SORTED_CHEAP_TO_EXPENSIVE,
    ITER_SORTED_EXPENSIVE_TO_CHEAP
};

// A list of objects with a sort key (a distance, as the callers use it), walked in the chosen order.
// The retail names take the object handle as an Int; first and next return it the same way (zero ends the walk).
class SimpleObjectIterator
{
public:
    SimpleObjectIterator();
    virtual ~SimpleObjectIterator();
    virtual Int first();
    virtual Int next();

    void insert(Int object, Real key);
    void sort(IterOrderType order);

private:
    char m_unk0x04[0x38];
};

typedef char SimpleObjectIteratorSize[(sizeof(SimpleObjectIterator) == 0x3C) ? 1 : -1];
