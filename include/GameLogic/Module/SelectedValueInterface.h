// SelectedValueInterface.h: the three-slot interface subobject at +0x0C of the sound selector client behaviors.
// Its table has three slots; only the last (the selected value getter) is declared, the two before it take argument
// types that are not recovered yet.
#pragma once
#ifndef BFME2_SELECTED_VALUE_INTERFACE_H
#define BFME2_SELECTED_VALUE_INTERFACE_H

#include "Common/GameType.h"

class SelectedValueInterface
{
public:
	virtual bool getSelectedValue(UnsignedInt *value) = 0;
};

#endif
