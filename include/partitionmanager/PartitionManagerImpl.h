// PartitionManagerImpl.h: the partition manager's implementation object and the intrusive link nodes around it.
// Target facts (retail game.dat 1.06): PartitionManagerImpl is 0x124 bytes (constructor 0x00627FB0) with its
// virtual destructor in slot 0 and twenty-one vectors of eight-byte elements at +0x18 (twelve bytes each; the
// destructor 0x00627DE0 runs cleanup 0x00627600 and then the vector destructors 0x00142D70 through the
// exception-aware array helper). The head of the chain of link nodes is at +0x114.
// A chain node is 0x30 bytes: its next pointer is at +0xC and the address of the pointer that points at it at +0x10
// (cleanup walks the chain and clears each such slot). Each depth's vector is a flattened quad tree whose first word per
// element is a counter pointer; _ClearNumObjBelow 0x00626AA0 zeroes a set element and recurses into its four
// children, 8 * count bytes apart.
// BfmeThingZU (0x00625800) carries two unlink chains, each a predecessor slot (+0x8, +0x18) and a successor
// (+0xC, +0x1C).
#pragma once
#ifndef BFME2_PARTITIONMANAGERIMPL_H
#define BFME2_PARTITIONMANAGERIMPL_H

#include <vector>

struct Rva009F56C0Element
{
	void *m_slot;				// +0x0 the counter the clear pass zeroes
	unsigned int m_unk04;			// +0x4
};

class Gen009F5040Node
{
public:
	unsigned char m_unk00[0xC];		// +0x00
	Gen009F5040Node *m_next;		// +0x0C
	Gen009F5040Node **m_prev;		// +0x10 the slot that holds the pointer to this node
	unsigned char m_unk14[0x1C];		// +0x14
};
typedef char Gen009F5040NodeSize[(sizeof(Gen009F5040Node) == 0x30) ? 1 : -1];

class BfmeChainRecord : public Gen009F5040Node
{
public:
	BfmeChainRecord(void *first, void *second, BfmeChainRecord **ownerLink);		// 0x006257C0
};

class BfmeThingEQR
{
public:
	virtual void vslot0() = 0;
	virtual void vslot1() = 0;
	virtual void vslot2() = 0;
	virtual void vslot3() = 0;
	virtual void vslot4() = 0;
	virtual void bfmeSlot5EQR(BfmeChainRecord *record) = 0;		// 5
	virtual BfmeChainRecord *bfmeSlot6EQR() = 0;				// 6
};

class BfmeThingZU
{
public:
	void bfmeUnhookZU();							// 0x00625800

	unsigned char m_unk00[8];					// +0x00
	BfmeThingZU **m_firstPrev;					// +0x08
	BfmeThingZU *m_firstNext;					// +0x0C
	unsigned char m_unk10[8];					// +0x10
	BfmeThingZU **m_secondPrev;					// +0x18
	BfmeThingZU *m_secondNext;					// +0x1C
};

class PartitionManagerImpl
{
public:
	virtual ~PartitionManagerImpl();					// 0x00627DE0
	void _ClearNumObjBelow(void **slot, unsigned int count);		// 0x00626AA0
	void cleanup();								// 0x00627600
	void bfmeAddEQR(BfmeThingEQR *thing);					// 0x00627810
	void linkNode(Gen009F5040Node *node);					// 0x006274B0

	unsigned char m_unk04[0x14];						// +0x04
	_STL::vector<Rva009F56C0Element> m_trees[21];				// +0x18
	BfmeChainRecord *m_head;						// +0x114
	unsigned char m_unk118[0xC];						// +0x118
};
typedef char PartitionManagerImplSize[(sizeof(PartitionManagerImpl) == 0x124) ? 1 : -1];

#endif
