// PostEffect.h: the full-screen post-processing effects (LookupTablePostEffect derives PostEffect) and the manager that
// holds the active one (the PostEffectsChunk of a map names them).
// Target facts: the manager is 0x20 bytes, created on first use by its getter (the map's Rva00102215Get); its first
// member is the active effect. The manager's apply forwards to the effect's apply, which calls the effect's doApply
// (slot 4) while the effect is enabled. W3DView::draw applies the active effect instead of the glow passes.
#pragma once
#ifndef BFME2_POSTEFFECT_H
#define BFME2_POSTEFFECT_H

#include "Common/GameType.h"

class PostEffect;

class PostEffectManager
{
public:
	Bool hasActiveEffect() const { return m_activeEffect != NULL; }
	void applyActiveEffect();				// applies the active effect when there is one (the map's rva00101EC3)

	PostEffect *m_activeEffect;				// +0x00
};

PostEffectManager *getPostEffectManager();	// creates the manager on first use (the map's Rva00102215Get)

#endif
