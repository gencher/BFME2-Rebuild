#pragma once

#include <stddef.h>

#include "Common/AsciiString.h"
#include "Common/Coord3D.h"

class Xfer;
class Object;
#pragma pack(push, 1)
class Waypoint
{
public:
	Waypoint(UnsignedInt id, AsciiString name, const Coord3D *location, AsciiString label1, AsciiString label2, AsciiString label3, Bool biDirectional, Int pathType, AsciiString unk);
	virtual ~Waypoint();
	void xfer(Xfer *xfer);
	void resolveLinks();	// resolves each stored link id into the waypoint it names

	unsigned int getID() const { return m_id; }
	const Coord3D *getLocation() const { return &m_location; }
	Waypoint *getNext() const { return m_next; }
	void addLink(Waypoint *way);
	Waypoint *getLink(Int index) const
	{
		if (index < 0 || index >= 8)
			return 0;
		return m_links[index];
	}
	Bool isValidUnitType(Object *obj);	// whether obj may take this waypoint's links (the pathfinder's search follows them)
	AsciiString getPathLabel1() const;
	AsciiString getPathLabel2() const;
	AsciiString getPathLabel3() const;

	unsigned int m_id;
	AsciiString m_name;
	Coord3D m_location;
	Waypoint *m_prev;
	Waypoint *m_next;
	Waypoint *m_links[8];
	// addLink records the waypoint that linked to this one.
	Waypoint *m_owner;
	Waypoint *m_unk0x44;
	Bool m_unk0x48;
	unsigned char m_pad0x49[3];
	Int m_numLinks;
	AsciiString m_pathLabel1;
	AsciiString m_pathLabel2;
	AsciiString m_pathLabel3;
	Bool m_biDirectional;
	unsigned char m_pad0x5D[3];
	// ScriptActions::doMoveCameraAlongWaypointPath requires path type 6.
	Int m_pathType;
	AsciiString m_unk0x64;
	Bool m_unk0x68;
	unsigned char m_pad0x69[3];
	unsigned char m_unk0x6C[0x1C];
	Bool m_unk0x88;
	unsigned char m_pad0x89[3];
	unsigned char m_unk0x8C[0x1C];
	Bool m_unk0xA8;
	Bool m_unk0xA9;
	unsigned char m_pad0xAA[2];
	Int m_unk0xAC;
	Int m_unk0xB0;
	Int m_unk0xB4;
	Bool m_unk0xB8;
	unsigned char m_pad0xB9[3];
	unsigned char m_unk0xBC[4];
};
#pragma pack(pop)

// The id the next waypoint created by a map load receives.
extern UnsignedInt TheNextWaypointID;

// Transfers a waypoint id through the int overload.
void XferWaypointID(Xfer *xfer, int *value);

// 0x00506CC3 (the ledger's placeholder name; Zero Hour's GameLogic.cpp has the same loop as its file-static
// findNamedWaypoint, but that name is bound to ArmyPlacer's lookup 0x0037F4D0): walks
// TheTerrainLogic->getFirstWaypoint() (slot 33) through m_next and returns the waypoint whose m_name compares equal,
// else NULL. GameLogic's build-plot check 0x0023FD71, startNewGame_PlaceMPBuildings 0x002421F5 and eight other sites
// call it.
Waypoint *Rva00506CC3FindWaypoint(const AsciiString &name);

typedef char WaypointOffsets[(offsetof(Waypoint, m_numLinks) == 0x4C &&
	offsetof(Waypoint, m_pathLabel3) == 0x58 && offsetof(Waypoint, m_pathType) == 0x60 &&
	offsetof(Waypoint, m_unk0xAC) == 0xAC && offsetof(Waypoint, m_unk0xBC) == 0xBC)
	? 1 : -1];
