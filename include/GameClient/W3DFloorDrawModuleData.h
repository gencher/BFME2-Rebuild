// W3DFloorDrawModuleData.h: the INI data of the floor draw module. SIZE 0x30.
// Target facts (retail game.dat 1.06):
// - Derives from W3DPropDrawModuleData (0x10 bytes) and adds the floor options and two vectors. The constructor
//   calls the prop data's constructor, builds the vector at +0x10, clears the three flag bytes and the fade rate and
//   builds the vector at +0x24; the destructor frees both vectors.
// - buildFieldParse chains W3DPropDrawModuleData::buildFieldParse and adds its own six-entry table (INI tokens below).
// - ModuleFactory allocates 0x30 bytes and runs the constructor.
#pragma once
#ifndef BFME2_W3DFLOORDRAWMODULEDATA_H
#define BFME2_W3DFLOORDRAWMODULEDATA_H

#include <stddef.h>
#include "Common/GameType.h"
#include "Common/Vector.h"
#include "GameClient/W3DPropDrawModuleData.h"

class INI;
class MultiIniFieldParse;

class W3DFloorDrawModuleData : public W3DPropDrawModuleData
{
public:
	W3DFloorDrawModuleData();
	virtual ~W3DFloorDrawModuleData();
	static void buildFieldParse(MultiIniFieldParse &parse);
	static ModuleData *friend_newModuleData(INI *ini);

	_STL::vector<Int> m_weatherTexture;				// 0x10 WeatherTexture (custom parser; the element type is only known to be four bytes wide)
	Bool m_staticModelLODMode;						// 0x1C StaticModelLODMode
	Bool m_forceToBack;								// 0x1D ForceToBack
	Bool m_startHidden;								// 0x1E StartHidden
	Real m_floorFadeRateOnObjectDeath;				// 0x20 FloorFadeRateOnObjectDeath
	_STL::vector<Int> m_hideIfModelConditions;		// 0x24 HideIfModelConditions (custom parser)
};
// SIZE 0x30
typedef char W3DFloorDrawModuleData_size[(sizeof(W3DFloorDrawModuleData) == 0x30) ? 1 : -1];
typedef char W3DFloorDrawModuleData_off_m_weatherTexture[(offsetof(W3DFloorDrawModuleData, m_weatherTexture) == 0x10) ? 1 : -1];
typedef char W3DFloorDrawModuleData_off_m_floorFadeRate[(offsetof(W3DFloorDrawModuleData, m_floorFadeRateOnObjectDeath) == 0x20) ? 1 : -1];
typedef char W3DFloorDrawModuleData_off_m_hideIfModelConditions[(offsetof(W3DFloorDrawModuleData, m_hideIfModelConditions) == 0x24) ? 1 : -1];

#endif
