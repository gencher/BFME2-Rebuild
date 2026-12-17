// Portions derived from Command & Conquer Generals and Command & Conquer Generals Zero Hour, (c) Electronic Arts Inc., GPL-3.0-or-later; see LICENSE and NOTICE.
#include "WWMath/colmathinlines.h"
#include "WWMath/AAPlaneClass.h"
#include "WWMath/PlaneClass.h"
#include "WWMath/LineSegClass.h"
#include "WWMath/TriClass.h"
#include "WWMath/SphereClass.h"
#include "WWMath/AABoxClass.h"
#include "WWMath/OBBoxClass.h"
#include "WWMath/Vector4.h"

// Generated from the ledger; map snapshot c591f7146f88c8a8248ebb8ae22f0c978c22aed463db64e05ef57ff0dfae99cc
// object=G00714D80 name-evidence=invented
// Extents and edges are hypotheses; byte verification alone does not establish original TU boundaries.
#define WWMATH_EPSILON 0.0001f

// FUNCTION: BFME2 0x00714D80 size=62 name=?Overlap_Test@CollisionMath@@SA?AW4OverlapType@1@ABVAAPlaneClass@@ABVVector3@@@Z evidence=N:ledger tier=B hypothesis:mm1-gap-unit
CollisionMath::OverlapType
CollisionMath::Overlap_Test(const AAPlaneClass & plane,const Vector3 & point)
{
	float delta = point[plane.Normal] - plane.Dist;
	if (delta > COINCIDENCE_EPSILON) {
		return POS;
	}
	if (delta < -COINCIDENCE_EPSILON) {
		return NEG;
	}
	return ON;
}

// FUNCTION: BFME2 0x00714DC0 size=143 name=?Overlap_Test@CollisionMath@@SA?AW4OverlapType@1@ABVAAPlaneClass@@ABVLineSegClass@@@Z evidence=N:ledger tier=B hypothesis:mm1-gap-unit
CollisionMath::OverlapType
CollisionMath::Overlap_Test(const AAPlaneClass & plane,const LineSegClass & line)
{
	int mask = 0;
	mask |= CollisionMath::Overlap_Test(plane,line.P0);
	mask |= CollisionMath::Overlap_Test(plane,line.P1);
	return eval_overlap_mask(mask);
}

// FUNCTION: BFME2 0x00714E50 size=203 name=?Overlap_Test@CollisionMath@@SA?AW4OverlapType@1@ABVAAPlaneClass@@ABVTriClass@@@Z evidence=N:ledger tier=B hypothesis:mm1-gap-unit
CollisionMath::OverlapType
CollisionMath::Overlap_Test(const AAPlaneClass & plane,const TriClass & tri)
{
	int mask = 0;
	mask |= CollisionMath::Overlap_Test(plane,*tri.V[0]);
	mask |= CollisionMath::Overlap_Test(plane,*tri.V[1]);
	mask |= CollisionMath::Overlap_Test(plane,*tri.V[2]);
	return eval_overlap_mask(mask);
}

// FUNCTION: BFME2 0x00714F20 size=53 name=?Overlap_Test@CollisionMath@@SA?AW4OverlapType@1@ABVAAPlaneClass@@ABVSphereClass@@@Z evidence=N:ledger tier=B hypothesis:mm1-gap-unit
CollisionMath::OverlapType
CollisionMath::Overlap_Test(const AAPlaneClass & plane,const SphereClass & sphere)
{
	float delta = sphere.Center[plane.Normal] - plane.Dist;
	if (delta > sphere.Radius) {
		return POS;
	}
	if (delta < sphere.Radius) {
		return NEG;
	}
	return BOTH;
}

// FUNCTION: BFME2 0x00714F60 size=139 name=?Overlap_Test@CollisionMath@@SA?AW4OverlapType@1@ABVAAPlaneClass@@ABVAABoxClass@@@Z evidence=N:ledger tier=B hypothesis:mm1-gap-unit
CollisionMath::OverlapType
CollisionMath::Overlap_Test(const AAPlaneClass & plane,const AABoxClass & box)
{
	float delta;
	int mask = 0;

	// check the 'min' side of the box
	delta = (box.Center[plane.Normal] - box.Extent[plane.Normal]) - plane.Dist;
	if (delta > WWMATH_EPSILON) {
		mask |= POS;
	} else if (delta < -WWMATH_EPSILON) {
		mask |= NEG;
	} else {
		mask |= ON;
	}

	// check the 'max' side of the box
	delta = (box.Center[plane.Normal] + box.Extent[plane.Normal]) - plane.Dist;
	if (delta > WWMATH_EPSILON) {
		mask |= POS;
	} else if (delta < -WWMATH_EPSILON) {
		mask |= NEG;
	} else {
		mask |= ON;
	}

	return eval_overlap_mask(mask);
}

