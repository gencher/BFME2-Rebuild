// AIBuilder.h: the per-player build manager every SkirmishAI starts with, SIZE 0x15C, a plain class with no virtual
// table. The object aggregates the AI builders whose rows sit in the same unit: AIBaseBuilder at +0x04, AIUnitBuilder at
// +0x38, AITeamBuilder at +0x90 (two of the placeholder-named members forward to it), a list head at +0x13C and
// AIDozerManager at +0x140 (the dozer-completion member and registerProducedObject call it). Those members are not typed
// yet, so the bytes are one gap.
#pragma once
#ifndef BFME2_AIBUILDER_H
#define BFME2_AIBUILDER_H

#include <stddef.h>
#include <list>
#include "Common/GameType.h"
#include "Common/AsciiString.h"

class AIBuildable;
class AIBuilderOrder;
class Object;
class Player;
class TeamPrototype;
class Xfer;

// One build order of the AIBuilder (the node data of the list at +0x13C). Only the fields onUnitCreated reads are recovered.
class AIBuilderOrder
{
public:
	virtual void vslot00();
	virtual void vslot01();
	virtual void vslot02();
	virtual void vslot03();
	virtual void vslot04();
	virtual void vslot05();
	virtual void vslot06();
	virtual void vslot07(Int state);						// slot 7: onUnitCreated hands it 2 when the new unit answers the order

	unsigned char m_unk0x04[4];						// +0x04
	ObjectID m_objectID;							// +0x08: the factory the order was given to
	AsciiString m_name;							// +0x0C: the template name of the unit ordered
	Int m_state;								// +0x10: 1 while the order waits for its unit
};

class AIBuilder
{
public:
	AIBuilder(Player *player);
	~AIBuilder();

	void update();
	void onUnitCreated(Object *factory, Object *unit, Bool isHorde);
	void registerProducedObject(Object *object);	// files a newly owned object under the builders that track its kind
	void registerBuildable(AIBuildable *buildable);
	void unRegisterProducedObject(Object *object);
	void rva004EC072(TeamPrototype *team);	// forwards to the team builder at +0x90
	void rva004EC07D(TeamPrototype *team);	// forwards to the team builder at +0x90
	void rva004EC2D4(ObjectID objectID);	// dozer completion

	unsigned char m_unk0x00[0x13C];
	_STL::list<AIBuilderOrder *> m_orders;			// +0x13C: the orders the builder has handed out and not yet seen finished
	unsigned char m_unk0x140[0x15C - 0x140];
};
typedef char AIBuilderSize[(sizeof(AIBuilder) == 0x15C) ? 1 : -1];

#endif
