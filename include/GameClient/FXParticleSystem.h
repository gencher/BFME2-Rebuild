// FXParticleSystem.h: BFME 2's own particle system (namespace FXParticleSystem).
//
// Scope: a namespace, not a class. Retail's export table spells every member
// `...@FXParticleSystem@@` with the namespace as the outermost scope and no class
// key, e.g. `?getFirst@?$CategoryModuleClass@$00@FXParticleSystem@@SAPBV12@XZ`
// = public: static CategoryModuleClass<1> const *FXParticleSystem::CategoryModuleClass<1>::getFirst(void).
//
// This header is being recovered family by family (agent fx1). Evidence is
// retail game.dat 1.06 only: the export table (exact decorated names), vtables,
// constructor stores and the bytes. The BFME 1 rebuild's
// fx_particle_system_category.h was read as a lead for the shape; where it
// differs from BFME 2's exports (member names, destructor virtuality, base
// access), the exports win.
#pragma once
#ifndef BFME2_FXPARTICLESYSTEM_H
#define BFME2_FXPARTICLESYSTEM_H

#include "Common/AsciiString.h"
#include "Common/Coord3D.h"
#include "Common/RandomValue.h"
#include "GameClient/ParticleSys.h"

class Coord2D;
class INI;
class Xfer;
struct IDirect3DVertexDeclaration9;

// Xfer helpers the particle code shares: the enum transfers (0x00306052, 0x00306022, 0x0030603A) and
// the random variable transfer (0x00306183).
void XferParticleShaderType(Xfer *xfer, Int *value);
void XferParticleType(Xfer *xfer, Int *value);
void XferParticlePriorityType(Xfer *xfer, Int *value);
Xfer &xferRandomVariable(Xfer &xfer, GameClientRandomVariable &variable);

// The cylinder emission volume's position helper: the direction scaled by the radius, at the given height.
void __stdcall computeCylinderEmissionPosition(Coord3D *out, Coord2D *direction, float radius, float z);

// The INI index lists the particle system template's Priority, Shader and Type use (.rdata).
extern const char *const ParticlePriorityNames[];
extern const char *const ParticleShaderTypeNames[];
extern const char *const ParticleTypeNames[];

namespace FXParticleSystem {

// ParticleSystemInfo: the particle system parameters ParticleSystemTemplate extends.
// Retail's table 0x007BB5C8: slot 0 the deleting destructor, slot 1 the folded empty
// body, slot 2 GetSnapshotName 0x00001272, slot 3 DoXfer 0x001F4F5A. Layout from DoXfer's
// transfers; the bytes it does not name, up to the 0x9C the derived template's own members
// start at, are not recovered.
class ParticleSystemInfo
{
public:
	ParticleSystemInfo();										// 0x001F4E82
	ParticleSystemInfo(const ParticleSystemInfo &that);			// 0x00002459
	ParticleSystemInfo &operator=(const ParticleSystemInfo &that);	// 0x0000200D
	virtual ~ParticleSystemInfo();								// 0x0000240E
	virtual void loadPostProcess() {}							// slot 1, the folded empty body
	virtual const char *GetSnapshotName();						// 0x00001272
	virtual void DoXfer(Xfer &xfer);							// 0x001F4F5A

	Bool m_isOneShot;											// 0x04 IsOneShot
	Int m_shaderType;											// 0x08 Shader
	Int m_particleType;											// 0x0C Type
	AsciiString m_particleName;									// 0x10 ParticleName
	GameClientRandomVariable m_lifetime;						// 0x14 Lifetime
	UnsignedInt m_systemLifetime;								// 0x20 SystemLifetime
	UnsignedInt m_sortLevel;									// 0x24 SortLevel
	GameClientRandomVariable m_size;							// 0x28 Size
	GameClientRandomVariable m_startSizeRate;					// 0x34 StartSizeRate
	UnsignedInt m_unk0x40;										// 0x40 (version 2 of the transfer)
	GameClientRandomVariable m_burstDelay;						// 0x44 BurstDelay
	GameClientRandomVariable m_burstCount;						// 0x50 BurstCount
	GameClientRandomVariable m_initialDelay;					// 0x5C InitialDelay
	AsciiString m_slaveSystemName;								// 0x68 SlaveSystem
	Coord3D m_slavePosOffset;									// 0x6C SlavePosOffset
	AsciiString m_attachedSystemName;							// 0x78 PerParticleAttachedSystem
	Int m_priority;												// 0x7C Priority
	Bool m_isGroundAligned;										// 0x80 IsGroundAligned
	Bool m_isEmitAboveGroundOnly;								// 0x81 IsEmitAboveGroundOnly
	Bool m_isParticleUpTowardsEmitter;							// 0x82 IsParticleUpTowardsEmitter
	Bool m_useMaximumHeight;									// 0x83 UseMaximumHeight
	Bool m_shroudEmitter;										// 0x84 ShroudEmitter
	UnsignedByte m_unk0x85[0x13];
	UnsignedByte m_unk0x98[4];									// 0x98 version 2 transfers these raw
};

// The tail of a particle system template: two bases (at +0 and +4) and a member at +8;
// the rest is not recovered.
class ParticleSystemTemplateTail
{
public:
	ParticleSystemTemplateTail() throw();						// 0x001FBF37
	ParticleSystemTemplateTail(const ParticleSystemTemplateTail &that);	// 0x001FC3BF
	~ParticleSystemTemplateTail();								// 0x001FBEB7
	ParticleSystemTemplateTail &operator=(const ParticleSystemTemplateTail &that);	// 0x001FC404

