// W3DHordeModelDrawModuleData.h: the INI data of W3DHordeModelDraw. The base W3DModelDrawModuleData ends at 0x188;
// the horde's own data is one LodOptions block per LOD level (LOW, MEDIUM, HIGH) after it.
#pragma once
#ifndef BFME2_W3D_HORDE_MODEL_DRAW_MODULE_DATA_H
#define BFME2_W3D_HORDE_MODEL_DRAW_MODULE_DATA_H

#include <stddef.h>
#include "Common/GameType.h"
#include "GameLogic/Module/W3DModelDrawModuleData.h"

class INI;
class MultiIniFieldParse;

class W3DHordeModelDrawModuleData : public W3DModelDrawModuleData
{
public:
	W3DHordeModelDrawModuleData();
	static void buildFieldParse(MultiIniFieldParse &parse);
	static ModuleData *friend_newModuleData(INI *ini);

	struct LodOptions
	{
		Bool m_allowMultipleModels;			// +0x00 AllowMultipleModels
		Int m_maxRandomTextures;			// +0x04 MaxRandomTextures
		Int m_maxRandomAnimations;			// +0x08 MaxRandomAnimations
		Real m_maxAnimFrameDelta;			// +0x0C MaxAnimFrameDelta
		Int m_randomStartFramePercent;		// +0x10 RandomStartFramePercent
	};

	LodOptions m_lodOptions[3];				// +0x188 filled by W3DModelDrawModuleData::parseLodOptions
};
typedef char W3DHordeModelDrawModuleData_lod_size[(sizeof(W3DHordeModelDrawModuleData::LodOptions) == 0x14) ? 1 : -1];
typedef char W3DHordeModelDrawModuleData_off_m_lodOptions[(offsetof(W3DHordeModelDrawModuleData, m_lodOptions) == 0x188) ? 1 : -1];

#endif
