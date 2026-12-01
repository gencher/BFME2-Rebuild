#pragma once
#include <stddef.h>
// SIZE 0x8, no virtual functions. Retail buildRegion 0x0030F8A2,
// appendPixelArgument 0x0030F9D8 and text transfer 0x0060DB58 read two ints.
// Base: retail spells ICoord2D's operands as ICoord2DBase (exports
// ??8ICoord2D@@QBE_NABUICoord2DBase@@@Z, ??YICoord2D@@QAEAAU0@ABUICoord2DBase@@@Z,
// ??0ICoord2D@@QAE@ABUICoord2DBase@@@Z, ??4ICoord2DBase@@QAEAAU0@ABU0@@Z and
// ??6@YAAAVDebug@@AAV0@ABUICoord2DBase@@@Z), so the two ints live in that base,
// as Coord3D's floats live in Coord3DBase.
struct ICoord2DBase
{
    int x; // 0x0
    int y; // 0x4
};

struct ICoord2D : public ICoord2DBase
{
	// Retail also exports constructors (??0ICoord2D@@QAE@XZ, ??0ICoord2D@@QAE@HH@Z and
	// ??0ICoord2D@@QAE@ABUICoord2DBase@@@Z). They are not declared here yet: a user-declared
	// constructor bars ICoord2D (and IRegion2D) from GameMessageArgumentType's union, and how retail's
	// union holds the pixel and the pixel region is not established.

	// Out of line in retail (exported; the pathfinder calls operator==).
	bool operator==(const ICoord2DBase &that) const;
	bool operator!=(const ICoord2DBase &that) const;
	ICoord2D &operator+=(const ICoord2DBase &that);
	ICoord2D &operator-=(const ICoord2DBase &that);
	ICoord2D &operator*=(int scale);
	ICoord2D &operator/=(int scale);
	ICoord2D &MoveBy(int delta);			// adds delta to both coordinates
};
typedef char ICoord2DSize[(sizeof(ICoord2D) == 8) ? 1 : -1];
typedef char ICoord2DYOffset[(offsetof(ICoord2DBase,y) == 4) ? 1 : -1];
