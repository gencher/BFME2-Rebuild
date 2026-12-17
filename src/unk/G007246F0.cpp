// Portions derived from Command & Conquer Generals and Command & Conquer Generals Zero Hour, (c) Electronic Arts Inc., GPL-3.0-or-later; see LICENSE and NOTICE.
#include "WWMath/colmathinlines.h"
#include "WWMath/AAPlaneClass.h"
#include "WWMath/PlaneClass.h"
#include "WWMath/LineSegClass.h"
#include "WWMath/TriClass.h"
#include "WWMath/SphereClass.h"
#include "WWMath/AABoxClass.h"
#include "WWMath/OBBoxClass.h"
// Generated from the ledger; map snapshot c591f7146f88c8a8248ebb8ae22f0c978c22aed463db64e05ef57ff0dfae99cc
// object=G007246F0 name-evidence=invented
// Extents and edges are hypotheses; byte verification alone does not establish original TU boundaries.
// FUNCTION: BFME2 0x007246F0 size=229 name=?Overlap_Test@CollisionMath@@SA?AW4OverlapType@1@ABVOBBoxClass@@ABVVector3@@@Z evidence=N:ledger tier=B hypothesis:mm1-gap-unit
CollisionMath::OverlapType
CollisionMath::Overlap_Test(const OBBoxClass & box,const Vector3 & point)
{
	// transform point into box coordinate system
	Vector3 localpoint;
	Matrix3::Transpose_Rotate_Vector(box.Basis,(point - box.Center),&localpoint);

	// if the point is outside any of the extents, it is outside the box
	if (WWMath::Fabs(localpoint.X) > box.Extent.X) {
		return OUTSIDE;
	}
	if (WWMath::Fabs(localpoint.Y) > box.Extent.Y) {
		return OUTSIDE;
	}
	if (WWMath::Fabs(localpoint.Z) > box.Extent.Z) {
		return OUTSIDE;
	}
	return INSIDE;
}

// FUNCTION: BFME2 0x007247E0 size=29 name=?Overlap_Test@CollisionMath@@SA?AW4OverlapType@1@ABVAABoxClass@@ABVOBBoxClass@@@Z evidence=N:ledger tier=B hypothesis:mm1-gap-unit
CollisionMath::OverlapType
CollisionMath::Overlap_Test(const AABoxClass & aabox,const OBBoxClass & obbox)
{
	if (CollisionMath::Intersection_Test(aabox,obbox)) {
		return BOTH;	// inside or overlapping
	} else {
		return OUTSIDE;
	}
}

// FUNCTION: BFME2 0x00724800 size=29 name=?Overlap_Test@CollisionMath@@SA?AW4OverlapType@1@ABVOBBoxClass@@ABVAABoxClass@@@Z evidence=N:ledger tier=B hypothesis:mm1-gap-unit
CollisionMath::OverlapType
CollisionMath::Overlap_Test(const OBBoxClass & obbox,const AABoxClass & aabox)
{
	if (CollisionMath::Intersection_Test(obbox,aabox)) {
		return BOTH;	// inside or overlapping
	} else {
		return OUTSIDE;
	}
}

// FUNCTION: BFME2 0x00724820 size=135 name=?Overlap_Test@CollisionMath@@SA?AW4OverlapType@1@ABVOBBoxClass@@ABVLineSegClass@@@Z evidence=N:ledger tier=B hypothesis:mm1-gap-unit
CollisionMath::OverlapType
CollisionMath::Overlap_Test(const OBBoxClass & box,const LineSegClass & line)
{
	CastResultStruct res;
	Collide(line,box,&res);
	return eval_overlap_collision(res);
}

// FUNCTION: BFME2 0x007248B0 size=183 name=?Overlap_Test@CollisionMath@@SA?AW4OverlapType@1@ABVOBBoxClass@@ABVTriClass@@@Z evidence=N:ledger tier=B hypothesis:mm1-gap-unit
CollisionMath::OverlapType
CollisionMath::Overlap_Test(const OBBoxClass & box,const TriClass & tri)
{
	CastResultStruct res;
	Collide(box,Vector3(0,0,0),tri,Vector3(0,0,0),&res);
	return eval_overlap_collision(res);
}

// FUNCTION: BFME2 0x00724970 size=183 name=?Overlap_Test@CollisionMath@@SA?AW4OverlapType@1@ABVOBBoxClass@@0@Z evidence=N:ledger tier=B hypothesis:mm1-gap-unit
CollisionMath::OverlapType
CollisionMath::Overlap_Test(const OBBoxClass & box,const OBBoxClass & box2)
{
	CastResultStruct res;
	Collide(box,Vector3(0,0,0),box2,Vector3(0,0,0),&res);
	return eval_overlap_collision(res);
}

// FUNCTION: BFME2 0x00724A30 size=772 name=?Collide@CollisionMath@@SA_NABVOBBoxClass@@ABVVector3@@ABVPlaneClass@@PAUCastResultStruct@@@Z evidence=N:ledger tier=B hypothesis:mm1-gap-unit
bool CollisionMath::Collide
(
	const OBBoxClass &		box,
	const Vector3 &			move_vector,
	const PlaneClass &		plane,
	CastResultStruct *		result
)
{
	float frac;

	float extent = box.Project_To_Axis(plane.N);
	float dist = Vector3::Dot_Product(plane.N,box.Center) + plane.D;
	float move = Vector3::Dot_Product(plane.N,move_vector);

	if (dist > extent) {
		if (dist + move > extent) {
			// entire move ok!
			frac = 1.0f;
		} else {
			// partial move allowed
			frac = (extent - dist) / move;
		}

	} else if (dist < -extent) {
		if (dist + move < -extent) {
			// entire move ok!
			frac = 1.0f;
		} else {
			// partial move allowed
			frac = (-extent - dist) / move;
		}
	} else {
		result->StartBad = true;
		result->Normal = plane.N;
		return true;
	}

	if (frac < result->Fraction) {
		result->Fraction = frac;
		result->Normal = plane.N;
		if (result->ComputeContactPoint) {

			Vector3 move_dir(move_vector);
			move_dir.Normalize();
			float move_extent = Vector3::Dot_Product(move_dir,box.Extent);
			result->ContactPoint = box.Center + result->Fraction*move_vector  + move_extent*move_dir;

		}
		return true;
	}
	return false;
}
