// AptObjectivesMenu.h: the objectives screen's free functions (AptObjectivesMenu.cpp).
#pragma once
#ifndef BFME2_APTOBJECTIVESMENU_H
#define BFME2_APTOBJECTIVESMENU_H

// sets the objectives state's byte at +4 (the map spells it as a placeholder);
// InGameUI::reset calls it.
void rva004E4317();

// the objectives state, created on first use; InGameUI::init calls it.
void *Rva004E4312GetRoute();

#endif
