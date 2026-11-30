// InGameToggleStanceCommandButton.h: the helpers the stance command button shares with its stance menu.
#pragma once
#ifndef BFME2_INGAMETOGGLESTANCECOMMANDBUTTON_H
#define BFME2_INGAMETOGGLESTANCECOMMANDBUTTON_H

// One stance and the game message the button sends to select it.
struct StanceMessage
{
	int stance;
	int message;
};

// Two words kept together: the first is read through a pointer, the second passed by value.
struct IntPair
{
	int m_first;
	int m_second;
};

int GetAssociatedMessageType(int stance);
void makePair(IntPair *out, const int *first, int second);

#endif
