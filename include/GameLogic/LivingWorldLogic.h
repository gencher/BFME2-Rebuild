// LivingWorldLogic.h: the War of the Ring (living world) game logic subsystem. SIZE 0x17C.
//
// Bases, in construction order: SubsystemInterface, Snapshot, seven listener lists (one per listener interface),
// then the building, region and player observer interfaces. MSVC lays the polymorphic bases out first, so the
// three observers sit at +0x10, +0x14 and +0x18 and the lists follow at +0x1C..+0x8B; the members start at +0x8C.
// The constructor builds the region manager, registers the logic with LivingWorldManager and adds the building
// and region observer bases to the two global registries; the destructor reverses that.
#pragma once

#include <list>
#include <map>
#include <set>
#include <stddef.h>
#include <vector>

#include "Apt/AptRef.h"
#include "Common/Coord2D.h"
#include "Common/OwnedPtr.h"
#include "Common/Snapshot.h"
#include "Common/SubsystemInterface.h"
#include "Common/UnicodeString.h"
#include "GameLogic/ListenerList.h"
#include "GameLogic/LivingWorldObservers.h"

class DelayedEventModule;
class LivingWorldArmy;
class LivingWorldBattle;
class LivingWorldAutoResolveSession;
class LivingWorldBuilding;
class LivingWorldBuildPlot;
class LivingWorldMessage;
struct LivingWorldMovieBeacon;
class LivingWorldPlayer;
class LivingWorldRegion;
class LivingWorldRegionManager;
class RegionAwardDispute;
class SpawnArmy;

// A spawn army's id (SpawnArmy +0x4C), saved through XferLivingWorldSpawnArmyID.
enum LivingWorldSpawnArmyID
{
	INVALID_LIVING_WORLD_SPAWN_ARMY_ID = 0
};

// A region victory held back until the turn resolves: who won it, which region and the award flags.
struct DelayedRegionVictory
{
	LivingWorldPlayer *player;	// saved as the player's id (XferDelayedRegionVictories 0x002B9BB7)
	int regionID;
	unsigned int flags;
};

// One finished campaign act as the campaign review lists it: its name, the score it earned and the victory level
// (2 for the best result, 1 for the next, the constructor's 3 until the act is decided).
struct CampaignActResult
{
	UnicodeString m_name;
	Int m_score;
	Int m_victoryLevel;
	CampaignActResult() : m_score(0), m_victoryLevel(3) {}
};

