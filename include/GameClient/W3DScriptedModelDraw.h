// W3DScriptedModelDraw.h: BFME 2's model draw module, the base of the W3D model draw family.
// Target facts (code RVAs; tables are .rdata RVAs, VA = RVA + 0x400000):
//  - Retail has no separate W3DModelDraw class: the image registers only the module name
//    "W3DScriptedModelDraw", and its constructor 0x000C0DD8 calls DrawModule's 0x000B19A1 directly,
//    then stores three tables: 0x007CA090 (68 slots) at +0x00, 0x007CC588 (ObjectDrawInterface,
//    49 slots) at +0x0C and 0x007CA08C (1 slot) at +0x10. The map's W3DModelDraw:: names on this
//    class's bodies are donor spellings of Zero Hour's W3DModelDraw, which this class corresponds to.
//  - The derived draw modules (W3DHordeModelDraw 0x00078A82, W3DTruckDraw 0x000CB3FB,
//    W3DSailModelDraw 0x000D078F, ...) call 0x000C0DD8 and store the same two secondary tables, so
//    they derive from this class and override only primary-table slots.
//  - Primary slots 0-61 are DrawModule's; the overrides below are the slots whose target differs
//    from DrawModule's table 0x007C9690. Slots 62-67 are this class's own virtuals.
//  - The +0x10 base is a one-slot interface (slot 0 0x000BFB76 takes a const ModelConditionFlags &);
//    slots 9 and 10 (0x000CF155) hand it out. Its class name is not recovered, so it is not
//    declared under a retail name (ModelConditionInterface below).
//  - Data members: offsets from the constructor (member constructors and EH states), the destructor
//    (reverse order) and xfer; names from WorldBuilder asserts, Zero Hour's W3DModelDraw and the INI
//    field tables, cautious descriptive names where only usage is known.
#pragma once
#ifndef BFME2_W3DSCRIPTEDMODELDRAW_H
#define BFME2_W3DSCRIPTEDMODELDRAW_H

#include "GameClient/DrawModule.h"
#include "WW3D2/Shadow.h"
#include "GameClient/ParticleBoneInfo.h"
#include "WWMath/Matrix3D.h"
#include "Common/ModelConditionFlags.h"
#include "GameLogic/Module/W3DModelDrawModuleData.h"
#include "Common/RadiusDecal.h"
#include "Common/RadiusDecalTemplate.h"
#include <set>
#include <vector>

class INI;
class ModelConditionFlags;
class RenderObjClass;
class TerrainTracksRenderObjClass;
class HAnimClass;
struct BfmePod248;

// One model condition state of the draw module data. Only the fields the recovered code touches are named.
struct ModelConditionInfo
{
	static void parseRealRange(INI *ini, void *instance, void *store, const void *userData);

	// Remembers a bone name (lower case, once) so the model state can find it later; empty and NONE are skipped.
	void addPublicBone(const AsciiString &boneName) const;

	Byte m_unk0x00[0x24];
	Real m_animMinSpeedFactor;		// 0x24
	Real m_animMaxSpeedFactor;		// 0x28
	Byte m_unk0x2C[0x58 - 0x2C];
	AsciiString m_skeletonName;			// 0x58: Skeleton
	AsciiString m_buttonImageName;		// 0x5C: ButtonImageName
	AsciiString m_portraitImageName;	// 0x60: PortraitImageName
	Byte m_unk0x64[0x70 - 0x64];		// 0x64: Texture
	AsciiString m_modelAnimationPrefix;	// 0x70: ModelAnimationPrefix
	AsciiString m_overrideTooltip;		// 0x74: OverrideTooltip
	mutable std::vector<AsciiString> m_publicBones;	// 0x78: the bone names the state's fields mention
	std::vector<AsciiString> m_weaponFireFXBoneName;	// 0x84: WeaponFireFXBone, by weapon slot
	std::vector<AsciiString> m_weaponRecoilBoneName;	// 0x90: WeaponRecoilBone
	std::vector<AsciiString> m_weaponMuzzleFlashName;	// 0x9C: WeaponMuzzleFlash
	std::vector<AsciiString> m_weaponLaunchBoneName;	// 0xA8: WeaponLaunchBone
	ParticleBoneList m_particleBones;	// 0xB4

