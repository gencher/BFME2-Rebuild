// AptComponent.h: the common base of the Apt screen components that draw themselves (the W3D color
// picker and 3D view panels).
//
// Target facts: the chain has two links. The root (vptr only, table of one slot: the deleting
// destructor) is shared with other Apt helpers. The component class adds one word at +4 that the
// constructor sets to -1 and a table of three slots: the deleting destructor and two pure functions,
// Init and Render. A derived panel installs its own table and carries an AptCallbackHost at +8.
#pragma once
#ifndef BFME2_APTCOMPONENT_H
#define BFME2_APTCOMPONENT_H

class AsciiString;

class AptComponentRoot
{
public:
	virtual ~AptComponentRoot() {}
};

class AptComponent : public AptComponentRoot
{
public:
	AptComponent() : m_id(-1) {}
	virtual ~AptComponent() {}
	virtual void Init(const AsciiString &name, const char *path) = 0;	// slot 1
	virtual void Render(int x, int y, int width, int height) = 0;		// slot 2

	int m_id;									// +0x04
};

#endif
