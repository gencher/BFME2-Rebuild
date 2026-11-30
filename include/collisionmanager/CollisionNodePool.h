// CollisionNodePool.h: the collision library's intrusive node list with a spare chain. Only the node
// release is declared; the layout in front of the spare chain is not recovered.
#pragma once
#ifndef BFME2_COLLISIONNODEPOOL_H
#define BFME2_COLLISIONNODEPOOL_H

#include "Common/GameType.h"

// A node sits on the active list through the address of the link that points at it, and on the spare
// chain through its next pointer.
struct CollisionNode
{
	UnsignedByte m_unk00[0x2C];		// +0x00 not yet recovered
	CollisionNode **m_prevLink;		// +0x2C the link that points at this node
	CollisionNode *m_next;			// +0x30
};

class CollisionNodePool
{
public:
	void releaseNode(CollisionNode *node);	// 0x00758AA0: takes the node off the active list and pushes it on the spare chain

private:
	UnsignedByte m_unk00[0xADEC];		// +0x0000 not yet recovered
	CollisionNode *m_spare;			// +0xADEC the spare chain
	UnsignedByte m_unkADF0[4];		// +0xADF0 not yet recovered
	CollisionNode *m_cursor;		// +0xADF4 the node the walk continues from
};

#endif
