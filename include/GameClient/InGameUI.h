#pragma once
struct FieldParse;
class View;
enum RadiusCursorType;
enum WeaponSlotType;
#include <stddef.h>
#include "Common/SubsystemInterface.h"
#include "Common/Snapshot.h"
#include "Common/Coord2D.h"
#include "Common/Coord3D.h"
#include "Common/PixelRegion.h"
#include "Common/StlList.h"
#include "Common/FreelistPool.h"
#include "Common/GameType.h"
#include "GameClient/InGameNotificationBox.h"
#if defined(_STLPORT_VERSION)
#include <map>
#include <list>
#include <vector>
#endif
#include "GameClient/Mouse.h"
#include "Common/RadiusDecal.h"
#include "Common/UnicodeString.h"
#include "Common/GlobalLanguage.h"
#include "Common/OwnedPtr.h"
#include "Common/ICoord2D.h"
#include "Common/IRegion2D.h"
#include "Common/RGBAColorInt.h"
#include "Common/RandomValue.h"
#include "Common/RadiusDecalTemplate.h"
#include "Common/StlHashMap.h"
#include "Common/STLTypedefs.h"
#include "GameClient/PlaceTerrainResourceClaimantFeedback.h"
#include "GameClient/TerrainResourceClaimDecal.h"
class DisplayString; struct RGBColor;
class Drawable; class Object; class Player; class CommandButton;
class ThingTemplate; class SpecialPowerTemplate; class GameMessage;
class GameWindow; class VideoBuffer; class VideoStreamInterface;
class InGameNotificationBoxMovieClip; class WindowLayout; class IngameNoticeDisplay;
class FloatingTextData; class WorldAnimationData; class MaterialPassClass;
class Overridable; class Anim2DTemplate; class SuperweaponInfo; class INI;
enum LegalBuildCode; enum KindOfType; enum CanAttackResult;
enum SpecialPowerType; enum WorldAnimationOptions;
class NamedTimerInfo; class Anim2D;
// Target ctor2A61A9/dtor2A5B30: SubsystemInterface+0, Snapshot+C,
// InGameNotificationBox+10. Primary table7FD410 has120 slots; secondary
// tables7FD400 (4) and7C7A64 (5). Derived ctor8EF3F starts members at9F0.
// Fields below audited against native ctor
// and INI table7FC338. Names: donor (ZH) where target accesses agree.
// Unknown spans and slot names remain explicit; no include-dependent layout.
class GameClientRandomVariable;
// A help box font setting: the font, size, weight and colour. Size 0x10 (the four help box font getters return one by value
// through the out-of-line copy constructor). InGameUI's constructor builds the four members without FontDesc's out-of-line constructor.
struct HelpBoxFontDesc {
    AsciiString name;   // +0x0 HelpBox<X>Font
    int size;           // +0x4 HelpBox<X>PointSize
    bool bold;          // +0x8 HelpBox<X>Bold
    int color;          // +0xC HelpBox<X>Color
};
class InGameUI : public SubsystemInterface, public Snapshot, public InGameNotificationBox {
public:
    enum SelectionRules { SELECTION_ANY = 0, SELECTION_ALL = 1 };
    // Values from getCanSelectedObjectsAttack 0x0029C779: 1 is the attack action, 14 the rally point action.
    enum ActionType { ACTIONTYPE_ATTACK_OBJECT = 1, ACTIONTYPE_SET_RALLY_POINT = 14 };
    class FormationPreviewDecal;
    // A pooled formation preview piece: a drawable or a decal, and whether a preview uses it now
    // (the pool at +0x590 holds them by template and hands out an unassigned one).
    class FormationPreviewPoolObject {
    public:
        void assign();          // shows the drawable
        void dismiss();         // hides it
        void releaseAssets();   // destroys the drawable and deletes the decal

        Drawable *m_drawable;
        FormationPreviewDecal *m_decal;
        bool m_assigned;
    };
    // One unit of the formation preview: its offset from the anchor and its pooled drawable and decal.
    struct FormationPreviewEntry { int x; int y; FormationPreviewPoolObject *m_pool; };
    // One particle of the Anim2D particle cursor (0x24 bytes; the cursor particle code adds them and
    // moves them: each drifts by its velocity, which its drag scales every frame).
    struct CursorParticle {
        CursorParticle();
        Anim2D *m_anim;              // +0x00
        Coord2D m_position;          // +0x04 screen position
        unsigned int m_expireFrame;  // +0x0C client frame
        unsigned int m_options;      // +0x10
        Coord2D m_velocity;          // +0x14
        Real m_drag;                 // +0x1C
        int m_size;                  // +0x20 ParticleCursorParticleSize
    };
    // A pending particle cursor burst: the client frame it starts and the Anim2D template it shows
    // (addBursts pushes them; the node's value is 8 bytes).
    struct ParticleCursorBurst {
        unsigned int m_frame;
        AsciiString m_anim2DName;
    };
    // The Anim2D particle cursor (GlobalData's ParticleCursor* settings): the random variables a burst
    // draws from, the bursts still to start and the cursor position they were last spawned at.
    // Set by setVariables, fed by addBursts.
    struct ParticleCursor {
        ParticleCursor()
        {
            m_pendingBursts.clear();
            m_lastPosition.x = m_lastPosition.y = -1;
        }
        void setVariables(const GameClientRandomVariable *particleLife, const GameClientRandomVariable *systemLife,
            const GameClientRandomVariable *driftVelX, const GameClientRandomVariable *driftVelY);
        void addBursts(AsciiString anim2DName, UnsignedInt burstCount);

