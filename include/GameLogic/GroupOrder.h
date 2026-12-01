// GroupOrder.h: base of the orders an AI group hands to its members. SIZE 0x18.
// Target facts: GroupOrder::GroupOrder() (0x005488C5) stores table 0x00C6A520,
// constructs a vector at +0x4 and clears +0x10 and +0x14; the copy constructor
// (0x005488E9) copies the vector and gives +0x10 a fresh nonzero serial; the
// destructor (0x00548948) frees the vector's storage and restores the Snapshot
// table 0x00BBB554. The table has fourteen slots: 0 deleting destructor, 1
// loadPostProcess, 2 class name, 3 xfer, 4 and 5 per-member hooks, 6 a hook, 7
// slot07Set, 8 getDestination, 9 isNearDestination, 10 a handle query, 11
// slot11Command, 12 getClassKey, 13 clone. Slots 1, 7, 9 and 10 have shared
// do-nothing bodies in the base; the others are pure.
#pragma once
#ifndef BFME2_GROUPORDER_H
#define BFME2_GROUPORDER_H

#include <vector>
#include "Common/GameType.h"
#include "Common/Coord3D.h"

class Xfer;
class AIGroup;
enum NameKeyType;
enum ScienceType;

struct GroupOrderCommand
{
	UnsignedByte m_unk0x00[0x14];						// not written by any row yet
	Coord3D m_position;									// +0x14
};
// SIZE 0x20

class GroupOrder
{
public:
	GroupOrder();										// 0x005488C5
	GroupOrder(const GroupOrder &other);				// 0x005488E9
	GroupOrder(AIGroup *holder);						// 0x00548A25
	virtual ~GroupOrder();								// 0x00548948

	virtual void loadPostProcess() {}
	virtual const char *getClassName() = 0;
	virtual void xfer(Xfer *xfer);
	virtual void memberDispatch(ObjectID id) = 0;
	virtual Bool memberUpdate(ObjectID id) = 0;
	virtual void vslot06(Int) = 0;
	virtual void slot07Set(Int) {}
	virtual Coord3D *getDestination(Int) = 0;
	virtual Bool isNearDestination(const Coord3D *) { return false; }
	virtual void *vslot10() { return 0; }
	virtual Bool slot11Command(Int *outType, GroupOrderCommand *command) = 0;
	virtual NameKeyType getClassKey() = 0;
	virtual GroupOrder *clone() = 0;

	_STL::vector<ScienceType> m_list;					// +0x04
	UnsignedInt m_serial;								// +0x10
	Int m_unk0x14;										// +0x14
};
// SIZE 0x18

#endif
