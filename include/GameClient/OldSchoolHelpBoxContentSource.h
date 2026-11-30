// OldSchoolHelpBoxContentSource.h: the control bar's help box content for one window, and the polymorphic base
// the control bar's content sources share (retail's table has the deleting destructor and five pure slots).
#pragma once
#ifndef BFME2_OLDSCHOOLHELPBOXCONTENTSOURCE_H
#define BFME2_OLDSCHOOLHELPBOXCONTENTSOURCE_H

class ControlBar;
class GameWindow;

class HelpBoxContentSource
{
public:
	virtual ~HelpBoxContentSource() {}
	virtual void vslot1() = 0;
	virtual int get() = 0;							// slot 2
	virtual void vslot3() = 0;
	virtual int equals(const HelpBoxContentSource *other) const = 0;	// slot 4
	virtual int kind() = 0;							// slot 5: the source's type id
};

class OldSchoolHelpBoxContentSource : public HelpBoxContentSource
{
public:
	virtual int get();
	virtual int equals(const HelpBoxContentSource *other) const;

	ControlBar *m_controlBar;						// +0x04
	GameWindow *m_window;							// +0x08
	int m_x0C;										// +0x0C
};

#endif
