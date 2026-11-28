// The tree buffer of the height-map renderer. Only the members that other units call are declared here.
#pragma once

#include "Common/GameType.h"
#include "Common/AsciiString.h"
#include "Common/Coord3D.h"
#include "Common/Snapshot.h"

class Matrix3D;
class W3DTreeDrawModuleData;

class W3DTreeBuffer : public Snapshot
{
public:
	void addTree(UnsignedInt id, Coord3D location, Real scale, const Matrix3D *transform, Real angle,
		const W3DTreeDrawModuleData *moduleData, Int kind, const AsciiString &modelName, const AsciiString &textureName);
};
