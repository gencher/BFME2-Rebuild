// MoveToFormationGroupOrder.h: the order that sends a group to a destination in formation. SIZE 0x48.
// Target facts: the constructors (0x00547F88, 0x00547FF2, 0x0054804C) call a
// GroupOrder constructor, store table 0x00C6A4CC, keep a value at +0x18, the
// destination at +0x1C, an angle at +0x28 and a flag at +0x2C, construct the
// member map at +0x30 and clear +0x44; clone (0x005480B1) allocates 0x48 and runs
// the copy constructor, which sets the +0x2C flag.
#pragma once
#ifndef BFME2_MOVETOFORMATIONGROUPORDER_H
#define BFME2_MOVETOFORMATIONGROUPORDER_H

#include <hash_map>
#include "GameLogic/GroupOrder.h"
#include "Common/STLTypedefs.h"

class AIGroup;

class MoveToFormationGroupOrder : public GroupOrder
{
public:
	MoveToFormationGroupOrder();										// 0x00547FF2
	MoveToFormationGroupOrder(AIGroup *holder, Int value, const Coord3D &destination, Real angle, Bool flag);	// 0x00547F88
	MoveToFormationGroupOrder(const MoveToFormationGroupOrder &other);	// 0x0054804C
	virtual ~MoveToFormationGroupOrder();								// 0x00547B8A

	virtual const char *getClassName();
	virtual void xfer(Xfer *xfer);
	virtual void memberDispatch(ObjectID id);
	virtual Bool memberUpdate(ObjectID id);
	virtual void vslot06(Int) {}
	virtual void slot07Set(Int);										// 0x00547B10
	virtual Coord3D *getDestination(Int);								// 0x00547AAE
	virtual Bool isNearDestination(const Coord3D *pos);					// 0x00547AD4
	virtual Bool slot11Command(Int *outType, GroupOrderCommand *command);	// 0x00547AB4
	virtual NameKeyType getClassKey();
	virtual GroupOrder *clone();										// 0x005480B1

	Int m_value18;														// +0x18
	Coord3D m_destination;												// +0x1C
	Real m_angle;														// +0x28
	Bool m_flag2C;
	_STL::hash_map<ObjectID, Coord3D, rts::hash<ObjectID>, _STL::equal_to<ObjectID> > m_members;	// +0x30
	Bool m_flag44;
};
// SIZE 0x48

#endif