        GameClientRandomVariable m_systemLife;      // +0x00 the delay before each burst starts (addBursts)
        GameClientRandomVariable m_particleLife;    // +0x0C
        GameClientRandomVariable m_driftVelX;       // +0x18
        GameClientRandomVariable m_driftVelY;       // +0x24
        _STL::list<ParticleCursorBurst> m_pendingBursts;   // +0x30
        ICoord2D m_lastPosition;                    // +0x34
    };
    // The subtitle shown by militarySubtitle (0x0029F530) and typed out by updateMilitarySubtitle (0x0029C404); size 0x48.
    // Names are Zero Hour's where it has the member; layout from the three functions.
    enum { MAX_SUBTITLE_LINES = 4 };
    struct MilitarySubtitleData {
        UnicodeString subtitle;                                 // +0x00
        unsigned int index;                                     // +0x04
        DisplayString *displayStrings[MAX_SUBTITLE_LINES];      // +0x08
        int lineOffsets[MAX_SUBTITLE_LINES];                    // +0x18
        DisplayString *wordString;                              // +0x28 the word being typed
        unsigned int currentDisplayString;                      // +0x2C
        unsigned int lifetime;                                  // +0x30
        unsigned int nextCharTime;                              // +0x34
        unsigned int elapsed;                                   // +0x38
        unsigned int lastTime;                                  // +0x3C
        unsigned int color;                                     // +0x40
        bool finished;                                          // +0x44
    };
    InGameUI();
    virtual ~InGameUI();
    virtual void init();
    virtual void reset();
    virtual void update();
    virtual void draw() = 0; // SubsystemInterface slot 12; InGameUI's table holds __purecall there

