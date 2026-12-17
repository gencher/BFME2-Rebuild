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
// object=G00723740 name-evidence=invented
// Extents and edges are hypotheses; byte verification alone does not establish original TU boundaries.
// FUNCTION: BFME2 0x00723740 size=140 name=?Intersection_Test@CollisionMath@@SA_NABVAABoxClass@@0@Z evidence=N:ledger tier=B hypothesis:mm1-gap-unit
bool CollisionMath::Intersection_Test(const AABoxClass & box,const AABoxClass & box2)
{
	Vector3 dc = box2.Center - box.Center;

	if (box.Extent.X + box2.Extent.X < WWMath::Fabs(dc.X)) return false;
	if (box.Extent.Y + box2.Extent.Y < WWMath::Fabs(dc.Y)) return false;
	if (box.Extent.Z + box2.Extent.Z < WWMath::Fabs(dc.Z)) return false;
	return true;
}

// FUNCTION: BFME2 0x007237D0 size=151 name=?Overlap_Test@CollisionMath@@SA?AW4OverlapType@1@ABVAABoxClass@@ABVSphereClass@@@Z evidence=N:ledger tier=B hypothesis:mm1-gap-unit
CollisionMath::OverlapType CollisionMath::Overlap_Test(const AABoxClass & box,const SphereClass & sphere)
{
	// TODO: this function seems incorrect.  Not currently using it though
	Vector3 dist = sphere.Center - box.Center;

	Vector3 extent;
	extent.X = box.Extent.X + sphere.Radius;
	extent.Y = box.Extent.Y + sphere.Radius;
	extent.Z = box.Extent.Z + sphere.Radius;

	//
	//	Check to see if the sphere is completely outside the box
	//
	if (WWMath::Fabs(dist.X) > extent.X) return OUTSIDE;
	if (WWMath::Fabs(dist.Y) > extent.Y) return OUTSIDE;
	if (WWMath::Fabs(dist.Z) > extent.Z) return OUTSIDE;

	return INSIDE;
}

// FUNCTION: BFME2 0x00723870 size=790 name=?Overlap_Test@CollisionMath@@SA?AW4OverlapType@1@ABVAABoxClass@@ABVLineSegClass@@@Z evidence=N:ledger tier=B hypothesis:mm1-gap-unit
CollisionMath::OverlapType CollisionMath::Overlap_Test(const AABoxClass & box,const LineSegClass & line)
{
	// If both endpoints are in, return INSIDE
	// If either was inside, return OVERLAPPED
	int inside_point_count = 0;
	if (CollisionMath::Overlap_Test(box,line.P0) == INSIDE) inside_point_count++;
	if (CollisionMath::Overlap_Test(box,line.P1) == INSIDE) inside_point_count++;

	if (inside_point_count == 2) {

		return INSIDE;

	} else if (inside_point_count == 1) {

		return OVERLAPPED;

	} else {

		// Here I'm using the separating axis theorem to test if the line-segment
		// and the box can be separated by a plane.  Any two convex objects that are
		// not intersecting can be separated by a plane defined by either a
		// face normal from one of the objects or the cross-product of an edge from
		// each object.  In the case of an axis-aligned box and a line-segment, we
		// have to check the three coordinate axes and the cross product between
		// each and the direction vector of the line segment.
		//
		// Here is the general test for an arbitrary axis:
		// -----------------------------------------------
		// box_proj = fabs(extent.X*axis.X) + fabs(extent.Y*axis.Y) + fabs(extent.Z*axis.Z)
		// p0_proj = fabs(dot_product(dp0,axis))
		// dp_proj = fabs(dot_product(dp,axis))
		// if (p0_proj > 0) {
		// 	if (p0_proj > box_proj - WWMath::Min(dp_proj,0.0f)) return OUTSIDE;
		// } else {
		// 	if (-p0_proj > box_proj + WWMath::Max(dp_proj,0.0f)) return OUTSIDE;
		// }
		//
		// In practice, there are optimizations you can make on each of the axes that
		// we need to test (see below).

		float box_proj,p0_proj,dp_proj;
		Vector3 dp0;
		Vector3::Subtract(line.P0,box.Center,&dp0);

		// Project box and line onto the x-axis
		// Since I know the axis is the x-axis, just take the x components of each
		// vector instead of doing the dot-product.  The projection of 'dp' is only
		// counted if it points towards the center of the box (i.e. it decreases the
		// chances of them being separated...)
		box_proj = box.Extent.X;
		p0_proj = dp0.X;
		dp_proj = line.DP.X;
		if (p0_proj > 0) {
			if (p0_proj > box_proj - WWMath::Min(dp_proj,0.0f)) return OUTSIDE;
		} else {
			if (-p0_proj > box_proj + WWMath::Max(dp_proj,0.0f)) return OUTSIDE;
		}

		// Project box and line onto the y-axis
		box_proj = box.Extent.Y;
		p0_proj = dp0.Y;
		dp_proj = line.DP.Y;
		if (p0_proj > 0) {
			if (p0_proj > box_proj - WWMath::Min(dp_proj,0.0f)) return OUTSIDE;
		} else {
			if (-p0_proj > box_proj + WWMath::Max(dp_proj,0.0f)) return OUTSIDE;
		}

		// Project box and line onto the z-axis
		box_proj = box.Extent.Z;
		p0_proj = dp0.Z;
		dp_proj = line.DP.Z;
		if (p0_proj > 0) {
			if (p0_proj > box_proj - WWMath::Min(dp_proj,0.0f)) return OUTSIDE;
		} else {
			if (-p0_proj > box_proj + WWMath::Max(dp_proj,0.0f)) return OUTSIDE;
		}

		// Project box and line onto (x cross line)
		// I'm manually optimizing the cross-product and taking advantage of the fact
		// that 'dp' will always project to zero for this axis.
		Vector3 axis;
		axis.Set(0,-line.Dir.Z,line.Dir.Y);	// == (1,0,0) cross (x,y,z)
		box_proj = WWMath::Fabs(axis.Y*box.Extent.Y) + WWMath::Fabs(axis.Z*box.Extent.Z);
		p0_proj = Vector3::Dot_Product(axis,dp0);
		if (WWMath::Fabs(p0_proj) > box_proj) return OUTSIDE;

		// Project box and line onto (y cross line)
		axis.Set(line.Dir.Z,0,-line.Dir.X);	// == (0,1,0) cross (x,y,z)
		box_proj = WWMath::Fabs(axis.X*box.Extent.X) + WWMath::Fabs(axis.Z*box.Extent.Z);
		p0_proj = Vector3::Dot_Product(axis,dp0);
		if (WWMath::Fabs(p0_proj) > box_proj) return OUTSIDE;

		// Project box and line onto (z cross line)
		axis.Set(-line.Dir.Y,line.Dir.X,0);	// == (0,0,1) cross (x,y,z)
		box_proj = WWMath::Fabs(axis.X*box.Extent.X) + WWMath::Fabs(axis.Y*box.Extent.Y);
		p0_proj = Vector3::Dot_Product(axis,dp0);
		if (WWMath::Fabs(p0_proj) > box_proj) return OUTSIDE;

	}
	return OVERLAPPED;
}