	// Zero Hour's TurretInfo (0x18 bytes, the stride handleClientTurretPositioning indexes).
	struct TurretInfo
	{
		NameKeyType m_turretAngleNameKey;	// 0x00
		NameKeyType m_turretPitchNameKey;	// 0x04
		Real m_turretArtAngle;				// 0x08
		Real m_turretArtPitch;				// 0x0C
		Int m_turretAngleBone;				// 0x10
		Int m_turretPitchBone;				// 0x14
	};

	Byte m_unk0xB8[0xD0 - 0xB8];
	std::vector<TurretInfo> m_turrets;	// 0xD0
	Shadow::ShadowTypeInfo *m_shadowInfo;	// 0xDC: allocated by the Shadow field; the other Shadow* fields fill it
	UnsignedInt m_shadowOpacityStart;		// 0xE0: ShadowOpacityStart
	Real m_shadowOpacityFadeInTime;			// 0xE4: ShadowOpacityFadeInTime
	UnsignedInt m_shadowOpacityPeak;		// 0xE8: ShadowOpacityPeak
	Real m_shadowOpacityFadeOutTime;		// 0xEC: ShadowOpacityFadeOutTime
	UnsignedInt m_shadowOpacityEnd;			// 0xF0: ShadowOpacityEnd
	Bool m_retainSubObjects;				// 0xF4: RetainSubObjects
	Bool m_turretsValid;				// 0xF5: Zero Hour's TURRETS_VALID bit
};

// One entry of the sub object show/hide and fade lists (updateSubObjects walks them 0x18 bytes apart): the sub
// object name, which may end in a wildcard, and the hide flag.
struct SubObjectVisibility
{
	AsciiString m_name;		// 0x00
	Bool m_hide;			// 0x04
	Byte m_unk0x05[0x13];	// 0x05
};

// One of the three animations the model draw plays on its render object (0x1C bytes, the draw keeps them from +0x110).
// The draw holds a reference on the animation; slot 1 is the animation slot 0 blends away from.
struct AnimSlot
{
	HAnimClass *m_anim;			// 0x00
	Real m_frame;				// 0x04: the current frame (Set_Animation's frame)
	Real m_prevFrame;			// 0x08: the frame before the last step
	Real m_blendTime;			// 0x0C: the blend time the debug string shows
	Int m_mode;					// 0x10: the HLod animation mode
	Int m_unk0x14;				// 0x14: 1 once cleared
	Bool m_unk0x18;				// 0x18
	Bool m_unk0x19;				// 0x19
};

// The one-slot interface at +0x10 of the model draw module.
class ModelConditionInterface
{
public:
	virtual void onModelConditionChange(const ModelConditionFlags &flags, Bool a, Int b) = 0;	// 0
};

// The animation named name for a model state's skeleton and animation prefix (with a level of detail when useLod is
// set); the caller releases the reference.
HAnimClass *Rva000BF7E8FindAnimTree(const AsciiString &name, const AsciiString &skeleton, const AsciiString &prefix,
	Bool useLod, Int lodLevel);

class W3DScriptedModelDraw : public DrawModule, public ObjectDrawInterface, public ModelConditionInterface
{
public:
	// The animation slots (the playing-animation queries compare their index unsigned against this count).
	static const UnsignedInt MAX_ANIMATION_SLOTS = 3;

	W3DScriptedModelDraw(Thing *thing, const ModuleData *moduleData);		// 0x000C0DD8
	static ModuleData *friend_newModuleData(INI *ini);

