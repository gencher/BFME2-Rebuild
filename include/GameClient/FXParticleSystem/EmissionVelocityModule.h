// FXParticleSystem/EmissionVelocityModule.h: the particle emitter's velocity modules. The module picks the
// initial velocity of each particle from the emission volume's position; Zero Hour's
// ParticleSystem EmissionVelocity (Ortho, Spherical, Hemispherical, Cylindrical, Outward) is the same family.
//
// Retail facts (game.dat 1.06): the module base has a destructor, a stub slot, one pure slot, the Xfer
// transfer and the velocity query; the Cylindrical and Outward modules keep two random variables at +0x1C and
// +0x28 behind 0x18 bytes of base state that are not recovered. The velocity query returns a vector through a
// hidden return slot, and the volume answers it through its first virtual slot.
#pragma once
#ifndef BFME2_EMISSIONVELOCITYMODULE_H
#define BFME2_EMISSIONVELOCITYMODULE_H

#include "Common/RandomValue.h"

class Xfer;

namespace FXParticleSystem {

struct Coord3D
{
	float x;
	float y;
	float z;
};

class EmissionVolumeModuleInterface
{
public:
	virtual Coord3D getVelocity(const Coord3D *position, float speed, float otherSpeed) = 0;	// slot 0
};

class EmissionVelocityModule
{
public:
	virtual ~EmissionVelocityModule();
	virtual void vslot1();
	virtual void vslot2() = 0;
protected:
	virtual void xfer(Xfer *xfer) = 0;
public:
	virtual Coord3D getVelocity(const Coord3D *position, EmissionVolumeModuleInterface *volume) = 0;

protected:
	unsigned char m_baseState[0x18];						// +0x04
};

class CylindricalEmissionVelocityModule : public EmissionVelocityModule
{
protected:
	virtual void xfer(Xfer *xfer);

public:
	GameClientRandomVariable m_radial;						// +0x1C
	GameClientRandomVariable m_normal;						// +0x28
};

class OutwardEmissionVelocityModule : public EmissionVelocityModule
{
public:
	virtual Coord3D getVelocity(const Coord3D *position, EmissionVolumeModuleInterface *volume);

	GameClientRandomVariable m_speed;						// +0x1C
	GameClientRandomVariable m_otherSpeed;					// +0x28
};

} // namespace FXParticleSystem

#endif
