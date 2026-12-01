// PlaceTerrainResourceClaimantFeedback.h: the decal and text that follow a terrain resource claimant
// (a building that claims resource terrain) while the player places it.
//
// Target facts: InGameUI keeps the INI parameters at +0x574 (INI table entries
// PlaceTerrainResourceClaimantDecal +0x574, PlaceTerrainResourceClaimantFont +0x578 (parseFontDesc),
// PlaceTerrainResourceClaimantFontColor +0x584); their constructor is out of line. handleBuildPlacements
// allocates the feedback (the constructor takes the parameters, the drawable and the claimant's
// TerrainResourceBehaviorModuleData) and keeps it in an OwnedPtr at InGameUI +0x588; the destructor
// is out of line. The feedback holds its implementation behind one pointer (update forwards to
// Impl::update).
#pragma once
#ifndef BFME2_PLACETERRAINRESOURCECLAIMANTFEEDBACK_H
#define BFME2_PLACETERRAINRESOURCECLAIMANTFEEDBACK_H

#include "Common/AsciiString.h"
#include "Common/GlobalLanguage.h"

class Drawable;
class TerrainResourceBehaviorModuleData;
struct ICoord2D;

struct FeedbackParams
{
	FeedbackParams();

	AsciiString m_decalTexture;			// +0x00 PlaceTerrainResourceClaimantDecal
	FontDesc m_font;					// +0x04 PlaceTerrainResourceClaimantFont
	int m_fontColor;					// +0x10 PlaceTerrainResourceClaimantFontColor
};
// SIZE 0x14
typedef char FeedbackParamsSize[sizeof(FeedbackParams) == 0x14 ? 1 : -1];

class PlaceTerrainResourceClaimantFeedback
{
public:
	PlaceTerrainResourceClaimantFeedback(FeedbackParams *params, Drawable *drawable, const TerrainResourceBehaviorModuleData *data);
	~PlaceTerrainResourceClaimantFeedback();

	void update(ICoord2D *anchor);		// forwards to the implementation
	void draw();

	class Impl;

private:
	Impl *m_impl;
};

#endif
