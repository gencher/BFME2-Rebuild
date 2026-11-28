// TaintManagerImpl.h: the taint grid behind BfmeTaintManager.
#pragma once
#ifndef BFME2_TAINTMANAGERIMPL_H
#define BFME2_TAINTMANAGERIMPL_H

#include "Common/GameType.h"
#include "Common/Region3D.h"

struct BfmePointFC
{
	float x;
	float y;
};

class TaintManagerImpl;

// One grid cell: the taint level, a state derived from it, and the owning object.
class BfmeCellFC
{
public:
	BfmeCellFC();
	~BfmeCellFC() {}

	void bfmeUpdate(int amount, bool absolute, int mode);

	unsigned char m_bfmeKind;
	int m_bfmeValue;
	int m_bfmeExtra;
};

// Reports each changed cell to the grid's visitor.
class BfmeRangeUpdaterFC
{
public:
	void operator()(int firstX, int lastX, int y);

	TaintManagerImpl *m_bfmeGrid;
	int m_bfmeAmount;
	int m_bfmeMode;
	bool m_bfmeAbsolute;
};

typedef void (__cdecl *BfmeCellVisitorFC)(int x, int y, unsigned char kind);

void __cdecl bfmeRasterCircleFC(int centerX, int centerY, int radius, BfmeRangeUpdaterFC updater);

class TaintManagerImpl
{
public:
	TaintManagerImpl();
	~TaintManagerImpl();

	void SetExtents(const Region3D *region, Real cellSize);
	void _ReallocCells(Region3D region, Real cellSize);
	void bfmeGetCellRange(BfmeCellFC **first, BfmeCellFC **last, int x1, int x2, int y);
	void ChangeTaintLevel(int x, int y, int radius, int amount, bool absolute, int mode);
	BfmeCellFC *bfmeCellAtWorld(Real worldX, Real worldY) const;

	Region3D m_bfmeRegion;					// +0x00
	Real m_bfmeCellSize;					// +0x18
	Real m_bfmeCellSizeInv;					// +0x1C
	int m_bfmeWidth;						// +0x20
	int m_bfmeHeight;						// +0x24
	BfmeCellFC *m_bfmeCells;				// +0x28
	BfmeCellVisitorFC m_bfmeVisitor;		// +0x2C
};
typedef char TaintManagerImplSize[(sizeof(TaintManagerImpl) == 0x30) ? 1 : -1];

#endif