	// DrawModule (primary table 0x007CA090)
	virtual NameKeyType getModuleNameKey() const;							// 4
	virtual void onDrawableBoundToObject();									// 6
	virtual void preloadAssets();											// 7
	virtual void *vslot09();												// 9: this + 0x10, the one-slot interface (0x000CF155)
	virtual void *vslot10();												// 10: the same body
	virtual void doDrawModule(const Matrix3D *transformMtx);				// 11
	virtual void setShadowsEnabled(Bool enable);							// 12
	virtual void releaseShadows();											// 13
	virtual void allocateShadows();											// 14
	virtual void vslot15();													// 15
	virtual void setHidden(Bool hidden);									// 16
	virtual Bool vslot17();													// 17
	virtual void vslot18(Bool a);											// 18
	virtual void vslot19(const AsciiString &a);								// 19
	virtual void setTerrainDecal(TerrainDecalType type);					// 20
	virtual void setTerrainDecalSize(Real x, Real y);						// 21
	virtual void setTerrainDecalOpacity(Real opacity);						// 22
	virtual void vslot23(Int a);											// 23
	virtual void vslot24(Int a);											// 24
	virtual void vslot25(const Coord3D *a, const Coord3D *b);				// 25
	virtual void vslot26(void *a);											// 26
	virtual void vslot27(Int a, Int b);										// 27
	virtual void vslot28();													// 28
	virtual void vslot29(Int a);											// 29
	virtual void setDeathDecalPosition(Int a);								// 30
	virtual void vslot31(Real a);											// 31
	virtual void vslot32(Int a);											// 32
	virtual void createDeathDecal(Int a, Real b, Int c);					// 33
	virtual void vslot34();													// 34
	virtual void setFullyObscuredByShroud(Bool fullyObscured);				// 35
	virtual void vslot36();													// 36
	virtual Bool isVisible() const;											// 37
	virtual void reactToTransformChange(const Matrix3D *oldMtx, const Coord3D *oldPos, Real oldAngle);	// 38
	virtual void reactToGeometryChange() {}									// 39: the shared `ret` 0x000B3FD0 (Zero Hour's is empty too)
	virtual ObjectDrawInterface *getObjectDrawInterface() { return this; }				// 42: 0x000CA841, this + 0x0C
	virtual const ObjectDrawInterface *getObjectDrawInterface() const { return this; }	// 41: the same body
	virtual RenderObjClass *getRenderObject();								// 49: a member load that folds with another class's getter at 0x00225A98
	virtual Real vslot50();													// 50
	virtual const Image *getPortraitImage();								// 51
	virtual const Image *getButtonImage();									// 52
	virtual void vslot53(Int a);											// 53
	virtual void SetRampMeshOverload(const char *name, Int index);								// 54
	virtual Bool vslot55();													// 55
	virtual void vslot56(AsciiString *a, Int b);							// 56
	virtual void vslot57();													// 57
	virtual void vslot58(Bool a);											// 58
	virtual void vslot59(void *a);											// 59
	virtual void vslot61();													// 61

