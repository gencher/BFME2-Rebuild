#pragma once

#include <deque>
#include "Common/GameType.h"
#include "Common/ThingTemplate.h"
#include "GameLogic/Object.h"

// Zero Hour's iteration orders; the sort below takes one.
enum IterOrderType
{
    ITER_FASTEST,
    ITER_SORTED_NEAR_TO_FAR,
    ITER_SORTED_FAR_TO_NEAR,
    ITER_SORTED_CHEAP_TO_EXPENSIVE,
    ITER_SORTED_EXPENSIVE_TO_CHEAP
};

// One entry of the iterator: an object and its sort key (a distance, as the callers use it).
struct ObjectKey
{
    Object *obj;
    Real numeric;
};

// The four orders the sort offers: by key, nearest first or farthest first, and by the object's build cost.
struct ObjectKeyNearToFar { bool operator()(const ObjectKey &a, const ObjectKey &b) const { return a.numeric < b.numeric; } };
struct ObjectKeyFarToNear { bool operator()(const ObjectKey &a, const ObjectKey &b) const { return a.numeric > b.numeric; } };
struct ObjectKeyCheapToExpensive
{
    bool operator()(const ObjectKey &a, const ObjectKey &b) const
    {
        return a.obj->getTemplate()->m_buildCost < b.obj->getTemplate()->m_buildCost;
    }
};
struct ObjectKeyExpensiveToCheap
{
    bool operator()(const ObjectKey &a, const ObjectKey &b) const
    {
        return b.obj->getTemplate()->m_buildCost < a.obj->getTemplate()->m_buildCost;
    }
};

class ObjectIteratorBase
{
public:
    virtual ~ObjectIteratorBase() { }
    virtual Int first() = 0;
    virtual Int next() = 0;
};

// A list of objects with a sort key, walked in the chosen order.
// The retail names take the object handle as an Int; first and next return it the same way (zero ends the walk).
class SimpleObjectIterator : public ObjectIteratorBase
{
public:
    SimpleObjectIterator();
    virtual ~SimpleObjectIterator();
    virtual Int first();
    virtual Int next();

    void insert(Int object, Real key);
    void sort(IterOrderType order);

private:
    typedef _STL::deque<ObjectKey> KeyList;

    KeyList::iterator m_cursor;     // 0x04
    KeyList m_keys;                 // 0x14
};

typedef char SimpleObjectIteratorSize[(sizeof(SimpleObjectIterator) == 0x3C) ? 1 : -1];