    virtual void __cdecl multiplayerMessageColor(const RGBColor *, UnicodeString, ...); //29E99F: multiplayer gate then formatted message
    virtual void __cdecl multiplayerMessage(UnicodeString, ...); //reverse declaration: actual slot16
    virtual void __cdecl multiplayerMessage(AsciiString, ...); //actual slot15;29E656/29E846 same multiplayer gate
    virtual void __cdecl messageColor(const RGBColor *, UnicodeString, ...);
    virtual void __cdecl message(UnicodeString, ...);
    virtual void __cdecl message(AsciiString, ...);
    virtual void toggleMessages() { m_messagesOn = 1 - m_messagesOn; }
    virtual bool isMessagesOn() { return m_messagesOn; }
    virtual void militarySubtitle(const AsciiString &, int);
    virtual void militarySubtitle(UnicodeString, int);
    virtual void removeMilitarySubtitle();
    virtual void displayCantBuildMessage(LegalBuildCode);
    virtual void beginAreaSelectHint(const GameMessage *);
    virtual void endAreaSelectHint(const GameMessage *);
    virtual void createMoveHint(const GameMessage *);
    virtual void createAttackHint(const GameMessage *);
    virtual void createForceAttackHint(const GameMessage *);
    virtual void createMouseoverHint(const GameMessage *);
    virtual void createCommandHint(const GameMessage *);
    virtual void createGarrisonHint(const GameMessage *);
    virtual void addSuperweapon(int, const AsciiString &, ObjectID, const SpecialPowerTemplate *);
    virtual bool removeSuperweapon(int, const AsciiString &, ObjectID, const SpecialPowerTemplate *);
    virtual void objectChangedTeam(const Object *, int, int);
    virtual void setSuperweaponDisplayEnabledByScript(bool);
    virtual bool getSuperweaponDisplayEnabledByScript() const;
    virtual void hideObjectSuperweaponDisplayByScript(const Object *);
    virtual void showObjectSuperweaponDisplayByScript(const Object *);
    virtual void setScrolling(bool);
    virtual bool isScrolling();
    virtual void setSelecting(bool);
    virtual bool isSelecting();
    virtual void setScrollAmount(Coord2D);
    virtual Coord2D getScrollAmount();
    virtual void setGUICommand(const CommandButton *);
    virtual const CommandButton *getGUICommand() const;
    virtual void beginFormationPreview(const Coord3D *); //29AA62 seeds990/99C and active98C; inferred
    virtual void setFormationPreviewEnd(const Coord3D *); //29AAC8 copies99C; inferred
    virtual bool isFormationPreviewActive() { return m_formationPreviewActive; }
    virtual int slot52() { return 0; }
    virtual void updateFormationPreview();
    virtual bool finishFormationPreview(); //29DB61 posts formation command464 and voice; inferred
    virtual void placeBuildAvailable(const ThingTemplate *, Drawable *);
    virtual const ThingTemplate *getPendingPlaceType();
    virtual ObjectID getPendingPlaceSourceObjectID();
    virtual void setPlacementStart(const ICoord2D *);
    virtual void setPlacementEnd(const ICoord2D *);
    virtual bool isPlacementAnchored();
    virtual void getPlacementPoints(ICoord2D *, ICoord2D *);
    virtual float getPlacementAngle();
    virtual bool isClientQuiet() const { return m_clientQuiet; } //name: donor(ZH)
    virtual void setClientQuiet(bool value) { m_clientQuiet = value; }
    virtual void clearPlacementAnchor(); //29AB03 clears anchor554; inferred
    virtual void selectDrawable(Drawable *);
    virtual void deselectDrawable(Drawable *);
    virtual void deselectAllDrawables();
    virtual void selectAllUnitsAcrossMap(bool, Player *); //29BE05 enumerates eligible player objects; inferred
    virtual int getSelectCount() { return m_selectCount; }
    virtual int getMaxSelectCount() { return m_maxSelectCount; }
    virtual unsigned int getFrameSelectionChanged() { return m_frameSelectionChanged; }
    virtual const _STL::list<Drawable *> *getAllSelectedDrawables() const;
    virtual const _STL::list<Drawable *> *getAllSelectedLocalDrawables();
    virtual Drawable *getFirstSelectedDrawable();
    virtual DrawableID getSoloNexusSelectedDrawableID() { return (DrawableID)m_soloNexusSelectedDrawableID; } //name: donor(ZH)
    virtual bool isDrawableSelected(DrawableID) const; //29C0A9 walks selected list and compares Drawable::getID; donor(ZH)
    virtual bool isAnySelectedKindOf(KindOfType) const;
    virtual bool isAllSelectedKindOf(KindOfType) const;
    virtual void setRadiusCursor(RadiusCursorType,const SpecialPowerTemplate *,WeaponSlotType,bool); //29FD1B; caller29A889 passes CommandButton4C/44/80; donor(ZH)
    virtual void setRadiusCursorNone();
    virtual void setInputEnabled(bool, bool *);
    virtual void disregardDrawable(Drawable *);
    virtual void preDraw();
    virtual void postDraw();
    virtual void drawMilitarySubtitle();
    virtual void playMovie(const AsciiString &); //name: donor(ZH);29ACE3 forwards named movie to player
    virtual void stopMovie();
    virtual VideoBuffer *videoBuffer(); //29ACFB delegates stream slot15; donor(ZH)
    virtual void playCameoMovie(const AsciiString &);
    virtual void stopCameoMovie();
    virtual VideoBuffer *cameoVideoBuffer(); //43812F reads5C8; donor(ZH)
    virtual int getMousedOverDrawableID() const;
    virtual void setQuitMenuVisible(bool); //29AC03 sets810 and cancels input modes; donor(ZH)
    virtual bool isQuitMenuVisible() const { return m_isQuitMenuVisible; }
    virtual const FieldParse *getInGameUIFieldParse() const; //slot96,8EFCC:81-entry table7FC338; distinct from inherited subsystem slot6
    virtual int selectUnitsMatchingCurrentSelection();
    virtual int selectMatchingAcrossScreen();
    virtual int selectMatchingAcrossMap();
    virtual int selectMatchingAcrossRegion(IRegion2D *);
    virtual void unidentifiedSlot101(const int *, const int *, int *);
    virtual bool getDisplayedMaxWarning() { return m_displayedMaxWarning; }
    virtual void setDisplayedMaxWarning(bool value) { m_displayedMaxWarning = value; }
    virtual void addFloatingText(const UnicodeString &, const Coord3D *, int);
    virtual void addIdleWorker(Object *);
    virtual void removeIdleWorker(Object *, int);
    virtual void selectNextIdleWorker();
    virtual void recreateControlBar();
    virtual void disableTooltipsUntil(unsigned int); //29B04D monotonic deadline7EC; donor(ZH)
    virtual void clearTooltipsDisabled(); //29B060 clears same deadline; donor(ZH)
    virtual bool areTooltipsDisabled() const;
private:
    virtual int getIdleWorkerCount();
    virtual Object *findIdleWorker(Object *);
    virtual void showIdleWorkerLayout();
    virtual void hideIdleWorkerLayout();
    virtual void updateIdleWorker();
public:
    virtual void resetIdleWorker();
    virtual View *createView() = 0; //W3D8EFD8 constructs W3DView2508; donor(ZH)
    virtual void createPalantir() = 0; //W3D8F32C allocates88, ctor10461F extends WB Palantir base; inferred

protected:
    virtual void loadPostProcess();
    virtual const char *GetSnapshotName() const { return "InGameUI"; }