	UnsignedByte m_unk0x00[0x0C];
};

// ParticleSystemManager (this namespace's, not the global one): only the lazily created vertex declaration is known.
class ParticleSystemManager
{
public:
	IDirect3DVertexDeclaration9 *GetVertexDeclaration();		// 0x001F4002

	UnsignedByte m_unk0x00[0x78];
	IDirect3DVertexDeclaration9 *m_vertexDeclaration;			// 0x78
};

// CPUParticle: the CPU-simulated particle group; only the reconnection to its system is known.
class CPUParticle
{
public:
	void LoadPostProcess();										// 0x001F6201

	UnsignedByte m_unk0x00[0x78];
	ParticleSystemHandle m_system;								// 0x78
	ParticleSystemID m_systemID;								// 0x84
};

// ParticleSystemTemplate (the INI-loaded template): table 0x00BE1A28.
class ParticleSystemTemplate : public ParticleSystemInfo
{
public:
	ParticleSystemTemplate(const AsciiString &name);			// 0x001FC1E0
	ParticleSystemTemplate(const ParticleSystemTemplate &that);	// 0x001FCE6B
	virtual ~ParticleSystemTemplate();							// 0x001FBF4D
	ParticleSystemTemplate &operator=(const ParticleSystemTemplate &that);	// 0x001FCED1
	void setSlaveSystemName(const AsciiString &name);			// 0x001F3FD0
	static void parse(INI *ini, void *instance, void *store, const void *userData);	// 0x001F3D2E

	AsciiString m_name;											// 0x9C
	ParticleSystemTemplate *m_slaveTemplate;					// 0xA0 the slave's template, looked up on first use
	ParticleSystemTemplateTail m_tail;							// 0xA4
};

template <int Category> class CategoryModuleClass;
template <int Category> class CategoryModuleTemplate;

// CategoryModuleClassBase<Category, HasDefault>
// Retail: the HasDefault = 1 form (categories 0..7) keeps the category's default
// module class. Its constructor is protected (`IAE`) and stores the module into
// s_default when asked (0x001F4363 for <1,1>: `cmp [esp+8],0; je; mov s_default,
// [esp+4]; ret 8`); getDefault is a static returning *s_default (0x001F435D).
// s_default is `private: static CategoryModuleClass<N> const *` (`0PBV...@B`).
template <int Category, int HasDefault = 1>
class CategoryModuleClassBase {
public:
	static const CategoryModuleClass<Category> &getDefault() { return *s_default; }

protected:
	CategoryModuleClassBase(const CategoryModuleClass<Category> &module, bool isDefault)
	{
		if (isDefault) {
			s_default = &module;
		}
	}

private:
	static const CategoryModuleClass<Category> *s_default;
};

template <int Category, int HasDefault>
const CategoryModuleClass<Category> *CategoryModuleClassBase<Category, HasDefault>::s_default;

// The HasDefault = 0 form (category 8 only): no default, and its constructor is
// public (`??0?$CategoryModuleClassBase@$07$0A@@FXParticleSystem@@QAE@...` =
// `mov eax,ecx; ret 8` at 0x001F446C).
template <int Category>
class CategoryModuleClassBase<Category, 0> {
public:
	CategoryModuleClassBase(const CategoryModuleClass<Category> &, bool) {}
};

// CategoryModuleClass<Category>: one registered module class of a category, kept
// in a singly linked list per category.
// Layout from the constructor 0x003A86DE (<1>): vptr +0, m_key +4, m_name +8,
// m_next +0xC; the constructor runs the base constructor inline (the s_default
// store), then links itself at the head of s_first.
// Vtable 0x0086FFFC (shared by all nine categories): two slots, both __purecall.
// The concrete classes fill them with createTemplate(INI *) const (slot 0) and
// createTemplate() const (slot 1) (ConcreteModuleClass<Box...> vtable 0x0081BEE8);
// MSVC 7.1 lays out same-name overloads in reverse declaration order.
// The destructor is protected and not virtual (`??1...@IAE@XZ`, 0x0057C03B: it
// only resets the vptr).
// Category 8 alone derives from the HasDefault = 0 form (retail exports
// CategoryModuleClassBase<8,0> and CategoryModuleClassBase<0..7,1>, nothing else).
template <int Category>
class CategoryModuleClass : public CategoryModuleClassBase<Category, Category != 8> {
public:
	const char *getKey() const { return m_key; }
	const char *getName() const { return m_name; }
	const CategoryModuleClass *getNext() const { return m_next; }

	static const CategoryModuleClass *getFirst() { return s_first; }

	virtual CategoryModuleTemplate<Category> *createTemplate() const = 0;
	virtual CategoryModuleTemplate<Category> *createTemplate(INI *ini) const = 0;

protected:
	CategoryModuleClass(bool isDefault, const char *key, const char *name)
		: CategoryModuleClassBase<Category, Category != 8>(*this, isDefault), m_key(key), m_name(name), m_next(s_first)
	{
		s_first = this;
	}
	~CategoryModuleClass() {}

private:
	const char *m_key;
	const char *m_name;
	const CategoryModuleClass *m_next;

	static const CategoryModuleClass *s_first;
};

template <int Category>
const CategoryModuleClass<Category> *CategoryModuleClass<Category>::s_first;

} // namespace FXParticleSystem

#endif // BFME2_FXPARTICLESYSTEM_H
