// Portions derived from Command & Conquer Generals and Command & Conquer Generals Zero Hour, (c) Electronic Arts Inc., GPL-3.0-or-later; see LICENSE and NOTICE.
// colmathinlines.h: the inline helpers that Zero Hour's colmath*.cpp files take from colmath.h, colmathaabox.h, aabox.h, obbox.h,
// matrix3.h and wwmath.h. Included only by the .cpp files that use them: the ledger rows of their out-of-line copies belong to other files.
// Target facts: retail expands them in the overlap and collision tests 0x00714DC0-0x007154A8, 0x00723870-0x007241BB,
// 0x007246F0-0x00724D34 and 0x0072B5E0-0x0072B77E, and keeps one copy of each in front of the file that uses it
// (0x00714BD0, 0x00714C00, 0x00714CC0; 0x007236C0, 0x007236F0; 0x00724610).
#pragma once
#ifndef BFME2_COLMATHINLINES_H
#define BFME2_COLMATHINLINES_H

#include "WWMath/CollisionMath.h"
#include "WWMath/colmathline.h"
#include "WWMath/colmathplane.h"
#include "WWMath/AABoxClass.h"
#include "WWMath/CastResultStruct.h"
#include "WWMath/Matrix3.h"
#include "WWMath/OBBoxClass.h"
#include "WWMath/Vector3.h"

inline Real WWMath::Min(Real a, Real b)
{
	if (a < b) return a;
	return b;
}

inline Real WWMath::Max(Real a, Real b)
{
	if (a > b) return a;
	return b;
}

inline CollisionMath::OverlapType CollisionMath::eval_overlap_mask(int mask)
{
	// check if all verts are "ON"
	if (mask == ON) {
		return ON;
	}

	// check if all verts are either "ON" or "POS"
	if ((mask & ~(POS | ON)) == 0) {
		return POS;
	}

	// check if all verts are either "ON" or "BACK"
	if ((mask & ~(NEG | ON)) == 0) {
		return NEG;
	}

	// otherwise, poly spans the plane.
	return BOTH;
}

inline CollisionMath::OverlapType CollisionMath::eval_overlap_collision(const CastResultStruct &res)
{
	if (res.Fraction < 1.0f) {
		return BOTH;
	} else {
		if (res.StartBad) {
			return NEG;
		} else {
			return POS;
		}
	}
}

inline CollisionMath::OverlapType CollisionMath::Overlap_Test(const AABoxClass &box, const Vector3 &point)
{
	if (WWMath::Fabs(point.X - box.Center.X) > box.Extent.X) return POS;
	if (WWMath::Fabs(point.Y - box.Center.Y) > box.Extent.Y) return POS;
	if (WWMath::Fabs(point.Z - box.Center.Z) > box.Extent.Z) return POS;

	return NEG;
}

// The projection is the sum of the absolute values of the projections of the three extents.
inline float AABoxClass::Project_To_Axis(const Vector3 &axis) const
{
	float x = Extent[0] * axis[0];
	float y = Extent[1] * axis[1];
	float z = Extent[2] * axis[2];

	return (WWMath::Fabs(x) + WWMath::Fabs(y) + WWMath::Fabs(z));
}

inline float OBBoxClass::Project_To_Axis(const Vector3 &axis) const
{
	float x = Extent[0] * Vector3::Dot_Product(axis, Vector3(Basis[0][0], Basis[1][0], Basis[2][0]));
	float y = Extent[1] * Vector3::Dot_Product(axis, Vector3(Basis[0][1], Basis[1][1], Basis[2][1]));
	float z = Extent[2] * Vector3::Dot_Product(axis, Vector3(Basis[0][2], Basis[1][2], Basis[2][2]));

	return (WWMath::Fabs(x) + WWMath::Fabs(y) + WWMath::Fabs(z));
}

inline OBBoxClass::OBBoxClass(const Vector3 &center, const Vector3 &extent) :
	Basis(1),
	Center(center),
	Extent(extent)
{
}

// The output may be the input; the input is copied first then.
inline void Matrix3::Rotate_Vector(const Matrix3 &A, const Vector3 &in, Vector3 *out)
{
	Vector3 tmp;
	const Vector3 *v;

	if (out == &in) {
		tmp = in;
		v = &tmp;
	} else {
		v = &in;
	}
	out->X = (A[0][0] * v->X + A[0][1] * v->Y + A[0][2] * v->Z);
	out->Y = (A[1][0] * v->X + A[1][1] * v->Y + A[1][2] * v->Z);
	out->Z = (A[2][0] * v->X + A[2][1] * v->Y + A[2][2] * v->Z);
}

inline void Matrix3::Transpose_Rotate_Vector(const Matrix3 &A, const Vector3 &in, Vector3 *out)
{
	Vector3 tmp;
	const Vector3 *v;

	if (out == &in) {
		tmp = in;
		v = &tmp;
	} else {
		v = &in;
	}
	out->X = (A[0][0] * v->X + A[1][0] * v->Y + A[2][0] * v->Z);
	out->Y = (A[0][1] * v->X + A[1][1] * v->Y + A[2][1] * v->Z);
	out->Z = (A[0][2] * v->X + A[1][2] * v->Y + A[2][2] * v->Z);
}

#endif
