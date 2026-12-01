// LivingWorldMovieBeacon.h: a map beacon a campaign act places to start a movie (SIZE 0x18). LivingWorldLogic
// numbers it from the region manager's beacon counter, asks LivingWorldManager for the beacon object and keeps
// it in its beacon vector until the act removes it by event name.
#pragma once
#ifndef BFME2_LIVINGWORLDMOVIEBEACON_H
#define BFME2_LIVINGWORLDMOVIEBEACON_H

#include "Common/AsciiString.h"
#include "Common/Coord2D.h"
#include "Common/Xfer.h"

struct LivingWorldMovieBeacon
{
	LivingWorldMovieBeacon() {}		// loadCampaignState news one (0x18 bytes) before reading it back
	LivingWorldMovieBeacon(const Coord2D &position, Int id, const AsciiString &movieName, Bool playNextActAfterMovie,
		const AsciiString &eventName)
		: m_position(position), m_id(id), m_movieName(movieName), m_eventName(eventName),
		  m_playNextActAfterMovie(playNextActAfterMovie)
	{
	}

	// Saved with the campaign state (LivingWorldLogic::saveCampaignState); called, not expanded (copy 0x002B22AF).
	void xfer(Xfer *xfer)
	{
		*xfer == m_position;
		*xfer == m_id;
		*xfer == m_movieName;
		*xfer == m_eventName;
		*xfer == m_playNextActAfterMovie;
	}

	Coord2D m_position;			// +0x00
	Int m_id;				// +0x08, the beacon object's id
	AsciiString m_movieName;		// +0x0C
	AsciiString m_eventName;		// +0x10
	Bool m_playNextActAfterMovie;		// +0x14
};

#endif
