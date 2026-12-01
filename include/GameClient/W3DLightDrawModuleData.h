// W3DLightDrawModuleData.h: the INI data of the light draw module. SIZE 0x48.
// Target facts (retail game.dat 1.06):
// - Derives from ModuleData only. The constructor clears the three colours and the flicker and pulse numbers, sets
//   Radius to 20 and Intensity to 1 and empties the bone name; the destructor releases that string.
// - buildFieldParse adds the ten-entry table (INI tokens below).
// - ModuleFactory allocates 0x48 bytes and runs the constructor.
#pragma once
#ifndef BFME2_W3DLIGHTDRAWMODULEDATA_H
#define BFME2_W3DLIGHTDRAWMODULEDATA_H

#include <stddef.h>
#include "Common/GameType.h"
#include "Common/AsciiString.h"
#include "Common/RGBColor.h"
#include "GameLogic/Module/ModuleData.h"

class INI;
class MultiIniFieldParse;

class W3DLightDrawModuleData : public ModuleData
{
public:
	W3DLightDrawModuleData();
	virtual ~W3DLightDrawModuleData();
	static void buildFieldParse(MultiIniFieldParse &parse);

	RGBColor m_ambientColor;						// 0x08 Ambient
	RGBColor m_diffuseColor;						// 0x14 Diffuse
	RGBColor m_specularColor;						// 0x20 Specular
	Real m_radius;									// 0x2C Radius
	Real m_intensity;								// 0x30 Intensity
	Real m_flickerAmplitude;						// 0x34 FlickerAmplitude
	Real m_flickerFrequency;						// 0x38 FlickerFrequency
	Real m_pulseAmplitude;							// 0x3C PulseAmplitude
	Real m_pulseFrequency;							// 0x40 PulseFrequency
	AsciiString m_attachToBone;						// 0x44 AttachToBoneInAnotherModule
};
// SIZE 0x48
typedef char W3DLightDrawModuleData_size[(sizeof(W3DLightDrawModuleData) == 0x48) ? 1 : -1];
typedef char W3DLightDrawModuleData_off_m_radius[(offsetof(W3DLightDrawModuleData, m_radius) == 0x2C) ? 1 : -1];
typedef char W3DLightDrawModuleData_off_m_attachToBone[(offsetof(W3DLightDrawModuleData, m_attachToBone) == 0x44) ? 1 : -1];

#endif
