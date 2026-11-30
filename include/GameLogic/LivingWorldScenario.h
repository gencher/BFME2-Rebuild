// LivingWorldScenario.h: the living-world scenario object and the view of the owner that holds it.
#pragma once
#ifndef BFME2_LIVINGWORLDSCENARIO_H
#define BFME2_LIVINGWORLDSCENARIO_H

class ScenarioOwnedObjectView
{
public:
	virtual ~ScenarioOwnedObjectView();
};

class ScenarioOwnerView
{
public:
	void replaceScenario(ScenarioOwnedObjectView *scenario);

private:
	char m_reserved[0x1C];
	ScenarioOwnedObjectView *m_owned;
};

#endif
