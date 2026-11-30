// Portions derived from Command & Conquer Generals and Command & Conquer Generals Zero Hour, (c) Electronic Arts Inc., GPL-3.0-or-later; see LICENSE and NOTICE.
// BfmeResetShaderRef.h: a one-pointer effect-shader handle with the device-reset pair of members (the ledger spells them
// BfmeResetShaderRef::Release_Device_Resources and Recreate_Device_Resources). Both reach the loaded effect through the
// asset factory's implementation and forward to the effect's OnLostDevice and OnResetDevice.
#pragma once
#ifndef BFME2_BFMERESETSHADERREF_H
#define BFME2_BFMERESETSHADERREF_H

#include "WW3D2/FXShaderAsset.h"

class BfmeResetShaderRef
{
public:
	BfmeResetShaderRef() : m_factory(0) {}
	void Release_Device_Resources();		// 0x00151553
	void Recreate_Device_Resources();		// 0x00151575

private:
	FXShaderAsset::Factory *m_factory;		// +0x0
};

typedef char BfmeResetShaderRefSize[(sizeof(BfmeResetShaderRef) == 4) ? 1 : -1];

#endif
