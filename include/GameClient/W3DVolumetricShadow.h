// Portions derived from Command & Conquer Generals Zero Hour, (c) Electronic Arts Inc., GPL-3.0-or-later; see LICENSE and NOTICE.
// W3DVolumetricShadow.h: stencil-volume shadows cast by animated or static models (Zero Hour's W3DVolumetricShadow.h).
// Target facts (retail game.dat): one shadow light (MAX_SHADOW_LIGHTS 1) and 160 meshes per model. The instance starts with
// Shadow's 0x68 bytes, then m_next +0x68, m_geometry +0x6C, m_robj +0x70, the three scalars +0x74..+0x7C, and the arrays
// m_shadowVolume +0x80, m_shadowVolumeVB +0x300 and m_shadowVolumeIB +0x580 (one pointer per mesh, 0x280 bytes each; the
// destructor 0x000F26DC walks them in that order). Members the written functions do not read keep Zero Hour's names.
#pragma once
#ifndef BFME2_W3DVOLUMETRICSHADOW_H
#define BFME2_W3DVOLUMETRICSHADOW_H

#include "Common/GameType.h"
#include "WW3D2/Shadow.h"
#include "GameClient/W3DBufferManager.h"
#include "GameClient/W3DShadowGeometry.h"
#include "WWMath/Vector3.h"
#include "WWMath/AABoxClass.h"
#include "WWMath/SphereClass.h"
#include "WWMath/Matrix4.h"

#define MAX_SHADOW_LIGHTS 1				// maximum number of shadow-casting lights; only one is supported

class RenderObjClass;
class RenderInfoClass;
class Matrix3D;
class Drawable;
class HashTableClass;
class W3DVolumetricShadow;

// Vertex and index storage of one shadow volume (Zero Hour's file-local Geometry struct).
struct Geometry
{
	Geometry();									// 0x000F0F98
	~Geometry();								// 0x000EFC45

	Int Create(Int numVertices, Int numPolygons);									// 0x000EFB99
	UnsignedShort *GetPolygonIndex(long polyId, short *indexList) const;			// 0x000EFC7A
	Int SetPolygonIndex(long polyId, short *indexList);							// 0x000EFCB7
	const Vector3 *SetVertex(int vertId, const Vector3 *vertex);					// 0x000EFCEE
	void setBoundingBox(const AABoxClass &box) { m_boundingBox = box; }			// 0x000F0FBD
	void setBoundingSphere(const SphereClass &sphere) { m_boundingSphere = sphere; }	// 0x000F0FC5

	Vector3 *m_verts;							// +0x00
	UnsignedShort *m_indices;					// +0x04
	Int m_numPolygon;							// +0x08
	Int m_numVertex;							// +0x0C
	Int m_numActivePolygon;						// +0x10 polygons filled with valid data
	Int m_numActiveVertex;						// +0x14 vertices filled with valid data
	Int m_flags;								// +0x18
	AABoxClass m_boundingBox;					// +0x1C object-space bounds of the volume
	SphereClass m_boundingSphere;
	Int m_visibleState;
};

struct W3DVolumetricShadowRenderTask : public W3DBufferManager::W3DRenderTask
{
	W3DVolumetricShadow *m_parentShadow;		// the casting object this volume belongs to
	UnsignedByte m_meshIndex;					// mesh of the volume within the parent
	UnsignedByte m_lightIndex;					// light of the volume within the parent
};

// The loaded shadow geometries, shared by every caster of one model (a HAnimManagerClass-shaped name table).
class W3DShadowGeometryManager
{
public:
	W3DShadowGeometryManager();
	~W3DShadowGeometryManager();				// 0x000F2797

	Int Load_Geom(RenderObjClass *robj, const char *name);						// 0x000F27D3
	W3DShadowGeometry *Peek_Geom(const char *name);
	Bool Add_Geom(W3DShadowGeometry *geom);

private:
	HashTableClass *GeomPtrTable;
	HashTableClass *MissingGeomTable;
};

class W3DVolumetricShadowManager
{
public:
	W3DVolumetricShadowManager();
	~W3DVolumetricShadowManager();				// 0x000F2ECB
	void reset();
	W3DVolumetricShadow *addShadow(RenderObjClass *robj, Shadow::ShadowTypeInfo *shadowInfo, Drawable *draw);	// 0x000F2BB9
	void removeShadow(W3DVolumetricShadow *shadow);
	void invalidateCachedLightPositions();		// 0x000F0912
	void renderShadows(RenderInfoClass &rinfo);	// 0x000F4AB7
	void ReleaseResources();					// 0x000F0972
	Bool ReAcquireResources();					// 0x000F09E1

protected:
	void renderStencilShadows();				// 0x000F0842