    virtual void xfer(Xfer *);
public:
    virtual bool isNotificationEnabled() const;
    virtual void setNotificationEnabled(bool);
    virtual void openNotification(const UnicodeString &, const InGameNotificationData &, int);
    virtual void DoClose();
    virtual int hasActiveNotification();

    bool getInputEnabled() { return m_inputEnabled && m_engineInputEnabled; }
    bool getEngineInputEnabled() const { return m_engineInputEnabled; }
    bool isInWaypointMode() const { return m_inWaypointMode; }
    bool isInForceAttackMode() const { return m_inForceAttackMode; }
    bool isInForceMoveToMode() const { return m_inForceMoveMode; }
    int getDrawableCaptionPointSize() { return m_drawableCaptionPointSize; }
    bool isDrawableCaptionBold() { return m_drawableCaptionBold; }
    void setEngineInputEnabled(bool);
    void setFiringArcTarget(const Coord3D *pos);
    void updateFiringArcTarget(const Coord3D *pos);
    void postFiringArcRotation();
    void setMissionHelpText(const UnicodeString &text, int duration);
    void clearMissionHelpText();
    void setMissionHelpTextPosition(const Coord2D *pos, Real width);
    void resetMissionHelpTextPosition();
    void setMouseCursorWhenIdle(Mouse::MouseCursor cursor);   // createCommandHint's cursor, unless selecting or scrolling
    void clearSelectionPolygon();
    void addSelectionPolygonPoint(ICoord2D point);
    bool isInSelectionPolygon(const ICoord2D &point);
    void clearWorldAnimations();                      // (Zero Hour's name)
    void clearCursorParticles();
    void destroyPlacementIcons();                     // (Zero Hour's name)
    bool canSelectedObjectsReach(const Coord3D *pos); // true for shrouded ground, or when a selected mobile unit can path there
    void setInputEnabled(bool);
    void resetCamera();
    void showNamedTimerDisplay(Bool show);	// 0x0029A61A (Zero Hour's name; ScriptActions 0x003BC107 passes 0 and 0x003BC115 passes 1; the map spells it ?set@Rva0029A61AByteSlot@@QAEXE@Z)
    void setNamedTimerOffsetY(Real offset);	// the spell book interface moves the named timers down by its height
    bool areSelectedObjectsControllable() const;
    void expireHint(int, unsigned int);
    void expireAllHints(int);
protected:
    void setMouseCursor(Mouse::MouseCursor);
    static GameWindow *m_replayWindow;  // VA 0x00DFEDF4, next to TheInGameUI: createReplayControl 0x0029C269 stores the replay-control window there (name: Zero Hour's member)
    void evaluateSoloNexus(Drawable * = 0);
    void addMessageText(const UnicodeString &, const RGBColor * = 0);
    void createControlBar();
    void createReplayControl();
    void updateMilitarySubtitle();
    void updateFloatingText();
    void drawFloatingText();
    void updateAndDrawWorldAnimations();
    void handleRadiusCursor();
    void handleBuildPlacements();
public:
    void updateLocalPhantomStructureDisplay();
    void updateOrderDisplayMode();
    void addNamedTimer(const AsciiString &, const UnicodeString &, bool);
    void removeNamedTimer(const AsciiString &timerName);   // (Zero Hour's name)
    void addWorldAnimation(Anim2DTemplate *, const Coord3D *, WorldAnimationOptions, float, float);
    void rva002A4A68();
    Coord2D rva0029D9F9();
    void clearFormationPreviewDrawables();
    void rva002A3E24();
    bool rva0029CC19(const Object *);
    bool rva0029FCD9(const char *name);   // whether an INI RadiusCursorTemplate has this name (CommandButton's parser asks)
    float getFiringArcAngle(const Object *obj) const;   // the facing toward the firing arc target, else the object's saved firing-arc orientation
    bool canSelectedObjectsDoAction(ActionType, const Object *, SelectionRules, bool) const;
    bool canSelectedObjectsEffectivelyUseWeapon(const CommandButton *, const Object *, const Coord3D *, SelectionRules) const;
    bool canSelectedObjectsNonAttackInteractWithObject(const Object *, SelectionRules) const;
    bool canSelectedObjectsDoSpecialPower(const CommandButton *, const Object *, const Coord3D *, SelectionRules, unsigned int, Object *) const;
    bool canSelectedObjectsOverrideSpecialPowerDestination(const Coord3D *, SelectionRules, SpecialPowerType) const;
    CanAttackResult getCanSelectedObjectsAttack(ActionType, const Object *, SelectionRules, bool) const;
    HelpBoxFontDesc getHelpBoxNameFont();		// 0x0029F8B8: the INI font, replaced by GlobalLanguage's when that has a name
    HelpBoxFontDesc getHelpBoxCostFont();		// 0x0029D844
    HelpBoxFontDesc getHelpBoxShortcutFont();	// 0x0029D8C6
    HelpBoxFontDesc getHelpBoxDescriptionFont();	// 0x0029D948
    void freeMessageResources();                // 0x0029B34B
    void freeMessageResource(int index);        // 0x0029B380
    void clearFloatingText();                   // 0x0029D30A
    void removeLocalPhantomStructureID(int id); // 0x0029F93A
    void addLocalPhantomStructureID(int id);    // 0x002A1111: adds the id unless it is 0 or already listed
    void rva002A123F(Object *);
    void rva002A1261(Object *);
    void rva002A1283(Object *);
    void notifyHeroEarnedAward(class CreateAHeroHero *, int);
    void notifyOfHeroSpawnEvent(Object *, const char *, const int *, float);
    FormationPreviewPoolObject *rva002A3E5A(ThingTemplate *);
    void rva002A470F(ThingTemplate *, const ICoord2D *, RGBColor);
    void rva002A4BFC(Object *, ThingTemplate *, const ICoord2D *, RGBColor);
    static void parseNamedRadiusDecalTemplate(INI *, void *, void *, const void *);
protected:
    SuperweaponInfo *findSWInfo(int, const AsciiString &, ObjectID, const SpecialPowerTemplate *);
public:
	// 0x002A4A0C: spawns a cursor particle burst (Anim2D template name by value, burst count, particle
	// life, system life, drift X, drift Y); CursorParticleSystemFXNugget 0x001E0D2D/0x001E0D73 call it.
	void rva002A4A0C(AsciiString anim2DName, UnsignedInt burstCount, const GameClientRandomVariable *particleLife,
		const GameClientRandomVariable *systemLife, const GameClientRandomVariable *driftVelX, const GameClientRandomVariable *driftVelY);

