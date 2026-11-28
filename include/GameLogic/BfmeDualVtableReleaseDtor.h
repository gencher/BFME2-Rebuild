// BfmeDualVtableReleaseDtor.h: the holder of a loaded module and an object to release (the particle editor loader that
// ScriptEngine::init builds, TheFXParticleEditor).
// Target facts: two tables. The base's (retail 0x007E3990) has the one virtual destructor slot and owns the module handle at
// +4. The derived class's (0x007E3994) adds a release target at +8; its destructor stores its own table, calls the target's
// slot 1 when the handle is set and then stores the base table (the empty base destructor, inlined). The constructor zeroes
// the handle in the base constructor and the target in the derived one.
#pragma once
#ifndef BFME2_BFMEDUALVTABLERELEASEDTOR_H
#define BFME2_BFMEDUALVTABLERELEASEDTOR_H

struct HINSTANCE__;

class BfmeReleaseTarget
{
public:
	virtual void bfmeSlot0() = 0;
	virtual void bfmeRelease() = 0;
};

class DllHandleBase
{
public:
	DllHandleBase() : m_module(0) {}
	virtual ~DllHandleBase() {}

protected:
	HINSTANCE__ *m_module;	// +0x04
};

class BfmeDualVtableReleaseDtor : public DllHandleBase
{
public:
	BfmeDualVtableReleaseDtor();
	virtual ~BfmeDualVtableReleaseDtor();

private:
	BfmeReleaseTarget *m_target;	// +0x08
};

#endif
