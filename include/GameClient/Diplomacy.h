// Diplomacy.h: the diplomacy (briefing history) screen's free functions.
// Zero Hour's UpdateDiplomacyBriefingText(AsciiString, Bool): InGameUI::reset passes
// AsciiString::TheEmptyString and true where Zero Hour does; militarySubtitle
// passes its text and false to the UnicodeString form. The map spells both as placeholders.
#pragma once
#ifndef BFME2_DIPLOMACY_H
#define BFME2_DIPLOMACY_H

#include "Common/GameType.h"

class AsciiString;
class UnicodeString;

void UpdateDiplomacyBriefingText(const AsciiString &newText, Bool clear);
void UpdateDiplomacyBriefingText(const UnicodeString &newText, Bool clear);

#endif