    bool m_superweaponHiddenByScript;   // +0x14 setSuperweaponDisplayEnabledByScript stores !enable; the constructor clears it (Zero Hour's name)
    bool m_inputEnabled;
    bool m_engineInputEnabled;
    _STL::list<WindowLayout *> m_windowLayouts;

    AsciiString m_currentlyPlayingMovie;
    _STL::list<Drawable *> m_selectedDrawables;
    _STL::list<Drawable *> m_selectedLocalDrawables;

    bool m_dragSelecting;
    IRegion2D m_dragSelectRegion;      // +0x2C

    bool m_displayedMaxWarning;        // +0x3C
    // Move-hint ring (evidence: createMoveHint 0x0029EAFA stores the position at +0x40+0x14*i,
    // the frame at +0x4C+0x14*i, a byte at +0x50+0x14*i, then bumps the index at +0x234 and wraps it at 25;
    // expireHint 0x0029ACA0 clears the frame and sets the byte).
    struct MoveHint {
        Coord3D pos;
        unsigned int frame;
        bool expired;
    };
    MoveHint m_moveHint[25];
    int m_moveHintIndex;
    const CommandButton *m_currentCommand;
    // Zero Hour's build progress slots: the constructor clears 64 of these (template, percent, control) from +0x23C.
    enum { MAX_BUILD_PROGRESS = 64 };
    struct BuildProgress {
        const ThingTemplate *m_thingTemplate;
        Real m_percentComplete;
        GameWindow *m_control;
    };
    BuildProgress m_buildProgress[MAX_BUILD_PROGRESS];
    const ThingTemplate *m_pendingPlaceType;   // +0x53C
    ObjectID m_pendingPlaceSourceObjectID;     // +0x540
    // One drawable that follows the cursor while placing a building, with its own angle (the
    // constructor allocates TheGlobalData->m_maxLineBuildObjects of these through new[] with a constructor;
    // handleBuildPlacements stores the angle it hands setOrientation at +4).
    struct PlacementIcon {
        PlacementIcon() : m_drawable(NULL), m_angle(0.0f) {}
        Drawable *m_drawable;
        Real m_angle;
    };
    PlacementIcon *m_placeIcon;     // +0x544
#if defined(_STLPORT_VERSION)
    _STL::vector<DrawableID> m_placeIconDrawableIDs; // +0x548 ids of the build-placement drawables; loadPostProcess 0x002A2184 (Snapshot +0xC: [ecx+0x53C]) hides and destroys them
#else
    unsigned char m_placeIconDrawableIDsStorage[0xC];
#endif
    bool m_placeAnchorInProgress;   // +0x554
    ICoord2D m_placeAnchorStart;
    ICoord2D m_placeAnchorEnd;

