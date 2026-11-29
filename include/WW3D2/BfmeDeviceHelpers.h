// Free functions and a shader preset that BFME 2's renderers use next to DXWrapper. They live in their own header
// because every added identifier in dxwrapper.h or ShaderClass.h changes code generation in their many includers.
#pragma once

#include "WW3D2/ShaderClass.h"
#include "WW3D2/TextureAsset.h"

class SurfaceClass;

// Zero Hour's DX8Wrapper::_Get_DX8_Back_Buffer; BFME 2 returns the surface by value.
SurfaceClass Get_DX8_Back_Buffer(int num);

void bfmeSetProjectionDepthBias(float bias);						// 0x0011F1C0
void BFME2Set_Texture(unsigned int stage, const TextureAsset &texture);	// 0x0011F4B0

extern ShaderClass AlphaShaderPreset;								// 0x009B6234, ShaderClass's alpha preset
