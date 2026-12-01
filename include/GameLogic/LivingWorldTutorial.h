// LivingWorldTutorial.h: the scripted tutorial of the living-world campaign map.
//
// Target facts: a PhaseSession holds the session task it runs at +0x14 and a flag at +0x18 that records
// that the task has been created (createTaskAfterAudio 0x003F8DAB creates the task if there is one and
// sets the flag). SessionTask::create is 0x003F88BC.
#pragma once
#ifndef BFME2_LIVINGWORLDTUTORIAL_H
#define BFME2_LIVINGWORLDTUTORIAL_H

#include "Common/GameType.h"

class LivingWorldTutorial
{
public:
	class SessionTask
	{
	public:
		void create();													// 0x003F88BC
	};

	class PhaseSession
	{
	public:
		void createTaskAfterAudio();									// 0x003F8DAB

	protected:
		UnsignedByte m_unk0x00[0x14];
		SessionTask *m_task;											// +0x14
		Bool m_taskCreated;												// +0x18
	};
};

#endif