    int m_selectCount;
    int m_maxSelectCount;           // +0x56C INI MaxSelectionSize
    unsigned int m_frameSelectionChanged;
    FeedbackParams m_placeTerrainResourceClaimantParams;   // +0x574 INI PlaceTerrainResourceClaimantDecal/Font/FontColor
    OwnedPtr<PlaceTerrainResourceClaimantFeedback> m_placeTerrainResourceClaimantFeedback; // +0x588 handleBuildPlacements resets it
    TerrainResourceClaimDecal m_terrainResourceClaimDecal;   // +0x58C INI TerrainResourceClaimDecal (parseTerrainResourceClaimDecal names it)
#if defined(_STLPORT_VERSION)
    _STL::multimap<const ThingTemplate *, FormationPreviewPoolObject> m_formationPreviewPool;  // +0x590 pooled preview pieces by template
#else
    unsigned char m_formationPreviewPoolStorage[0xC];
#endif
    unsigned int m_formationSelectionHash;     // +0x59C hash of the selected ids the preview was planned for
#if defined(_STLPORT_VERSION)
    _STL::vector<FormationPreviewEntry> m_formationPreviewEntries;  // +0x5A0
#else
    unsigned char m_formationPreviewEntriesStorage[0xC];
#endif
    unsigned int m_formationPreviewFadeFrame;  // +0x5AC
    bool m_formationPreviewShown;              // +0x5B0
    FormationPreviewPoolObject *m_formationArrows[4];  // +0x5B4 front, line, left and right arrow
    VideoStreamInterface *m_videoStream;       // +0x5C4
    VideoBuffer *m_cameoVideoBuffer;           // +0x5C8
    VideoStreamInterface *m_cameoVideoStream;  // +0x5CC
    // The on-screen message ring (addMessageText 0x0029BA58 shifts entries 0..4 into 1..5 through the
    // out-of-line UIMessage copy assignment 0x0029A778, then fills entry 0).
    struct UIMessage {
        UnicodeString fullText;        // +0
        DisplayString *displayString;  // +4
        unsigned int timestamp;        // +8 logic frame the message was added
        int color;                     // +0xC
    };
    UIMessage m_uiMessages[6];         // +0x5D0
    // Per-player superweapon displays: 20 maps (0xC bytes each) from the power name to its entries
    // (findSWInfo 0x002A435D indexes them as 0x630 + 0xC * playerIndex and reads each entry's object id at +0x18;
    // hide/showObjectSuperweaponDisplayByScript 0x0029E20B/0x0029E25A walk all 20). Real STLport types under // stlport46.
#if defined(_STLPORT_VERSION)
    _STL::map<AsciiString, _STL::list<SuperweaponInfo *> > m_superweapons[20];
#else
    unsigned char m_superweaponStorage[20][0xC];
#endif
    // INI table names the members from here to +0x7E8.
    Coord2D m_superweaponPosition;             // +0x720 SuperweaponCountdownPosition
    float m_superweaponFlashDuration;          // +0x728
    AsciiString m_superweaponNormalFont;
    int m_superweaponNormalPointSize;
    bool m_superweaponNormalBold;
    AsciiString m_superweaponReadyFont;
    int m_superweaponReadyPointSize;
    bool m_superweaponReadyBold;
    unsigned int m_superweaponLastFlashFrame;  // +0x744
    int m_superweaponFlashColor;               // +0x748
    bool m_superweaponUsedFlashColor;          // +0x74C
#if defined(_STLPORT_VERSION)
    _STL::map<AsciiString, NamedTimerInfo *> m_namedTimers;   // +0x750 Zero Hour's NamedTimerMap (removeNamedTimer finds by name)
#else
    unsigned char m_namedTimersStorage[0xC];
#endif
    Coord2D m_namedTimerPosition;              // +0x75C NamedTimerCountdownPosition
    float m_namedTimerOffsetY;                 // +0x764 setNamedTimerOffsetY, from the spell book's height
    bool m_namedTimerCentered;                 // +0x768 NamedTimerCountdownCentered
    float m_namedTimerFlashDuration;           // +0x76C
    unsigned int m_namedTimerLastFlashFrame;   // +0x770
    int m_namedTimerFlashColor;                // +0x774
    bool m_namedTimerUsedFlashColor;           // +0x778
    bool m_showNamedTimers;                    // +0x779 showNamedTimerDisplay
    AsciiString m_namedTimerNormalFont;
    int m_namedTimerNormalPointSize;
    bool m_namedTimerNormalBold;
    int m_namedTimerNormalColor;
    AsciiString m_namedTimerReadyFont;
    int m_namedTimerReadyPointSize;
    bool m_namedTimerReadyBold;
    int m_namedTimerReadyColor;
    AsciiString m_drawableCaptionFont;
    int m_drawableCaptionPointSize;
    bool m_drawableCaptionBold;
    int m_drawableCaptionColor;
    // The four help box fonts (INI HelpBox<Name|Cost|Shortcut|Description> Font/PointSize/Bold/Color).
    HelpBoxFontDesc m_helpBoxNameFont;          // +0x7AC
    HelpBoxFontDesc m_helpBoxCostFont;          // +0x7BC
    HelpBoxFontDesc m_helpBoxShortcutFont;      // +0x7CC
    HelpBoxFontDesc m_helpBoxDescriptionFont;   // +0x7DC
    unsigned int m_tooltipsDisabledUntil;       // +0x7EC disableTooltipsUntil (Zero Hour's name)
    MilitarySubtitleData *m_militarySubtitle;   // +0x7F0 the typed military subtitle being shown, or null (removeMilitarySubtitle 0x002A0C87)
    IngameNoticeDisplay *m_noticeDisplay;     // +0x7F4 created by the constructor; update calls its update every frame
    bool m_isScrolling;
    bool m_isSelecting;
    int m_mouseMode;          // 0 default, 2 GUI-command targeting (setGUICommand 0x0029A889)
    int m_mouseModeCursor;    // cursor restored after a GUI command (setMouseCursor 0x0029A5D6)
    DrawableID m_mousedOverDrawableID;   // +0x804 getMousedOverDrawableID
    Coord2D m_scrollAmt;

