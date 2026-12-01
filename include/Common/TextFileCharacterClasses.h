// TextFileCharacterClasses.h: the INI text scanner's per-byte character classification.
#pragma once

extern int TextFileCharacterClasses[256];

int getCharacterClass(int character);
