// MeshInstancingManager.h: the instanced mesh manager (TheMeshInstancingManager).
#pragma once
#ifndef BFME2_MESHINSTANCINGMANAGER_H
#define BFME2_MESHINSTANCINGMANAGER_H

#include "Common/GameType.h"
#include "Common/SubsystemInterface.h"


class MeshInstancingManager : public SubsystemInterface
{
public:
	MeshInstancingManager();
	virtual ~MeshInstancingManager();

	virtual void init();
	virtual void reset();
	virtual void update();

private:
	UnsignedByte m_unk0x0C[0x24 - 0x0C];	// not recovered yet
};

extern MeshInstancingManager *TheMeshInstancingManager;

#endif
