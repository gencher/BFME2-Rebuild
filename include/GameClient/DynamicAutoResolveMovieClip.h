// DynamicAutoResolveMovieClip.h: the strategic HUD's auto-resolve result movie and the
// implementation that listens to its Apt callbacks.
#pragma once
#ifndef BFME2_DYNAMICAUTORESOLVEMOVIECLIP_H
#define BFME2_DYNAMICAUTORESOLVEMOVIECLIP_H

#include "Common/AsciiString.h"
#include "Common/UnicodeString.h"
#include "GameClient/AptCallbackAdders.h"
#include "GameClient/AptCommandMap.h"

namespace StrategicHUD
{
	class DynamicAutoResolveMovieClip
	{
	public:
		class Impl;

		virtual ~DynamicAutoResolveMovieClip() {}
		virtual void notifyOpen() = 0;
		virtual void notifyClosed() = 0;
		virtual void notifySkipButtonClicked() = 0;
		virtual void notifyAllyPanelLoaded(int index, int level, const AsciiString &name) = 0;
		virtual void notifyAllyPanelUnloaded(int index) = 0;
		virtual void notifyEnemyPanelLoaded(int index, int level, const AsciiString &name) = 0;
		virtual void notifyEnemyPanelUnloaded(int index) = 0;
	};
}

class StrategicHUD::DynamicAutoResolveMovieClip::Impl : public DelegateTarget
{
public:
	typedef void (DynamicAutoResolveMovieClip::*PanelLoaded)(int index, int level, const AsciiString &name);
	typedef void (DynamicAutoResolveMovieClip::*PanelUnloaded)(int index);

	void OnClosed(const char *path);
	void OnSkipButtonClicked(const char *path);
	void OnPanelUnloaded(const char *path, PanelUnloaded notify);
	void OnAllyPanelUnloaded(const char *path);
	void OnEnemyPanelUnloaded(const char *path);
	void OnPanelLoaded(const char *path, PanelLoaded notify);
	void OnAllyPanelLoaded(const char *path);
	void OnEnemyPanelLoaded(const char *path);

private:
	DynamicAutoResolveMovieClip *m_owner;
	int m_level;
	AsciiString m_name;
	UnicodeString m_regionName;
	AptCommandMapAdder m_commandMaps;
	int m_state;
	int m_resultState;
	int m_audioHandle;
};

#endif
