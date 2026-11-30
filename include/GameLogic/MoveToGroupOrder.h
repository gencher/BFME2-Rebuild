// MoveToGroupOrder.h: the order that sends a group to one destination. SIZE 0x40.
// Target facts: the constructors (0x005479C3, 0x00547A18, 0x00547963) call a
// GroupOrder constructor, store table 0x00C6A478, fill the destination at +0x18
// and the two flags at +0x24 and +0x25, construct the member map at +0x28 and
// clear +0x3C; clone (0x00547A77) allocates 0x40 and runs the copy constructor,
// which sets the issued flag and takes only the second flag from its source.
#pragma once
#ifndef BFME2_MOVETOGROUPORDER_H
#define BFME2_MOVETOGROUPORDER_H

#include <hash_map>
#include "GameLogic/GroupOrder.h"
#include "Common/STLTypedefs.h"

class MoveToGroupOrder : public GroupOrder
{
public:
	MoveToGroupOrder();									// 0x005479C3
	MoveToGroupOrder(const MoveToGroupOrder &other);	// 0x00547A18
	virtual ~MoveToGroupOrder();						// 0x0054747E

	virtual const char *getClassName();
	virtual void xfer(Xfer *xfer);
	virtual void memberDispatch(ObjectID id);
	virtual Bool memberUpdate(ObjectID id);
	virtual void vslot06(Int) {}
	virtual void slot07Set(Int);						// 0x005471DF
	virtual Coord3D *getDestination(Int);				// 0x0054719D
	virtual Bool isNearDestination(const Coord3D *pos);	// 0x005471A3
	virtual Bool slot11Command(Int *outType, GroupOrderCommand *command);	// 0x005471E6
	virtual NameKeyType getClassKey();
	virtual GroupOrder *clone();						// 0x00547A77

	Coord3D m_destination;								// +0x18
	Bool m_flag24;
	Bool m_flag25;
	_STL::hash_map<ObjectID, Coord3D, rts::hash<ObjectID>, _STL::equal_to<ObjectID> > m_members;	// +0x28
	Int m_value3C;
};
// SIZE 0x40

#endif