// FUNCTION: BFME2 0x00714FF0 size=207 name=?Overlap_Test@CollisionMath@@SA?AW4OverlapType@1@ABVPlaneClass@@ABVLineSegClass@@@Z evidence=N:ledger tier=B hypothesis:mm1-gap-unit
CollisionMath::OverlapType
CollisionMath::Overlap_Test(const PlaneClass & plane,const LineSegClass & line)
{
	int mask = 0;
	mask |= CollisionMath::Overlap_Test(plane,line.P0);
	mask |= CollisionMath::Overlap_Test(plane,line.P1);
	return eval_overlap_mask(mask);
}

// FUNCTION: BFME2 0x007150C0 size=294 name=?Overlap_Test@CollisionMath@@SA?AW4OverlapType@1@ABVPlaneClass@@ABVTriClass@@@Z evidence=N:ledger tier=B hypothesis:mm1-gap-unit
CollisionMath::OverlapType
CollisionMath::Overlap_Test(const PlaneClass & plane,const TriClass & tri)
{
	int mask = 0;
	mask |= CollisionMath::Overlap_Test(plane,*tri.V[0]);
	mask |= CollisionMath::Overlap_Test(plane,*tri.V[1]);
	mask |= CollisionMath::Overlap_Test(plane,*tri.V[2]);
	return eval_overlap_mask(mask);
}

// FUNCTION: BFME2 0x007151F0 size=85 name=?Overlap_Test@CollisionMath@@SA?AW4OverlapType@1@ABVPlaneClass@@ABVSphereClass@@@Z evidence=N:ledger tier=B hypothesis:mm1-gap-unit
CollisionMath::OverlapType
CollisionMath::Overlap_Test(const PlaneClass & plane,const SphereClass & sphere)
{
	float dist = Vector3::Dot_Product(sphere.Center,plane.N) - plane.D;
	if (dist > sphere.Radius) {
		return POS;
	}
	if (dist < -sphere.Radius) {
		return NEG;
	}
	return BOTH;
}

// FUNCTION: BFME2 0x00715250 size=600 name=?Overlap_Test@CollisionMath@@SA?AW4OverlapType@1@ABVPlaneClass@@ABVOBBoxClass@@@Z evidence=N:ledger tier=B hypothesis:mm1-gap-unit
CollisionMath::OverlapType
CollisionMath::Overlap_Test(const PlaneClass & plane,const OBBoxClass & box)
{
	// rotate the plane normal into box coordinates
	Vector3 local_normal;
	Vector3 posfarpt;
	Vector3 negfarpt;
	Matrix3::Transpose_Rotate_Vector(box.Basis,plane.N,&local_normal);

	get_far_extent(local_normal,box.Extent,&posfarpt);

	// transform the two extreme box coordinates into world space
	Matrix3::Rotate_Vector(box.Basis,posfarpt,&posfarpt);
	negfarpt = -posfarpt;
	posfarpt += box.Center;
	negfarpt += box.Center;

	// overlap test
	if (Overlap_Test(plane,negfarpt) == POS) {
		return POS;
	}
	if (Overlap_Test(plane,posfarpt) == NEG) {
		return NEG;
	}
	return BOTH;
}

// FUNCTION: BFME2 0x007154B0 size=67 name=??_0Vector4@@QAEAAV0@M@Z evidence=N:ledger tier=B hypothesis:mm1-gap-unit
// Retail keeps an uncalled out-of-line copy of the header inline; taking its address emits it.
Vector4 &(Vector4::*Vector4DivideAssign)(Real k) = &Vector4::operator/=;
// FUNCTION: BFME2 0x00715500 size=69 name=?Swap@@YAXAAVVector4@@0@Z evidence=N:ledger tier=B hypothesis:mm1-gap-unit
// Retail keeps an uncalled out-of-line copy of the header inline; taking its address emits it.
void (*Vector4Swap)(Vector4 &a, Vector4 &b) = &Swap;
