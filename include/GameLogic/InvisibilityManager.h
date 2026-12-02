#pragma once
class Object;
class Xfer;
#include "Common/GameType.h"
#include "Common/Snapshot.h"
// GameLogic+0x178's manager, named by its retail snapshot string ("InvisibilityManager", VA 0x00BEE034).
// Target facts:
//  - SIZE 0x18: GameLogic::init 0x00243EE7 allocates 0x18 and calls the constructor 0x00243177, which
//    stores the Snapshot table 0x00BEE024 and constructs a map at +4; 0x0043821C (also called by init)
//    sets +0x10 (Real) and clears +0x14.
//  - Snapshot table 0x00BEE024: deleting dtor 0x002431AF, the shared empty loadPostProcess 0x000B3FD0,
//    GetSnapshotName 0x002431A9, xfer 0x0043A047. The destructor 0x004398D8 clears and destroys the map.
//  - GameLogic's destructor 0x00243BA0 deletes it through slot 0.
class InvisibilityManager : public Snapshot
{
public:
 virtual ~InvisibilityManager(); // 0x004398D8
 void reset(); // 0x00439920 (map placeholder ?rva00439920@Rva00439920): GameLogic::reset 0x002442A4 calls it; clears the map, restores +0x10 and clears +0x14
 bool detected(Object *,Object *,int,int); // 0x00439E0C
 void rva00439CF7(Object *object,int duration,const void *nugget); // 0x00439CF7 (the map spells the class Rva00439CF7; InvisibilitySpecialPower::doSpecialPowerAtObject 0x004C2419 calls it on TheGameLogic+0x178)

protected:
 virtual void loadPostProcess() {}	// slot 1, the shared empty body 0x000B3FD0
 virtual const char *GetSnapshotName() const { return "InvisibilityManager"; }	// slot 2, 0x002431A9
 virtual void xfer(Xfer *xfer);	// slot 3, 0x0043A047

private:
 UnsignedByte m_unk0x04[0xC];	// +0x04 a map keyed by Int (operator[] 0x00439C73); its value type is not recovered
 Real m_unk0x10;	// +0x10 (0x0043821C)
 Int m_unk0x14;	// +0x14 (0x0043821C)
};
// SIZE 0x18
