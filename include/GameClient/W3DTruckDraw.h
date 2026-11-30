// W3DTruckDraw.h: the wheeled-vehicle model draw (W3DScriptedModelDraw subclass).
// Target facts: the constructor 0x000CB3FB calls W3DScriptedModelDraw's 0x000C0DD8 and stores the
// primary table 0x007CC650 (68 slots) and the base's two secondary tables. Against the base's table
// 0x007CA090 it overrides slots 0-4, 11 (doDrawModule 0x000CC80E), 16 (setHidden 0x000CC781),
// 35 (setFullyObscuredByShroud 0x000CDF0A) and 63 (onRenderObjRecreated 0x000CC7A1). The map spells
// two of these bodies W3DTankTruckDraw (Zero Hour's class); in retail they are only in this table.
// The class is 0x488 bytes (friend_newModuleInstance 0x00064AB5 news 0x488). updateBones 0x000CB8CB
// stores the bone indices at +0x320..+0x368, the bone count at +0x370 and the render object at +0x484.
// The constructor clears the data members in declaration order: three flags, the three particle
// handles, the wheel rotations, the bone indices and the two sounds.
#pragma once
#ifndef BFME2_W3DTRUCKDRAW_H
#define BFME2_W3DTRUCKDRAW_H

#include "GameClient/W3DScriptedModelDraw.h"
#include "GameClient/ParticleSys.h"
#include "Common/AudioEventRTS.h"
#include "GameLogic/Module/W3DTruckDrawModuleData.h"

class RenderObjClass;

class W3DTruckDraw : public W3DScriptedModelDraw
{
public:
	W3DTruckDraw(Thing *thing, const ModuleData *moduleData);
	static ModuleData *friend_newModuleData(INI *ini);
	virtual NameKeyType getModuleNameKey() const;							// 4: 0x000CB578
	virtual void doDrawModule(const Matrix3D *transformMtx);				// 11: 0x000CC80E
	virtual void setHidden(Bool hidden);									// 16: 0x000CC781
	virtual void setFullyObscuredByShroud(Bool fullyObscured);				// 35: 0x000CDF0A
	virtual void onRenderObjRecreated();									// 63: 0x000CC7A1

protected:
	virtual ~W3DTruckDraw();												// 0: scalar deleting 0x000CDF34
	virtual void loadPostProcess();											// 1: 0x000CDE47
	virtual const char *GetSnapshotName() const;							// 2: 0x000CB5BD
	virtual void xfer(Xfer *xfer);											// 3: 0x000CB14E

	const W3DTruckDrawModuleData *getW3DTruckDrawModuleData() const { return static_cast<const W3DTruckDrawModuleData *>(m_moduleData); }
	void updateBones();														// 0x000CB8CB
	void tossEmitters();													// 0x000CB5C3
	void createEmitters();													// 0x000CB682
	void enableEmitters(Bool enable);										// 0x000CB826

	Bool m_effectsInitialized;												// 0x2E8
	Bool m_wasAirborne;														// 0x2E9
	Bool m_isPowersliding;													// 0x2EA
	ParticleSystemHandle m_dustEffect;										// 0x2EC
	ParticleSystemHandle m_dirtEffect;										// 0x2F8
	ParticleSystemHandle m_powerslideEffect;								// 0x304
	Real m_frontWheelRotation;												// 0x310
	Real m_rearWheelRotation;												// 0x314
	Real m_midFrontWheelRotation;											// 0x318
	Real m_midRearWheelRotation;											// 0x31C
	Int m_frontLeftTireBone;												// 0x320
	Int m_frontRightTireBone;												// 0x324
	Int m_rearLeftTireBone;													// 0x328
	Int m_rearRightTireBone;												// 0x32C
	Int m_midFrontLeftTireBone;												// 0x330
	Int m_midFrontRightTireBone;											// 0x334
	Int m_midRearLeftTireBone;												// 0x338
	Int m_midRearRightTireBone;												// 0x33C
	Int m_midMidLeftTireBone;												// 0x340
	Int m_midMidRightTireBone;												// 0x344
	Int m_frontLeftTireBone2;												// 0x348
	Int m_frontRightTireBone2;												// 0x34C
	Int m_rearLeftTireBone2;												// 0x350
	Int m_rearRightTireBone2;												// 0x354
	Int m_midMidLeftTireBone2;												// 0x358
	Int m_midMidRightTireBone2;												// 0x35C
	Int m_cabBone;															// 0x360
	Real m_curCabRotation;													// 0x364
	Int m_trailerBone;														// 0x368
	Real m_curTrailerRotation;												// 0x36C
	Int m_prevNumBones;														// 0x370
	AudioEventRTS m_powerslideSound;										// 0x374
	AudioEventRTS m_landingSound;											// 0x3FC
	RenderObjClass *m_prevRenderObj;										// 0x484
};
// SIZE 0x488

typedef char W3DTruckDrawSize[(sizeof(W3DTruckDraw) == 0x488) ? 1 : -1];

#endif
