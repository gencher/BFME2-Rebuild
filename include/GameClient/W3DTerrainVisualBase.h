// W3DTerrainVisualBase.h: the ledger's owner of a folded save-game transfer body that stores only the
// version pair (1, 1). Only that body is declared; the other Snapshot slots stay pure.
#pragma once
#ifndef BFME2_W3DTERRAINVISUALBASE_H
#define BFME2_W3DTERRAINVISUALBASE_H

#include "Common/Snapshot.h"

class Xfer;

class W3DTerrainVisualBase : public Snapshot
{
protected:
	virtual void xfer(Xfer *xfer);
};

#endif