	// ObjectDrawInterface (table 0x007CC588): every slot is this class's
	virtual Bool clientOnly_getRenderObjInfo(Coord3D *pos, Real *boundingSphereRadius, Matrix3D *transform) const;	// 0
	virtual Bool clientOnly_getRenderObjBoundBox(OBBoxClass *boundingBox) const;						// 1
	virtual Bool clientOnly_getRenderObjBoneTransform(const AsciiString &boneName, Matrix3D *set) const;	// 2
	virtual Int getPristineBonePositionsForConditionState(const ModelConditionFlags &condition, const char *boneNamePrefix,
		Int startIndex, Coord3D *positions, Matrix3D *transforms, Int maxBones, Int *unused) const;	// 3
	virtual Int getCurrentBonePositions(const char *boneNamePrefix, Int startIndex, Coord3D *positions,
		Matrix3D *transforms, Int maxBones) const;													// 4
	virtual Bool getCurrentWorldspaceClientBonePositions(const char *boneName, Matrix3D &transform) const;	// 5
	virtual Bool getProjectileLaunchOffset(const ModelConditionFlags &condition, Int wslot, Int specificBarrelToUse,
		Matrix3D *launchPos, Int tur, Coord3D *turretRotPos, Coord3D *turretPitchPos) const;			// 6
	virtual void updateProjectileClipStatus(UnsignedInt shotsRemaining, UnsignedInt maxShots, Int slot);	// 7
	virtual void updateDrawModuleSupplyStatus(Int maxSupply, Int currentSupply) {}			// 8: the shared `ret 8` 0x0050B238
	virtual Int getPlayingAnimationCount();									// 9
	virtual AsciiString getPlayingAnimationName(Int index);					// 10
	virtual void *getPlayingAnimationNameKey(Int index);					// 11
	virtual void buildPlayingAnimationStringInfo(Int index, AsciiString *name, AsciiString *info);	// 12
	virtual void *vslot13();												// 13
	virtual Bool getAnimationFrameCount(const AsciiString &name, Int *count);	// 14
	virtual void getPlayingAnimationFrameRanges(Int index, Real *first, Real *last);	// 15
	virtual void vslot16(Int a);											// 16
	virtual void vslot17(Int a, Int b);										// 17
	virtual void notifyDrawModuleDependencyCleared();						// 18
	virtual void vslot19(Int a);											// 19
	virtual void vslot20(Real a);											// 20
	virtual void replaceIndicatorColor(UnsignedInt color);					// 21
	virtual Bool handleWeaponFireFX(Int wslot, Int specificBarrelToUse, const FXList *fxl, Real weaponSpeed,
		const Coord3D *victimPos);											// 22
	virtual Int getBarrelCount(Int wslot) const;							// 23
	virtual void setSelectable(Bool selectable);							// 24
	virtual void setAnimationLoopDuration(UnsignedInt numFrames);			// 25
	virtual void setAnimationCompletionTime(UnsignedInt numFrames);			// 26
	virtual Bool updateBonesForClientParticleSystems(Bool a);				// 27
	virtual void setPauseAnimation(Bool pauseAnim);							// 28
	virtual void updateSubObjects();										// 29
	virtual void vslot30(Int a);											// 30
	virtual void vslot31(Int a, Int b);										// 31
	virtual void drawInterfaceSlot32(Int a);								// 32
	virtual void vslot33(const void *textures);								// 33
	virtual void vslot34(const AsciiString &a, Bool b, Bool c, Real d, Real e);	// 34
	virtual void vslot35(AsciiString a, Bool b, UnsignedInt c);				// 35
	virtual Int vslot36(Int a);												// 36
	virtual Int vslot37(Int a);												// 37
	virtual Int vslot38(Int a);												// 38
	virtual Int vslot39(Int a);												// 39
	virtual Int vslot40();													// 40
	virtual Int vslot41();													// 41
	virtual Bool vslot42(BridgeInfo *info, PolygonTrigger **trigger, RenderObjClass **robj, Bool b);	// 42
	virtual Bool vslot43(BridgeInfo *info, PolygonTrigger **trigger, RenderObjClass **robj, Bool b);	// 43
	virtual Bool vslot44(Int a, void *b);									// 44
	virtual void vslot45();													// 45
	virtual void vslot46();													// 46
	virtual Bool vslot47(Int *a, void *b) { return true; }					// 47: the shared `mov al,1; ret 8` 0x0050B5F1
	virtual void vslot48(Int a) const;										// 48

protected:
	virtual ~W3DScriptedModelDraw();										// 0x000C79C9
	virtual void loadPostProcess();											// 1
	virtual const char *GetSnapshotName() const;							// 2
	virtual void xfer(Xfer *xfer);											// 3

	// This class's own virtuals, slots 62-67 of the primary table.
	virtual void slot62();													// 62: 0x000B3D39, no arguments
public:
	// Slot 63 is public: the ledger spells W3DTankDraw's and W3DTruckDraw's overrides UAE.
	virtual void onRenderObjRecreated() {}									// 63: the shared `ret`; W3DTruckDraw and W3DTankDraw override it (map names, Zero Hour's)
protected:
	virtual Bool setModelState(const ModelConditionInfo *newState, Bool arg2, void *arg3);	// 64: 0x000C4E23 (map's spelling; the last argument's type is not recovered)
	virtual void adjustTransformMtx(Matrix3D &mtx) const {}				// 65: the shared `ret 4`; W3DSailModelDraw's override 0x000D08C3 transforms the matrix (Zero Hour's name)
	virtual Int slot66();													// 66: 0x000C124C returns 100000
	virtual Int slot67(Int count);											// 67: 0x000B3E96, a client random value in [0, count - 1]

