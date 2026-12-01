// W3DVegetationBufferBase.h: the shared base of the tree and shrub buffers of the height-map renderer.
// Retail facts: its table holds the deleting destructor, pure loadPostProcess, GetSnapshotName, xfer,
// a pure slot and an empty slot; the constructor builds the four buffer vectors at +0x04/+0x10/+0x1C/+0x28,
// two texture holders at +0x40 and +0x68, the hundred sway offsets at +0x90, sets the sway version to -1 and
// takes the frame scale at +0x5BC from the game engine's client frames per logic frame. SIZE 0x5C0.
#pragma once
#ifndef BFME2_W3DVEGETATIONBUFFERBASE_H
#define BFME2_W3DVEGETATIONBUFFERBASE_H

#include <vector>
#include "Common/GameType.h"
#include "Common/Snapshot.h"
#include "WWMath/Vector3.h"

class DX8VertexBufferClass;
class DX8IndexBufferClass;
class Xfer;

class W3DVegetationBufferBase : public Snapshot
{
public:
	W3DVegetationBufferBase();
	virtual ~W3DVegetationBufferBase();

protected:
	virtual const char *GetSnapshotName() const;
	virtual void xfer(Xfer *xfer);

	enum { NUM_SWAY_ENTRIES = 100, MAX_SWAY_TYPES = 10 };

	_STL::vector<DX8VertexBufferClass *> m_vertexBuffers;		// +0x04
	_STL::vector<Int> m_curNumVertices;				// +0x10
	_STL::vector<DX8IndexBufferClass *> m_indexBuffers;		// +0x1C
	_STL::vector<Int> m_curNumIndices;				// +0x28
	UnsignedByte m_unk34[0x5C];					// +0x34 the texture and shader state, not yet recovered
	Vector3 m_swayOffsets[NUM_SWAY_ENTRIES];			// +0x90
	Int m_curSwayVersion;						// +0x540
	Real m_curSwayOffset[MAX_SWAY_TYPES];				// +0x544
	Real m_curSwayStep[MAX_SWAY_TYPES];				// +0x56C
	Real m_curSwayFactor[MAX_SWAY_TYPES];				// +0x594
	Real m_framesPerLogicFrame;					// +0x5BC the game engine's client frames per logic frame
};
// SIZE 0x5C0
typedef char W3DVegetationBufferBaseSize[(sizeof(W3DVegetationBufferBase) == 0x5C0) ? 1 : -1];

#endif
