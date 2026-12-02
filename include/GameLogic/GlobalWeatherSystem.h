// The weather subsystem owns the five parsed weather records beginning at +0x30.
// Constructor 0x00318588 installs SubsystemInterface at +0 and Snapshot at +0x0C.
// Its element constructor 0x00318329 clears the reference at +0 and the flag at +4.
// The destructor at 0x0010F149 releases the AudioEventInfoRef's counted pointee.
#pragma once
#ifndef BFME2_GLOBALWEATHERSYSTEM_H
#define BFME2_GLOBALWEATHERSYSTEM_H

#include "Common/AsciiString.h"
#include "Common/AudioEventRef.h"
#include "Common/BitFlags.h"
#include "Common/INI/FieldParse.h"
#include "Common/Snapshot.h"
#include "Common/SubsystemInterface.h"
#include "GameLogic/ObjectFilter.h"

struct WeatherData
{
	AudioEventInfoRef m_weatherSound;								// 0x00
	Bool m_hasLightning;								// 0x04

	static const FieldParse m_fieldParseTable[];
};

typedef char WeatherDataSize[(sizeof(WeatherData) == 8) ? 1 : -1];

class GlobalWeatherSystem : public SubsystemInterface, public Snapshot
{
public:
	GlobalWeatherSystem();
	virtual ~GlobalWeatherSystem();

	virtual void init() {}
	virtual void reset();
	virtual void update();

	static void parseWeatherData(INI *ini);
	void rva003186EE(Int, Int, Int);								// 0x003186EE
	void rva00318719();												// 0x00318719
	void rva00318333(Object *object, Bool flag);
	void rva00318807(Int, Int *, void *, const AsciiString *, const AsciiString *, Int);	// 0x00318807 (the map's placeholder argument types)

protected:
	virtual void loadPostProcess();
	virtual const char *GetSnapshotName() const;
	virtual void xfer(Xfer *xfer);

private:
	Int m_unk0x10;
	Int m_unk0x14;
	Int m_unk0x18;
	ObjectFilter m_filter;							// 0x1C
	AsciiString m_unk0x20;
	Int m_unk0x24;
	Int m_unk0x28;
	Int m_unk0x2C;
	WeatherData m_weather[5];						// 0x30
	BitFlags<11> m_unk0x58;
};

extern GlobalWeatherSystem *TheGlobalWeatherSystem;

#endif /* BFME2_GLOBALWEATHERSYSTEM_H */
