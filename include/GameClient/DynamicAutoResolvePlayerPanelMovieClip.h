// The auto-resolve player panel's implementation object; only the members the written functions read.
#pragma once
#ifndef BFME2_DYNAMICAUTORESOLVEPLAYERPANELMOVIECLIP_H
#define BFME2_DYNAMICAUTORESOLVEPLAYERPANELMOVIECLIP_H

#include "Common/AsciiString.h"
#include "Common/UnicodeString.h"
#include "GameClient/AptCommandMap.h"

namespace StrategicHUD
{
namespace DynamicAutoResolvePlayerPanelMovieClip
{
class Impl : public DelegateTarget
{
public:
	virtual ~Impl();

	void SetPlayerNameString(const UnicodeString &name);
	void SetPlayerUnitCountString(const UnicodeString &count);

private:
	unsigned int m_level;	// the movie's level, "_level%u"
	AsciiString m_name;		// the panel clip's name inside that level
};
}
}

#endif
