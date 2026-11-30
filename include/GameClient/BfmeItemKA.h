// BfmeItemKA.h: the items that run once per call of bfmeGoKA (the ledger's own class name).
// Target facts (retail game.dat): bfmeGoKA 0x00260805 walks the pointer range
// [g_bfmeBegKA (0x009FEA44), g_bfmeEndKA (0x009FEA48)) and calls bfmeDoKA 0x00260787
// on each item, a direct call.
#pragma once
#ifndef BFME2_BFMEITEMKA_H
#define BFME2_BFMEITEMKA_H

class BfmeItemKA
{
public:
	void bfmeDoKA();												// 0x00260787
};

extern BfmeItemKA **g_bfmeBegKA;									// 0x009FEA44
extern BfmeItemKA **g_bfmeEndKA;									// 0x009FEA48

void bfmeGoKA();													// 0x00260805

#endif
