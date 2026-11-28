// TaintManagerImpl.h: the taint grid behind BfmeTaintManager.
// Layout from the retail constructor and accessors: the 0x30-byte grid holds its region, the
// cell size and its inverse, the cell counts, the 12-byte cell array and the paint visitor.
#pragma once
#ifndef BFME2_TAINTMANAGERIMPL_H
#define BFME2_TAINTMANAGERIMPL_H

#include "Common/GameType.h"
#include "Common/Region3D.h"

// One taint cell: a level byte (0x80 is neutral), the paint class derived from it and the owning mode.
class BfmeCellFC
{
public:
	BfmeCellFC() : m_kind(0x80), m_value(0), m_mode(-1) {}
	~BfmeCellFC() {}

	void bfmeUpdate(int amount, bool absolute, int mode);

	unsigned char m_kind;
	int m_value;
	int m_mode;
};

class BfmeRangeUpdaterFC;

class TaintManagerImpl
{
public:
	TaintManagerImpl();
	~TaintManagerImpl();

	void SetExtents(const Region3D *region, Real cellSize);
	void ChangeTaintLevel(int x, int y, int radius, int amount, bool absolute, int mode);
	BfmeCellFC *bfmeCellAtWorld(Real worldX, Real worldY) const;
	void bfmeGetCellRange(BfmeCellFC **first, BfmeCellFC **last, int x1, int x2, int y);
	void _ReallocCells(Region3D region, Real cellSize);

	Region3D m_region;
	Real m_cellSize;
	Real m_cellSizeInv;
	int m_width;
	int m_height;
	BfmeCellFC *m_cells;
	void (*m_visitor)(int, int, int);
};
typedef char TaintManagerImplSize[sizeof(TaintManagerImpl) == 0x30 ? 1 : -1];

class BfmeRangeUpdaterFC
{
public:
	void operator()(int firstX, int lastX, int y);

	TaintManagerImpl *m_grid;
	int m_amount;
	int m_mode;
	bool m_absolute;
};

void bfmeRasterCircleFC(int centerX, int centerY, const int radius, BfmeRangeUpdaterFC updater);

#endif