	void handleClientTurretPositioning();
private:
	void doStartOrStopParticleSys();										// 0x000B6EDE
public:
	void processAnimations();
	void rva000C0386();
	void rva000B3E82(UnsignedByte flag);
	UnsignedByte rva000B3A68();
	Real rva000B4E23();
	void rva000BFB51(Real frame);
	void adjustAnimation(const BfmePod248 *state, Real frame, Bool a, Bool b, Bool c);
	void setAnimationSlot(Int slot, HAnimClass *anim, Bool a, Int mode, Real b, Real frame, Real prevFrame, Bool c, Int d);
	void applyAnimationFrame(RenderObjClass *robj);
	void applyBlendedAnimation(RenderObjClass *robj);
	Bool rva000BF9FC(const BfmePod248 *state, Bool a, Int b);
	const W3DModelDrawModuleData *getW3DModelDrawModuleData() const { return static_cast<const W3DModelDrawModuleData *>(getModuleData()); }
	const BfmePod248 *getPrevAnimState(const BfmePod248 *state) const { return getW3DModelDrawModuleData()->getPrevAnimState(state); }
	const BfmePod248 *getNextAnimState(const BfmePod248 *state) const { return getW3DModelDrawModuleData()->getNextAnimState(state); }
	void rva000B3C61(Int slot);
	void rva000B3CCF(Int to, Int from);
	void rva000B5FE6();
	void rva000B5D7F(HAnimClass *anim, Bool a, Int mode, Real blendTime, Real frame, Real prevFrame, Bool c, Real speed);
	void rva000B2FBB(Real a, const Matrix3D *transform);
	Real getCurrentAnimFraction() const;
	Bool setCurAnimDurationInMsec(Real desiredDurationInMsec);
	void applySubObjectVisibility(SubObjectVisibility *info, RenderObjClass *subObject, Int subObjectIndex);	// 0x000B3885
	void rva000B710D(Matrix3D &mtx);
	PolygonTrigger *getPolygon(RenderObjClass *robj, Real *height);
	Bool getRamp(BridgeInfo *info, AsciiString boneName, PolygonTrigger **polygon, RenderObjClass **mesh, Bool useObjectTransform);
	Bool rva000B4CE2(Real *angle);
	AsciiString rva000C2E3A(const AsciiString &modelName);
	void rva000B38F9(SubObjectVisibility *info, RenderObjClass *subObject, Int subObjectIndex);	// the fade list's counterpart of applySubObjectVisibility
protected:

