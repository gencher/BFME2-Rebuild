// The tree buffer of the height-map renderer (Zero Hour's W3DTreeBuffer on the shared vegetation base).
// Retail facts: the constructor builds 1200 trees of 0xE8 bytes at +0x5C0 (the tree count follows at +0x44540)
// and 64 tree types of 0x5C bytes at +0x44558; the tree type count is at +0x45C58.
#pragma once

#include "Common/GameType.h"
#include "Common/AsciiString.h"
#include "Common/Coord2D.h"
#include "Common/Coord3D.h"
#include "GameClient/W3DVegetationBufferBase.h"
#include "WWMath/Matrix3D.h"
#include "WWMath/SphereClass.h"
#include "WWMath/Vector3.h"

class MeshClass;
class RenderObjClass;
class W3DTreeDrawModuleData;

enum W3DToppleState
{
	TOPPLE_UPRIGHT = 0,
	TOPPLE_FALLING,
	TOPPLE_FOGGED,
	TOPPLE_DOWN
};

enum
{
	W3D_TOPPLE_OPTIONS_NONE = 0,
	W3D_TOPPLE_OPTIONS_NO_BOUNCE = 1,
	W3D_TOPPLE_OPTIONS_NO_FX = 2
};

struct TTree
{
	Vector3 location;				// +0x00 drawing location
	Real scale;					// +0x0C
	Matrix3D transform;				// +0x10 the orientation the map gives the tree
	Int treeType;					// +0x40
	Bool visible;					// +0x44 updated each frame
	SphereClass bounds;				// +0x48
	DrawableID drawableID;				// +0x58
	Int pushAside;					// +0x5C
	Int swayType;					// +0x60
	Int firstIndex;					// +0x64 first vertex in the vertex buffer
	Int bufferNdx;					// +0x68 which vertex buffer the tree is in
	Real m_angularVelocity;				// +0x6C
	Real m_angularAcceleration;			// +0x70
	Coord3D m_toppleDirection;			// +0x74
	W3DToppleState m_toppleState;			// +0x80
	Real m_angularAccumulation;			// +0x84
	Bool m_toppleFXDone;				// +0x88
	UnsignedInt m_options;				// +0x8C
	Matrix3D m_mtx;					// +0x90 the toppled orientation
	UnsignedInt m_sinkFramesLeft;			// +0xC0
	Bool m_bSinking;				// +0xC4
	Int m_morphState;				// +0xC8
	Int m_originalType;				// +0xCC
	Int m_morphType;				// +0xD0
	Int m_morphFramesLeft;				// +0xD4
	RenderObjClass *m_morphFrom;			// +0xD8
	RenderObjClass *m_morphTo;			// +0xDC
	Int m_alpha;					// +0xE0
	Int m_targetAlpha;				// +0xE4
};
// SIZE 0xE8

struct TTreeType
{
	MeshClass *m_mesh;				// +0x00
	Vector3 m_offset;				// +0x04
	SphereClass m_bounds;				// +0x10
	const W3DTreeDrawModuleData *m_data;		// +0x20
	Coord2D m_uvScale[2];				// +0x24
	Coord2D m_uvOffset[2];				// +0x34
	Bool m_doShadow;				// +0x44
	AsciiString m_textureName;			// +0x48
	AsciiString m_modelName;			// +0x4C
	AsciiString m_modelTexture;			// +0x50
	AsciiString m_templateName;			// +0x54
	Int m_morphTreeType;				// +0x58
};
// SIZE 0x5C

class W3DTreeBuffer : public W3DVegetationBufferBase
{
public:
	W3DTreeBuffer();
	virtual ~W3DTreeBuffer();

	void addTree(UnsignedInt id, Coord3D location, Real scale, const Matrix3D *transform, Real randomScaleAmount,
		const W3DTreeDrawModuleData *moduleData, Int kind, const AsciiString &textureName, const AsciiString &templateName);
	Int addTreeType(const AsciiString &modelName, const AsciiString &modelTexture, const void *data, Int kind,
		const AsciiString &textureName, const AsciiString &templateName);
	Int addMorphTreeType(const AsciiString &templateName, Int kind, const AsciiString &textureName);

protected:
	virtual void xfer(Xfer *xfer);

	void loadTreesInVertexAndIndexBuffers();
	void updateVertexBuffer();
	void updateTexture();
	void updateTopplingTree(TTree *tree);

	enum { MAX_TREE_VERTEX = 30000, MAX_TREE_INDEX = 60000, MAX_TREES = 1200, MAX_TYPES = 64, DELETED_TREE_TYPE = -2 };

	TTree m_trees[MAX_TREES];			// +0x5C0
	Int m_numTrees;					// +0x44540
	Bool m_anythingChanged;				// +0x44544 reload the buffers
	Bool m_updateVertices;				// +0x44545 refill the vertices of the loaded trees
	Bool m_treesAdded;				// +0x44546
	_STL::vector<Int> m_unk44548;			// +0x44548
	Bool m_initialized;				// +0x44554
	Bool m_isTerrainPass;				// +0x44555
	Bool m_needToUpdateTexture;			// +0x44556
	TTreeType m_treeTypes[MAX_TYPES];		// +0x44558
	Int m_numTreeTypes;				// +0x45C58
	Bool m_buffersChanged;				// +0x45C5C
	Int m_treeStep;					// +0x45C60
	Bool m_alphaChanged;				// +0x45C64
};
// SIZE 0x45C68
typedef char W3DTreeBufferSize[(sizeof(W3DTreeBuffer) == 0x45C68) ? 1 : -1];
typedef char TTreeSize[(sizeof(TTree) == 0xE8) ? 1 : -1];
typedef char TTreeTypeSize[(sizeof(TTreeType) == 0x5C) ? 1 : -1];
