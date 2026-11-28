// TexturesMaterialShaderBooking.h: the per-pass list of texture, material and
// shader combinations DX8FVFCategoryContainer::Generate_Texture_Categories has
// already made a texture category for (dx8renderer.cpp).
#pragma once
#ifndef BFME2_TEXTURESMATERIALSHADERBOOKING_H
#define BFME2_TEXTURESMATERIALSHADERBOOKING_H

#include "WW3D2/ShaderClass.h"
#include "WW3D2/TextureAsset.h"

class VertexMaterialClass;

const unsigned int MAX_ADDED_TYPE_COUNT = 64;
const unsigned int BOOKING_TEX_STAGES = 2;

struct Textures_Material_And_Shader_Booking_Struct
{
	TextureAsset added_textures[BOOKING_TEX_STAGES][MAX_ADDED_TYPE_COUNT];		// +0x000
	VertexMaterialClass *added_materials[MAX_ADDED_TYPE_COUNT];			// +0x200
	ShaderClass added_shaders[MAX_ADDED_TYPE_COUNT];				// +0x300
	unsigned int added_type_count;							// +0x400

	Textures_Material_And_Shader_Booking_Struct() : added_type_count(0) {}

	bool Add_Textures_Material_And_Shader(TextureAsset *texs, VertexMaterialClass *mat, ShaderClass shd);	// 0x00143AD0
};

#endif