	const ModelConditionInfo *m_curState;	// 0x14
	const BfmePod248 *m_curAnimState;	// 0x18: the animation state (adjustAnimation reads its animations at +0x50 and its script at +0x6C)
	Byte m_unk0x1C[0x44 - 0x1C];		// 0x1C
	Int m_whichAnimInCurState;		// 0x44: the animation of m_curAnimState that plays, -1 for none (WorldBuilder's assert names it)
	Bool m_unk0x48;					// 0x48
	Bool m_fullyObscuredByShroud;	// 0x49 (setFullyObscuredByShroud 0x000B6FFE stores it; W3DTruckDraw's override 0x000CDF0A compares against it)
	Bool m_shadowEnabled;			// 0x4A
	Bool m_unk0x4B;					// 0x4B
	Bool m_hidden;					// 0x4C
	Bool m_unk0x4D;					// 0x4D
	Byte m_unk0x4E[2];				// 0x4E
	RenderObjClass *m_renderObject;	// 0x50
	Byte m_unk0x54[4];				// 0x54
	Shadow *m_shadow;				// 0x58
	Shadow *m_terrainDecal;			// 0x5C
	TerrainTracksRenderObjClass *m_trackRenderObject;	// 0x60
	Byte m_unk0x64[4];				// 0x64
	std::vector<SubObjectVisibility> m_subObjectVec;		// 0x68: the sub objects to show or hide
	std::vector<SubObjectVisibility> m_fadeSubObjectVec;	// 0x74: the sub objects to fade
	Bool m_unk0x80;					// 0x80
	Bool m_pauseAnimation;			// 0x81
	Byte m_unk0x82[2];				// 0x82
	Int m_animationMode;			// 0x84
	Byte m_unk0x88[4];				// 0x88
	Real m_parentTurnAngle;			// 0x8C: the turn toward the parent bone's heading (the constructor clears it)
	Real m_blendFramesLeft;			// 0x90: the frames left of the blend from animation slot 1 into slot 0
	Real m_blendFrames;				// 0x94: the blend's length in frames (1 when no blend runs)
	Real m_unk0x98;					// 0x98: the speed rva000B5D7F was last given
	Real m_animFrameRateMultiplier;	// 0x9C: the speed setCurAnimDurationInMsec gives the current animation (1 by default)
	Bool m_unk0xA0;					// 0xA0: cleared while a parent drawable's bone is set
	Byte m_unk0xA1[3];				// 0xA1
	DrawableID m_parentDrawableID;	// 0xA4: the drawable whose bone this one rides on
	std::set<Int> m_unk0xA8;		// 0xA8
	AsciiString m_parentBoneName;	// 0xB4
	UnsignedInt m_lastAnimationSyncTime;	// 0xB8: the display sync time the animations were last processed at (WorldBuilder's assert names it)
	Int m_lodLevel;					// 0xBC: the model level of detail (Rva000B2BA3Get at construction)
	Byte m_unk0xC0[4];				// 0xC0
	Int m_missingSubObjectReports;	// 0xC4: asset errors left to report for a missing sub object (the constructor allows five)
	Byte m_unk0xC8[0x48];			// 0xC8
	AnimSlot m_animSlots[MAX_ANIMATION_SLOTS];	// 0x110
	Byte m_unk0x164[0x18];			// 0x164
	ModelConditionFlags m_conditionFlags;	// 0x17C
	Bool m_subObjectsChanged;		// 0x1C8: the show/hide list needs applying
	Bool m_fadeSubObjectsChanged;	// 0x1C9: the fade list needs applying
	Bool m_unk0x1CA;				// 0x1CA
	Bool m_unk0x1CB;				// 0x1CB: m_unk0x1CC stands in for the current animation state
	const BfmePod248 *m_unk0x1CC;	// 0x1CC
	RadiusDecal m_selectionDecal;					// 0x1D0: the selection decal (slots 25-27)
	RadiusDecalTemplate m_selectionDecalTemplate;	// 0x1E0
	Int m_selectable;				// 0x214: the selectable state loadPostProcess restores (-1: none set)
	RadiusDecal m_deathDecal;						// 0x218: the death decal (slots 29-33)
	RadiusDecalTemplate m_deathDecalTemplate;		// 0x228
	Bool m_unk0x25C;				// 0x25C
	Byte m_unk0x25D[3];				// 0x25D
	AsciiString m_unk0x260;			// 0x260
	AsciiString m_rampNames[2];		// 0x264
	Real m_constructionPercent;		// 0x26C: the object's construction percent, copied at the start of a logic frame
	Byte m_unk0x270[0x1C];			// 0x270
	Bool m_unk0x28C;				// 0x28C
	Bool m_unk0x28D;				// 0x28D
	Bool m_unk0x28E;				// 0x28E
	Byte m_unk0x28F;				// 0x28F
	Matrix3D m_blendMatrix;			// 0x290: the transform the draw blends away from (the drawable's at construction)
	Real m_blendFraction;			// 0x2C0: 1 once the blend is done (the constructor's value)
	UnsignedInt m_blendFrame;		// 0x2C4: the client frame of the last blend step
	Real m_prevTurretAngle;			// 0x2C8: the turret angles the client draw interpolates between (the constructor's -9999 means unset)
	Real m_prevTurretPitch;			// 0x2CC
	Real m_newTurretAngle;			// 0x2D0
	Real m_newTurretPitch;			// 0x2D4
	Bool m_unk0x2D8;				// 0x2D8
	Bool m_portraitImageDirty;		// 0x2D9: the portrait image is looked up again on the next getPortraitImage
	Bool m_unk0x2DA;				// 0x2DA
	const Image *m_portraitImage;	// 0x2DC: the current model state's PortraitImageName
	const Image *m_buttonImage;		// 0x2E0: the current model state's ButtonImageName
	AsciiString m_buttonImageName;	// 0x2E4: the button image name m_buttonImage was looked up for
};

typedef char W3DScriptedModelDraw_size[(sizeof(W3DScriptedModelDraw) == 0x2E8) ? 1 : -1];

#endif
