#pragma once

#include "Common/GameType.h"
#include "Common/Vector.h"
#include "Common/Snapshot.h"
#include "Common/SubsystemInterface.h"
#include "GameLogic/SkirmishAI/SkirmishAI.h"

class GateOpenBehaviorList;
class Object;
class Player;
class Team;
class TeamPrototype;

// The map still spells this class Rva002A8AB1Record.
class SkirmishAI;
typedef SkirmishAI Rva002A8AB1Record;

struct Rva002A8F24Record
{
    // The AI's tracked units: a list of object IDs at +0x04 (W3DDisplay's skirmish AI stats count it through the
    // shared size COMDAT 0x002BEDAB and fetch each object through 0x0025BFF8).
    class UnitList
    {
    public:
        unsigned int getCount() const;  // 0x002BEDAB (the size of the ID list; the COMDAT the map names hash_map::bucket_count)
        Object *getObject(int index);   // 0x0025BFF8: the object of the index'th ID
    private:
        int m_unk0x00;
        _STL::vector<ObjectID> m_ids;   // +0x04
    };

    // ScoreKeeper::updateFrame (0x0039D1F1) adds this field to the
    // player's frame money after following the +0x0C pointer.
    struct ScoreMoneySource
    {
        unsigned int getFarmCount() const;  // the same size COMDAT 0x002BEDAB on the record's list at +0x04
        unsigned char m_unk0x00[0x14];
        int m_moneyForScore;
    };

    UnitList *m_units;                  // +0x00
    unsigned char m_unk0x04[0x8];
    ScoreMoneySource *m_scoreMoneySource;
};

// Construction puts SubsystemInterface first and Snapshot at +0xC.
// GetSnapshotName returns the subsystem's class name.
class SkirmishAIManager : public SubsystemInterface, public Snapshot
{
public:
    SkirmishAIManager();
    virtual ~SkirmishAIManager();

    virtual void init() {}
    virtual void reset();
    virtual void update();

    void UnRegister(Object *object);
    void rva002A9365(Object *object);
    void rva002A95F9();	// 0x002A95F9 (GameLogic's new-game step 0x00248278 calls it after the players' newMap)
    Rva002A8F24Record *rva002A8F24(Player *player);
    Rva002A8AB1Record *rva002A8AB1(Player *player);

    unsigned char m_unk0x010[0x840];
    float m_aiRevivalCostDiscountLimit;
    float m_aiRevivalTimeDiscountLimit;
    unsigned char m_unk0x858[0x8];
    // Player::setPlayerType also creates AI for non-computer skirmish players when set.
    bool m_forceSkirmishPlayerAI;
    unsigned char m_unk0x861[0xDF];
    // Created by the manager and used by GateOpenAndCloseBehavior.
    GateOpenBehaviorList *m_gateList;

protected:
    virtual void loadPostProcess() {}
    virtual const char *GetSnapshotName() const;
    virtual void xfer(Xfer *xfer);
};

// GameEngine allocates this exact size before calling the constructor.
typedef char SkirmishAIManagerSizeCheck[sizeof(SkirmishAIManager) == 0x944 ? 1 : -1];

extern SkirmishAIManager *TheSkirmishAIManager;
