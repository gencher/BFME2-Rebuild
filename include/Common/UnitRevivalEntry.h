// UnitRevivalEntry.h: one unit a player can revive or rebuild, kept in UnitRevivalTracker's vector.
// SIZE 0xD8. Target facts (retail game.dat): the default constructor 0x0037E352 clears +0x00,
// +0x04, +0x08 (float), sets +0x0C and +0x10 to 1, clears the 0x80-byte mask at +0x14 (helper
// 0x001EAE6F), then +0x94 = 0, +0x98 = -1, +0x9C = 0, bytes at +0xA0 and +0xA1, ints at
// +0xA4, +0xA8, +0xAC, the helper object at +0xB0, +0xC8 = 0, +0xCC = 1.0f, +0xD0 = 0 and the
// name string at +0xD4. getThingTemplate (0x0037E270) looks the name up in TheThingFactory;
// removeBuildUnit (0x0037EEB9) compares it with a template's name; rva0037EF2D (0x0037EF2D)
// finds an entry by the int at +0xA4.
#pragma once
#ifndef BFME2_UNITREVIVALENTRY_H
#define BFME2_UNITREVIVALENTRY_H

#include "Common/GameType.h"
#include "Common/AsciiString.h"
#include "Common/UnicodeString.h"
#include "Common/UpgradeMaskType.h"

class Image;
class ThingTemplate;
class Player;
class Object;

// The record at +0xB0: three Ints, a wide and a narrow string and a Bool. Its constructor clears
// every field and is out of line (the entry constructors call it); Object and CarryoverUnit embed
// a record of the same shape.
struct UnitRevivalRecord
{
	UnitRevivalRecord();

	Int m_unk0x00;													// +0x00
	Int m_unk0x04;													// +0x04
	Int m_unk0x08;													// +0x08
	UnicodeString m_unk0x0C;										// +0x0C
	AsciiString m_unk0x10;											// +0x10
	Bool m_unk0x14;													// +0x14
};
typedef char UnitRevivalRecord_size[(sizeof(UnitRevivalRecord) == 0x18) ? 1 : -1];

class UnitRevivalEntry
{
public:
	UnitRevivalEntry();
	UnitRevivalEntry(const ThingTemplate *thingTemplate);

	void setThingTemplateName(const AsciiString &name);				// 0x0037E3D9
	void *getThingTemplate();										// 0x0037E270

	const Image *calcButtonImage(const Player *player);				// 0x0037EBEA
	Int revivalEntryCalcCostToBuild(const Player *player, Object *object);	// 0x0037E18A
	Int revivalEntryCalcTimeToBuild(const Player *player, Object *object);	// 0x0037E1FD

	const Image *m_reviveImage;										// +0x00 returned by calcButtonImage while +0xA0 is set
	const Image *m_cachedImage;										// +0x04 the create-a-hero button image calcButtonImage looks up once
	Real m_unk0x08;													// +0x08 0.0f after the constructors
	Int m_unk0x0C;													// +0x0C 1 after the constructors
	Int m_unk0x10;													// +0x10 1 after the constructors
	UpgradeMaskType m_upgrades;										// +0x14
	Int m_buildCost;												// +0x94 ThingTemplate::m_buildCost (ctor 0x0037E289, setThingTemplateName 0x0037E3D9)
	Int m_unk0x98;													// +0x98 -1 until the entry is queued, then the frame (productionSystemQueueCreateUnit)
	UnsignedInt m_buildFrames;										// +0x9C the template's build time converted to an unsigned int (ctor 0x0037E289, setThingTemplateName 0x0037E3D9)
	Bool m_unk0xA0;													// +0xA0 cleared by the constructors; setThingTemplateName copies cost and time only while it is false
	Bool m_unk0xA1;													// +0xA1 cleared by the constructors
	Int m_unk0xA4;													// +0xA4 (rva0037EF2D matches an entry by it)
	Int m_unk0xA8;													// +0xA8
	Int m_unk0xAC;													// +0xAC
	UnitRevivalRecord m_unk0xB0;									// +0xB0
	Int m_unk0xC8;													// +0xC8 the constructor 0x0037E352 clears it; RespawnUpdate::triggerDeathBeforeRespawn 0x004AF63E stores the experience tracker's +0x28 into it
	Real m_unk0xCC;													// +0xCC 1.0f after the constructor, set to 0.998f when queued
	AsciiString m_unk0xD0;											// +0xD0
	AsciiString m_thingTemplateName;								// +0xD4, the name getThingTemplate looks up
};
// SIZE 0xD8

#endif
