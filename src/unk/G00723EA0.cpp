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
// object=G00723EA0 name-evidence=invented
// Extents and edges are hypotheses; byte verification alone does not establish original TU boundaries.
// FUNCTION: BFME2 0x00723EA0 size=160 name=?Overlap_Test@CollisionMath@@SA?AW4OverlapType@1@ABVAABoxClass@@ABVTriClass@@@Z evidence=N:ledger tier=B hypothesis:mm1-gap-unit
CollisionMath::OverlapType CollisionMath::Overlap_Test(const AABoxClass & box,const TriClass & tri)
{
	CastResultStruct res;
	CollisionMath::Collide(box,Vector3(0,0,0),tri,&res);
	return eval_overlap_collision(res);
}

// FUNCTION: BFME2 0x00723F40 size=635 name=?Collide@CollisionMath@@SA_NABVAABoxClass@@ABVVector3@@ABVPlaneClass@@PAUCastResultStruct@@@Z evidence=N:ledger tier=B hypothesis:mm1-gap-unit
bool CollisionMath::Collide
(
	const AABoxClass &		box,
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
			float move_extent = Vector3::Dot_Product(box.Extent,move_dir);
			result->ContactPoint = box.Center + result->Fraction * move_vector + move_extent * move_dir;
		}
		return true;
	}

	return false;
}
