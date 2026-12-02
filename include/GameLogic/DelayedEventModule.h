// DelayedEventModule.h: the base of the timed campaign events LivingWorldLogic queues (audio, camera, spline
// camera, world text and region flash events; the save labels their kind "DelayedEventType"). A Snapshot;
// LivingWorldLogic destroys them through the virtual destructor in slot 0.
//
// The default constructors, the destructors of the base and the camera event and every GetSnapshotName are
// inline: LivingWorldLogic.cpp creates the events when a save is loaded (xferDelayedEvents), so its object holds
// their tables and those inline copies. update, xfer and the other destructors are out of line.
#pragma once
#ifndef BFME2_DELAYEDEVENTMODULE_H
#define BFME2_DELAYEDEVENTMODULE_H

#include "Common/AsciiString.h"
#include "Common/Coord3D.h"
#include "Common/GameType.h"
#include "Common/OpaqueRefElement4.h"
#include "Common/Snapshot.h"

class LivingWorldLogic;

class DelayedEventModule : public Snapshot
{
	friend class LivingWorldLogic;		// xferDelayedEvents transfers each event directly (slot 3)
public:
	DelayedEventModule() {}
	virtual ~DelayedEventModule() {}
	virtual Bool update() = 0;		// slot 4: runs the event; true once it is done
	virtual Bool isFinished(Bool expired) { return false; }	// slot 5: the base answers false
	virtual Int getType() const = 0;	// slot 6: the DelayedEventType bit of the event

	UnsignedInt m_framesLeft;		// +0x04, the delay in frames (at least one)
	Bool m_sequential;			// +0x08, waits in LivingWorldLogic's queue until the running events finish

protected:
	virtual void loadPostProcess() {}
	virtual void xfer(Xfer *xfer);		// the delay and the sequential flag
};

// Type 1: plays a sound once its delay has run out.
class DelayedAudioEventModule : public DelayedEventModule
{
	friend class LivingWorldLogic;
public:
	DelayedAudioEventModule() {}
	virtual ~DelayedAudioEventModule();
	virtual Bool update();
	virtual Int getType() const { return 1; }

protected:
	virtual const char *GetSnapshotName() const { return "DelayedAudioEventModule"; }
	virtual void xfer(Xfer *xfer);

	OpaqueRefElement4 m_sound;		// +0x0C
};

// Type 2: shows a text in the world.
class DelayedWorldTextEventModule : public DelayedEventModule
{
	friend class LivingWorldLogic;
public:
	DelayedWorldTextEventModule() {}
	virtual ~DelayedWorldTextEventModule();
	virtual Bool update();
	virtual Int getType() const { return 2; }

protected:
	virtual const char *GetSnapshotName() const { return "DelayedWorldTextEventModule"; }
	virtual void xfer(Xfer *xfer);

	AsciiString m_text;			// +0x0C
};

// Type 4: moves the War of the Ring camera to a position.
class DelayedCameraEventModule : public DelayedEventModule
{
	friend class LivingWorldLogic;
public:
	DelayedCameraEventModule() {}
	virtual Bool update();
	virtual Int getType() const { return 4; }

protected:
	virtual const char *GetSnapshotName() const { return "DelayedCameraEventModule"; }
	virtual void xfer(Xfer *xfer);

	Coord3D m_position;			// +0x0C
	Real m_unk0x18;				// +0x18
	UnsignedInt m_unk0x1C;			// +0x1C, a duration in frames
};

// Type 8: flies the camera along a spline. Its constructor builds a map and is called rather than expanded.
class DelayedSplineCameraEventModule : public DelayedEventModule
{
	friend class LivingWorldLogic;
public:
	DelayedSplineCameraEventModule();
	virtual ~DelayedSplineCameraEventModule();
	virtual Bool update();
	virtual Bool isFinished(Bool expired);
	virtual Int getType() const { return 8; }

protected:
	virtual const char *GetSnapshotName() const { return "DelayedSplineCameraEventModule"; }
	virtual void xfer(Xfer *xfer);

	UnsignedByte m_unk0x0C[0x1C - 0x0C];	// +0x0C a map of the spline's points, then one more value
};

#endif