	W3DVolumetricShadow *m_shadowList;
	W3DVolumetricShadowRenderTask *m_dynamicShadowVolumesToRender;
	W3DShadowGeometryManager *m_W3DShadowGeometryManager;
};

class W3DVolumetricShadow : public Shadow
{
	friend class W3DVolumetricShadowManager;

public:
	W3DVolumetricShadow();						// 0x000F1528
	virtual ~W3DVolumetricShadow();				// 0x000F26DC
	virtual void release();						// 0x000F168B

	void addNeighborlessEdges(Int meshIndex, PolyNeighbor *us);					// 0x000F17CA
	void Update(Bool forceUpdate);				// 0x000F4017

protected:
	void SetGeometry(W3DShadowGeometry *geometry);								// 0x000F16B4
	void updateOptimalExtrusionPadding();		// 0x000F1212
	void updateVolumes(Real zoffset);			// 0x000F3D23
	void updateMeshVolume(Int meshIndex, Int lightIndex, const Matrix3D *meshXform, const AABoxClass &meshBox, Real floorZ);	// 0x000F2FFA

	void RenderVolume(Int meshIndex, Int lightIndex);							// 0x000F49D0
	void RenderMeshVolume(Int meshIndex, Int lightIndex, const Matrix3D *meshXform);	// 0x000F200A
	void RenderDynamicMeshVolume(Int meshIndex, Int lightIndex, const Matrix3D *meshXform);	// 0x000F42FF
	void RenderMeshVolumeBounds(Int meshIndex, Int lightIndex, const Matrix3D *meshXform);	// 0x000F2203

	void buildSilhouette(Int meshIndex, Vector3 *lightPosWorld);				// 0x000F2D25
	void addSilhouetteEdge(Int meshIndex, PolyNeighbor *visible, PolyNeighbor *hidden);	// 0x000F1735
	void addSilhouetteIndices(Int meshIndex, Short edgeStart, Short edgeEnd);	// 0x000EFDBB
	Bool allocateSilhouette(Int meshIndex, Int numVertices);					// 0x000F07C3
	void deleteSilhouette(Int meshIndex);										// 0x000F0803
	void resetSilhouette(Int meshIndex);										// 0x000F0832

	void constructVolume(Vector3 *lightPos, Real shadowExtrudeDistance, Int volumeIndex, Int meshIndex);	// 0x000EFDF6
	void constructVolumeVB(Vector3 *lightPosObject, Real shadowExtrudeDistance, Int volumeIndex, Int meshIndex);	// 0x000F0251
	Bool allocateShadowVolume(Int volumeIndex, Int meshIndex, Int numVertices);	// 0x000F185F
	void deleteShadowVolume(Int volumeIndex);									// 0x000F18FD

	W3DVolumetricShadow *m_next;				// +0x68 the manager's list
	W3DShadowGeometry *m_geometry;				// +0x6C
	RenderObjClass *m_robj;						// +0x70 the model casting the shadow
	Real m_shadowLengthScale;					// +0x74
	Real m_robjExtent;							// +0x78 the farthest horizontal reach of the shadow from the object's centre
	Real m_extraExtrusionPadding;				// +0x7C

	Geometry *m_shadowVolume[MAX_SHADOW_LIGHTS][MAX_SHADOW_CASTER_MESHES];							// +0x080
	W3DBufferManager::W3DVertexBufferSlot *m_shadowVolumeVB[MAX_SHADOW_LIGHTS][MAX_SHADOW_CASTER_MESHES];	// +0x300
	W3DBufferManager::W3DIndexBufferSlot *m_shadowVolumeIB[MAX_SHADOW_LIGHTS][MAX_SHADOW_CASTER_MESHES];	// +0x580
	W3DVolumetricShadowRenderTask m_shadowVolumeRenderTask[MAX_SHADOW_LIGHTS][MAX_SHADOW_CASTER_MESHES];	// +0x800
	Int m_shadowVolumeCount[MAX_SHADOW_CASTER_MESHES];						// +0xF80
	Vector3 m_lightPosHistory[MAX_SHADOW_LIGHTS][MAX_SHADOW_CASTER_MESHES];
	Matrix4x4 m_objectXformHistory[MAX_SHADOW_LIGHTS][MAX_SHADOW_CASTER_MESHES];

	Short *m_silhouetteIndex[MAX_SHADOW_CASTER_MESHES];						// silhouette vertex index list; edges occur in pairs
	Short m_numSilhouetteIndices[MAX_SHADOW_CASTER_MESHES];					// edge indices in each silhouette
	Short m_maxSilhouetteEntries[MAX_SHADOW_CASTER_MESHES];					// capacity of each silhouette
	Int m_numIndicesPerMesh[MAX_SHADOW_CASTER_MESHES];
	Bool m_pendingUpdate;						// +0x4900 an Update(true) arrived before the shadow buffers existed
};

#endif
