// Namespace that resolves the members of a structure-typed effect parameter.
#pragma once
#ifndef BFME2_FX_SHADER_PARAMETER_SOURCE_NAMESPACE_STRUCT_H
#define BFME2_FX_SHADER_PARAMETER_SOURCE_NAMESPACE_STRUCT_H

#include "WW3D2/FXShaderParameterSourceNamespace.h"

class FXShaderParameterSourceNamespace_Struct : public FXShaderParameterSourceNamespace
{
public:
	virtual void ResolveBindings(const char *name, const char *parameter, FXShaderParameterBinder *binder);
};

#endif
