// Portions derived from Command & Conquer Generals and Command & Conquer Generals Zero Hour, (c) Electronic Arts Inc., GPL-3.0-or-later; see LICENSE and NOTICE.
#pragma once
#ifndef BFME2_TRIANGLESIDE_H
#define BFME2_TRIANGLESIDE_H

#include "WWMath/Vector3.h"

// A mesh edge whose endpoints are ordered by the hashes of their coordinate bits.
struct TriangleSide
{
	TriangleSide() {}
	TriangleSide(const Vector3 &l1, const Vector3 &l2);
	bool operator==(const TriangleSide &s);

	Vector3 loc1;
	Vector3 loc2;
};

// Where an edge was first seen: its two vertex indices and the polygon that owns it (Zero Hour's meshmdl.cpp spells the
// constructors the same way; the zeroing one is the table entry's).
struct SideIndexInfo
{
	unsigned short vidx1;
	unsigned short vidx2;
	unsigned polygon_index;
	SideIndexInfo() : vidx1(0), vidx2(0), polygon_index(0) {}
	SideIndexInfo(int) {}
};

#endif