class LivingWorldLogic : public SubsystemInterface, public Snapshot,
	public ListenerList<LivingWorldTurnObserver>,
	public ListenerList<LivingWorldAutoResolveEventObserver>,
	public ListenerList<LivingWorldRTSEventObserver>,
	public ListenerList<LivingWorldLogicObserver>,
	public ListenerList<RegionAwardDisputeObserver>,
	public ListenerList<LivingWorldRetreatObserver>,
	public ListenerList<LivingWorldObserver>,
	public LivingWorldBuildingObserver, public LivingWorldRegionObserver, public LivingWorldPlayerObserver
{
public:
	LivingWorldLogic();
	virtual ~LivingWorldLogic();
	virtual void init();
	virtual void reset();
	virtual void update();

	virtual void loadPostProcess();
	virtual const char *GetSnapshotName() const;
	virtual void xfer(Xfer *xfer);

	// LivingWorldBuildingObserver: a building's upgrades are dropped while the turn's first phase runs.
	virtual void event1_1(LivingWorldBuilding *building);
	// LivingWorldRegionObserver
	virtual void OnRegionChangedOwnership(LivingWorldRegion *region, Int oldOwnerID, Int newOwnerID);
	// LivingWorldPlayerObserver: a defeated player, a unified region, an announcement.
	virtual void event5_0(const LivingWorldPlayer *player);
	virtual void event5_1(const LivingWorldPlayer *player, LivingWorldRegion *region, LivingWorldRegion *other);
	virtual void event5_2(const LivingWorldPlayer *player, const LivingWorldEvaEvent *event, LivingWorldRegion *region);

	// Collect unique team keys for either the active players or all players.
	void collectActiveTeams(_STL::set<int> *teams);
	void collectTeams(_STL::set<int> *teams);
	unsigned int getNumActiveTeams();
	unsigned int getNumTeams();
	SpawnArmy *UseGenericSpawnArmyForPlayer(const AsciiString &armyName, LivingWorldPlayer *player);	// records the player as the army's user
	void spawnCity(SpawnArmy *city);			// a city spawn army becomes a city army without player control
	void StartAutoResolveBattle(LivingWorldBattle *battle);	// the session then runs from update
	void AutoResolveBattle(LivingWorldBattle *battle);		// resolves the battle at once
	void ValidatePlayers();
	bool isSelectionLocked() const;
	Int getRankLevelLimit();			// the initial maximum ring level while selection is locked or outside the campaign rules, else the game logic's limit
	Int validateArmyMoveToArmy(LivingWorldArmy *army, LivingWorldArmy *target);	// the region manager's entry check from the army's region to the target's
	bool rva0051AEEF() const;
	int rva002B2B66();
	void rva002B2955(int regionID, int reinforcements, int arg3, int arg4, int arg5, int arg6, int arg7);
	void rva002B894D(int team);
	void rva002B8984(int team);
	int rva002B3166();	// Pre-increments the id counter at +0xA4 and returns it (plot ids)
	bool rva002B3669();
	bool rva002B4B83();
	LivingWorldPlayer *findPlayer(int id, unsigned int *index);
	LivingWorldPlayer *findPlayer(const AsciiString &name, unsigned int *index);
	LivingWorldPlayer *GetPlayerAtIndex(int index);
	void RemovePlayer(LivingWorldPlayer *player);
	void removePlayerByID(int id);
	LivingWorldRegion *getBattleRegion();
	LivingWorldRegionManager *getRegionManager() const { return m_regionManager; }
	int getBattleRegionIndex() const { return m_battleRegionIndex; }
	void updateBattleMarkers();
	void requestEndGame(int arg);
	void hideEndGame();
	Bool findRegionContaining(Int key);	// forwards a non-zero key to the region manager's search (Object::onDie passes its living-world key)
	LivingWorldRegion *getRegionByID(int id);
	LivingWorldArmy *findPlayerArmy(int id);
	LivingWorldArmy *findCityArmy(int id);
	LivingWorldArmy *findArmy(int id);
	LivingWorldArmy *rva002B4948(LivingWorldPlayer *owner, LivingWorldRegion *region, LivingWorldArmy *exclude);
	void scheduleNullable(LivingWorldRegion *region, LivingWorldPlayer *player);
	bool hasUnresolvedDisputeFor(const LivingWorldPlayer *player);
	int getNumHumanPlayers(bool includeEliminated);
	void setLocalPlayer(LivingWorldPlayer *player);
	void cycleLocalPlayer();
	bool isArmySelectable(LivingWorldArmy *army);	// the local player may select and order the army now
	Bool canExchangeArmyMembers(LivingWorldArmy *army, LivingWorldArmy *other);	// two of a player's armies in the first phase, as the tutorial allows
	// The local player may build on the plot, or give orders to the building, in the first phase.
	Bool canBuildOnPlot(LivingWorldBuildPlot *plot);
	Bool canOrderBuilding(LivingWorldBuilding *building);
	Bool getAlliesShareControl() const { return m_alliesShareControl; }
	Bool isCampaignAdvancePending() const { return m_campaignAdvancePending; }
	Bool hasQueuedMessages() const { return !m_messages.empty(); }
	Int allocateArmyID() { return ++m_nextArmyID; }
	void setCampaignAdvancePending(Bool pending) { m_campaignAdvancePending = pending; }
	void refreshLocalArmies();
	void destroyArmy(LivingWorldArmy *army);
	void processArmyDestroyList();
	bool IsCurrentTurnPhaseFinished();
	bool rva002B3740();
	int getCampaignVictoryLevel();
	bool AdvanceTurnPhase();
	void MarkTroopForUpgrades(int entryID, LivingWorldArmy *army, const LivingWorldBuilding *armory);	// 0x002B3FD3
	void CancelTroopUpgrades(int entryID, LivingWorldArmy *army);	// 0x002B4026
	// Starts a battle the way its players chose: method bit 2 auto-resolves it, bit 8 loads the real-time
	// battle; either way the human players' choices are cleared first.
	void resolveBattle(UnsignedInt method, LivingWorldBattle *battle);
	Bool rva002B89E1(LivingWorldBattle *battle);	// (loads the battle as a real-time battle)

	int getTotalCampaignScore();
	Int getStartingCashRTS();
	Bool EndTurn();
	void UpdateTurnPhase();				// lets the AI players order, advances the phase when it is done, ends the turn
	void endArmyTurns();

	// Turn phase work (CheckTurnPhaseTransitions runs these when the phase changes).
	void focusOnPlayerHomeRegion(LivingWorldPlayer *player);
	void startArmyMovement();
	void mergeArmiesInRegions();
	void moveArmies();
	void processDelayedRegionVictories();
	void checkVictoryConditions();
	void AutoMarkUnitsForUpgrades();
	void AdjustArmyTargetLocations();
	void CheckHeadToHeadBattles();
	void PrepareRetreats();
	int getStartingMoney();
	Bool hasNoPlayers();
	void addArmy(LivingWorldArmy *army);
	void queueArmyForDestruction(LivingWorldArmy *army);
	void addDelayedEvent(DelayedEventModule *event);
	void destroyArmyByID(Int id);
	Bool canLocalPlayerControl(Int playerID);
	Bool isArmyRetreating(LivingWorldArmy *army);
	Bool isAnyArmyInTransit();
	Bool isMessageModal();				// the message on screen holds the turn
	AptRef<LivingWorldMessage> peekMessage();		// the first queued message, null when none waits
	void showNextMessage();				// shows the first queued message and makes it current
	void updateMessages();				// drops a finished current message and shows the next
	Bool WillPlayerBeEliminatedIfHeOrSheLosesThisRegion(Int playerID, Int regionID);	// the region is the player's home
	Bool isMovementPhaseIdle();			// a movement phase with no message showing or queued
	Bool allRetreatsResolved();			// every retreating army has its move under way
	Bool localRetreatsResolved();			// the same for the local player's retreating armies
	Bool IsLocalPlayerAllowedToEndPhase();
	Bool requestEndPhase();				// sends MSG_LW_DONE_PHASE for the local player when it may end the phase
	void setupBattleMission();			// passes the battle region's map and opening to the game logic
	DelayedEventModule *findDelayedEvent(Int type);
	Bool hasDelayedEventOfType(Int typeMask);		// a running delayed event's type bit is in the mask
	Bool canIssueOrders();				// an order phase without battles, camera moves, alerts or type-4 events
	void captureRegion(LivingWorldRegion *region, LivingWorldPlayer *player, Bool quiet);
	void awardRegion(LivingWorldRegion *region, LivingWorldPlayer *player);
	void awardRegionIfValid(LivingWorldRegion *region, LivingWorldPlayer *player);

	// The planning phase's time limit (the game rule at index 6, in seconds), outside battles and tutorials.
	Bool isPhaseTimed();
	Int getPhaseTimeLimitFrames();
	UnsignedInt getPhaseTimeLimitSeconds();
	Int GetTimeAllowedForCurrentPhaseInFrames();		// what is left of the limit
	UnsignedInt getPhaseSecondsLeft();
	Bool GetTimeRemainingForCurrentPhaseInFrames();		// true once a timed phase has run out (UpdateTurnPhase tests al)
	void moveArmy(LivingWorldArmy *army, LivingWorldRegion *region, Coord2D position, Int flags);
	// A player's move order: in the order phases, an army outside any region goes straight to the target; one
	// inside a region must be allowed to enter it, is halted, and then moves when the target is another region.
	void armyMoveRequest(LivingWorldArmy *army, LivingWorldRegion *region, const Coord2D *position, Int flags);
	Coord2D AdjustArmyMoveTargetPos(LivingWorldRegion *region, const Coord2D *position);	// the position, or the region's centre when it lies outside the region
	Bool canArmyEnterRegion(LivingWorldArmy *army, LivingWorldRegion *region);	// the region manager's entry check (0 or 1) and the tutorial's
	Bool canOrderArmy(LivingWorldArmy *army);			// the running tutorial allows orders for the army
	void haltArmy(LivingWorldArmy *army, Int flags);		// an army the tutorial lets us order stops where it is
	void moveArmyToRegion(LivingWorldArmy *army, LivingWorldRegion *region, Int flags);	// the local player, or an ally while allies share control
	Bool hasUnresolvedDisputes() const;
	void addActResult(CampaignActResult result);
	void getCampaignSideText(AsciiString *text);

	// Campaign movie beacons: a campaign act places one; playing it removes it and may queue the next act.
	LivingWorldMovieBeacon *findMovieBeacon(Int id) const;
	LivingWorldMovieBeacon *findMovieBeacon(const AsciiString &eventName);
	void removeMovieBeacon(LivingWorldMovieBeacon *beacon);
	void removeMovieBeacon(const AsciiString &eventName);
	void playMovieBeacon(LivingWorldMovieBeacon *beacon);

	// Fresh ids for the objects the campaign creates; each counter is saved with the logic.
	Int allocateBuildingID();
	Int allocateSpawnArmyID();
	Int allocatePlayerID();

	// Empty the containers the logic owns.
	void deleteAllPlayers();
	void deleteCityArmies();
	void clearArmies();
	void deleteDelayedEvents();
	void deleteQueuedDelayedEvents();
	// Save games: the campaign state follows the id counters when a War of the Ring game runs.
	UnsignedInt loadCampaignState(Xfer *xfer);		// returns the version it read
	void xferCampaignState(Xfer *xfer);			// the turn state, players, armies, delayed victories and disputes (version 7)
	void startCampaign();					// empties the logic's containers and marks a War of the Ring game as running
	void XferPlayers(Xfer *xfer);
	void xferArmyIDs(Xfer *xfer, _STL::vector<LivingWorldArmy *> *armies);	// 0x002B8D06: the armies as ids, found again on load
	void xferDelayedEvents(Xfer *xfer, _STL::vector<DelayedEventModule *> *events);	// each event's type, then the event
	void xferActResults(Xfer *xfer);			// the finished acts: name, score, victory level
	void XferDelayedRegionVictories(Xfer *xfer);		// each held victory as player id, region id and flags
	void xferRegionAwardDisputes(Xfer *xfer);		// the disputes keyed by region id; loading replaces them
	void saveCampaignState(Xfer *xfer);
	void scheduleLoadGameParchmentFade();			// queues the two parchment map fades a loaded campaign game plays
	void activateQueuedDelayedEvents();		// the queued delayed events replace the running ones, which are deleted
	void removeMovieBeacons();
	void deleteRegionAwardDisputes();

	bool isTutorialRunning();			// a War of the Ring game runs and its campaign has a tutorial
	void stopAlertTimer();
	void startAlertTimer();

	_STL::vector<LivingWorldPlayer *> m_players;				// +0x8C
	LivingWorldPlayer *m_localPlayer;						// +0x98
	Int m_nextArmyID;								// +0x9C
	Int m_nextBuildingID;								// +0xA0
	Int m_nextBuildPlotID;								// +0xA4
	Int m_nextSpawnArmyID;								// +0xA8, saved through XferLivingWorldSpawnArmyID
	Int m_nextPlayerID;								// +0xAC, -1 before the first player
	LivingWorldRegionManager *m_regionManager;					// +0xB0
	bool m_flagB4;									// +0xB4: a War of the Ring game is running
	bool m_flagB5;									// +0xB5
	bool m_flagB6;									// +0xB6
	int m_battleRegionIndex;							// +0xB8
	_STL::vector<LivingWorldMovieBeacon *> m_movieBeacons;				// +0xBC
	Bool m_campaignAdvancePending;							// +0xC8
	Bool m_hasCampaignState;							// +0xC9: saved with the game
	_STL::vector<DelayedEventModule *> m_delayedEvents;				// +0xCC
	_STL::vector<DelayedEventModule *> m_queuedDelayedEvents;			// +0xD8
	Int m_alertSoundDelay;								// +0xE4
	Bool m_alertTimerActive;							// +0xE8
	Bool m_lastConquestScriptless;							// +0xE9, the last captured region ran no act script
	Int m_difficulty;								// +0xEC, saved through XferGameDifficulty
	_STL::list<CampaignActResult> m_actResults;					// +0xF0
	int m_turnPhase;								// +0xF4
	int m_previousTurnPhase;							// +0xF8, -1 before the first transition
	int m_turn;									// +0xFC
	unsigned int m_frame;								// +0x100
	unsigned int m_phaseStartFrame;							// +0x104
	Bool m_localPlayerHasBattles;							// +0x108
	Bool m_localPlayerHasDisputes;							// +0x109
	Bool m_endPhaseRequested;							// +0x10A
	Bool m_alliesShareControl;							// +0x10B
	_STL::vector<LivingWorldArmy *> m_armies;					// +0x10C
	_STL::vector<LivingWorldArmy *> m_armyDestroyList;				// +0x118
	_STL::vector<LivingWorldArmy *> m_cityArmies;					// +0x124
	_STL::map<int, RegionAwardDispute *> m_regionAwardDisputes;			// +0x130
	_STL::multimap<LivingWorldSpawnArmyID, Int> m_genericSpawnArmyUsers;		// +0x13C: generic spawn army to player id
	_STL::vector<DelayedRegionVictory> m_delayedRegionVictories;			// +0x148
	_STL::vector<AptRef<LivingWorldMessage> > m_messages;				// +0x154
	AptRef<LivingWorldMessage> m_currentMessage;					// +0x160
	UnsignedInt m_gameOverExitFrame;						// +0x164
	Bool m_gameOver;								// +0x168
	Bool m_alertTimerWaiting;							// +0x169
	Int m_alertTimerFrames;								// +0x16C
	Int m_unusedCount;								// +0x170, only the constructor writes it
	Bool m_exitRequested;								// +0x174
	Bool m_leavingGame;								// +0x175
	Bool m_soloWarningSent;								// +0x176
	Bool m_allyWarningSent;								// +0x177
	OwnedPtr<LivingWorldAutoResolveSession> m_autoResolveSession;			// +0x178
private:
	void AddDelayedRegionVictory(LivingWorldRegion *region, LivingWorldPlayer *player, unsigned int flags);	// 0x002B9B42
	void CheckTurnPhaseTransitions();
};

typedef char LivingWorldLogicSizeCheck[sizeof(LivingWorldLogic) == 0x17C ? 1 : -1];
typedef char LivingWorldLogicPlayersOffset[offsetof(LivingWorldLogic, m_players) == 0x8C ? 1 : -1];
typedef char LivingWorldLogicTurnOffset[offsetof(LivingWorldLogic, m_turn) == 0xFC ? 1 : -1];
typedef char LivingWorldLogicAutoResolveOffset[offsetof(LivingWorldLogic, m_autoResolveSession) == 0x178 ? 1 : -1];

extern LivingWorldLogic *TheLivingWorldLogic;

// The army's troop may be disbanded: it exists, the tutorial allows it, it is not already disbanding and it is no hero.
Bool CanDisbandArmyMember(LivingWorldArmy *army, Int entryID);

// Advances the campaign to its next act once the movie that requested it has played.
void continueCampaignAfterMovie();
Bool startNextCampaignAct();
