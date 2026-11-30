// BfmeItemKA.h: the ledger's name for a registered subtitle window as bfmeGoKA sees it.
// Target facts (retail game.dat): bfmeGoKA 0x00260805 walks the pointer range
// [g_bfmeBegKA (0x009FEA44), g_bfmeEndKA (0x009FEA48)) and calls bfmeDoKA 0x00260787
// on each item, a direct call; bfmeDoKA reads the SubTitleWindow members (+0x4C..+0x68).
#pragma once
#ifndef BFME2_BFMEITEMKA_H
#define BFME2_BFMEITEMKA_H

#include "GameClient/SubTitleWindow.h"

class BfmeItemKA : public SubTitleWindow
{
public:
	void bfmeDoKA();												// 0x00260787
};

extern BfmeItemKA **g_bfmeBegKA;									// 0x009FEA44
extern BfmeItemKA **g_bfmeEndKA;									// 0x009FEA48

void bfmeGoKA();													// 0x00260805

#endif
