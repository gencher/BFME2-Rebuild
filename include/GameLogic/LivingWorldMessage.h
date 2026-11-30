// LivingWorldMessage.h: a pop-up message of the War of the Ring map (ally or enemy defeated, region unified and
// the like). LivingWorldLogic queues them as reference-counted handles and shows one at a time.
#pragma once
#ifndef BFME2_LIVINGWORLDMESSAGE_H
#define BFME2_LIVINGWORLDMESSAGE_H

#include "Apt/AptRef.h"

class LivingWorldMessage : public AptRefTarget
{
public:
	virtual ~LivingWorldMessage();
};

#endif
