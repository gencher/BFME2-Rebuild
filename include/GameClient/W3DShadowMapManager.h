// W3DShadowMapManager.h: the shadow map renderer W3DDisplay drives each frame (the global at VA 0x00DE1FF8;
// the members live in W3DShadowMapManager.cpp). Only the calls W3DDisplay makes are declared.
#pragma once
#ifndef BFME2_W3DSHADOWMAPMANAGER_H
#define BFME2_W3DSHADOWMAPMANAGER_H

class RTS3DScene;

class W3DShadowMapManager
{
public:
	void UpdateShadowMap(RTS3DScene *scene);		// 0x0007DC01: renders the shadow map from the scene
	void beginShadowedRender();					// 0x0007C18E: sets the shadow map up as a texture for the views
	void endShadowedRender();					// 0x0007B6F3: releases it again
};

extern W3DShadowMapManager *TheW3DShadowMapManager;

#endif
