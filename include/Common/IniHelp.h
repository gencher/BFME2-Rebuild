// IniHelp.h: inihelp.cpp's loader.
#pragma once
#ifndef BFME2_INIHELP_H
#define BFME2_INIHELP_H

class INI;

// loads every INI file the subsystem legend lists for the block and parses each
// with parse (Anim2D's and InGameUI's init call it).
bool IniLoad(const char *block, void (*parse)(INI *));

// the PrerequisiteSciences field parser (Science.ini)
void iniParseScienceVectorVector(INI *ini, void *instance, void *store, const void *userData);	// 0x0033A310

#endif