    bool m_isQuitMenuVisible;
    bool m_messagesOn;
    int m_messageColor1;
    int m_messageColor2;
    ICoord2D m_messagePosition;
    ICoord2D m_messagePositionLW;    // +0x824 MessagePositionLW

    AsciiString m_messageFont;
    int m_messagePointSize;
    bool m_messageBold;
    int m_messageDelayMS;
    RGBAColorInt m_militaryCaptionColor;       // +0x83C
    Coord2D m_militaryCaptionPosition;         // +0x84C
    bool m_militaryCaptionCentered;            // +0x854
    AsciiString m_militaryCaptionTitleFont;
    int m_militaryCaptionTitlePointSize;
    bool m_militaryCaptionTitleBold;
    AsciiString m_militaryCaptionFont;
    int m_militaryCaptionPointSize;
    bool m_militaryCaptionBold;
    int m_militaryCaptionDelayMS;              // +0x870
#if defined(_STLPORT_VERSION)
    _STL::hash_map<NameKeyType, RadiusDecalTemplate, rts::hash<NameKeyType>, _STL::equal_to<NameKeyType> > m_radiusCursorTemplates;   // +0x874 INI RadiusCursorTemplate entries, by name key
#else
    unsigned char m_radiusCursorTemplatesStorage[0x14];
#endif
    int m_radiusCursorType;   // setRadiusCursorNone 0x0029A64A stores 0
    RadiusDecal m_radiusDecal; // +0x88C, size 0x10; clear() at 0x00330DBA
    NameKeyType m_radiusCursorUseWeaponScatterRadius;   // +0x89C INI RadiusCursorUseWeaponScatterRadius
    _STL::list<FloatingTextData *> m_floatingTextList;

    float m_floatingTextTimeOut;
    float m_floatingTextMoveUpSpeed;
    float m_floatingTextMoveVanishRate;
    bool m_inWaypointMode;
    int m_8B4;
    bool m_inForceAttackMode;
    bool m_inForceMoveMode;
    bool m_8BA;
    bool m_cameraRotatingLeft;   // +0x8BB keyboard camera rotation and zoom (Zero Hour's names); InGameUI::update applies them
    bool m_cameraRotatingRight;
    bool m_cameraZoomingIn;
    bool m_cameraZoomingOut;
    bool m_keyboardScrollLeft;   // +0x8BF keyboard scrolling; InGameUI::update scrolls the tactical view by them
    bool m_keyboardScrollRight;
    bool m_keyboardScrollUp;
    bool m_keyboardScrollDown;
    bool m_drawRMBScrollAnchor;
    bool m_moveRMBScrollAnchor;
    unsigned char m_8C5;
    bool m_clientQuiet;
    int m_8C8;
    _STL::list<WorldAnimationData *> m_worldAnimationList;
    _STL::list<CursorParticle *> m_cursorParticles;   // +0x8D0 the particle cursor's Anim2D particles (the cursor particle update moves them, clearCursorParticles frees them)
    ParticleCursor m_particleCursor;            // +0x8D4
    // The drag-selection polygon: its points and their bounds (clearSelectionPolygon clears both, isInSelectionPolygon tests a point).
    _STL::list<ICoord2D> m_selectionPolygon;    // +0x910
    IRegion2D m_selectionPolygonBounds;         // +0x914
    bool m_selectionPolygonActive;              // +0x924
    _STL::list<Object *, FreelistAllocator<Object *> > m_idleWorkers[20];	// pooled: addIdleWorker 0x002A3D98 calls the pooled push_back 0x001EC03C

