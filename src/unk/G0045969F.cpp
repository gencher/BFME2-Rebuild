// Generated from the ledger; map snapshot c591f7146f88c8a8248ebb8ae22f0c978c22aed463db64e05ef57ff0dfae99cc
// object=G0045969F name-evidence=invented
// Extents and edges are hypotheses; byte verification alone does not establish original TU boundaries.
#include "GameClient/Drawable.h"
#include "GameLogic/Object.h"
#include "GameLogic/Module/AIUpdate.h"
#include "GameLogic/Module/ClickReactionBehavior.h"

// FUNCTION: BFME2 0x0045969F size=90 name=?update@ClickReactionBehavior@@UAEHXZ evidence=X:proven (vtable) tier=B hypothesis:mm1-gap-unit
// Lets the click count fall by one a frame and ends the reaction when its time is over or the unit has something to do.
UpdateSleepTime ClickReactionBehavior::update()
{
	Drawable *draw = getObject()->getDrawable();
	AIUpdateInterface *ai = getObject()->getAIUpdateInterface();
	if (draw != NULL && ai != NULL)
	{
		if (m_unk0x24 > 0)
			--m_unk0x24;
		if (m_unk0x28 > 0)
		{
			--m_unk0x28;
			if (m_unk0x28 == 0 || !ai->isIdle())
			{
				rva00459864(true);
				m_unk0x28 = 0;
			}
		}
		return UPDATE_SLEEP_NONE;
	}
	return UPDATE_SLEEP_FOREVER;
}
