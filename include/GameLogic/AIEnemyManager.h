// AIEnemyManager.h: the skirmish AI's list of enemy players and the one it has chosen to attack.
// Layout: the owning player at +0x00, a vector of (player index, priority) records at +0x04, a counter at +0x10 and the chosen
// player index at +0x14.
#pragma once
#ifndef BFME2_AIENEMYMANAGER_H
#define BFME2_AIENEMYMANAGER_H

#include <vector>
#include "Common/GameType.h"

class Player;
class Xfer;

class AIEnemyManager
{
public:
	void DoXfer(Xfer *xfer);

private:
	struct Enemy
	{
		Int m_playerIndex;
		Real m_priority;
	};

	Player *m_owner;				// +0x00
	std::vector<Enemy> m_enemies;	// +0x04
	UnsignedInt m_counter;			// +0x10
	Int m_chosen;					// +0x14
};
typedef char AIEnemyManager_size[(sizeof(AIEnemyManager) == 0x18) ? 1 : -1];

#endif