    GameWindow *m_idleWorkerWin;
    int m_currentIdleWorkerDisplay;   // +0x97C (Zero Hour's name; the constructor sets -1)
    unsigned int m_soloNexusSelectedDrawableID;
    unsigned int m_unitHelpTextDelay;                 // +0x984 INI UnitHelpTextDelay
    unsigned int m_selectNearestBuilderCycleTimeOut;  // +0x988 INI SelectNearestBuilderCycleTimeOut
    bool m_formationPreviewActive;
    bool m_formationDirectionValid;
    Coord3D m_formationStart;                  // +0x990
    Coord3D m_formationEnd;                    // +0x99C
    Coord2D m_formationDirection;              // +0x9A8
    int m_formationType;                       // +0x9B0
    bool m_firingArcTargetValid;               // +0x9B4 setFiringArcTarget
    Coord3D m_firingArcTarget;                 // +0x9B8 posted with MSG_DO_ROTATE_FIRINGARC by postFiringArcRotation

    _STL::list<int> m_localPhantomStructureIDs;  // +0x9C4 ObjectIDs of the local player's phantom (not yet built) structures; updateLocalPhantomStructureDisplay 0x002A1158 walks it, 0x0029F93A removes an id

    int m_buildPlacementMode;                    // +0x9C8 placeBuildAvailable: 1 for a KINDOF_WALL_HUB template (line building), 2 for any other
    OwnedPtr<InGameNotificationBoxMovieClip> m_notificationBox;   // +0x9CC the destructor's member clean-up deletes it
    // The INI table 0x007FC338 (entries 73..80) names these eight members: a message and a timeout for each hero event.
    AsciiString m_heroInitialSpawnNotificationMessage;    // +0x9D0 HeroInitialSpawnNotificationMessage
    float m_heroInitialSpawnNotificationTimeout;          // +0x9D4
    AsciiString m_heroRespawnNotificationMessage;         // +0x9D8
    float m_heroRespawnNotificationTimeout;               // +0x9DC
    AsciiString m_heroDeathNotificationMessage;           // +0x9E0
    float m_heroDeathNotificationTimeout;                 // +0x9E4
    AsciiString m_heroEarnedAwardNotificationMessage;     // +0x9E8
    float m_heroEarnedAwardNotificationTimeout;           // +0x9EC
};

extern InGameUI *TheInGameUI;

typedef char InGameUISizeCheck[sizeof(InGameUI)==0x9F0 ? 1 : -1];
typedef char InGameUICommandOffset[offsetof(InGameUI,m_currentCommand)==0x238 ? 1 : -1];
typedef char InGameUIPlaceIconOffset[offsetof(InGameUI,m_placeIcon)==0x544 ? 1 : -1];
typedef char InGameUIFeedbackOffset[offsetof(InGameUI,m_placeTerrainResourceClaimantParams)==0x574 ? 1 : -1];
typedef char InGameUIVideoOffset[offsetof(InGameUI,m_videoStream)==0x5C4 ? 1 : -1];
typedef char InGameUINamedTimersOffset[offsetof(InGameUI,m_namedTimerPosition)==0x75C ? 1 : -1];
typedef char InGameUIHelpBoxOffset[offsetof(InGameUI,m_helpBoxNameFont)==0x7AC ? 1 : -1];
typedef char InGameUIMessageFontOffset[offsetof(InGameUI,m_messageFont)==0x82C ? 1 : -1];
typedef char InGameUIRadiusOffset[offsetof(InGameUI,m_radiusCursorType)==0x888 ? 1 : -1];
typedef char InGameUIParticleCursorOffset[offsetof(InGameUI,m_particleCursor)==0x8D4 ? 1 : -1];
typedef char InGameUIIdleWorkersOffset[offsetof(InGameUI,m_idleWorkers)==0x928 ? 1 : -1];
typedef char InGameUIFormationOffset[offsetof(InGameUI,m_formationPreviewActive)==0x98C ? 1 : -1];
typedef char InGameUINotificationOffset[offsetof(InGameUI,m_notificationBox)==0x9CC ? 1 : -1];
