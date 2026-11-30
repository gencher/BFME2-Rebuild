// Portions derived from Command & Conquer Generals and Command & Conquer Generals Zero Hour, (c) Electronic Arts Inc., GPL-3.0-or-later; see LICENSE and NOTICE.
// W3DWaypointBuffer.h: draw buffer for the waypoint paths of selected units (Zero Hour's W3DDevice/GameClient/W3DWaypointBuffer.h).
//
// Target facts (retail game.dat 1.06, RVAs):
//  - The constructor 0x000DFCD5 stores the waypoint node render object at +0, the segmented line at +4 and the line texture handle at +8.
//  - The destructor 0x000DFDD9 releases the node object and the line, then the texture handle.
#pragma once
#ifndef BFME2_W3DWAYPOINTBUFFER_H
#define BFME2_W3DWAYPOINTBUFFER_H

#include "WW3D2/TextureAsset.h"

class RenderObjClass;
class SegmentedLineClass;

class W3DWaypointBuffer
{
public:
	W3DWaypointBuffer();
	~W3DWaypointBuffer();

	RenderObjClass *m_waypointNodeRobj;	// +0x00
	SegmentedLineClass *m_line;			// +0x04
	TextureAsset m_texture;				// +0x08
};

#endif
