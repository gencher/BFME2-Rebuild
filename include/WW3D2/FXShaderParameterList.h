// FXShaderParameterList.h: the list an FXShader's parameters are appended to: an STLport vector of the 0x24-byte
// FXShaderParameter records with Append on top.
// Evidence (retail game.dat): Append 0x00082EB8 (61 bytes) walks begin (+0) to end (+4) in 0x24-byte steps comparing
// names, assigns the match through 0x00151336 or push_backs through 0x0007D9EC; TextureMapperClass::Convert_To_FXShader
// (0x00187690, 0x00187850, 0x00187AD0) and FXShaderAsset::Load (0x00151915) call it. FXShaderSetup keeps one at +0x0C:
// its constructors 0x001525FB and 0x00152DE9 build it through the out-of-line default constructor 0x001F81BF (the vector
// built over a default allocator), its destructor 0x00152411 destroys it with the vector destructor 0x0007C5D5, and
// both unwind funclets reach it through 0x0007C632, the 'jmp 0x0007C5D5' body of this class's own destructor.
// FXShaderSetup::Load_W3D 0x00152E4D builds a local list and hands it to InitializeShader as the vector.
#pragma once
#ifndef BFME2_FXSHADERPARAMETERLIST_H
#define BFME2_FXSHADERPARAMETERLIST_H

#include <vector>
#include "WW3D2/FXShaderParameter.h"

class FXShaderParameterList : public std::vector<FXShaderParameter>
{
public:
	void Append(const FXShaderParameter &parameter);		// 0x00082EB8
};

#endif
