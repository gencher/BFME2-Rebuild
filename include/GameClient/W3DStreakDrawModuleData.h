// W3DStreakDrawModuleData.h: the INI data of the streak draw module. SIZE 0x34.
// Target facts (retail game.dat 1.06):
// - Derives from ModuleData only. The constructor sets Length and Width to their defaults, Additive to true, the
//   colour to white, NumSegments to 5 and empties the texture name and builds the weather texture vector; the
//   destructor destroys the vector, then releases the texture name.
// - buildFieldParse adds the seven-entry table (INI tokens below).
// - ModuleFactory allocates 0x34 bytes and runs the constructor.
#pragma once
#ifndef BFME2_W3DSTREAKDRAWMODULEDATA_H
#define BFME2_W3DSTREAKDRAWMODULEDATA_H

#include <stddef.h>
#include "Common/GameType.h"
#include "Common/AsciiString.h"
#include "Common/RGBColor.h"
#include "Common/Vector.h"
#include "GameLogic/Module/ModuleData.h"

class INI;
class MultiIniFieldParse;

class W3DStreakDrawModuleData : public ModuleData
{
public:
	W3DStreakDrawModuleData();
	virtual ~W3DStreakDrawModuleData();
	static void buildFieldParse(MultiIniFieldParse &parse);
	static ModuleData *friend_newModuleData(INI *ini);

	Real m_length;									// 0x08 Length
	Real m_width;									// 0x0C Width
	Bool m_additive;								// 0x10 Additive
	RGBColor m_color;								// 0x14 Color
	UnsignedInt m_numSegments;						// 0x20 NumSegments
	AsciiString m_texture;							// 0x24 Texture
	_STL::vector<Int> m_weatherTexture;				// 0x28 WeatherTexture (custom parser; the element type is only known to be four bytes wide)
};
// SIZE 0x34
typedef char W3DStreakDrawModuleData_size[(sizeof(W3DStreakDrawModuleData) == 0x34) ? 1 : -1];
typedef char W3DStreakDrawModuleData_off_m_color[(offsetof(W3DStreakDrawModuleData, m_color) == 0x14) ? 1 : -1];
typedef char W3DStreakDrawModuleData_off_m_weatherTexture[(offsetof(W3DStreakDrawModuleData, m_weatherTexture) == 0x28) ? 1 : -1];

#endif
