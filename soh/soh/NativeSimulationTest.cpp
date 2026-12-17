#include "StalfosTemporal.h"
// Opt-in observational 20-Hz replay. No gameplay arithmetic lives in this module.
#include "NativeSimulationTest.hpp"
#include "NativeSimulationValidation.hpp"
#include "PlayerTemporal.h"
#include "frame_interpolation.h"
#include "first_person_view.h"
#include "PlayerContactBridge.h"
#include "PlayerTemporalCore.hpp"
#include "PlayerSchedulerCore.hpp"
#include <chrono>
#include <array>
#include <thread>
#include <libultraship/bridge/windowbridge.h>
#include <ship/Context.h>
#include "SaveManager.h"
#include <fast/ShaderCompilationStats.h>
#include "NativeSimulationPresentation.h"
#include "NativeSimulationPresentationCoverage.hpp"
#include "NativeSimulationHudObservation.h"
#include "NativeSimulationMessageObservation.h"
#include <cmath>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <limits>
#include <map>
#include <memory>
#include <sstream>
#include <stdexcept>
#include <unordered_map>
#include <vector>
#include "soh/ResourceManagerHelpers.h"
#include "soh/Enhancements/gameconsole.h"
#include "soh/Enhancements/game-interactor/GameInteractor.h"
extern "C" {
#include "global.h"
#include "player_pose.h"
#include "player_animation.h"
#include "player_animation_sample.h"
#include "player_input.h"
extern EffectContext sEffectContext;
void OTRAudio_Exit(void);
extern EffectSsInfo sEffectSsInfo;
#include "regs.h"
#include "message_data_textbox_types.h"
#include "overlays/actors/ovl_En_Kanban/z_en_kanban.h"
#include "overlays/actors/ovl_Obj_Timeblock/z_obj_timeblock.h"
#include "overlays/actors/ovl_Door_Warp1/z_door_warp1.h"
#include "overlays/actors/ovl_En_Bom/z_en_bom.h"
#include "overlays/actors/ovl_En_Bombf/z_en_bombf.h"
#include "overlays/actors/ovl_En_Bom_Chu/z_en_bom_chu.h"
#include "overlays/actors/ovl_En_Rd/z_en_rd.h"
#include "overlays/actors/ovl_En_Rr/z_en_rr.h"
#include "overlays/actors/ovl_En_Boom/z_en_boom.h"
#include "overlays/actors/ovl_En_Fish/z_en_fish.h"
#include "overlays/actors/ovl_En_Box/z_en_box.h"
#include "overlays/actors/ovl_Bg_Ydan_Sp/z_bg_ydan_sp.h"
#include "overlays/actors/ovl_En_Dekubaba/z_en_dekubaba.h"
void EnDekubaba_StunnedVertical(EnDekubaba*, PlayState*);
#include "overlays/actors/ovl_Boss_Goma/z_boss_goma.h"
void BossGoma_SetupFloorStunned(BossGoma*);
#include "overlays/actors/ovl_En_Arrow/z_en_arrow.h"
#include "overlays/actors/ovl_En_Nutsball/z_en_nutsball.h"
#include "overlays/actors/ovl_En_Syateki_Itm/z_en_syateki_itm.h"
#include "overlays/actors/ovl_En_Syateki_Man/z_en_syateki_man.h"
#include "overlays/actors/ovl_En_G_Switch/z_en_g_switch.h"
#include "overlays/actors/ovl_En_Ex_Ruppy/z_en_ex_ruppy.h"
void EnSyatekiItm_CheckTargets(EnSyatekiItm*, PlayState*);
#include "overlays/actors/ovl_Door_Shutter/z_door_shutter.h"
#include "overlays/actors/ovl_Demo_Kankyo/z_demo_kankyo.h"
#include "overlays/actors/ovl_Obj_Switch/z_obj_switch.h"
#include "overlays/actors/ovl_En_Horse/z_en_horse.h"
#include "overlays/actors/ovl_En_Ossan/z_en_ossan.h"
#include "overlays/actors/ovl_En_Test/z_en_test.h"
void EnTest_SetupSlashDown(EnTest*);
void EnTest_SlashDown(EnTest*, PlayState*);
void func_80862FA8(EnTest*, PlayState*);
#include "overlays/actors/ovl_En_Door/z_en_door.h"
#include "overlays/actors/ovl_Arms_Hook/z_arms_hook.h"
void ArmsHook_Wait(ArmsHook* hook, PlayState* play);
void ArmsHook_PullPlayer(ArmsHook* hook);
void ArmsHook_Shoot(ArmsHook* hook, PlayState* play);
s32 Player_StartFishing(PlayState* play);
void Player_ZeroSpeedXZ(Player* player);
s32 func_8084B3CC(PlayState* play, Player* player);
void func_8083A0F4(PlayState* play, Player* player);
s32 Player_SetStartingMovement(PlayState* play, Player* player, f32 distance);
s32 Player_HandleSlopes(PlayState* play, Player* player, CollisionPoly* floor);
void func_80837B9C(Player* player, PlayState* play);
void func_8083C0E8(Player* player, PlayState* play);
void Player_SetupRoll(Player* player, PlayState* play);
void func_80864158(EnTest* enemy, f32 speed);
void DoorShutter_Idle(DoorShutter* door, PlayState* play);
void DoorShutter_UnbarredCheckSwitchFlag(DoorShutter* door, PlayState* play);
void DoorShutter_WaitClear(DoorShutter* door, PlayState* play);
void DoorShutter_BarAndWaitSwitchFlag(DoorShutter* door, PlayState* play);
s32 func_80838FB8(PlayState* play, Player* player);
}

using nlohmann::json;
namespace {
bool enabled = false, measuring = false, verbose = false;
EnTest* stalfosTestActor=nullptr;
json stalfosFrames=json::array();
json rollFrames=json::array();
struct WallSlashCheck {
    float restX = 0;
    unsigned worldCameraChanges = 0;
    int starts = 0;
    bool recoiling = false, recovered = false, moved = false;
    float minimumSpeed = 0, strikeX = 0, retreat = 0;
} wallSlash;
unsigned blockReleaseRecoilTicks=0, blockReleaseMovingTicks=0;
bool blockReleaseExited=false;
struct DungeonProgressionCheck {
    enum class Bars { None, RoomClear, Switch };
    Actor* actor = nullptr;
    std::string kind;
    Bars bars = Bars::None;
    int sourceRoom = -1;
    int destinationRoom = -1;
    uint64_t acceptedQ = UINT64_MAX;
    float shutterRise = 0.0f;
    Vec3f exitStart{}, exitEye{};
    float exitDistance = 0.0f, exitCameraTravel = 0.0f;
    bool exitReady = false;
    int unlockSwitch = -1;
    int keyMap = -1;
    int barSwitch = -1;
    uint64_t deniedTick = 0, triggerTick = 0, unbarredTick = 0, offerTick = 0;
    uint64_t deniedQ = UINT64_MAX;
    unsigned retractUpdates = 0;
    float previousBars = 1.0f;
    bool observedTempClear = false;
    int approachFloorActor = -1;
    int startingSmallKeys = 0;
    bool keyRequired = false;
    bool bossRoomReached = false;
    bool shutterUnlocked = false;
    uint64_t bossArrivalTick = 0;
    int chestStart = 0;
    bool itemShown = false;
    unsigned chestWallSteps = 0;
    unsigned chestFloorSteps = 0;
    int initialHealth = 0;
    int minimumHealth = 0;
    int webSwitch = -1;
    float webY = 0.0f;
    unsigned attackWorldTicks = 0;
    float closestAttackXZ = 10000.0f;

    bool IsShutter() const {
        return bars != Bars::None || kind == "shutter" || kind == "boss-shutter" || kind == "small-key-shutter";
    }
} dungeonProgression;
constexpr int ProgressionChestFlag = 31;
constexpr int RouteSwitchFlag = 10; // Authored upper floor switch in Dodongo's Cavern.
constexpr int RouteRupeeFlag = 30;
struct PickupSwitchCheck {
    Actor* floorSwitch = nullptr;
    std::array<int, 3> beforePlayerStep{};
    unsigned pickupTick = 0;
    unsigned switchTick = 0;
    unsigned supportTicks = 0;
    unsigned offSwitchTicks = 0;
    unsigned intermediateChecks = 0;
} pickupSwitch;
constexpr int ArrowSwitchFlag = 29;
struct ArrowSwitchCheck {
    Actor* eye = nullptr;
    unsigned pausedTicks = 0;
    unsigned resumedTick = 0;
    unsigned menuTicks = 0;
    int initialAmmo = 0;
    int arrowType = ARROW_NORMAL;
    int initialMagic = 0;
    int magicCost = 0;
    unsigned detachedTick = 0;
    unsigned hitTick = 0;
    unsigned setTick = 0;
    unsigned hits = 0;
    unsigned worldUpdates = 0;
    bool beforeSwitchUpdate = false;
    Vec3f flightStart{};
    Vec3f firstMovement{};
    bool haveMovement = false;
} arrowSwitch;
struct CombatItemCheck {
    Actor* receiver = nullptr;
    int item = ITEM_NONE;
    int switchFlag = -1;
    int initialAmmo = 0;
    int initialHealth = 0;
    int minimumHealth = 0;
    unsigned projectiles = 0;
    unsigned hits = 0;
    unsigned hitTick = 0;
    unsigned responseTick = 0;
    unsigned stunWorldUpdates = 0;
} combatItem;
struct GohmaContactCheck {
    uint64_t heldEpoch = 0;
    bool hitStop = false;
    unsigned frozenFrames = 0;
    BossGoma* boss = nullptr;
    int initialHealth = 0;
    int finalHealth = 0;
    unsigned firstDamageTick = 0;
    unsigned lastDamageTick = 0;
    unsigned damageUpdates = 0;
} gohmaContact;
struct BoomerangCheck {
    bool enabled = false;
    Actor* projectile = nullptr;
    unsigned spawns = 0;
    unsigned worldUpdates = 0;
    unsigned lastUpdateTick = 0;
    unsigned returnTick = 0;
    unsigned returnUpdate = 0;
    unsigned catchTick = 0;
    float catchSpeed = 0.0f;
} boomerang;
constexpr int ShopStartingRupees = 50;
constexpr int ShopStartingNuts = 2;
constexpr int ShopNutPrice = 15;
constexpr int ShopNutCount = 5;
struct AnjuTradeCheck {
    Actor* npc = nullptr;
    bool wrong = false, decline = false;
    bool gettingItem = false;
    unsigned requests = 0, handoffs = 0, inventoryChanges = 0;
    uint64_t introduction = 0, prompt = 0, refusal = 0, grant = 0, completion = 0, recovery = 0;
    unsigned choiceText = 0;
    uint64_t exchangeQ = UINT64_MAX, textQ = UINT64_MAX, receiveQ = UINT64_MAX, grantQ = UINT64_MAX;
    int item = ITEM_NONE;
    int initialItem() const { return wrong ? ITEM_POCKET_EGG : ITEM_POCKET_CUCCO; }
} anju;

struct ShopPurchaseCheck {
    Actor* keeper = nullptr;
    int beforeState = OSSAN_STATE_IDLE;
    int lastState = OSSAN_STATE_IDLE;
    int lastCursor = -1;
    int selectedPrice = 0;
    int selectedCount = 0;
    unsigned checkoutTick = 0;
    unsigned purchases = 0;
    unsigned exitTick = 0;
    bool fanfare = false;
    int refusalText = 0, initialRupees = ShopStartingRupees, initialNuts = ShopStartingNuts;
    unsigned refusals = 0, resumedTick = 0;
    unsigned itemHandoffTick = 0, chargeTick = 0, charges = 0, highStepsAfterExit = 0;
    json route = json::array();
} shopPurchase;
struct LedgeTraversalCheck {
    int wallIndex = -1;
    Vec3f edge{};
    Vec3f outward{};
    unsigned grabTick = 0;
    unsigned readyTick = 0;
    unsigned climbTick = 0;
    unsigned finishTick = 0;
    unsigned heldTicks = 0;
    unsigned immediateClimbs = 0;
    float hangY = 0.0f;
    float maxHangDrift = 0.0f;
    int initialHealth = 0;
} ledgeTraversal;
struct HardLandingCheck {
    int height = 0;
    int initialHealth = 0;
    int healthBefore = 0;
    int stunBefore = 0;
    unsigned damageEvents = 0;
    unsigned impactTick = 0;
    unsigned firstDecrementTick = 0;
    unsigned recoveryTick = 0;
    unsigned worldDecrements = 0;
    unsigned heldSubsteps = 0;
    bool movedAfterRecovery = false;
} hardLanding;
struct WarpPad {
    const char* name;
    int song, quest, learned, scene, entrance;
};
constexpr WarpPad warpPads[] = {
    { "minuet", OCARINA_SONG_MINUET, QUEST_SONG_MINUET, EVENTCHKINF_LEARNED_MINUET_OF_FOREST,
      SCENE_SACRED_FOREST_MEADOW, ENTR_SACRED_FOREST_MEADOW_WARP_PAD },
    { "nocturne", OCARINA_SONG_NOCTURNE, QUEST_SONG_NOCTURNE, EVENTCHKINF_LEARNED_NOCTURNE_OF_SHADOW,
      SCENE_GRAVEYARD, ENTR_GRAVEYARD_WARP_PAD },
    { "requiem", OCARINA_SONG_REQUIEM, QUEST_SONG_REQUIEM, EVENTCHKINF_LEARNED_REQUIEM_OF_SPIRIT,
      SCENE_DESERT_COLOSSUS, ENTR_DESERT_COLOSSUS_WARP_PAD },
    { "bolero", OCARINA_SONG_BOLERO, QUEST_SONG_BOLERO, EVENTCHKINF_LEARNED_BOLERO_OF_FIRE,
      SCENE_DEATH_MOUNTAIN_CRATER, ENTR_DEATH_MOUNTAIN_CRATER_WARP_PAD },
    { "serenade", OCARINA_SONG_SERENADE, QUEST_SONG_SERENADE, EVENTCHKINF_LEARNED_SERENADE_OF_WATER,
      SCENE_LAKE_HYLIA, ENTR_LAKE_HYLIA_WARP_PAD },
    { "prelude", OCARINA_SONG_PRELUDE, QUEST_SONG_PRELUDE, EVENTCHKINF_LEARNED_PRELUDE_OF_LIGHT,
      SCENE_TEMPLE_OF_TIME, ENTR_TEMPLE_OF_TIME_WARP_PAD },
};
const WarpPad* warpPad = nullptr;
struct SongWarpCheck {
    bool verifyArrival = false;
    unsigned promptTick = 0;
    unsigned destinationTick = 0;
    unsigned firstWarpUpdateTick = 0;
    unsigned playerHiddenTick = 0;
    unsigned transitionTick = 0;
    unsigned maxDepartureActors = 0;
    unsigned arrivalTick = 0;
    unsigned arrivalEffectTick = 0;
    unsigned hiddenWaitUpdates = 0;
    unsigned revealTick = 0;
    unsigned groundedTick = 0;
    unsigned controlTick = 0;
    unsigned movementTick = 0;
    unsigned resumedHz = 0;
    Vec3f controlPosition{};
} songWarp;
struct MinuetLessonCheck {
    bool enabled = false;
    unsigned grantTick = 0;
    unsigned startTick = 0;
    unsigned cutsceneFrames = 0;
    unsigned controlTick = 0;
    unsigned movementTick = 0;
    unsigned resumedHz = 0;
    unsigned advanceEdges = 0;
    unsigned playbackSuccessTick = 0;
    unsigned handoffHolds = 0, scriptedUpdates = 0;
    unsigned cueBefore = 0, cuePlacements = 0;
    json cueChanges = json::array();
    Vec3f controlPosition{};
} minuetLesson;
struct FaroreReturnCheck {
    bool enabled = false;
    bool movedAfterArrival = false;
    uint64_t choiceTick = 0;
    uint64_t departureTick = 0;
    uint64_t arrivalTick = 0;
    uint64_t revealTick = 0;
    uint64_t groundedTick = 0;
    unsigned hiddenUpdates = 0;
    unsigned resumedHz = 0;
    s16 entrance = -1;
    s8 room = -1;
    Vec3f anchor{};
} faroreReturn;
struct StrafeObservation {
    const Actor* target = nullptr;
    float speed = 0.0f;
    float blend = 0.0f;
    float maxAcceleration = 0.0f;
    float maxBrake = 0.0f;
    float maxBlendStep = 0.0f;
    unsigned samples = 0;
} strafe;
uint64_t stalfosFirstExit=UINT64_MAX, stalfosWorldUpdates=0;
int stalfosInitialHealth=0, stalfosPlayerHealth=0;
bool performanceOnly = false;
struct FrameTiming {
    double previous = 0, windowStart = 0;
    uint64_t intervals = 0, slowFrames = 0, windows = 0, maximumFrame = 0, windowIntervals = 0, excluded = 0;
    double totalMs = 0, maximumMs = 0, worstWindowMs = 0;
    std::array<uint64_t, 2001> histogram{}; // 0.05-ms buckets, bounded at100ms
    NativeValidation::Ring<double, 64> tail;
    std::array<uint64_t, 6> slowByOffset{};
    void Add(double now, bool exclude = false) {
        if (exclude) {
            ++excluded;
            previous = windowStart = now;
            windowIntervals = 0;
            return;
        }
        if (previous) {
            double ms = (now - previous) * 1000;
            ++intervals; totalMs += ms;
            if (ms > maximumMs) { maximumMs = ms; maximumFrame = intervals; }
            slowFrames += ms > 12.5;
            if (ms > 12.5) ++slowByOffset[intervals % 6];
            ++histogram[std::min<size_t>(2000, static_cast<size_t>(ms * 20))];
            tail.Push(ms);
            if (++windowIntervals == 120) {
                worstWindowMs = std::max(worstWindowMs,
                    (now - windowStart) * 1000);
                windowStart = now; ++windows; windowIntervals = 0;
            }
        } else windowStart = now;
        previous = now;
    }
    double Percentile(double fraction) const {
        uint64_t count = 0;
        for (size_t i = 0; i < histogram.size(); ++i) {
            count += histogram[i];
            if (count >= static_cast<uint64_t>(std::ceil(intervals * fraction))) return (i + 1) * 0.05;
        }
        return maximumMs;
    }
} frameTiming, completionTiming, steadyFrameTiming;
Fast::ShaderCompilationStats previousShaderStats;
uint64_t measuredShaderCompilations = 0, measuredShaderCacheHits = 0;
double measuredShaderCompileMs = 0;
bool previousFrameCompiled = false;
double lastInputPoll = 0, maxInputToPresentMs = 0, totalInputToPresentMs = 0;
uint64_t inputToPresentSamples = 0, inputToPresentOverBudget = 0;
bool verifyPresentationPurity = false, purityNegativeControl = false;
bool observeTemporal = false, singleStepControl = false;
bool detailedSnapshots = false;
std::filesystem::path referenceCheckpoints;
json checkpoints = json::array(), expectedCheckpoints;
std::unique_ptr<NativeValidation::Assertions> onlineAssertions;
NativeValidation::Ring<json, 4> boundaryRing;
void DumpFailureDiagnostics();
PlayerTemporal::CanonicalControl qaControl;
PlayerTemporal::PlayerStepControl qaPlayerControl;
uint64_t qaSequence = 0, qaHolds = 0;
json qaPlayerCommands = json::array();
std::map<std::string, unsigned> worldOpportunities;
std::ofstream temporalSnapshots;
std::ofstream playerStepSnapshots;
std::ofstream playerInputEvents;
json purityCoverage = json::object(), admissionCoverage = json::object();
json fixture, previousPhase;
std::filesystem::path output;
std::ofstream snapshots, trace;
std::vector<std::string> pendingTrace;
uint64_t tick = 0, setupFrames = 0, engineFrames = 0, audioBlocks = 0, audioSamples = 0, sequence = 0;
uint64_t spawnOrdinal = 0, sceneEpoch = 0;
Vec3f openingEye{}, openingAt{};
uint32_t audioClockCalls = 0;
int updateCalls = 0, drawCalls = 0;
uint64_t playerPoseGeneration = 0, playerContacts = 0;
std::string phase = "initialization";
std::unordered_map<Actor*, uint64_t> actorIds;
Actor* currentActor = nullptr;
Actor* distantTarget = nullptr;
Actor* bridgeTarget = nullptr;
uint64_t bridgeTargetUpdates = 0, bridgeCuts = 0;
uint64_t bridgeCutWorldQ = 0, bridgeCutReplayQ = 0;
uint16_t bridgeParts = 0xffff;
int16_t bridgeCooldown = 0;
bool bridgeInvalidated = false;
Actor* interactionTarget = nullptr;
std::string interactionKind;
uint64_t interactionUpdates = 0, interactionTalkQ = UINT64_MAX, interactionWorldEdges = 0, interactionOverlaps = 0;
uint64_t interactionTextboxQ = UINT64_MAX;
uint64_t dialogueClosingChecks = 0;
bool dialogueCloseInjected = false, dialogueClosingStep = false;
uint64_t interactionBushes = 0, interactionContacts = 0;
bool interactionDestroyed = false;
json mechanicSamples = json::array();
json spinEvents = json::array();
const void* spinAnimation = nullptr;
int spinStage = -2, spinActionVar = -1000;
bool spinReleasing = false;
json Animation(SkelAnime& animation);

void ObserveSpin(Player* p, uint64_t timeQ) {
    if (fixture.value("mechanic_case", std::string()) != "spin") return;
    const bool charging = (p->stateFlags1 & PLAYER_STATE1_CHARGING_SPIN_ATTACK) != 0;
    // EnMThunder consumes/clears the request flag later in the world tick.
    // Observe the actual melee action as well, at either sampling boundary.
    const bool releasing = (p->stateFlags2 & PLAYER_STATE2_SPIN_ATTACKING) != 0 ||
        (p->meleeWeaponAnimation >= PLAYER_MWA_SPIN_ATTACK_1H &&
         std::strcmp(NativeSimTest_PlayerActionName(p), "Player_Action_808502D0") == 0);
    const int stage = !charging ? -1 : p->unk_858 < .1f ? 0 : p->unk_858 <= .15f ? 1 : p->unk_858 < .85f ? 2 : 3;
    if (spinAnimation != p->skelAnime.animation || stage != spinStage || releasing != spinReleasing ||
        (charging && spinActionVar != p->av2.actionVar2)) {
        spinEvents.push_back({{"q",timeQ},{"charge",p->unk_858},{"stage",stage},{"spin",releasing},
            {"action_var",p->av2.actionVar2},{"frame",p->skelAnime.curFrame},
            {"action",NativeSimTest_PlayerActionName(p)},{"melee_animation",p->meleeWeaponAnimation},
            {"magic",gSaveContext.magic},{"magic_state",gSaveContext.magicState},
            {"animation",Animation(p->skelAnime)}});
        spinAnimation = p->skelAnime.animation; spinStage = stage;
        spinReleasing = releasing; spinActionVar = p->av2.actionVar2;
    }
}
int mechanicHealth = 0;
uint64_t mechanicHeldBombSteps = 0, mechanicHeldExplosionSteps = 0, mechanicDamageSteps = 0;
uint64_t mechanicCrawlSteps = 0, mechanicCrawlCameraSteps = 0;
float mechanicCrawlFarthestZ = 0;
uint64_t mechanicMountedTicks = 0, mechanicHorseAEdges = 0, mechanicCarrotsUsed = 0;
int mechanicLastCarrots = -1;
uint64_t mechanicWaterTicks = 0, mechanicCurrentTicks = 0, aimResponseChecks = 0;
float mechanicBodyMaxStep = 0;
uint64_t mechanicBodySteps = 0;
json mechanicBodyPeak;
uint64_t highWorldTransactions = 0, previousWorldHighSteps = 0;
uint64_t phaseContactOrder = 14695981039346656037ull, phaseContactEvents = 0;
json phaseContactBoundaries = json::array();
uint32_t liveState2Seen = 0;
std::map<uint32_t, uint64_t> liveState2Samples;
uint64_t liveHintSamples = 0, liveStatusFrames = 0;
uint64_t renderAttempts = 0, renderedFrames = 0, firstPersonFrames = 0, worldCUpEdges = 0;
uint64_t currentPlayerPoseSubmissions = 0;
json nextFrameResponses = json::array();
PlayerPosePacket previousPresentedPose{};
bool havePresentedPose = false;
Player previousPresentedPlayer{};
Player previousTransitionPlayer{};
bool haveTransitionPlayer = false;
std::ofstream actionTransitions;
uint64_t transitionActionStart = 0;
std::chrono::steady_clock::time_point renderStart;
void ObserveLiveIndicators(Player* player) {
    if (!fixture.value("observe_live_indicators",false)) return;
    liveState2Seen |= player->stateFlags2;
    ++liveState2Samples[player->stateFlags2];
    liveHintSamples += player->naviTextId > 0;
}
std::vector<Actor*> actorScope;
struct Stream { uint64_t calls = 0, drawCalls = 0; uint32_t state = 0; uint64_t order = 14695981039346656037ull; };
std::map<std::string, Stream> streams;
[[noreturn]] void Fail(const std::string& message);
struct StepObservation {
    PlayerTemporalObservation temporal{};
    Player player{}; // private bounded copies, pointers are never followed by the dumper
    uint64_t worldTick=0;
    Vec3f targetPosition{},targetFocus{};
    Vec3s cameraInput{};
    int cameraMode=0;
};
NativeValidation::Ring<StepObservation,32> stepRing;
StepObservation previousStep;
bool havePreviousStep=false, posePending=false;
Player poseBefore{};
uint64_t highSteps=0,motionChecks=0,movingChecks=0,animationChecks=0,cameraChanges=0,targetChecks=0;
uint64_t poseChecks=0,warmChecks=0,sweepChecks=0,noMotionChecks=0,targetWorldUpdates=0;
uint64_t hiddenWorldSteps = 0;
uint64_t committedPoseChecks = 0, poseSerialBeforeStep = 0, highObservationGaps = 0;
json controlChecks=json::array();
bool Equal(Vec3f a,Vec3f b) { return a.x==b.x && a.y==b.y && a.z==b.z; }
void DumpFailureDiagnostics() {
    // Do not call gameplay/Float() here: this path must also handle nonfinite state.
    try {
        std::ofstream boundaries(output/"failure-boundaries.jsonl");
        boundaryRing.Visit([&](const json& row){boundaries<<row.dump()<<'\n';});
        std::ofstream steps(output/"failure-player-steps.jsonl");
        stepRing.Visit([&](const StepObservation& s){
            auto vec=[](Vec3f v){return json::array({v.x,v.y,v.z});};
            json weapons=json::array(),joints=json::array(),quads=json::array();
            for (const auto& w:s.player.meleeWeaponInfo) weapons.push_back({{"active",w.active},{"base",vec(w.base)},{"tip",vec(w.tip)}});
            for (const auto& j:s.player.jointTable) joints.push_back({j.x,j.y,j.z});
            for (const auto& q:s.player.meleeWeaponQuads) { json points=json::array();for (auto v:q.dim.quad) points.push_back(vec(v));quads.push_back(points); }
            steps<<json{{"tick",s.worldTick},{"step",s.temporal.step},{"start_q",s.temporal.start},{"end_q",s.temporal.end},
                {"pose",s.temporal.pose},{"animation_generation",s.temporal.animation},
                {"input_sequence",s.temporal.sequence},{"pressed",s.temporal.pressed},{"released",s.temporal.released},
                {"position",vec(s.player.actor.world.pos)},{"velocity",vec(s.player.actor.velocity)},
                {"frame",s.player.skelAnime.curFrame},{"speed",s.player.skelAnime.playSpeed},
                {"yaw",s.player.yaw},{"melee_state",s.player.meleeWeaponState},{"bg_flags",s.player.actor.bgCheckFlags},
                {"joints",joints},{"weapons",weapons},{"quads",quads},
                {"target_position",vec(s.targetPosition)},{"target_focus",vec(s.targetFocus)},
                {"camera_mode",s.cameraMode},{"camera_input",{s.cameraInput.x,s.cameraInput.y,s.cameraInput.z}}}.dump()<<'\n';
        });
    } catch (...) { /* Preserve the original diagnostic failure even if disk is full. */ }
}
void CheckPose(const char* site, Player* player) {
    if (!measuring) return;
    const auto timing = PlayerTemporal_Observe();
    if (!timing.high) return;
    auto fail=[&](const char* message) {
        StepObservation current;current.player=*player;current.temporal=PlayerTemporal_Observe();current.worldTick=tick;
        stepRing.Push(current);Fail(message);
    };
    const bool begin=std::strcmp(site,"pose.begin")==0 || std::strcmp(site,"player_step.begin")==0;
    const bool end=std::strcmp(site,"pose.end")==0 || std::strcmp(site,"player_step.end")==0;
    if (begin) {
        if (posePending) fail("overlapping authoritative pose");
        poseSerialBeforeStep = timing.pose;
        poseBefore = *player;
        posePending = true;
    }
    if (!end) return;
    if (!posePending) fail("missing authoritative pose begin");
    ++poseChecks;posePending=false;
    for (unsigned i=1;i<3;++i) {
        const auto& a=poseBefore.meleeWeaponInfo[i];const auto& b=player->meleeWeaponInfo[i];
        const auto& old=poseBefore.meleeWeaponQuads[i-1].dim.quad;const auto& now=player->meleeWeaponQuads[i-1].dim.quad;
        bool same=true;for (unsigned j=0;j<4;++j) same &= Equal(old[j],now[j]);
        if (!a.active && b.active) { if (!same) fail("sword warm-up changed swept quad");++warmChecks; }
        else if (a.active && b.active && poseBefore.meleeWeaponState>0 && player->meleeWeaponState>0) {
            if (Equal(a.base,b.base) && Equal(a.tip,b.tip)) {
                if (!same) fail("unchanged sword endpoints changed swept quad");++noMotionChecks;
            } else {
                if (!Equal(now[0],b.base) || !Equal(now[1],b.tip) || !Equal(now[2],a.base) || !Equal(now[3],a.tip))
                    fail("sword sweep lost committed endpoint history");
                ++sweepChecks;
            }
        }
    }
}

std::string Hex(uint64_t value, int width) {
    std::ostringstream str;
    str << std::hex << std::setfill('0') << std::setw(width) << value;
    return str.str();
}
[[noreturn]] void Fail(const std::string& message) {
    if (!output.empty()) DumpFailureDiagnostics();
    if (!output.empty() && !std::filesystem::exists(output / "result.json")) {
        std::ofstream file(output / "result.json");
        file << json{{"schema", 1}, {"status", "fail"}, {"error", message}, {"tick", tick},
                     {"phase", phase}, {"ticks_completed", tick}}.dump(2) << '\n';
    }
    if (snapshots.is_open()) snapshots.flush();
    if (trace.is_open()) trace.flush();
    fprintf(stderr, "Native simulation test failed at tick %llu (%s): %s\n",
            static_cast<unsigned long long>(tick), phase.c_str(), message.c_str());
    if (performanceOnly) OTRAudio_Exit();
    std::exit(2);
}

// These fixtures seed status state once, then observe the real Player update.
// They do not run a duplicate status helper or replace the Player action.
struct PlayerStatusState {
    int shock = 0, shockPhase = 0, health = 0;
    bool burning = false;
    uint64_t effectEpochs = 0;
    std::array<uint8_t, PLAYER_BODYPART_MAX> flames{};
};
struct PlayerStatusChecks {
    bool open = false, world = false, shockSeeded = false, burnSeeded = false;
    bool extinguishSeeded = false, extinguishInjected = false;
    uint64_t worlds = 0, intermediates = 0, shockTicks = 0, burnTicks = 0;
    uint64_t shockExpiries = 0, burnExpiries = 0, damagePulses = 0, burnStartTick = 0;
    uint64_t extinguishTicks = 0, extinguishExpiries = 0, extinguishDamagePulses = 0;
    uint64_t extinguishEffectChecks = 0, intermediateEffectChecks = 0;
    int initialHealth = 0;
    PlayerStatusState before;
} playerStatusChecks;

PlayerStatusState ReadPlayerStatus(Player* player) {
    PlayerStatusState state;
    state.shock = player->bodyShockTimer;
    state.shockPhase = player->unk_892;
    state.health = gSaveContext.health;
    state.burning = player->bodyIsBurning != 0;
    // Slot epochs increase on effect insertion, including replacement of a
    // still-live effect. Unlike live counts, they detect duplicate emissions.
    for (int i = 0; i < sEffectSsInfo.tableSize; ++i) state.effectEpochs += sEffectSsInfo.table[i].epoch;
    std::memcpy(state.flames.data(), player->bodyFlameTimers, state.flames.size());
    return state;
}

void ObservePlayerStatus(const char* site, PlayState* play) {
    if (!enabled || !measuring || !fixture.value("test_player_status_cadence", false)) return;
    const bool worldBegin = !std::strcmp(site, "actor.update.begin");
    const bool intermediateBegin = !std::strcmp(site, "player_step.begin");
    const bool worldEnd = !std::strcmp(site, "actor.update.end");
    const bool intermediateEnd = !std::strcmp(site, "player_step.end");
    if (!worldBegin && !intermediateBegin && !worldEnd && !intermediateEnd) return;
    auto* player = GET_PLAYER(play);
    auto& check = playerStatusChecks;
    auto require = [&](bool condition, const std::string& detail) {
        if (!condition) Fail(std::string("Player status cadence at ") + site + ": " + detail);
    };
    if (worldBegin || intermediateBegin) {
        require(!check.open, "missing previous end observation");
        if (worldBegin && !check.shockSeeded) {
            require(tick == 0 && !player->bodyShockTimer && !player->bodyIsBurning,
                    "status fixture did not start cleanly");
            require(gSaveContext.health > 20 && player->invincibilityTimer == 0,
                    "status fixture requires healthy, vulnerable Player");
            player->bodyShockTimer = 40;
            player->unk_892 = 0;
            check.initialHealth = gSaveContext.health;
            check.shockSeeded = true;
        }
        if (worldBegin && !check.burnSeeded && tick >= 42 && (play->gameplayFrames & 7) == 0) {
            require(player->bodyShockTimer == 0, "shock did not expire before burn stage");
            // Twenty world decrements cover damage opportunities at0,8,16,
            // followed by a zero/expired stage. No shield destruction is seeded.
            player->bodyIsBurning = true;
            std::memset(player->bodyFlameTimers, 20, sizeof(player->bodyFlameTimers));
            check.burnStartTick = tick;
            check.burnSeeded = true;
        }
        if (worldBegin && tick == 72) {
            require(!player->bodyIsBurning && check.burnTicks == 20 && check.burnExpiries == 1 &&
                        check.damagePulses == 3 && gSaveContext.health == check.initialHealth - 3,
                    "natural burn stage incomplete before extinguish stage");
            player->bodyIsBurning = true;
            std::memset(player->bodyFlameTimers, 20, sizeof(player->bodyFlameTimers));
            check.extinguishSeeded = true;
        }
        const bool injectFootstep = check.extinguishSeeded && !check.extinguishInjected &&
            ((intermediateBegin && tick == 72) ||
             (worldBegin && tick == 73 && fixture.value("player_hz", 20) == 20));
        if (injectFootstep) {
            // Inject the incoming event only. The production Player update
            // must clear its flag and retain its world-owned extinguish effect.
            // This covers event retention, not a running/rolling animation.
            player->stateFlags2 |= PLAYER_STATE2_FOOTSTEP;
            check.extinguishInjected = true;
        }
        require(player->linearVelocity == 0.0f &&
                    (!(player->stateFlags2 & PLAYER_STATE2_FOOTSTEP) || injectFootstep) &&
                    !(player->stateFlags1 & (PLAYER_STATE1_IN_CUTSCENE | PLAYER_STATE1_DEAD)) &&
                    player->invincibilityTimer == 0 && player->currentShield != PLAYER_SHIELD_DEKU &&
                    player->currentTunic != PLAYER_TUNIC_GORON,
                "isolated idle/status preconditions changed");
        check.before = ReadPlayerStatus(player);
        check.world = worldBegin;
        check.open = true;
        return;
    }

    require(check.open && check.world == worldEnd, "unpaired status observation");
    const auto after = ReadPlayerStatus(player);
    const auto& before = check.before;
    const int expectedShock = check.world && before.shock ? before.shock - 1 : before.shock;
    require(after.shock == expectedShock, "shock expected " + std::to_string(expectedShock) +
                ", got " + std::to_string(after.shock));
    if (!check.world) {
        require(after.shockPhase == before.shockPhase, "intermediate shock effect advanced");
        require(after.effectEpochs == before.effectEpochs, "intermediate status effect emitted");
        ++check.intermediateEffectChecks;
    }
    int expectedFlame = before.flames[0];
    if (check.world && before.burning && expectedFlame > 0) --expectedFlame;
    if (check.world && tick == 73) {
        require(check.extinguishInjected, "extinguish event was not injected");
        expectedFlame = 0;
        require(after.effectEpochs == before.effectEpochs, "extinguished burn emitted another effect");
        ++check.extinguishEffectChecks;
    }
    require(!(player->stateFlags2 & PLAYER_STATE2_FOOTSTEP), "incoming footstep event was not cleared");
    for (size_t i = 0; i < after.flames.size(); ++i) {
        const int expected = check.world && before.burning ? expectedFlame : before.flames[i];
        require(after.flames[i] == expected, "flame " + std::to_string(i) + " expected " +
                    std::to_string(expected) + ", got " + std::to_string(after.flames[i]));
    }
    const bool expectedBurning = check.world && before.burning ? expectedFlame > 0 : before.burning;
    require(after.burning == expectedBurning, "burn expiry changed at wrong opportunity");
    const bool damageDue = check.world && before.burning && expectedFlame > 0 &&
        (play->gameplayFrames & 7) == 0;
    const int expectedHealth = before.health - (damageDue ? 1 : 0);
    require(after.health == expectedHealth, "health expected " + std::to_string(expectedHealth) +
                ", got " + std::to_string(after.health));
    if (check.world) {
        ++check.worlds;
        check.shockTicks += before.shock > 0;
        check.shockExpiries += before.shock > 0 && after.shock == 0;
        if (check.extinguishSeeded) {
            check.extinguishTicks += before.burning;
            check.extinguishExpiries += before.burning && !after.burning;
            check.extinguishDamagePulses += damageDue;
        } else {
            check.burnTicks += before.burning;
            check.burnExpiries += before.burning && !after.burning;
            check.damagePulses += damageDue;
        }
    } else ++check.intermediates;
    check.open = false;
}

void FinishPlayerStatusChecks() {
    if (!fixture.value("test_player_status_cadence", false)) return;
    const auto& check = playerStatusChecks;
    const unsigned playerHz = fixture.value("player_hz", 20);
    const bool passed = !check.open && check.shockSeeded && check.burnSeeded && check.worlds == tick &&
        check.intermediates == tick * (playerHz / 20 - 1) && check.shockTicks == 40 && check.burnTicks == 20 &&
        check.shockExpiries == 1 && check.burnExpiries == 1 && check.damagePulses == 3 &&
        check.extinguishSeeded && check.extinguishInjected && check.extinguishTicks == 2 &&
        check.extinguishExpiries == 1 && check.extinguishEffectChecks == 1 &&
        check.intermediateEffectChecks == check.intermediates && check.extinguishDamagePulses <= 1 &&
        gSaveContext.health == check.initialHealth - 3 - static_cast<int>(check.extinguishDamagePulses);
    const json report = {{"status", passed ? "pass" : "fail"}, {"player_hz", playerHz},
        {"world_checks", check.worlds}, {"intermediate_checks", check.intermediates},
        {"shock_ticks", check.shockTicks}, {"shock_expiries", check.shockExpiries},
        {"burn_start_tick", check.burnStartTick}, {"burn_ticks", check.burnTicks},
        {"burn_expiries", check.burnExpiries}, {"damage_pulses", check.damagePulses},
        {"extinguish_event_injected", check.extinguishInjected}, {"extinguish_ticks", check.extinguishTicks},
        {"extinguish_expiries", check.extinguishExpiries}, {"extinguish_damage_pulses", check.extinguishDamagePulses},
        {"extinguish_no_effect_checks", check.extinguishEffectChecks},
        {"intermediate_no_effect_checks", check.intermediateEffectChecks},
        {"health_delta", gSaveContext.health - check.initialHealth}};
    { std::ofstream file(output / "player-status-cadence.json"); file << report.dump(2) << '\n';
      if (!file) Fail("Player status receipt write failed"); }
    if (!passed) Fail("Player status cadence coverage incomplete: " + report.dump());
}

// Bounded action tests use the real damage entry and a real hook actor's latch
// handoff. They do not claim to exercise an enemy collision or a hookable target.
struct ActionRateChecks {
    std::string kind;
    bool open = false, world = false, beforeActive = false, entered = false, finished = false;
    bool beforeParent = false, analogStruggle = false;
    int beforeTimer = 0, beforePhase = 0, beforeHealth = 0, initialHealth = 0;
    uint16_t pressed = 0;
    Vec3f position{}, velocity{};
    ArmsHook* hook = nullptr;
    uint64_t samples = 0, worldCounts = 0, intermediateChecks = 0, damagePulses = 0;
    uint64_t inputEdges = 0, firstInputQ = 0, entryQ = 0, releaseQ = 0, exitQ = 0, motionChecks = 0;
    uint64_t analogProgress = 0;
    double maxMotion = 0, travel = 0;
} actionRateChecks;

void ObserveActionRate(const char* site, PlayState* play) {
    auto& c = actionRateChecks;
    if (!enabled || !measuring || c.kind.empty()) return;
    const bool begin = !std::strcmp(site, "actor.update.begin") || !std::strcmp(site, "player_step.begin");
    const bool end = !std::strcmp(site, "actor.update.end") || !std::strcmp(site, "player_step.end");
    const bool hookMotion = !std::strcmp(site, "hookshot.motion.end");
    if (!begin && !end && !hookMotion) return;
    auto* p = GET_PLAYER(play);
    const auto time = PlayerTemporal_Observe();
    const uint64_t q = tick * 6 + (time.high ? time.start % 6 : 0);
    const bool hook = c.kind == "hookshot", freeze = c.kind == "freeze";
    const char* name = hook ? "Player_Action_80850AEC" : freeze ? "Player_Action_8084FB10" : "Player_Action_8084FBF4";
    auto active = [&]() { return !std::strcmp(NativeSimTest_PlayerActionName(p), name); };
    auto require = [&](bool okay, const char* why) {
        if (!okay) Fail(c.kind + " action rate at q" + std::to_string(q) + ": " + why);
    };
    if (hookMotion) {
        if (!hook) return;
        require(c.open && c.beforeActive, "hook motion outside its action");
        // Observe the pull before queued animation translation. Intermediate
        // step.end includes root motion; canonical actor.update.end precedes it.
        const float gain = time.high && !p->actor.child ? float(time.end - time.start) / 6.0f : 1.0f;
        const float before[] = {c.position.x,c.position.y,c.position.z};
        const float velocity[] = {c.velocity.x,c.velocity.y,c.velocity.z};
        const float after[] = {p->actor.world.pos.x,p->actor.world.pos.y,p->actor.world.pos.z};
        double squared = 0;
        for (int i = 0; i < 3; ++i) {
            require(std::isfinite(after[i]) && std::fabs(after[i] - (before[i] + velocity[i] * gain)) < 0.002f,
                    "hook displacement did not match its world pull or terminal correction");
            squared += double(after[i]-before[i]) * (after[i]-before[i]);
        }
        const double distance = std::sqrt(squared);
        if (c.beforeParent) {
            require(distance <= 30.001 * gain, "hook exceeded its 30-units-per-world pull cap");
            c.maxMotion = std::max(c.maxMotion,distance); c.travel += distance; ++c.motionChecks;
        }
        return;
    }
    if (begin) {
        require(!c.open, "unpaired begin");
        c.world = !std::strcmp(site, "actor.update.begin");
        // Observation retains the last consumed event. At begin, time.step is
        // the previous committed step, so only its successor owns a fresh edge.
        c.pressed = c.world ? play->state.input[0].press.button :
            (time.consumingStep == time.step + 1 ? time.pressed : 0);
        if (!hook && c.world && tick == 2) {
            require((p->actor.bgCheckFlags & BGCHECKFLAG_GROUND) && !p->invincibilityTimer,
                    "damage entry requires grounded vulnerable Player");
            c.initialHealth = gSaveContext.health;
            p->actor.colChkInfo.damage = 4;
            func_80837C0C(play, p, freeze ? PLAYER_HIT_RESPONSE_FROZEN : PLAYER_HIT_RESPONSE_ELECTRIFIED,
                         0.0f, 0.0f, p->yaw, 20);
            require(active() && p->av2.actionVar2 == (freeze ? 0 : 20), "real damage entry failed");
            require(gSaveContext.health == c.initialHealth - 4, "initial damage was not applied once");
        }
        if (hook && c.world && tick == 30) {
            require(Player_HoldsHookshot(p) && p->heldActor && p->heldActor->id == ACTOR_ARMS_HOOK,
                    "C-item input did not produce a held hook");
            c.hook = reinterpret_cast<ArmsHook*>(p->heldActor);
            // Author the latch boundary, not a Player action or a flight velocity.
            // Subsequent world ArmsHook updates own pull velocity and release.
            p->actor.child = p->heldActor = nullptr;
            c.hook->actor.parent = nullptr;
            ArmsHook_Wait(c.hook, play);
            c.hook->timer = 0;
            c.hook->actor.world.pos = {p->unk_3C8.x + 300.0f, p->unk_3C8.y + 120.0f, p->unk_3C8.z};
            ArmsHook_PullPlayer(c.hook);
        }
        c.beforeActive = active(); c.beforeTimer = p->av2.actionVar2; c.beforePhase = p->av1.actionVar1;
        c.beforeHealth = gSaveContext.health; c.position = p->actor.world.pos; c.velocity = p->actor.velocity;
        c.beforeParent = c.hook && p->actor.parent == &c.hook->actor;
        c.open = true;
        return;
    }
    require(c.open, "unpaired end"); ++c.samples;
    if (!c.entered && active()) { c.entered = true; c.entryQ = q; }
    if (c.beforeActive && !c.finished) {
        if (!hook && (!freeze || c.beforePhase >= 0)) {
            const int edge = freeze && (c.pressed & (BTN_A | BTN_B)) ? 5 : 0;
            const int after = active() ? p->av2.actionVar2 : 0;
            const int expected = c.beforeTimer + (freeze ? int(c.world)+edge : -int(c.world));
            if (c.analogStruggle) {
                const int analog = after - expected;
                require(analog >= 0 && analog <= 5 && (c.world || analog == 0),
                        "analog struggle escaped world-sample ownership");
                c.analogProgress += analog;
            } else {
                require(after == expected, "action timer or struggle input has incorrect cadence");
            }
            if (c.world) ++c.worldCounts; else ++c.intermediateChecks;
            if (edge) { if (!c.inputEdges) c.firstInputQ = q; ++c.inputEdges; }
            const int damage = freeze && c.world && play->gameplayFrames % 4 == 0 &&
                !p->invincibilityTimer && !Player_InBlockingCsMode(play,p) ? 1 : 0;
            require(gSaveContext.health == c.beforeHealth - damage, "periodic damage repeated or skipped");
            c.damagePulses += damage;
            if (freeze && p->av1.actionVar1 < 0 && !c.releaseQ) c.releaseQ = q;
        }
        if (!active()) {
            c.finished = true; c.exitQ = q;
            if (hook) require(!p->actor.parent && p->heldActor == &c.hook->actor, "hook release ownership failed");
        }
    }
    c.open = false;
}

void FinishActionRate() {
    const auto& c = actionRateChecks;
    if (c.kind.empty()) return;
    const bool hook = c.kind == "hookshot", freeze = c.kind == "freeze";
    const unsigned hz = fixture.value("player_hz",20);
    const bool passed = c.entered && c.finished && !c.open && c.samples == tick * (hz/20) &&
        (hook ? c.motionChecks > 5 && c.travel > 150 :
         // The scripted three-turns/second gesture's canonical20 receipt awards
         // 35 points and releases at q372. Require those same world boundaries.
         ((c.analogStruggle ? c.analogProgress == 35 && c.worldCounts == 61 && c.releaseQ == 372 :
                             c.worldCounts == (freeze ? 96 : 20)) &&
          (hz == 20 || c.intermediateChecks > 0) &&
          (!freeze || (c.inputEdges == 1 && c.firstInputQ == (hz == 120 ? 31 : 36) && c.damagePulses > 0))));
    const json report = {{"status",passed ? "pass" : "fail"},{"mechanic",c.kind},{"player_hz",hz},
        {"samples",c.samples},{"entry_q",c.entryQ},{"release_q",c.releaseQ},{"exit_q",c.exitQ},
        {"world_counts",c.worldCounts},{"intermediate_checks",c.intermediateChecks},
        {"damage_pulses",c.damagePulses},{"input_edges",c.inputEdges},{"first_input_q",c.firstInputQ},
        {"analog_progress",c.analogProgress},
        {"motion_checks",c.motionChecks},{"checked_travel",c.travel},{"maximum_step_motion",c.maxMotion}};
    { std::ofstream f(output / "action-rate.json"); f << report.dump(2) << '\n';
      if (!f) Fail("action rate receipt write failed"); }
    if (!passed) Fail("action rate coverage incomplete: " + report.dump());
}

// Real world actors, with only their placement authored here. Actor_Spawn uses
// Shipwright's normal resource-backed object fallback outside map loading.
// No action, push accumulator, platform timer or motion is synthesized.
struct DynaChecks {
    std::string kind;
    DynaPolyActor* target = nullptr;
    Vec3f beforeActor{};
    float beforeIntent = 0, initialY = 0, firstHeight = 0;
    bool open = false, haveHeight = false, removed = false, detached = false;
    uint64_t worlds = 0, pushes = 0, pulls = 0, intermediates = 0, riders = 0;
    uint64_t rotating = 0, falling = 0, presentationCorrections = 0;
    s16 beforeYaw = 0;
    float lastY = 0, maximumCorrection = 0, firstRadius = 0;
    double maximumIntent = 0, maximumActorStep = 0, maximumRideDrift = 0;
} dynaChecks;

void SetupDynaChecks() {
    auto& c = dynaChecks; c = {};
    c.kind = fixture.value("test_dyna",std::string());
    if (c.kind.empty()) return;
    auto* play = gPlayState;
    auto* p = GET_PLAYER(play);
    if (c.kind == "rotate" || c.kind == "collapse") {
        const bool rotate = c.kind == "rotate";
        const int id = rotate ? ACTOR_BG_RELAY_OBJECTS : ACTOR_OBJ_LIFT;
        auto* actor = play->actorCtx.actorLists[ACTORCAT_BG].head;
        while (actor && (actor->id != id || !actor->update || (rotate && actor->params != 0))) actor = actor->next;
        if (!actor) Fail("authored " + c.kind + " platform not loaded");
        c.target = reinterpret_cast<DynaPolyActor*>(actor);
        c.initialY = actor->world.pos.y;
        Vec3f probe = actor->world.pos;
        if (rotate) probe.x += 25.0f;
        probe.y += 60.0f;
        CollisionPoly* poly = nullptr;
        s32 bgId = BGCHECK_SCENE;
        const float y = BgCheck_EntityRaycastFloor5(play, &play->colCtx, &poly, &bgId, &p->actor, &probe);
        if (!poly || bgId != c.target->bgId) Fail("could not place Link on the authored " + c.kind + " platform");
        func_8083C0E8(p, play);
        p->actor.world.pos = p->actor.prevPos = p->actor.home.pos = {probe.x, y, probe.z};
        p->actor.floorPoly = poly;
        p->actor.floorBgId = bgId;
        p->actor.floorHeight = y;
        p->actor.bgCheckFlags = BGCHECKFLAG_GROUND;
        p->linearVelocity = p->actor.speedXZ = 0;
        p->actor.velocity = {};
        Camera_InitPlayerSettings(GET_ACTIVE_CAM(play), p);
        return;
    }
    Vec3f pos = p->actor.world.pos;
    const bool lift = c.kind == "lift";
    if (lift) {
        pos.y += 40.0f;
    } else {
        pos.x += Math_SinS(p->yaw) * 80.0f;
        pos.z += Math_CosS(p->yaw) * 80.0f;
    }
    auto* actor = Actor_Spawn(&gPlayState->actorCtx,gPlayState,lift ? ACTOR_BG_HIDAN_FSLIFT : ACTOR_EN_AM,
        pos.x,pos.y,pos.z,0,0,0,0);
    if (!actor || !actor->update) Fail("dyna fixture actor did not spawn");
    c.target = reinterpret_cast<DynaPolyActor*>(actor); c.initialY = pos.y;
    if (lift) {
        if (!actor->child || !actor->child->update) Fail("real lift target child missing");
        p->actor.world.pos.y += 150.0f;
        p->actor.home.pos = p->actor.prevPos = p->actor.world.pos;
        p->actor.bgCheckFlags &= ~BGCHECKFLAG_GROUND;
    }
}

void ObserveDyna(const char* site, PlayState* play, Actor* actor) {
    auto& c = dynaChecks;
    if (!enabled || !measuring || !c.target) return;
    auto require = [&](bool okay, const char* why) {
        if (!okay) Fail(c.kind + " coupling at tick" + std::to_string(tick) + ": " + why);
    };
    if (c.removed) {
        if (actor == &GET_PLAYER(play)->actor && !std::strcmp(site,"actor.update.end") &&
            !DynaPoly_IsBgIdBgActor(actor->floorBgId)) c.detached = true;
        return;
    }
    if (actor == &c.target->actor) {
        if (!std::strcmp(site,"actor.update.begin")) {
            c.beforeActor = actor->world.pos;
            c.beforeYaw = actor->shape.rot.y;
            const float intent = c.target->unk_150;
            c.maximumIntent = std::max(c.maximumIntent,double(std::fabs(intent)));
            require(std::fabs(intent) <= 2.001f,"world push intent multiplied");
            c.pushes += intent > 0; c.pulls += intent < 0;
        } else if (!std::strcmp(site,"actor.update.end")) {
            const double distance = Math_Vec3f_DistXYZ(&c.beforeActor,&actor->world.pos);
            c.maximumActorStep = std::max(c.maximumActorStep,distance); ++c.worlds;
            if (c.kind == "lift") require(distance <= 4.001,"lift world displacement changed");
            c.rotating += actor->shape.rot.y != c.beforeYaw;
            c.falling += actor->world.pos.y < c.initialY - 2.0f && actor->velocity.y < 0.0f;
            c.lastY = actor->world.pos.y;
            c.removed = actor->update == nullptr;
        }
        return;
    }
    if (actor != &GET_PLAYER(play)->actor) return;
    if (!std::strcmp(site,"player_step.begin")) {
        c.beforeActor = c.target->actor.world.pos; c.beforeIntent = c.target->unk_150; c.open = true;
    } else if (!std::strcmp(site,"player_step.end")) {
        require(c.open,"unpaired intermediate observation"); c.open = false; ++c.intermediates;
        require(c.beforeIntent == c.target->unk_150 && Equal(c.beforeActor,c.target->actor.world.pos),
                "Player-only step mutated world actor intent or position");
    }
    if (!std::strcmp(site,"actor.update.end") || !std::strcmp(site,"player_step.end")) {
        auto* p = GET_PLAYER(play);
        if (c.kind != "push" && p->actor.floorBgId == c.target->bgId && (p->actor.bgCheckFlags & BGCHECKFLAG_GROUND)) {
            const float height = p->actor.world.pos.y - c.target->actor.world.pos.y;
            const float radius = Math_Vec3f_DistXZ(&p->actor.world.pos, &c.target->actor.world.pos);
            if (!c.haveHeight) { c.haveHeight = true; c.firstHeight = height; c.firstRadius = radius; }
            const float drift = c.kind == "rotate" ? std::abs(radius - c.firstRadius) : std::abs(height - c.firstHeight);
            c.maximumRideDrift = std::max(c.maximumRideDrift, double(drift));
            if (c.kind != "collapse") require(drift < (c.kind == "lift" ? 0.1f : 0.5f),
                                              "Link moved off his platform-relative anchor");
            ++c.riders;
        }
    }
}

void FinishDynaChecks() {
    const auto& c = dynaChecks;
    if (!c.target) return;
    const auto high = fixture.value("player_hz", 20) > 20;
    const bool presentation = !high || c.presentationCorrections > 5;
    const bool passed = !c.open && (c.kind == "collapse" ? c.riders > 10 && c.falling > 5 &&
        c.removed && c.detached && presentation : c.worlds == tick &&
        (c.kind == "rotate" ? c.rotating > 10 && c.riders > 30 && presentation :
         c.kind == "lift" ? c.riders > 30 && c.lastY-c.initialY > 80.0f && presentation : c.pushes > 5 && c.pulls > 5));
    const json report = {{"status",passed ? "pass" : "fail"},{"mechanic",c.kind},
        {"player_hz",fixture.value("player_hz",20)},{"world_updates",c.worlds},
        {"push_opportunities",c.pushes},{"pull_opportunities",c.pulls},{"maximum_intent",c.maximumIntent},
        {"maximum_actor_step",c.maximumActorStep},{"intermediate_checks",c.intermediates},
        {"rider_checks",c.riders},{"maximum_ride_drift",c.maximumRideDrift},
        {"rise",c.lastY-c.initialY},{"rotation_ticks",c.rotating},{"fall_ticks",c.falling},{"removed",c.removed},
        {"detached",c.detached},{"presentation_corrections",c.presentationCorrections},
        {"maximum_presentation_correction",c.maximumCorrection}};
    { std::ofstream f(output / "dyna-coupling.json"); f << report.dump(2) << '\n'; }
    if (!passed) Fail("dyna coverage incomplete: " + report.dump());
}

// Seed only the owning actor's handoff or call the existing action entry.
// The engine owns animation, counter progress, attachments and release.
struct ActionClockChecks {
    std::string kind;
    bool open = false, world = false, active = false, entered = false, finished = false, manual = false, manualSeeded = false;
    int timer = 0;
    float frame = 0, speed = 0, length = 0;
    uint64_t changes = 0, held = 0, manualSamples = 0, highWaitSamples = 0;
    int attachment = 0;
    bool attached = false;
    uint64_t alignmentSamples = 0;
    int initialHeartCapacity = 0;
    bool heartAnimationEnded = false;
} actionClockChecks;

const char* ClockAction(const std::string& kind) {
    if (kind == "gallery") return "Player_Action_8084FA54";
    if (kind == "fishing") return "Player_Action_80850C68";
    if (kind == "heavy") return "Player_Action_80846120";
    if (kind == "lift") return "Player_Action_80846050";
    if (kind == "void") return "Player_Action_8084F88C";
    if (kind == "heart") return "Player_Action_8084E6D4";
    return "Player_Action_80846408";
}

void SetupActionClocks() {
    auto& c = actionClockChecks; c = {};
    c.kind = fixture.value("test_action_clock",std::string());
    if (c.kind.empty()) return;
    auto* p = GET_PLAYER(gPlayState);
    if (c.kind == "gallery") {
        gPlayState->shootingGalleryStatus = 16;
        if (!func_8084B3CC(gPlayState,p)) Fail("gallery owner handoff failed");
    } else if (c.kind == "fishing") {
        if (gPlayState->sceneNum != SCENE_FISHING_POND) Fail("fishing clock requires the pond interface");
        gPlayState->interfaceCtx.unk_260 = 1; // Owner starts play; the normal interface equips B.
        if (!Player_StartFishing(gPlayState)) Fail("fishing owner handoff failed");
    } else if (c.kind == "void") {
        p->stateFlags1 |= PLAYER_STATE1_FLOOR_DISABLED;
        gPlayState->nextEntranceIndex = gSaveContext.entranceIndex;
        if (!func_80838FB8(gPlayState,p)) Fail("void transition handoff failed");
    } else if (c.kind == "heart") {
        c.initialHeartCapacity = gSaveContext.healthCapacity;
        const auto& pos = p->actor.world.pos;
        if (Flags_GetCollectible(gPlayState, 0x1F) ||
            !Actor_Spawn(&gPlayState->actorCtx, gPlayState, ACTOR_ITEM_B_HEART, pos.x, pos.y, pos.z, 0, 0, 0, 0))
            Fail("heart container fixture could not spawn an uncollected reward");
    } else {
        const bool heavy = c.kind == "heavy";
        Inventory_ChangeUpgrade(UPG_STRENGTH,(heavy || c.kind=="lift") ? 3 : 0);
        Actor* prop = Actor_Spawn(&gPlayState->actorCtx,gPlayState,heavy ? ACTOR_BG_HEAVY_BLOCK : ACTOR_EN_KUSA,
            p->actor.world.pos.x,p->actor.world.pos.y,p->actor.world.pos.z-60.0f,0,c.kind=="lift" ? 0x4000 : 0,0,0);
        if (!prop || !prop->update) Fail("carry clock prop failed to spawn");
        p->interactRangeActor = prop;
        // Both original grab callers retain the offer while waiting for the lift animation.
        // Without this flag Player_UpdateCommon clears it before heavy pickup frame41.
        p->stateFlags1 |= PLAYER_STATE1_CARRYING_ACTOR;
        p->getItemId = GI_NONE;
        p->getItemEntry = GET_ITEM_NONE;
        Player_ZeroSpeedXZ(p);
        p->unk_6AD = 0;
        func_8083A0F4(gPlayState,p);
    }
}

void ObserveActionClocks(const char* site, PlayState* play) {
    auto& c = actionClockChecks;
    if (!enabled || !measuring || c.kind.empty()) return;
    const bool begin = !std::strcmp(site,"actor.update.begin") || !std::strcmp(site,"player_step.begin");
    const bool end = !std::strcmp(site,"actor.update.end") || !std::strcmp(site,"player_step.end");
    if (!begin && !end) return;
    auto* p = GET_PLAYER(play);
    auto active = [&]() { return !std::strcmp(NativeSimTest_PlayerActionName(p),ClockAction(c.kind)); };
    auto require = [&](bool okay, const char* why) {
        if (!okay) Fail(c.kind + " clock at tick" + std::to_string(tick) + ": " + why);
    };
    if (begin) {
        require(!c.open,"unpaired begin"); c.open = true;
        c.world = !std::strcmp(site,"actor.update.begin");
        if (c.kind == "heavy" && active()) {
            if (p->skelAnime.curFrame < 41.0f) {
                require((p->stateFlags1 & PLAYER_STATE1_CARRYING_ACTOR) && p->interactRangeActor &&
                        p->interactRangeActor->id == ACTOR_BG_HEAVY_BLOCK && p->interactRangeActor->update,
                        "heavy pickup lost its original grab preconditions");
            } else if (p->skelAnime.curFrame < 229.0f) {
                require(p->heldActor && p->heldActor->id == ACTOR_BG_HEAVY_BLOCK && p->heldActor->update,
                        "heavy throw lost its held block");
            }
        }
        if (c.world && tick == 5 && c.kind == "gallery") {
            require(active(),"gallery entry missing");
            play->shootingGalleryStatus = -2; // Original gallery actor's closing notification.
        }
        if (c.world && c.kind == "fishing" && !c.manualSeeded && active() && p->av2.actionVar2 != 0) {
            p->unk_858 = 0.5f; p->unk_85C = -0.5f; // World fishing actor's lure-direction handoff.
            c.manualSeeded = true;
        }
        c.active = active(); c.entered |= c.active;
        c.attachment = p->unk_3BC.y; c.attached = p->heldActor != nullptr;
        c.timer = c.kind == "gallery" ? play->shootingGalleryStatus : p->av2.actionVar2;
        c.frame = p->skelAnime.curFrame; c.speed = p->skelAnime.playSpeed; c.length = p->skelAnime.animLength;
        c.heartAnimationEnded = c.kind == "heart" && c.frame == p->skelAnime.endFrame;
        c.manual = c.kind == "fishing" && c.active && c.timer && (p->unk_858 || p->unk_85C);
        return;
    }
    require(c.open,"unpaired end"); c.open = false;
    if (c.active) {
        if (c.manual) {
            const auto time = PlayerTemporal_Observe();
            float expected = c.frame + c.speed * (time.high ? (time.end-time.start) * 0.25f : R_UPDATE_RATE * 0.5f);
            if (expected >= c.length) expected -= c.length;
            require(active() && p->skelAnime.curFrame == expected,"manual animation advanced at the wrong rate");
            ++c.manualSamples;
        } else if (c.kind == "lift" && c.attached && p->heldActor && active()) {
            const auto time=PlayerTemporal_Observe();
            const float duration=time.high ? (time.end-time.start)/6.0f : 1.0f;
            require(std::abs(int16_t(p->unk_3BC.y-c.attachment)) <= 4000*(R_UPDATE_RATE*0.5f)*duration+1,
                    "held attachment alignment changed too fast");
            ++c.alignmentSamples;
        } else if (c.kind == "void") {
            require(p->av2.actionVar2 == c.timer+int(c.world),"void wait skipped world opportunity");
            require((play->transitionTrigger != TRANS_TRIGGER_OFF) == (c.timer+int(c.world)>9),
                    "void transition did not keep its original boundary");
            if (c.world) ++c.changes; else ++c.held;
            c.finished |= play->transitionTrigger != TRANS_TRIGGER_OFF;
        } else if (c.kind == "gallery" && c.timer < 0) {
            require(play->shootingGalleryStatus == c.timer + int(c.world),"gallery closing skipped world opportunity");
            if (c.world) ++c.changes; else ++c.held;
        } else if (c.heartAnimationEnded && c.timer >= 2) {
            const int expected = c.timer - int(c.world);
            require(active() ? p->av2.actionVar2 == expected : expected == 1,
                    "heart container hold must spend one count per world update");
            if (c.world) ++c.changes; else ++c.held;
        } else if ((c.kind == "carry" && c.timer > 0) || (c.kind == "heavy" && c.timer > 0)) {
            if (PlayerTemporal_Observe().high) ++c.highWaitSamples;
            const bool remains = active();
            if (c.kind == "carry") {
                require(remains ? p->av2.actionVar2 == c.timer-int(c.world) : c.world && c.timer == 1,
                        "failed lift hold skipped world opportunity");
            } else {
                require(remains ? p->av2.actionVar2 == c.timer+int(c.world) : c.world && c.timer == 21,
                        "heavy throw recovery skipped world opportunity");
            }
            if (c.world) ++c.changes; else ++c.held;
        }
        if (!active()) c.finished = true;
    }
    c.entered |= active();
}

void FinishActionClocks() {
    const auto& c = actionClockChecks;
    if (c.kind.empty()) return;
    const bool heart = c.kind == "heart";
    const int expectedChanges = c.kind == "gallery" ? 2 : c.kind == "carry" ? 15 : c.kind == "void" ? 10 : heart ? 19 : 21;
    bool pass = c.entered && !c.open && (c.kind == "fishing" ? c.manualSamples >= 30 :
        c.kind == "lift" ? c.finished && c.alignmentSamples>0 :
        c.finished && c.changes == expectedChanges);
    json report = {{"status",pass ? "pass" : "fail"},{"kind",c.kind},{"entered",c.entered},
        {"finished",c.finished},{"world_changes",c.changes},{"held_steps",c.held},
        {"manual_samples",c.manualSamples},{"high_wait_samples",c.highWaitSamples},{"alignment_samples",c.alignmentSamples}};
    if (heart) {
        const int capacityGain = gSaveContext.healthCapacity - c.initialHeartCapacity;
        const bool collected = Flags_GetCollectible(gPlayState, 0x1F);
        const bool released = !(GET_PLAYER(gPlayState)->stateFlags1 & PLAYER_STATE1_GETTING_ITEM);
        pass = pass && capacityGain == 16 && collected && released &&
            (fixture.value("player_hz", 20) == 20 || c.held > 0);
        report.update({{"status", pass ? "pass" : "fail"}, {"capacity_gain", capacityGain},
                       {"collectible_flag", collected}, {"controls_released", released}});
    }
    { std::ofstream f(output / "action-clock.json"); f << report.dump(2) << '\n'; }
    if (!pass) Fail("action clock coverage incomplete: " + report.dump());
}

// Four bounded scenarios use real C-item input, swim entry and existing scene geometry.
struct MotionEffectChecks {
    std::string kind, action;
    bool open = false, world = false, bunny = false, slope = false;
    int timer = 0, divePhase = 0, tilt = 0;
    float speed = 0;
    uint64_t rng = 0, worlds = 0, held = 0, scoopSounds = 0, swimWait = 0, turns = 0, rises = 0, slides = 0;
    double maxSlideChange = 0;
    bool pushOpen = false;
    float pushBefore = 0, pushTarget = 0, pushStep = 0;
    uint64_t pushSamples = 0;
    int16_t yaw = 0, targetYaw = 0;
    bool grounded = false;
    uint64_t airSamples = 0;
    double maxAirBrake = 0, maxAirTurn = 0;
    uint64_t voidSurfaces = 0, voidTick = 0;
    float voidGap = 0;
    int voidPoly = -1;
    int materialPoly = -1;
    float depth = 0, drift = 0, ripple = 0, pushSpeed = 0;
    int startingHealth = 0;
    int firstSurfaceDamage = -1;
    uint64_t wallDamagePulses = 0, lastWallDamage = 0;
    uint64_t materialSamples = 0, waterHolds = 0, ironSink = 0, ironWalk = 0;
    bool icePrimed = false;
} motionEffectChecks;

bool MatchesTestSurface(PlayState* play, CollisionPoly* poly, int bgId, const std::string& kind) {
    const auto type = SurfaceType_GetFloorType(&play->colCtx, poly, bgId);
    if (kind == "sand") return type == 4 || type == 7 || type == 12;
    if (kind == "ice") return type == 5;
    if (kind == "hot") return type == 2 || type == 3;
    return kind == "conveyor" && SurfaceType_IsConveyor(&play->colCtx, poly, bgId) &&
        SurfaceType_GetConveyorSpeed(&play->colCtx, poly, bgId) > 0;
}

void SetupMotionEffects() {
    auto& c = motionEffectChecks; c = {};
    c.kind = fixture.value("test_motion_effect",std::string());
    if (c.kind.empty()) return;
    auto* play = gPlayState; auto* p = GET_PLAYER(play);
    c.startingHealth = gSaveContext.health;
    const auto equipment = fixture.value("surface_equipment", std::string());
    if (equipment == "iron" || equipment == "hover") {
        const auto boots = equipment == "iron" ? EQUIP_VALUE_BOOTS_IRON : EQUIP_VALUE_BOOTS_HOVER;
        gSaveContext.inventory.equipment |= OWNED_EQUIP_FLAG(EQUIP_TYPE_BOOTS, boots - 1);
        Inventory_ChangeEquipment(EQUIP_TYPE_BOOTS, boots);
        Player_SetEquipmentData(play, p);
        Player_SetBootData(play, p);
    } else if (equipment == "goron") {
        gSaveContext.inventory.equipment |= OWNED_EQUIP_FLAG(EQUIP_TYPE_TUNIC, EQUIP_VALUE_TUNIC_GORON - 1);
        Inventory_ChangeEquipment(EQUIP_TYPE_TUNIC, EQUIP_VALUE_TUNIC_GORON);
        Player_SetEquipmentData(play, p);
    }
    if (c.kind == "bunny" || c.kind == "scoop") {
        gSaveContext.equips.buttonItems[1] = c.kind == "bunny" ? ITEM_MASK_BUNNY : ITEM_BOTTLE;
        const int slot = c.kind == "bunny" ? SLOT_TRADE_CHILD : SLOT_BOTTLE_1;
        gSaveContext.inventory.items[slot] = gSaveContext.equips.buttonItems[1];
        gSaveContext.equips.cButtonSlots[0] = slot;
    } else if (c.kind == "swim") {
        p->actor.world.pos.y -= 60.0f;
        p->actor.prevPos = p->actor.world.pos;
        if (Player_SetStartingMovement(play,p,180.0f)) Fail("swim entry requires deep water");
        Inventory_ChangeUpgrade(UPG_SCALE,2);
    } else if (c.kind == "iron-water") {
        const auto* header = play->colCtx.colHeader;
        for (int i = 0; i < header->numPolygons; ++i) {
            auto* poly = &header->polyList[i];
            if (COLPOLY_GET_NORMAL(poly->normal.y) < 0.98f ||
                SurfaceType_GetSceneExitIndex(&play->colCtx, poly, BGCHECK_SCENE)) continue;
            Vec3f v[3];
            CollisionPoly_GetVerticesByBgId(poly, BGCHECK_SCENE, &play->colCtx, v);
            Vec3f probe{(v[0].x+v[1].x+v[2].x)/3, (v[0].y+v[1].y+v[2].y)/3 + 35.0f,
                        (v[0].z+v[1].z+v[2].z)/3};
            float surface = probe.y;
            WaterBox* box = nullptr;
            if (!WaterBox_GetSurface1(play, &play->colCtx, probe.x, probe.z, &surface, &box) ||
                surface < probe.y + 20.0f || surface > probe.y + 110.0f) continue;
            CollisionPoly* found = nullptr;
            s32 bgId;
            const float y = BgCheck_EntityRaycastFloor5(play, &play->colCtx, &found, &bgId, &p->actor, &probe);
            if (found != poly || bgId != BGCHECK_SCENE) continue;
            func_8083C0E8(p, play);
            p->actor.world.pos = p->actor.prevPos = p->actor.home.pos = probe;
            p->actor.floorPoly = poly;
            p->actor.floorHeight = y;
            p->actor.floorBgId = bgId;
            p->actor.bgCheckFlags = BGCHECKFLAG_WATER;
            p->actor.yDistToWater = surface - probe.y;
            p->actor.velocity = {};
            p->linearVelocity = p->actor.speedXZ = p->pushedSpeed = 0;
            Camera_InitPlayerSettings(GET_ACTIVE_CAM(play), p);
            return;
        }
        Fail("Iron Boots fixture requires an authored submerged floor");
    } else if (c.kind == "air") {
        // Controlled drop over the ordinary Kokiri fixture ground. Enter the
        // real falling action, leaving landing, motion and collision to the game.
        p->actor.world.pos.y += 200.0f;
        p->actor.prevPos = p->actor.world.pos;
        p->actor.bgCheckFlags &= ~(BGCHECKFLAG_GROUND | BGCHECKFLAG_GROUND_TOUCH);
        func_80837B9C(p,play);
        p->actor.shape.rot.y=0; p->yaw=0x2000; p->linearVelocity=6.0f;
        p->actor.velocity={Math_SinS(p->yaw)*6.0f,0,Math_CosS(p->yaw)*6.0f};
        Camera_InitPlayerSettings(GET_ACTIVE_CAM(play),p);
    } else if (c.kind == "sand" || c.kind == "ice" || c.kind == "hot" || c.kind == "conveyor") {
        auto* header = play->colCtx.colHeader;
        const auto floorType = fixture.value("test_floor_type", -1);
        float largestArea = 0;
        Vec3f position{};
        for (int i = 0; i < header->numPolygons; ++i) {
            auto* poly = &header->polyList[i];
            if (COLPOLY_GET_NORMAL(poly->normal.y) < 0.98f || !MatchesTestSurface(play, poly, BGCHECK_SCENE, c.kind) ||
                (floorType >= 0 && SurfaceType_GetFloorType(&play->colCtx, poly, BGCHECK_SCENE) != unsigned(floorType)) ||
                SurfaceType_GetSceneExitIndex(&play->colCtx, poly, BGCHECK_SCENE) ||
                func_80041EA4(&play->colCtx, poly, BGCHECK_SCENE) == FLOOR_PROPERTY_12) continue;
            Vec3f v[3];
            CollisionPoly_GetVerticesByBgId(poly, BGCHECK_SCENE, &play->colCtx, v);
            const float area = std::abs((v[1].x-v[0].x)*(v[2].z-v[0].z) - (v[2].x-v[0].x)*(v[1].z-v[0].z));
            if (area <= largestArea) continue;
            Vec3f probe{(v[0].x+v[1].x+v[2].x)/3, (v[0].y+v[1].y+v[2].y)/3 + 40.0f,
                        (v[0].z+v[1].z+v[2].z)/3};
            CollisionPoly* floor = nullptr;
            s32 bgId;
            const float y = BgCheck_EntityRaycastFloor5(play, &play->colCtx, &floor, &bgId, &p->actor, &probe);
            if (floor != poly || bgId != BGCHECK_SCENE) continue;
            largestArea = area;
            position = {probe.x, y, probe.z};
            c.materialPoly = i;
        }
        if (c.materialPoly < 0) Fail("scene has no suitable authored " + c.kind + " floor");
        func_8083C0E8(p, play);
        p->actor.world.pos = p->actor.prevPos = p->actor.home.pos = position;
        p->actor.floorPoly = &header->polyList[c.materialPoly];
        p->actor.floorBgId = BGCHECK_SCENE;
        p->actor.floorHeight = position.y;
        p->actor.bgCheckFlags |= BGCHECKFLAG_GROUND;
        p->prevFloorType = SurfaceType_GetFloorType(&play->colCtx, p->actor.floorPoly, BGCHECK_SCENE);
        p->floorTypeTimer = 0;
        p->linearVelocity = 0;
        p->actor.speedXZ = 0;
        p->actor.velocity = {};
        p->unk_6C4 = 0;
        p->pushedSpeed = 0;
        Camera_InitPlayerSettings(GET_ACTIVE_CAM(play), p);
    } else if (c.kind == "slope" || c.kind == "uphill") {
        if (play->transitionTrigger != TRANS_TRIGGER_OFF) Fail("slope setup began during a scene transition");
        auto* header = play->colCtx.colHeader;
        CollisionPoly* best = nullptr; Vec3f position{}; float largest = 0;
        for (int i=0; i<header->numPolygons; ++i) {
            auto* poly = &header->polyList[i];
            const float ny = COLPOLY_GET_NORMAL(poly->normal.y);
            if (ny < 0.5f || ny > 0.95f || SurfaceType_GetFloorEffect(&play->colCtx,poly,BGCHECK_SCENE) != FLOOR_EFFECT_1 ||
                SurfaceType_GetSceneExitIndex(&play->colCtx,poly,BGCHECK_SCENE) != 0 ||
                func_80041EA4(&play->colCtx,poly,BGCHECK_SCENE) == FLOOR_PROPERTY_5 ||
                func_80041EA4(&play->colCtx,poly,BGCHECK_SCENE) == FLOOR_PROPERTY_12) continue;
            Vec3f v[3]; CollisionPoly_GetVerticesByBgId(poly,BGCHECK_SCENE,&play->colCtx,v);
            float area = std::fabs((v[1].x-v[0].x)*(v[2].z-v[0].z)-(v[2].x-v[0].x)*(v[1].z-v[0].z));
            if (area > largest) {
                largest=area; best=poly;
                position={(v[0].x+v[1].x+v[2].x)/3,(v[0].y+v[1].y+v[2].y)/3,(v[0].z+v[1].z+v[2].z)/3};
            }
        }
        if (!best) Fail("scene has no suitable real slippery slope");
        func_8083C0E8(p,play); // Controlled ordinary idle handoff before entering the actual slope handler.
        p->actor.world.pos = p->actor.prevPos = p->actor.home.pos = position;
        p->actor.floorPoly=best; p->actor.floorBgId=BGCHECK_SCENE; p->actor.floorHeight=position.y;
        p->actor.bgCheckFlags |= BGCHECKFLAG_GROUND;
        p->yaw=p->actor.shape.rot.y=p->actor.world.rot.y=Math_Atan2S(best->normal.z,best->normal.x) +
            (c.kind=="uphill" ? 0x8000 : 0);
        p->linearVelocity=c.kind=="uphill" ? 6.0f : 2.0f;
        p->actor.velocity={Math_SinS(p->yaw)*p->linearVelocity,0,Math_CosS(p->yaw)*p->linearVelocity};
        if (c.kind=="slope" && !Player_HandleSlopes(play,p,best)) Fail("real slope did not admit sliding: action="+
            std::string(NativeSimTest_PlayerActionName(p))+" flags="+std::to_string(p->stateFlags1)+
            " cs="+std::to_string(p->csAction));
        Camera_InitPlayerSettings(GET_ACTIVE_CAM(play),p);
        if(c.kind=="uphill") GET_ACTIVE_CAM(play)->inputDir.y=p->yaw;
    }
}

void ObserveMotionEffects(const char* site, PlayState* play) {
    auto& c = motionEffectChecks;
    if (!enabled || !measuring || c.kind.empty()) return;
    if (c.kind == "wall-damage" && !std::strcmp(site,"player.surface_wall_damage")) {
        const auto* p = GET_PLAYER(play);
        if (!PlayerTemporal_WorldOpportunity(p) || !p->actor.wallPoly ||
            !SurfaceType_IsWallDamage(&play->colCtx, p->actor.wallPoly, p->actor.wallBgId) ||
            (c.wallDamagePulses && tick - c.lastWallDamage < 20)) {
            Fail("damaging wall hit escaped the world cadence or invulnerability window");
        }
        ++c.wallDamagePulses;
        c.lastWallDamage = tick;
        return;
    }
    if (!std::strcmp(site,"player.void_surface") && fixture.value("check_slope_void",false)) {
        auto* p=GET_PLAYER(play);
        if (!PlayerTemporal_WorldOpportunity(p) || !p->actor.floorPoly ||
            p->actor.floorBgId!=BGCHECK_SCENE || p->floorProperty!=FLOOR_PROPERTY_5 ||
            !(p->actor.bgCheckFlags&BGCHECKFLAG_GROUND) ||
            p->actor.world.pos.y-p->actor.floorHeight>=100.0f)
            Fail("slope void did not originate from a grounded real static respawn surface");
        ++c.voidSurfaces; c.voidTick=tick;
        c.voidGap=p->actor.world.pos.y-p->actor.floorHeight;
        c.voidPoly=int(p->actor.floorPoly-play->colCtx.colHeader->polyList);
        return;
    }
    if (c.kind=="uphill" && !std::strncmp(site,"slope.push.",11)) {
        auto* p=GET_PLAYER(play);
        if (!std::strcmp(site,"slope.push.begin")) {
            if(c.pushOpen || !p->actor.floorPoly) Fail("invalid uphill observation");
            c.pushOpen=true; c.pushBefore=p->pushedSpeed;
            c.pushTarget=(1.0f-COLPOLY_GET_NORMAL(p->actor.floorPoly->normal.y))*40.0f;
            c.pushStep=std::max(c.pushTarget*c.pushTarget*0.015f,1.2f);
        } else {
            if(!c.pushOpen) Fail("unpaired uphill end");
            const auto time=PlayerTemporal_Observe();
            const float duration=time.high ? (time.end-time.start)/6.0f : 1.0f;
            const float distance=c.pushTarget-c.pushBefore;
            const float expected=c.pushBefore+std::copysign(std::min(std::fabs(distance),c.pushStep*duration),distance);
            if(std::fabs(p->pushedSpeed-expected)>0.00001f) Fail("uphill force ignored elapsed Player duration");
            c.pushOpen=false; ++c.pushSamples;
        }
        return;
    }
    const bool begin = !std::strcmp(site,"actor.update.begin") || !std::strcmp(site,"player_step.begin");
    const bool end = !std::strcmp(site,"actor.update.end") || !std::strcmp(site,"player_step.end");
    if (!begin && !end) return;
    auto* p = GET_PLAYER(play);
    const std::string action = NativeSimTest_PlayerActionName(p);
    auto require = [&](bool okay,const char* why) { if (!okay) Fail(c.kind+" at tick"+std::to_string(tick)+": "+why); };
    if (begin) {
        require(!c.open,"unpaired begin"); c.open=true; c.world=!std::strcmp(site,"actor.update.begin");
        c.action=action; c.timer=p->av2.actionVar2; c.divePhase=p->av1.actionVar1; c.tilt=p->unk_6C2;
        c.speed=p->linearVelocity; c.rng=streams["gameplay"].calls; c.bunny=p->currentMask==PLAYER_MASK_BUNNY;
        c.depth=p->unk_6C4; c.drift=p->actor.speedXZ; c.ripple=p->unk_854; c.pushSpeed=p->pushedSpeed;
        c.yaw=p->yaw; c.targetYaw=p->actor.shape.rot.y; c.grounded=p->actor.bgCheckFlags&BGCHECKFLAG_GROUND;
        c.slope=p->actor.floorPoly && SurfaceType_GetFloorEffect(&play->colCtx,p->actor.floorPoly,p->actor.floorBgId)==FLOOR_EFFECT_1;
        return;
    }
    require(c.open,"unpaired end"); c.open=false;
    const auto time=PlayerTemporal_Observe(); const float duration=time.high ? (time.end-time.start)/6.0f : 1.0f;
    if (c.kind == "swim" && !c.world && (p->actor.bgCheckFlags & BGCHECKFLAG_WATER)) {
        require(p->unk_854 == c.ripple, "ripple accumulation escaped world cadence");
        ++c.waterHolds;
    }
    if (c.kind == "iron-water" && (p->actor.bgCheckFlags & BGCHECKFLAG_WATER)) {
        require(p->currentBoots == PLAYER_BOOTS_IRON && p->pushedSpeed == 0.0f,
                "Iron Boots did not suppress current acceleration");
        if (!(p->actor.bgCheckFlags & BGCHECKFLAG_GROUND) && p->actor.velocity.y < 0.0f) ++c.ironSink;
        if ((p->actor.bgCheckFlags & BGCHECKFLAG_GROUND) && p->linearVelocity > 0.2f) ++c.ironWalk;
    }
    if (c.kind == "hot" && c.firstSurfaceDamage < 0 && gSaveContext.health < c.startingHealth) {
        require(c.world, "floor damage fired outside a world opportunity");
        c.firstSurfaceDamage = static_cast<int>(tick);
    }
    if (c.materialPoly >= 0 && p->actor.floorPoly &&
        ((p->actor.bgCheckFlags & BGCHECKFLAG_GROUND) || (c.kind == "sand" && p->currentBoots == PLAYER_BOOTS_HOVER)) &&
        MatchesTestSurface(play, p->actor.floorPoly, p->actor.floorBgId, c.kind)) {
        if (c.kind == "sand") {
            if (p->currentBoots == PLAYER_BOOTS_HOVER) {
                require(p->unk_6C4 == 0.0f, "Hover Boots sank into a sinking floor");
                ++c.materialSamples;
            } else if (!c.world) {
                require(p->unk_6C4 == c.depth, "sinking depth advanced between world ticks");
                ++c.held;
            } else {
                const bool shallow = SurfaceType_GetFloorType(&play->colCtx, p->actor.floorPoly, p->actor.floorBgId) == 4;
                const float factor = (p->currentBoots == PLAYER_BOOTS_IRON) ? 2.0f : 1.0f;
                const float expected = c.depth + factor * std::clamp(((shallow ? 1300.0f : 20000.0f) - c.depth) * 0.02f,
                                                                    0.0f, 300.0f);
                require(std::abs(p->unk_6C4 - expected) < 0.001f, "stationary sinking missed its authored step");
                ++c.materialSamples;
            }
        } else if (c.kind == "ice") {
            if (!c.icePrimed) {
                // Seed a release from motion once the game has sampled the ice.
                p->actor.speedXZ = 4.0f;
                p->actor.world.rot.y = p->yaw;
                c.icePrimed = true;
            } else if (c.drift > 0.0f) {
                require(std::abs(p->actor.speedXZ - std::max(0.0f, c.drift - 0.35f * duration)) < 0.0001f,
                        "ice braking ignored elapsed duration");
                ++c.materialSamples;
            }
        } else if (c.kind == "conveyor" && p->pushedSpeed > 0.0f) {
            constexpr float speeds[] = {0.5f, 1.0f, 3.0f};
            const auto speed = SurfaceType_GetConveyorSpeed(&play->colCtx, p->actor.floorPoly, p->actor.floorBgId);
            require(speed <= std::size(speeds), "invalid conveyor grade");
            const float target = speeds[speed - 1];
            require(std::abs(p->pushedSpeed - std::min(target, c.pushSpeed + target * 0.1f * duration)) < 0.0001f,
                    "conveyor acceleration ignored elapsed duration");
            ++c.materialSamples;
        } else if (c.kind == "hot") {
            ++c.materialSamples;
        }
    }
    if((c.kind=="slope" || c.kind=="air") && c.action=="Player_Action_8084411C" && action==c.action && !c.grounded) {
        // Neutral input in this real slope-to-fall fixture: ordinary air control
        // brakes toward zero and turns toward the held shape yaw. The initial
        // jump-speed clamp is a constraint, not a rate-dependent decrement.
        require(!p->focusActor && !(p->stateFlags2&PLAYER_STATE2_HOPPING),"unsupported air-check profile");
        const float before=std::min(c.speed,R_RUN_SPEED_LIMIT/100.0f);
        const bool reversing=std::abs(int16_t(c.yaw-c.targetYaw))>0x6000;
        const float brake=(reversing ? 1.0f : 0.1f)*duration;
        require(before>=0 && std::fabs(p->linearVelocity-std::max(0.0f,before-brake))<0.00001f,
                "air braking ignored elapsed duration");
        const int turn=std::abs(int16_t(p->yaw-c.yaw));
        require(reversing ? (p->linearVelocity==0 ? p->yaw==c.targetYaw : turn==0) :
                turn<=200*(R_UPDATE_RATE*0.5f)*duration+1,"air steering changed too fast");
        c.maxAirBrake=std::max(c.maxAirBrake,double(before-p->linearVelocity));
        c.maxAirTurn=std::max(c.maxAirTurn,double(turn)); ++c.airSamples;
    }
    if (c.kind=="bunny" && c.bunny && p->currentMask==PLAYER_MASK_BUNNY) {
        const auto calls=streams["gameplay"].calls-c.rng;
        require(c.world ? calls>=2 : calls==0,"cosmetic RNG escaped world ownership");
        if(c.world) ++c.worlds; else ++c.held;
    }
    if(c.action=="Player_Action_8084D7C4" && c.timer>0) {
        require(action==c.action ? p->av2.actionVar2==c.timer-int(c.world) : c.world && c.timer==1,
                "swim entry wait skipped world opportunity");
        if(c.world) ++c.swimWait;
    }
    if(c.action=="Player_Action_8084DAB4") ++c.turns;
    if(c.action=="Player_Action_8084DC48" && c.divePhase>=2 && action==c.action) {
        require(std::abs(int16_t(p->unk_6C2-c.tilt)) <= 1200*(R_UPDATE_RATE*0.5f)*duration+2,
                "surfacing pitch changed too fast");
        ++c.rises;
    }
    if(c.action=="Player_Action_SlideOnSlope" && action==c.action && c.slope && p->actor.floorPoly &&
       SurfaceType_GetFloorEffect(&play->colCtx,p->actor.floorPoly,p->actor.floorBgId)==FLOOR_EFFECT_1) {
        const double change=std::fabs(p->linearVelocity-c.speed);
        require(change<=1.5*duration+0.001,"slope acceleration changed too fast");
        c.maxSlideChange=std::max(c.maxSlideChange,change); ++c.slides;
    }
}

void FinishMotionEffects() {
    const auto& c=motionEffectChecks;
    if(c.kind.empty()) return;
    if(fixture.value("check_slope_void",false) &&
       (c.voidSurfaces!=1 || gPlayState->transitionTrigger==TRANS_TRIGGER_OFF))
        Fail("slope did not make exactly one valid respawn handoff");
    const auto& finalPosition=GET_PLAYER(gPlayState)->actor.world.pos;
    // This checks the force operation, not sustained ascent: this steep real
    // face legitimately changes to sliding after the initial uphill approach.
    const bool materialPassed = c.materialSamples >= 5 &&
        (c.kind != "sand" || fixture.value("player_hz", 20) == 20 || c.held >= 5 ||
         GET_PLAYER(gPlayState)->currentBoots == PLAYER_BOOTS_HOVER) &&
        (c.kind != "hot" || (c.firstSurfaceDamage >= 0 &&
         (fixture.value("surface_equipment", std::string()) != "goron" ||
          (c.firstSurfaceDamage >= 59 && c.firstSurfaceDamage <= 61))));
    const bool pass=!c.open && !c.pushOpen && (c.materialPoly >= 0 ? materialPassed :
        c.kind == "wall-damage" ? c.wallDamagePulses > 0 && c.startingHealth - gSaveContext.health ==
            static_cast<int>(4 * c.wallDamagePulses) :
        c.kind == "iron-water" ? c.ironSink > 5 && c.ironWalk > 20 : c.kind=="uphill" ? c.pushSamples>0 :
        c.kind=="bunny" ? c.worlds>=25 : c.kind=="scoop" ? c.scoopSounds==1 :
        c.kind=="air" ? c.airSamples>=10 && (GET_PLAYER(gPlayState)->actor.bgCheckFlags&BGCHECKFLAG_GROUND) :
        c.kind=="slope" ? c.slides>=10 && c.airSamples>=5 : c.swimWait==20 && c.turns>0 && c.rises>0 &&
        (fixture.value("player_hz", 20) == 20 || c.waterHolds > 0));
    json report={{"status",pass?"pass":"fail"},{"kind",c.kind},{"worlds",c.worlds},{"intermediate_holds",c.held},
        {"scoop_sounds",c.scoopSounds},{"swim_wait",c.swimWait},{"turn_samples",c.turns},{"rise_samples",c.rises},
        {"slope_samples",c.slides},{"max_slope_speed_change",c.maxSlideChange},{"uphill_samples",c.pushSamples},
        {"air_samples",c.airSamples},{"max_air_braking",c.maxAirBrake},{"max_air_turn",c.maxAirTurn},
        {"final_position",{finalPosition.x,finalPosition.y,finalPosition.z}},
        {"final_action",NativeSimTest_PlayerActionName(GET_PLAYER(gPlayState))},
        {"void_surfaces",c.voidSurfaces},{"void_tick",c.voidTick},{"void_polygon",c.voidPoly},{"void_gap",c.voidGap}};
    if (c.materialPoly >= 0) {
        const auto* p = GET_PLAYER(gPlayState);
        report["material"] = {{"polygon", c.materialPoly}, {"samples", c.materialSamples}, {"sink_depth", p->unk_6C4},
                              {"push_speed", p->pushedSpeed}, {"health_lost", c.startingHealth - gSaveContext.health},
                              {"first_damage_tick", c.firstSurfaceDamage}, {"boots", p->currentBoots},
                              {"tunic", p->currentTunic}};
    }
    if (c.kind == "swim") report["intermediate_water_holds"] = c.waterHolds;
    if (c.kind == "iron-water") {
        report["submerged_sink_steps"] = c.ironSink;
        report["submerged_walk_steps"] = c.ironWalk;
    }
    if (c.kind == "wall-damage") report["wall_damage_pulses"] = c.wallDamagePulses;
    {std::ofstream f(output/"motion-effect.json");f<<report.dump(2)<<'\n';}
    if(!pass) Fail("motion/effect coverage incomplete: "+report.dump());
}

struct SpellWaitChecks {
    std::string kind;
    bool open = false, world = false, active = false, entered = false, finished = false;
    int phase = 0, timer = 0, initialMagic = 0;
    int protectionTimerBefore = 0;
    uint64_t positive = 0, negative = 0, held = 0, spawns = 0, entryQ = 0, exitQ = 0;
    uint64_t protectionTicks = 0, protectionHeldSteps = 0, protectionStartTick = 0, protectionEndTick = 0;
} spellWaitChecks;

void ObserveSpellWait(const char* site, PlayState* play) {
    auto& c = spellWaitChecks;
    if (!enabled || !measuring || c.kind.empty()) return;
    const bool begin = !std::strcmp(site,"actor.update.begin") || !std::strcmp(site,"player_step.begin");
    const bool end = !std::strcmp(site,"actor.update.end") || !std::strcmp(site,"player_step.end");
    if (!begin && !end) return;
    auto* p = GET_PLAYER(play);
    const bool active = !std::strcmp(NativeSimTest_PlayerActionName(p),"Player_Action_808507F4");
    const auto time = PlayerTemporal_Observe();
    const uint64_t q = tick * 6 + (time.high ? time.start % 6 : 0);
    auto require = [&](bool okay, const char* reason) {
        if (!okay) Fail(c.kind + " spell at q" + std::to_string(q) + ": " + reason);
    };
    if (begin) {
        require(!c.open,"unpaired begin");
        c.open = true; c.world = !std::strcmp(site,"actor.update.begin");
        c.active = active; c.phase = p->av1.actionVar1; c.timer = p->av2.actionVar2;
        c.protectionTimerBefore = gSaveContext.nayrusLoveTimer;
        return;
    }
    require(c.open,"unpaired end"); c.open = false;
    if (c.kind == "nayru" && c.protectionTimerBefore > 0) {
        require(gSaveContext.nayrusLoveTimer == c.protectionTimerBefore, "Player step advanced the protection timer");
        if (!c.world) ++c.protectionHeldSteps;
    }
    if (!c.entered && active) {
        c.entered = true; c.entryQ = q;
        const int phase = c.kind == "farore" ? 0 : c.kind == "nayru" ? 1 : 2;
        require(p->av1.actionVar1 == phase,"wrong spell selected");
    }
    if (c.active && c.phase >= 0) {
        if (c.timer < 0) {
            const int expected = c.timer == -1 && c.world ? 2 : c.timer + int(c.world);
            require(active && p->av2.actionVar2 == expected,"respawn wait cadence");
            if (c.world) ++c.negative; else ++c.held;
            if (expected == 2) require(gSaveContext.fw.set == 1 &&
                gSaveContext.respawn[RESPAWN_MODE_TOP].data == 1,"warp point not recorded");
        } else if (c.timer >= 2) {
            const int limit = c.kind == "farore" ? 70 : 10;
            require(active && p->av2.actionVar2 == c.timer + int(c.world),"spell hold cadence");
            require(p->av1.actionVar1 == (c.world && c.timer > limit ? -1 : c.phase),"spell release threshold");
            if (c.world) ++c.positive; else ++c.held;
        } else if (c.timer == 0 && active && p->av2.actionVar2 == 1) {
            const s16 actorIds[] = {ACTOR_MAGIC_WIND, ACTOR_MAGIC_DARK, ACTOR_MAGIC_FIRE};
            const s16 expectedActor = actorIds[c.kind == "farore" ? 0 : c.kind == "nayru" ? 1 : 2];
            int actors = 0;
            for (int category = 0; category < ACTORCAT_MAX; ++category)
                for (Actor* a = play->actorCtx.actorLists[category].head; a; a = a->next)
                    actors += a->update && a->id == expectedActor;
            require(actors == 1,"spell actor missing or duplicated"); ++c.spawns;
        }
    }
    if (c.active && !active) { c.finished = true; c.exitQ = q; }
}

void ObserveNayruProtection(const char* site, PlayState* play, Actor* actor) {
    auto& check = spellWaitChecks;
    if (!measuring || check.kind != "nayru" || !actor || actor->id != ACTOR_MAGIC_DARK ||
        std::strcmp(site, "actor.update.end")) return;

    const uint64_t frame = tick + 1;
    const int timer = gSaveContext.nayrusLoveTimer;
    const auto* player = GET_PLAYER(play);
    if (!actor->update) {
        if (check.protectionEndTick || check.protectionTicks != 1200 || timer || player->invincibilityTimer ||
            frame - check.protectionStartTick != 1200)
            Fail("Nayru protection expired outside its 1200-world-tick interval");
        check.protectionEndTick = frame;
    } else if (timer) {
        if (!check.protectionStartTick) check.protectionStartTick = frame;
        ++check.protectionTicks;
        if (timer != check.protectionTicks || frame - check.protectionStartTick + 1 != check.protectionTicks ||
            player->invincibilityTimer != -100)
            Fail("Nayru protection did not advance once on its world update");
    }
}

void FinishSpellWait() {
    const auto& c = spellWaitChecks;
    if (c.kind.empty()) return;
    const bool farore = c.kind == "farore";
    const bool nayru = c.kind == "nayru";
    const bool protectionComplete = !nayru || (c.protectionEndTick != 0 &&
        (fixture.value("player_hz",20) == 20 || c.protectionHeldSteps > 0));
    const bool passed = c.entered && c.finished && !c.open && c.spawns == 1 &&
        c.positive == (farore ? 70 : 10) && c.negative == (farore ? 9 : 0) &&
        protectionComplete && gSaveContext.magic == c.initialMagic - (nayru ? 24 : 12);
    json receipt = {{"status",passed ? "pass" : "fail"},{"spell",c.kind},
        {"player_hz",fixture.value("player_hz",20)},{"entry_q",c.entryQ},{"exit_q",c.exitQ},
        {"world_hold_increments",c.positive},{"world_respawn_increments",c.negative},
        {"intermediate_holds",c.held},{"spell_spawns",c.spawns},
        {"magic_consumed",c.initialMagic-gSaveContext.magic}};
    if (nayru) {
        receipt["protection"] = {{"start_tick", c.protectionStartTick}, {"end_tick", c.protectionEndTick},
            {"world_updates", c.protectionTicks}, {"intermediate_holds", c.protectionHeldSteps}};
    }
    { std::ofstream f(output / "spell-wait.json"); f << receipt.dump(2) << '\n';
      if (!f) Fail("spell receipt write failed"); }
    if (!passed) Fail("spell wait coverage incomplete: " + receipt.dump());
}

// Real small-hit entry and real soil/item exchange. Observe the action-owned
// timers online; no action/timer assignment or full substep trace is needed.
struct ActionWaitChecks {
    std::string kind;
    Actor* bean = nullptr;
    bool open = false, world = false, entered = false, finished = false, beforeAction = false;
    int beforeTimer = 0, initialHealth = 0, beforeHealth = 0, initialAmmo = 0;
    uint64_t decrements = 0, heldSteps = 0, damageEvents = 0, enterQ = 0, exitQ = 0;
    uint64_t firstDecrementQ = UINT64_MAX, lastDecrementQ = 0, samples = 0;
} actionWaitChecks;

Actor* FindBean(PlayState* play) {
    for (Actor* actor = play->actorCtx.actorLists[ACTORCAT_BG].head; actor; actor = actor->next)
        if (actor->id == ACTOR_OBJ_BEAN && actor->update) return actor;
    Fail("bean fixture requires the scene's live soil actor");
}

void ObserveActionWait(const char* site, PlayState* play) {
    auto& c = actionWaitChecks;
    if (!enabled || !measuring || c.kind.empty()) return;
    const bool begin = !std::strcmp(site, "actor.update.begin") || !std::strcmp(site, "player_step.begin");
    const bool end = !std::strcmp(site, "actor.update.end") || !std::strcmp(site, "player_step.end");
    if (!begin && !end) return;
    auto* p = GET_PLAYER(play);
    const auto time = PlayerTemporal_Observe();
    const uint64_t q = tick * 6 + (time.high ? time.start % 6 : 0);
    const bool bean = c.kind == "bean";
    auto active = [&]() { return !std::strcmp(NativeSimTest_PlayerActionName(p),
        bean ? "Player_Action_8084279C" : "Player_Action_8084377C"); };
    auto require = [&](bool okay, const char* why) {
        if (!okay) Fail(c.kind + " action wait at q" + std::to_string(q) + ": " + why);
    };
    if (begin) {
        require(!c.open, "unpaired begin");
        c.world = !std::strcmp(site, "actor.update.begin");
        if (!bean && c.world && tick == 2) {
            require((p->actor.bgCheckFlags & BGCHECKFLAG_GROUND) && !p->invincibilityTimer,
                    "small-hit fixture did not start grounded and vulnerable");
            // Same public request used by actors. Ordinary Player damage handling
            // chooses the action, launches Link, and sets its own recovery timer.
            Actor_SetPlayerKnockbackSmall(play, nullptr, 3.0f, p->yaw, 6.0f, 4);
        }
        c.beforeAction = active();
        c.beforeTimer = p->av2.actionVar2;
        c.beforeHealth = gSaveContext.health;
        c.open = true;
        return;
    }
    require(c.open, "unpaired end");
    ++c.samples;
    if (gSaveContext.health < c.beforeHealth) ++c.damageEvents;
    if (!c.entered && active()) {
        c.entered = true; c.enterQ = q;
        require(p->av2.actionVar2 == (bean ? 80 : 4), "entry did not author the expected timer");
    }
    if (c.beforeAction && !c.finished) {
        const bool remains = active();
        const int after = remains ? p->av2.actionVar2 : 0;
        require(after == c.beforeTimer || after == c.beforeTimer - 1, "timer skipped a count");
        if (after < c.beforeTimer) {
            require(c.world, "countdown advanced on a Player-only step");
            if (c.firstDecrementQ == UINT64_MAX) c.firstDecrementQ = q;
            else require(q - c.lastDecrementQ == 6, "grounded countdown skipped a world opportunity");
            c.lastDecrementQ = q; ++c.decrements;
        } else if (!c.world) ++c.heldSteps;
        if (!remains) {
            require(c.beforeTimer == 1 && c.world, "action released before its countdown");
            c.finished = true; c.exitQ = q;
        }
    }
    c.open = false;
}

void FinishActionWait() {
    const auto& c = actionWaitChecks;
    if (c.kind.empty()) return;
    const bool bean = c.kind == "bean";
    const unsigned hz = fixture.value("player_hz", 20);
    const int ammoUsed = bean ? c.initialAmmo - AMMO(ITEM_BEAN) : 0;
    const bool planted = bean && FindBean(gPlayState) == c.bean &&
        Flags_GetSwitch(gPlayState, c.bean->params & 0x3f);
    const bool passed = !c.open && c.entered && c.finished && c.decrements == (bean ? 80 : 4) &&
        c.samples == tick * (hz / 20) && (hz == 20 || c.heldSteps > 0) &&
        (bean ? planted && ammoUsed == 1 && c.damageEvents == 0 :
                c.damageEvents == 1 && gSaveContext.health < c.initialHealth);
    const json report = {{"status",passed ? "pass" : "fail"},{"mechanic",c.kind},{"player_hz",hz},
        {"samples",c.samples},{"entry_q",c.enterQ},{"exit_q",c.exitQ},
        {"first_countdown_q",c.firstDecrementQ},{"last_countdown_q",c.lastDecrementQ},
        {"world_countdowns",c.decrements},{"held_intermediate_steps",c.heldSteps},
        {"damage_events",c.damageEvents},{"health_delta",gSaveContext.health-c.initialHealth},
        {"beans_used",ammoUsed},{"bean_planted",planted}};
    { std::ofstream file(output / "action-wait.json"); file << report.dump(2) << '\n';
      if (!file) Fail("action wait receipt write failed"); }
    if (!passed) Fail("action wait coverage incomplete: " + report.dump());
}

// Two bounded item-lifetime fixtures; all countdowns, actions and collision
// queries execute through the ordinary Player update, never a helper replay.
struct PlayerItemTimerChecks {
    std::string kind;
    bool open = false, world = false, armed = false, expired = false, landed = false, itemRemoved = false;
    int beforeTimer = 0, beforeAmmo = 0, initialAmmo = 0;
    float beforeScale = 0, startY = 0, minY = 0, maxY = 0;
    float hoverHoldMinY = 0, hoverHoldMaxY = 0;
    uint64_t hoverHoldSamples = 0;
    const char* hoverBeforeAction = nullptr;
    float hoverBeforeX = 0, hoverBeforeZ = 0, hoverRunDistance = 0;
    uint64_t hoverRunStarts = 0, hoverRunStops = 0;
    bool hoverSlewEligible = false;
    float hoverBeforeSpeed = 0, hoverSlewCap = 0, hoverMaxSpeedDelta = 0;
    uint64_t hoverSlewChecks = 0, hoverSlewChanges = 0;
    uint64_t worlds = 0, intermediates = 0, countdowns = 0, expiries = 0, ammoUsed = 0;
    uint64_t groundedRefreshes = 0, expiryTick = UINT64_MAX, landingTick = UINT64_MAX, postExpiryWorlds = 0;
} playerItemTimerChecks;

void ObservePlayerItemTimer(const char* site, PlayState* play) {
    auto& check = playerItemTimerChecks;
    if (!enabled || !measuring || check.kind.empty()) return;
    const bool worldBegin = !std::strcmp(site, "actor.update.begin");
    const bool intermediateBegin = !std::strcmp(site, "player_step.begin");
    const bool worldEnd = !std::strcmp(site, "actor.update.end");
    const bool intermediateEnd = !std::strcmp(site, "player_step.end");
    if (!worldBegin && !intermediateBegin && !worldEnd && !intermediateEnd) return;
    auto* player = GET_PLAYER(play);
    const bool hover = check.kind == "hover";
    auto require = [&](bool condition, const std::string& detail) {
        if (!condition) Fail(check.kind + " timer at " + site + ": " + detail);
    };
    if (worldBegin || intermediateBegin) {
        require(!check.open, "missing previous end observation");
        if (hover) {
            require(player->currentBoots == PLAYER_BOOTS_HOVER, "Hover Boots are not equipped");
            if (worldBegin && tick == 2) {
                require((player->actor.bgCheckFlags & BGCHECKFLAG_GROUND) &&
                            player->actor.floorPoly && player->actor.floorBgId == BGCHECK_SCENE &&
                            player->hoverBootsTimer == 19,
                        "airborne setup requires the real grounded19 refresh on static floor");
                // A short drop above the already settled static floor. Preserve
                // the production timer and action; normal collision owns landing.
                player->actor.world.pos.y += 80.0f;
                player->actor.prevPos = player->actor.home.pos = player->actor.world.pos;
                player->actor.velocity.y = 0.0f;
                player->fallStartHeight = static_cast<int16_t>(player->actor.world.pos.y);
                player->actor.bgCheckFlags &= ~(BGCHECKFLAG_GROUND | BGCHECKFLAG_GROUND_TOUCH |
                                               BGCHECKFLAG_GROUND_LEAVE | BGCHECKFLAG_GROUND_STRICT);
                check.startY = check.minY = check.maxY = player->actor.world.pos.y;
                check.armed = true;
            }
            check.beforeTimer = player->hoverBootsTimer;
            check.hoverBeforeAction = NativeSimTest_PlayerActionName(player);
            check.hoverBeforeX = player->actor.world.pos.x;
            check.hoverBeforeZ = player->actor.world.pos.z;
            // This airborne fixture has no impulses; the actual hover branch
            // remains eligible through the expiry step before collision runs.
            check.hoverSlewEligible = check.armed && !check.expired &&
                !(player->skelAnime.movementFlags & 0x80) &&
                !(player->stateFlags1 & (PLAYER_STATE1_IN_WATER | PLAYER_STATE1_IN_CUTSCENE));
            check.hoverBeforeSpeed = player->actor.speedXZ;
            const unsigned quanta = PlayerTemporal_HighStepQuanta(player);
            check.hoverSlewCap = 0.35f * (quanta ? quanta / 6.0f : 1.0f);
        } else {
            if (worldBegin && tick == 20) {
                require(player->heldItemAction == PLAYER_IA_DEKU_STICK && player->itemAction == PLAYER_IA_DEKU_STICK &&
                            player->unk_85C == 1.0f && player->unk_860 == 0 && AMMO(ITEM_STICK) >= 2,
                        "real C-item input did not equip an intact, unlit stick");
                // Same initial lifetime as an actual torch ignition; the fixture
                // does not replace the item action or manually expire the stick.
                player->unk_860 = 210;
                check.initialAmmo = AMMO(ITEM_STICK);
                check.armed = true;
            }
            check.beforeTimer = player->unk_860;
            check.beforeScale = player->unk_85C;
            check.beforeAmmo = AMMO(ITEM_STICK);
            if (check.armed && !check.expired)
                require(player->heldItemAction == PLAYER_IA_DEKU_STICK && check.beforeTimer > 0 && check.beforeScale > 0,
                        "burning stick disappeared before its lifetime expired");
        }
        check.world = worldBegin;
        check.open = true;
        return;
    }

    require(check.open && check.world == worldEnd, "unpaired item observation");
    if (check.world) ++check.worlds;
    else ++check.intermediates;
    if (hover) {
        if (check.hoverSlewEligible) {
            const float delta = std::fabs(player->actor.speedXZ - check.hoverBeforeSpeed);
            require(delta <= check.hoverSlewCap + 0.00001f,
                    "speedXZ slew exceeded per-step cap: delta " + std::to_string(delta) +
                        ", cap " + std::to_string(check.hoverSlewCap));
            check.hoverMaxSpeedDelta = std::max(check.hoverMaxSpeedDelta, delta);
            ++check.hoverSlewChecks;
            check.hoverSlewChanges += delta > 0.000001f;
        }
        if (!check.armed) {
            require((player->actor.bgCheckFlags & BGCHECKFLAG_GROUND) && player->hoverBootsTimer == 19,
                    "ordinary grounded update did not refresh19");
            ++check.groundedRefreshes;
        } else if (!check.expired) {
            const int expected = check.beforeTimer - (check.world ? 1 : 0);
            require(!(player->actor.bgCheckFlags & BGCHECKFLAG_GROUND), "landed before hover countdown completed");
            require(player->hoverBootsTimer == expected, "expected " + std::to_string(expected) +
                        ", got " + std::to_string(player->hoverBootsTimer));
            check.minY = std::min(check.minY, player->actor.world.pos.y);
            check.maxY = std::max(check.maxY, player->actor.world.pos.y);
            if (expected > 0) {
                // Entry precedes hover detection; compare the sustained hold
                // against its first real airborne endpoint, not the injected Y.
                if (check.hoverHoldSamples++ == 0)
                    check.hoverHoldMinY = check.hoverHoldMaxY = player->actor.world.pos.y;
                check.hoverHoldMinY = std::min(check.hoverHoldMinY, player->actor.world.pos.y);
                check.hoverHoldMaxY = std::max(check.hoverHoldMaxY, player->actor.world.pos.y);
                require(check.hoverHoldMaxY - check.hoverHoldMinY <= 0.001f,
                        "sustained hover height drift: min " + std::to_string(check.hoverHoldMinY) +
                            ", max " + std::to_string(check.hoverHoldMaxY));
                const char* afterAction = NativeSimTest_PlayerActionName(player);
                const bool wasRun = !std::strcmp(check.hoverBeforeAction, "Player_Action_80842180");
                const bool isRun = !std::strcmp(afterAction, "Player_Action_80842180");
                check.hoverRunStarts += !std::strcmp(check.hoverBeforeAction, "Player_Action_Idle") && isRun;
                check.hoverRunStops += wasRun && !std::strcmp(afterAction, "Player_Action_Idle");
                if (wasRun || isRun) {
                    const float dx = player->actor.world.pos.x - check.hoverBeforeX;
                    const float dz = player->actor.world.pos.z - check.hoverBeforeZ;
                    check.hoverRunDistance += std::sqrt(dx * dx + dz * dz);
                }
            }
            if (check.world) ++check.countdowns;
            if (expected == 0) {
                check.expired = true; ++check.expiries; check.expiryTick = tick;
            }
        } else if (player->actor.bgCheckFlags & BGCHECKFLAG_GROUND) {
            require(player->hoverBootsTimer == 19, "landing did not refresh19");
            if (!check.landed) check.landingTick = tick;
            check.landed = true;
            ++check.groundedRefreshes;
        }
    } else if (check.armed && !check.expired) {
        if (!check.world) {
            require(player->unk_860 == check.beforeTimer && player->unk_85C == check.beforeScale &&
                        AMMO(ITEM_STICK) == check.beforeAmmo,
                    "intermediate update advanced stick lifetime, scale or ammo");
        } else {
            ++check.countdowns;
            const bool expires = check.beforeTimer == 1;
            const int expectedTimer = expires ? 1 : check.beforeTimer - 1;
            const int expectedAmmo = check.beforeAmmo - (expires ? 1 : 0);
            require(player->unk_860 == expectedTimer && AMMO(ITEM_STICK) == expectedAmmo,
                    "world countdown/ammo mismatch: timer " + std::to_string(player->unk_860) +
                        ", ammo " + std::to_string(AMMO(ITEM_STICK)));
            if (expires) {
                require(player->unk_85C == 0.0f, "expired stick did not reach zero scale");
                check.expired = true; ++check.expiries; ++check.ammoUsed; check.expiryTick = tick;
            }
        }
    } else if (check.expired) {
        require(AMMO(ITEM_STICK) == check.initialAmmo - 1, "stick ammo changed again after expiry");
        check.itemRemoved |= player->heldItemAction != PLAYER_IA_DEKU_STICK;
        check.postExpiryWorlds += check.world;
    }
    check.open = false;
}

void FinishPlayerItemTimerChecks() {
    const auto& check = playerItemTimerChecks;
    if (check.kind.empty()) return;
    const unsigned hz = fixture.value("player_hz", 20);
    const bool coverage = !check.open && check.armed && check.expired && check.expiries == 1 &&
        check.worlds == tick && check.intermediates == tick * (hz / 20 - 1);
    const bool passed = coverage && (check.kind == "hover" ?
        check.countdowns == 19 && check.expiryTick == 20 && check.landed && check.groundedRefreshes > 2 &&
            check.hoverHoldSamples == 18 * (hz / 20) && check.hoverRunStarts >= 1 &&
            check.hoverRunStops >= 1 && check.hoverRunDistance > 1.0f &&
            check.hoverSlewChecks == check.hoverHoldSamples + 1 && check.hoverSlewChanges > 0 :
        check.countdowns == 210 && check.expiryTick == 229 && check.ammoUsed == 1 &&
            check.itemRemoved && check.postExpiryWorlds >= 2);
    const json report = {{"status", passed ? "pass" : "fail"}, {"mechanic", check.kind}, {"player_hz", hz},
        {"world_checks", check.worlds}, {"intermediate_checks", check.intermediates},
        {"countdown_opportunities", check.countdowns}, {"expiries", check.expiries}, {"expiry_tick", check.expiryTick},
        {"grounded_refreshes", check.groundedRefreshes}, {"landing_tick", check.landingTick},
        {"hover_start_y", check.startY}, {"hover_min_y", check.minY}, {"hover_max_y", check.maxY},
        {"hover_hold_samples", check.hoverHoldSamples}, {"hover_hold_min_y", check.hoverHoldMinY},
        {"hover_hold_max_y", check.hoverHoldMaxY},
        {"hover_run_starts", check.hoverRunStarts}, {"hover_run_stops", check.hoverRunStops},
        {"hover_run_distance_xz", check.hoverRunDistance},
        {"hover_slew_checks", check.hoverSlewChecks}, {"hover_slew_changes", check.hoverSlewChanges},
        {"hover_max_speed_delta", check.hoverMaxSpeedDelta},
        {"ammo_used", check.ammoUsed}, {"item_removed", check.itemRemoved},
        {"post_expiry_world_checks", check.postExpiryWorlds}};
    { std::ofstream file(output / "player-item-timer.json"); file << report.dump(2) << '\n';
      if (!file) Fail("Player item timer receipt write failed"); }
    if (!passed) Fail("Player item timer coverage incomplete: " + report.dump());
}

// Observe the scene's real locked handle door; never assign an action, timer,
// key, switch or room state. The fixture only positions Player during setup.
struct DoorLockChecks {
    Actor* actor = nullptr;
    Player* player = nullptr;
    PlayState* play = nullptr;
    EnDoorActionFunc idleAction = nullptr;
    bool playerOpen = false, actorOpen = false, world = false, accepted = false;
    bool beforeOpening = false, beforeActorIdle = false;
    int beforePlayerTimer = 0, beforeLockTimer = 0, beforeKeys = 0, initialKeys = 0;
    unsigned beforePressed = 0;
    uint64_t sampleQ = 0, acceptedQ = UINT64_MAX, playerUnlockedQ = UINT64_MAX, actorUnlockedQ = UINT64_MAX;
    uint64_t worlds = 0, intermediates = 0, actorWorlds = 0, playerDecrements = 0, actorDecrements = 0;
    uint64_t starts = 0, keysSpent = 0, boundaryChecks = 0;
} doorLockChecks;

EnDoor* DoorLockTarget(PlayState* play) {
    const auto& check = doorLockChecks;
    if (!play || play != check.play || play->sceneNum != SCENE_FIRE_TEMPLE ||
        GET_PLAYER(play) != check.player || gSaveContext.mapIndex != SCENE_FIRE_TEMPLE)
        Fail("door lock fixture lost its Fire Temple/Player context");
    // Compare retained identity before following it; a room/actor lifetime change
    // fails through the ordinary test reporter rather than dereferencing residue.
    for (Actor* actor = play->actorCtx.actorLists[ACTORCAT_DOOR].head; actor; actor = actor->next) {
        if (actor != check.actor) continue;
        if (actor->id != ACTOR_EN_DOOR || !actor->update || (static_cast<u16>(actor->params) & 0x3ff) != 0x97)
            Fail("door lock fixture target changed identity or lock type");
        return reinterpret_cast<EnDoor*>(actor);
    }
    Fail("door lock fixture target is no longer a live room door");
}

void SetupDoorLockChecks() {
    if (!fixture.value("test_door_lock", false)) return;
    doorLockChecks = {};
    auto& check = doorLockChecks;
    auto* play = gPlayState;
    if (!play || play->sceneNum != SCENE_FIRE_TEMPLE || play->roomCtx.curRoom.num != 0 ||
        gSaveContext.mapIndex != SCENE_FIRE_TEMPLE || !GET_PLAYER(play))
        Fail("door lock fixture requires the ordinary Fire Temple entrance room");
    check.play = play;
    check.player = GET_PLAYER(play);
    for (Actor* actor = play->actorCtx.actorLists[ACTORCAT_DOOR].head; actor; actor = actor->next) {
        if (actor->id == ACTOR_EN_DOOR && actor->world.pos.x == 280.0f &&
            actor->world.pos.y == 0.0f && actor->world.pos.z == 140.0f) {
            if (check.actor) Fail("door lock fixture has an ambiguous scene door");
            check.actor = actor;
        }
    }
    auto* door = DoorLockTarget(play);
    auto* player = check.player;
    Vec3f relative;
    Actor_WorldToActorCoords(&door->actor, &relative, &player->actor.world.pos);
    check.initialKeys = gSaveContext.inventory.dungeonKeys[gSaveContext.mapIndex];
    if ((static_cast<u16>(door->actor.params) >> 10) != 34 || door->actor.shape.rot.y != 0 ||
        door->lockTimer != 10 || door->playerIsOpening || Flags_GetSwitch(play, 0x17) ||
        check.initialKeys != 8 || std::fabs(relative.x) >= 1.0f || std::fabs(relative.y) >= 1.0f ||
        relative.z <= 20.0f || relative.z >= 50.0f || player->actor.shape.rot.y != -32768 ||
        !(player->actor.bgCheckFlags & BGCHECKFLAG_GROUND) || player->doorActor != &door->actor ||
        player->doorType != PLAYER_DOORTYPE_HANDLE || player->doorTimer != 10 ||
        Player_InCsMode(play) || !door->actionFunc) {
        const json actual = {
            {"transition_index", static_cast<u16>(door->actor.params) >> 10},
            {"door_yaw", door->actor.shape.rot.y}, {"lock_timer", door->lockTimer},
            {"opening", door->playerIsOpening != 0}, {"switch_0x17", Flags_GetSwitch(play, 0x17) != 0},
            {"keys", check.initialKeys}, {"relative_pos", {relative.x, relative.y, relative.z}},
            {"player_pos", {player->actor.world.pos.x, player->actor.world.pos.y, player->actor.world.pos.z}},
            {"player_yaw", player->actor.shape.rot.y}, {"bg_flags", player->actor.bgCheckFlags},
            {"grounded", (player->actor.bgCheckFlags & BGCHECKFLAG_GROUND) != 0},
            {"offered_target", player->doorActor == &door->actor}, {"door_type", player->doorType},
            {"expected_door_type", PLAYER_DOORTYPE_HANDLE}, {"player_timer", player->doorTimer},
            {"in_cs_mode", Player_InCsMode(play) != 0}, {"door_action_present", door->actionFunc != nullptr},
            {"player_action", NativeSimTest_PlayerActionName(player)}, {"player_speed", player->linearVelocity},
            {"player_state1", player->stateFlags1}, {"setup_frames", setupFrames}
        };
        Fail("door lock fixture did not settle at the real locked door offer with eight debug-save keys: " +
             actual.dump());
    }
    check.idleAction = door->actionFunc;
}

void ObserveDoorLockPlayer(const char* site, PlayState* play) {
    if (!enabled || !measuring || !fixture.value("test_door_lock", false)) return;
    const bool worldBegin = !std::strcmp(site, "actor.update.begin");
    const bool stepBegin = !std::strcmp(site, "player_step.begin");
    const bool worldEnd = !std::strcmp(site, "actor.update.end");
    const bool stepEnd = !std::strcmp(site, "player_step.end");
    if (!worldBegin && !stepBegin && !worldEnd && !stepEnd) return;
    auto& check = doorLockChecks;
    auto* door = DoorLockTarget(play);
    auto* player = check.player;
    if (worldBegin || stepBegin) {
        if (check.playerOpen) Fail("door fixture missed a Player end observation");
        check.playerOpen = true;
        check.world = worldBegin;
        const auto temporal = PlayerTemporal_Observe();
        check.sampleQ = tick * 6 + (worldBegin ? 0 : temporal.start % 6);
        check.beforePlayerTimer = player->doorTimer;
        check.beforeOpening = door->playerIsOpening != 0;
        check.beforePressed = worldBegin ? play->state.input[0].press.button : temporal.pressed;
        return;
    }
    if (!check.playerOpen || check.world != worldEnd) Fail("door fixture has unmatched Player observations");
    if (!check.beforeOpening && door->playerIsOpening) {
        const uint64_t expectedQ = fixture.value("player_hz", 20) == 120 ? 7 : 12;
        if (check.accepted || !(check.beforePressed & BTN_A) || check.sampleQ != expectedQ ||
            std::strcmp(NativeSimTest_PlayerActionName(player), "Player_Action_80845EF8") ||
            player->doorActor != &door->actor || player->doorTimer != 10 || player->skelAnime.endFrame != 0.0f)
            Fail("door fixture did not start the ordinary locked-door action on its A input opportunity");
        check.accepted = true;
        check.acceptedQ = check.sampleQ;
        ++check.starts;
    }
    if (player->doorTimer != check.beforePlayerTimer) {
        if (!check.accepted || !check.world || check.beforePlayerTimer <= 0 ||
            player->doorTimer != check.beforePlayerTimer - 1)
            Fail("Player door countdown changed outside one world decrement");
        ++check.playerDecrements;
    }
    const bool waitReleased = check.accepted && player->av2.actionVar2 != 0 && player->skelAnime.endFrame > 0.0f;
    if (waitReleased && check.playerUnlockedQ == UINT64_MAX) check.playerUnlockedQ = check.sampleQ;
    // A world Player end precedes the paired door update, so synchronization is
    // checked at the full frame below. Intermediate steps have no such producer.
    if (stepEnd && waitReleased && door->lockTimer != 0)
        Fail("intermediate Player released the door wait before its world-owned lock");
    check.world ? ++check.worlds : ++check.intermediates;
    check.playerOpen = false;
}

void ObserveDoorLockActor(const char* site, PlayState* play, Actor* actor) {
    if (!enabled || !measuring || !fixture.value("test_door_lock", false) || actor != doorLockChecks.actor) return;
    auto& check = doorLockChecks;
    auto* door = DoorLockTarget(play);
    if (!std::strcmp(site, "actor.update.begin")) {
        if (check.actorOpen) Fail("door fixture missed a world actor end observation");
        check.actorOpen = true;
        check.beforeLockTimer = door->lockTimer;
        check.beforeKeys = gSaveContext.inventory.dungeonKeys[gSaveContext.mapIndex];
        check.beforeActorIdle = door->actionFunc == check.idleAction;
    } else if (!std::strcmp(site, "actor.update.end")) {
        if (!check.actorOpen) Fail("door fixture missed a world actor begin observation");
        const int expected = check.beforeLockTimer - (!check.beforeActorIdle && check.beforeLockTimer > 0);
        if (door->lockTimer != expected) Fail("EnDoor lock countdown did not retain its ordinary world opportunity");
        if (door->lockTimer != check.beforeLockTimer) {
            ++check.actorDecrements;
            if (!door->lockTimer) check.actorUnlockedQ = tick * 6;
        }
        const int spent = check.beforeKeys - gSaveContext.inventory.dungeonKeys[gSaveContext.mapIndex];
        if (spent) {
            if (spent != 1 || !check.accepted || check.keysSpent || !check.beforeActorIdle ||
                !Flags_GetSwitch(play, 0x17)) Fail("door fixture did not consume exactly one key through EnDoor");
            ++check.keysSpent;
        }
        ++check.actorWorlds;
        check.actorOpen = false;
    }
}

void ObserveDoorLockBoundary(PlayState* play) {
    if (!fixture.value("test_door_lock", false)) return;
    auto* door = DoorLockTarget(play);
    auto& check = doorLockChecks;
    if (check.playerOpen || check.actorOpen) Fail("door fixture reached a boundary with an open observation");
    if (check.playerUnlockedQ != UINT64_MAX && door->lockTimer != 0)
        Fail("Player released the door wait before the lock at full world boundary q" +
             std::to_string(tick * 6) + "; remaining lock ticks " + std::to_string(door->lockTimer));
    ++check.boundaryChecks;
}

void FinishDoorLockChecks() {
    if (!fixture.value("test_door_lock", false)) return;
    auto* door = DoorLockTarget(gPlayState);
    const auto& check = doorLockChecks;
    const unsigned hz = fixture.value("player_hz", 20);
    const bool passed = !check.playerOpen && !check.actorOpen && check.starts == 1 && check.keysSpent == 1 &&
        check.playerDecrements == 10 && check.actorDecrements == 10 && check.worlds == tick &&
        check.intermediates == tick * (hz / 20 - 1) && check.actorWorlds == tick && check.boundaryChecks == tick &&
        check.playerUnlockedQ != UINT64_MAX && check.actorUnlockedQ != UINT64_MAX &&
        check.playerUnlockedQ >= check.actorUnlockedQ && check.player->doorTimer == 0 && door->lockTimer == 0 &&
        gSaveContext.inventory.dungeonKeys[gSaveContext.mapIndex] == check.initialKeys - 1 &&
        Flags_GetSwitch(gPlayState, 0x17) && check.player->skelAnime.curFrame > 0.0f;
    const json report = {{"status", passed ? "pass" : "fail"}, {"player_hz", hz},
        {"accepted_q", check.acceptedQ}, {"player_unlocked_q", check.playerUnlockedQ},
        {"actor_unlocked_q", check.actorUnlockedQ}, {"starts", check.starts}, {"keys_spent", check.keysSpent},
        {"world_checks", check.worlds}, {"intermediate_checks", check.intermediates},
        {"actor_world_checks", check.actorWorlds}, {"boundary_checks", check.boundaryChecks},
        {"player_decrements", check.playerDecrements}, {"actor_decrements", check.actorDecrements}};
    { std::ofstream file(output / "door-lock.json"); file << report.dump(2) << '\n';
      if (!file) Fail("door lock receipt write failed"); }
    if (!passed) Fail("door lock coverage incomplete: " + report.dump());
}

json Float(float value) {
    if (!std::isfinite(value)) Fail("non-finite semantic float");
    uint32_t bits;
    std::memcpy(&bits, &value, sizeof(bits));
    return {{"bits", Hex(bits, 8)}, {"value", value}};
}
json Vec(const Vec3f& value) { return {{"x", Float(value.x)}, {"y", Float(value.y)}, {"z", Float(value.z)}}; }
json Rot(const Vec3s& value) { return {{"x", value.x}, {"y", value.y}, {"z", value.z}}; }
json ActorId(Actor* actor) {
    if (!actor) return nullptr;
    auto it = actorIds.find(actor);
    if (it == actorIds.end()) return "untracked";
    return "scene" + std::to_string(sceneEpoch) + ":spawn" + std::to_string(it->second);
}
bool AuditCanonicalContacts() {
    return enabled && measuring && NativeSimTest_ConfigInt("player_hz",20) == 20;
}
void AuditContactRecord(json event) {
    event["tick"] = tick; event["phase"] = phase; event["actor"] = ActorId(currentActor);
    // Hash a small typed event directly, never serialize a phase snapshot.
    for (unsigned char byte : NativeValidation::Hash(event))
        phaseContactOrder = (phaseContactOrder ^ byte) * 1099511628211ull;
    ++phaseContactEvents;
}
void AuditContactSample(const char* site, Player* p) {
    if (!AuditCanonicalContacts()) return;
    AuditContactRecord({{"kind","player_sample"},{"site",site},{"melee_state",p->meleeWeaponState},
        {"melee_animation",p->meleeWeaponAnimation},{"combo",p->unk_845}});
}
json Polygon(CollisionPoly* poly) {
    if (!poly) return nullptr;
    // Semantic geometry, not an address or allocator-dependent polygon ordinal.
    return {{"type", poly->type}, {"vertices", {poly->flags_vIA, poly->flags_vIB, poly->vIC}},
            {"normal", Rot(poly->normal)}, {"dist", poly->dist}};
}
json ActorState(Actor* actor) {
    return {{"identity", ActorId(actor)}, {"type", actor->id}, {"params", actor->params},
            {"category", actor->category}, {"room", actor->room}, {"flags", actor->flags},
            {"position", Vec(actor->world.pos)}, {"previous_position", Vec(actor->prevPos)},
            {"rotation", Rot(actor->world.rot)}, {"shape_rotation", Rot(actor->shape.rot)},
            {"focus", Vec(actor->focus.pos)}, {"velocity", Vec(actor->velocity)},
            {"speed_xz", Float(actor->speedXZ)}, {"gravity", Float(actor->gravity)},
            {"min_velocity_y", Float(actor->minVelocityY)}, {"scale", Vec(actor->scale)},
            {"bg_flags", actor->bgCheckFlags}, {"floor_height", Float(actor->floorHeight)},
            {"floor_bg_id", actor->floorBgId}, {"wall_bg_id", actor->wallBgId},
            {"floor", Polygon(actor->floorPoly)}, {"wall", Polygon(actor->wallPoly)},
            {"wall_yaw", actor->wallYaw}, {"health", actor->colChkInfo.health},
            {"damage", actor->colChkInfo.damage}, {"displacement", Vec(actor->colChkInfo.displacement)},
            {"freeze_timer", actor->freezeTimer}, {"color_filter_timer", actor->colorFilterTimer},
            {"is_drawn", actor->isDrawn}, {"initializing", actor->init != nullptr},
            {"alive", actor->update != nullptr}, {"has_draw", actor->draw != nullptr},
            {"parent", ActorId(actor->parent)}, {"child", ActorId(actor->child)}, {"sfx", actor->sfx}};
}
json Animation(SkelAnime& animation) {
    std::string resource = "unmapped";
    if (animation.animation && ResourceMgr_OTRSigCheck(static_cast<char*>(animation.animation)))
        resource = static_cast<const char*>(animation.animation);
    return {{"resource", resource}, {"mode", animation.mode}, {"frame", Float(animation.curFrame)},
            {"start", Float(animation.startFrame)}, {"end", Float(animation.endFrame)},
            {"length", Float(animation.animLength)}, {"speed", Float(animation.playSpeed)},
            {"morph_weight", Float(animation.morphWeight)}, {"morph_rate", Float(animation.morphRate)},
            {"movement_flags", animation.movementFlags}, {"previous_translation", Rot(animation.prevTransl)},
            {"previous_rotation", animation.prevRot}};
}
json PlayerState(Player* player) {
    json state = ActorState(&player->actor);
    state["action"] = NativeSimTest_PlayerActionName(player);
    state["animation"] = Animation(player->skelAnime);
    state["upper_animation"] = Animation(player->upperSkelAnime);
    state["linear_velocity"] = Float(player->linearVelocity);
    state["yaw"] = player->yaw;
    state["state_flags"] = {player->stateFlags1, player->stateFlags2, player->stateFlags3};
    state["action_variables"] = {player->av1.actionVar1, player->av2.actionVar2};
    state["invincibility_timer"] = player->invincibilityTimer;
    state["target_timer"] = player->zTargetActiveTimer;
    state["target"] = ActorId(player->focusActor);
    state["held_actor"] = ActorId(player->heldActor);
    state["door_timer"] = player->doorTimer;
    state["fall_distance"] = player->fallDistance;
    state["fall_start_height"] = player->fallStartHeight;
    state["melee_state"] = player->meleeWeaponState;
    state["melee_animation"] = player->meleeWeaponAnimation;
    state["cs_action"] = player->csAction;
    state["damage_flicker"] = player->damageFlickerAnimCounter;
    state["left_hand"] = Vec(player->leftHandPos);
    state["body_parts"] = json::array();
    for (auto& pos : player->bodyPartsPos) state["body_parts"].push_back(Vec(pos));
    state["weapon_geometry"] = json::array();
    for (auto& weapon : player->meleeWeaponInfo)
        state["weapon_geometry"].push_back({{"active", weapon.active}, {"tip", Vec(weapon.tip)}, {"base", Vec(weapon.base)}});
    state["shield_quad"] = json::array();
    for (auto& pos : player->shieldQuad.dim.quad) state["shield_quad"].push_back(Vec(pos));
    return state;
}
json ColliderState(const Collider& c, PlayState* play) {
    json state = {{"actor", ActorId(c.actor)}, {"at_actor", ActorId(c.at)}, {"ac_actor", ActorId(c.ac)},
        {"oc_actor", ActorId(c.oc)}, {"at_flags", c.atFlags}, {"ac_flags", c.acFlags},
        {"oc_flags", {c.ocFlags1, c.ocFlags2}}, {"shape", c.shape}, {"material", c.colType}};
    auto indices = [&](Collider** list, int count) {
        json result = json::array();
        for (int i = 0; i < count; ++i) if (list[i] == &c) result.push_back(i);
        return result;
    };
    state["registered_at"] = indices(play->colChkCtx.colAT, play->colChkCtx.colATCount);
    state["registered_ac"] = indices(play->colChkCtx.colAC, play->colChkCtx.colACCount);
    state["registered_oc"] = indices(play->colChkCtx.colOC, play->colChkCtx.colOCCount);
    return state;
}
json ColliderElement(const ColliderInfo& info) {
    return {{"touch_flags", info.toucherFlags}, {"bump_flags", info.bumperFlags}, {"oc_flags", info.ocElemFlags},
        {"damage_flags", info.toucher.dmgFlags}, {"damage", info.toucher.damage}, {"effect", info.toucher.effect},
        {"accept_flags", info.bumper.dmgFlags}, {"defense", info.bumper.defense},
        {"hit_position", Rot(info.bumper.hitPos)}};
}
json QuadState(const ColliderQuad& quad, PlayState* play) {
    auto state = ColliderState(quad.base, play);
    state["element"] = ColliderElement(quad.info);
    state["vertices"] = json::array();
    for (const auto& v : quad.dim.quad) state["vertices"].push_back(Vec(v));
    state["nearest_distance"] = Float(quad.dim.acDist);
    return state;
}
json MatrixState(const MtxF& matrix) {
    json result = json::array();
    for (int i = 0; i < 4; ++i) for (int j = 0; j < 4; ++j) result.push_back(Float(matrix.mf[i][j]));
    return result;
}
json PlayerDetail(PlayState* play) {
    auto* p = GET_PLAYER(play);
    if (!p) return nullptr;
    json state = {{"pose_generation", playerPoseGeneration}, {"contact_count", playerContacts},
        {"combo_count", p->unk_845}, {"combo_timer", p->unk_844},
        {"held_item_action", p->heldItemAction}, {"item_action", p->itemAction},
        {"model_group", p->modelGroup}, {"hand_types", {p->leftHandType, p->rightHandType}},
        {"shield", p->currentShield}, {"parallel_yaw", p->parallelYaw}, {"head_rotation", Rot(p->headLimbRot)},
        {"upper_rotation", Rot(p->upperLimbRot)}, {"upper_yaw", p->upperLimbYawSecondary},
        {"root_tilt", p->unk_6C2}, {"root_offset", Float(p->unk_6C4)},
        {"attachment_rotation", Rot(p->unk_3BC)}, {"hookshot_position", Vec(p->unk_3C8)},
        {"left_hand_matrix", MatrixState(p->mf_9E0)}, {"shield_matrix", MatrixState(p->shieldMf)},
        {"previous_waist", Vec(p->unk_A88)}, {"feet", {Vec(p->actor.shape.feetPos[0]), Vec(p->actor.shape.feetPos[1])}},
        {"floor_pitch", p->floorPitch}, {"floor_pitch_alt", p->floorPitchAlt}, {"floor_property", p->floorProperty},
        {"previous_floor_type", p->prevFloorType}, {"floor_timer", p->floorTypeTimer},
        {"ledge_height", Float(p->yDistToLedge)}, {"wall_distance", Float(p->distToInteractWall)},
        {"ledge_type", p->ledgeClimbType}, {"ledge_timer", p->ledgeClimbDelayTimer},
        {"stick_history_index", p->controlStickDataIndex}, {"stick_directions", p->controlStickDirections},
        {"stick_spin_angles", p->controlStickSpinAngles}, {"previous_stick_angle", p->prevControlStickAngle},
        {"previous_stick_magnitude", Float(p->prevControlStickMagnitude)},
        {"textbox_cooldown", p->textboxBtnCooldownTimer}, {"pushed_speed", Float(p->pushedSpeed)},
        {"pushed_yaw", p->pushedYaw}, {"sword_quads", {QuadState(p->meleeWeaponQuads[0], play), QuadState(p->meleeWeaponQuads[1], play)}},
        {"shield_quad", QuadState(p->shieldQuad, play)}};
    state["cylinder"] = ColliderState(p->cylinder.base, play);
    state["cylinder"]["element"] = ColliderElement(p->cylinder.info);
    state["cylinder"]["position"] = Rot(p->cylinder.dim.pos);
    state["cylinder"]["height"] = p->cylinder.dim.height;
    state["cylinder"]["radius"] = p->cylinder.dim.radius;
    state["cylinder"]["y_shift"] = p->cylinder.dim.yShift;
    state["joints"] = json::array(); state["morph_joints"] = json::array();
    state["upper_joints"] = json::array(); state["upper_morph_joints"] = json::array();
    for (int i = 0; i < PLAYER_LIMB_BUF_COUNT; ++i) {
        state["joints"].push_back(Rot(p->jointTable[i]));
        state["morph_joints"].push_back(Rot(p->morphTable[i]));
        state["upper_joints"].push_back(Rot(p->upperJointTable[i]));
        state["upper_morph_joints"].push_back(Rot(p->upperMorphTable[i]));
    }
    state["signs"] = json::array();
    for (Actor* a = play->actorCtx.actorLists[ACTORCAT_PROP].head; a; a = a->next) {
        if (a->id != ACTOR_EN_KANBAN || a->init || !a->update) continue;
        auto* sign = reinterpret_cast<EnKanban*>(a);
        json target = {{"identity", ActorId(a)}, {"position", Vec(a->world.pos)},
            {"action", sign->actionState}, {"parts", sign->partFlags}, {"invincibility", sign->invincibilityTimer},
            {"cut_type", sign->cutType}, {"piece_type", sign->pieceType}, {"damage", a->colChkInfo.damage}};
        // Fragments do not initialize or register the sign cylinder.
        if (a->params != ENKANBAN_PIECE) {
            target["collider"] = ColliderState(sign->collider.base, play);
            target["element"] = ColliderElement(sign->collider.info);
        }
        state["signs"].push_back(std::move(target));
    }
    return state;
}
json CameraState(Camera* cam) {
    if (!cam) return nullptr;
    return {{"eye", Vec(cam->eye)}, {"at", Vec(cam->at)}, {"up", Vec(cam->up)},
            {"eye_next", Vec(cam->eyeNext)}, {"fov", Float(cam->fov)}, {"distance", Float(cam->dist)},
            {"xz_speed", Float(cam->xzSpeed)}, {"speed_ratio", Float(cam->speedRatio)},
            {"pos_offset", Vec(cam->posOffset)}, {"player_delta", Vec(cam->playerPosDelta)},
            {"input_direction", Rot(cam->inputDir)}, {"direction", Rot(cam->camDir)},
            {"mode", cam->mode}, {"setting", cam->setting}, {"status", cam->status},
            {"anim_state", cam->animState}, {"timer", cam->timer}, {"target", ActorId(cam->target)},
            {"at_lerp", Float(cam->atLERPStepScale)}, {"yaw_rate_inv", Float(cam->yawUpdateRateInv)},
            {"pitch_rate_inv", Float(cam->pitchUpdateRateInv)}, {"r_rate_inv", Float(cam->rUpdateRateInv)},
            {"fov_rate", Float(cam->fovUpdateRate)}, {"xz_offset_rate", Float(cam->xzOffsetUpdateRate)},
            {"y_offset_rate", Float(cam->yOffsetUpdateRate)}};
}
json DrawState(PlayState* play) {
    NativeSimHudObservation h = {};
    NativeSimMessageObservation m = {};
    Interface_GetNativeSimHudObservation(play, &h);
    Message_GetNativeSimObservation(play, &m);
    json hud, message;
    // Explicit fields only: never serialize POD padding, pointers, or resource text.
#define HUD_FIELD(name) hud[#name] = h.name
    HUD_FIELD(main_next_second); HUD_FIELD(main_state_timer);
    HUD_FIELD(sub_next_second); HUD_FIELD(sub_state_timer);
    HUD_FIELD(digits); HUD_FIELD(timer_x); HUD_FIELD(timer_y);
    HUD_FIELD(env_hazard); HUD_FIELD(env_hazard_active);
    HUD_FIELD(game_mode); HUD_FIELD(no_ui); HUD_FIELD(pause_state); HUD_FIELD(pause_debug_state);
    HUD_FIELD(game_over_state); HUD_FIELD(message_mode); HUD_FIELD(message_length);
    HUD_FIELD(player_state_flags1); HUD_FIELD(player_state_flags2); HUD_FIELD(player_state_flags3);
    HUD_FIELD(player_cs_action); HUD_FIELD(player_unk_6ad); HUD_FIELD(player_item_action); HUD_FIELD(magic_state);
    HUD_FIELD(transition_trigger); HUD_FIELD(transition_mode); HUD_FIELD(cutscene_state);
    HUD_FIELD(in_cutscene_mode); HUD_FIELD(minigame_state); HUD_FIELD(shooting_gallery_status);
    HUD_FIELD(scene); HUD_FIELD(bowling_switch_38); HUD_FIELD(timer_gate_open); HUD_FIELD(countdown_length_gate_open);
    HUD_FIELD(draw_debug_mode); HUD_FIELD(draw_world_enabled); HUD_FIELD(draw_overlay_enabled);
    HUD_FIELD(pause_menu_mode); HUD_FIELD(transition_unknown_state);
    HUD_FIELD(c_up_timer); HUD_FIELD(c_up_invisible); HUD_FIELD(counter_digits);
    HUD_FIELD(do_action_state); HUD_FIELD(do_action_current); HUD_FIELD(do_action_next);
    hud["do_action_rotation"] = Float(h.do_action_rotation);
    HUD_FIELD(navi_calling); HUD_FIELD(a_alpha); HUD_FIELD(b_alpha); HUD_FIELD(health_alpha);
    HUD_FIELD(magic_alpha); HUD_FIELD(screen_fill_alpha);
    hud["health_capacity"] = gSaveContext.healthCapacity;
#undef HUD_FIELD
    json hudPaint;
#define HUD_PAINT_FIELD(name) hudPaint[#name] = h.paint.name
    HUD_PAINT_FIELD(observed); HUD_PAINT_FIELD(draw_frame); HUD_PAINT_FIELD(clock_count);
    HUD_PAINT_FIELD(digit_count); HUD_PAINT_FIELD(timer_id); HUD_PAINT_FIELD(clock_x); HUD_PAINT_FIELD(clock_y);
    HUD_PAINT_FIELD(clock_width); HUD_PAINT_FIELD(clock_height); HUD_PAINT_FIELD(clock_s); HUD_PAINT_FIELD(clock_t);
    HUD_PAINT_FIELD(digit_values); HUD_PAINT_FIELD(digit_x); HUD_PAINT_FIELD(digit_y);
    HUD_PAINT_FIELD(digit_width); HUD_PAINT_FIELD(digit_height); HUD_PAINT_FIELD(digit_s); HUD_PAINT_FIELD(digit_t);
    HUD_PAINT_FIELD(digit_r); HUD_PAINT_FIELD(digit_g); HUD_PAINT_FIELD(digit_b); HUD_PAINT_FIELD(digit_a);
#undef HUD_PAINT_FIELD
    hud["paint"] = std::move(hudPaint);
#define MESSAGE_FIELD(name) message[#name] = m.name
    MESSAGE_FIELD(textId); MESSAGE_FIELD(choiceTextId); MESSAGE_FIELD(msgLength); MESSAGE_FIELD(msgMode);
    MESSAGE_FIELD(derivedState); MESSAGE_FIELD(textBoxProperties); MESSAGE_FIELD(textBoxType); MESSAGE_FIELD(textBoxPos);
    MESSAGE_FIELD(msgBufPos); MESSAGE_FIELD(textDrawPos); MESSAGE_FIELD(decodedTextLen); MESSAGE_FIELD(textUnskippable);
    MESSAGE_FIELD(textDelay); MESSAGE_FIELD(textDelayTimer); MESSAGE_FIELD(stateTimer); MESSAGE_FIELD(textboxEndType);
    MESSAGE_FIELD(choiceIndex); MESSAGE_FIELD(choiceNum); MESSAGE_FIELD(textPosX); MESSAGE_FIELD(textPosY);
    MESSAGE_FIELD(textColorR); MESSAGE_FIELD(textColorG); MESSAGE_FIELD(textColorB); MESSAGE_FIELD(textColorAlpha);
    MESSAGE_FIELD(textboxColorRed); MESSAGE_FIELD(textboxColorGreen); MESSAGE_FIELD(textboxColorBlue);
    MESSAGE_FIELD(textboxColorAlphaCurrent); MESSAGE_FIELD(textboxColorAlphaTarget);
    MESSAGE_FIELD(ocarinaMode); MESSAGE_FIELD(ocarinaAction); MESSAGE_FIELD(hasTalkActor);
    MESSAGE_FIELD(startFrameCount); MESSAGE_FIELD(textboxSkipped); MESSAGE_FIELD(nextTextId); MESSAGE_FIELD(textBoxNum);
    MESSAGE_FIELD(textFade); MESSAGE_FIELD(textIsCredits); MESSAGE_FIELD(messageHasSetSfx); MESSAGE_FIELD(lastPlayedSong);
    MESSAGE_FIELD(lastLanguage); MESSAGE_FIELD(displayAsEnglish); MESSAGE_FIELD(language);
    MESSAGE_FIELD(textboxX); MESSAGE_FIELD(textboxY); MESSAGE_FIELD(textboxWidth); MESSAGE_FIELD(textboxHeight);
    MESSAGE_FIELD(textboxTexWidth); MESSAGE_FIELD(textboxTexHeight); MESSAGE_FIELD(textboxXTarget); MESSAGE_FIELD(textboxYTarget);
    MESSAGE_FIELD(textboxWidthTarget); MESSAGE_FIELD(textboxHeightTarget);
    MESSAGE_FIELD(textboxTexWidthTarget); MESSAGE_FIELD(textboxTexHeightTarget);
    MESSAGE_FIELD(textboxEndX); MESSAGE_FIELD(textboxEndY); MESSAGE_FIELD(textInitX); MESSAGE_FIELD(textInitY);
    MESSAGE_FIELD(textLineSpacing); MESSAGE_FIELD(textCharScale); MESSAGE_FIELD(yreg15); MESSAGE_FIELD(yreg31);
    MESSAGE_FIELD(actionState); MESSAGE_FIELD(actionCurrent); MESSAGE_FIELD(actionTarget);
    MESSAGE_FIELD(actionOverride); MESSAGE_FIELD(actionOverrideId);
    message["actionRotation"] = Float(m.actionRotation);
    MESSAGE_FIELD(hudVisibilityMode); MESSAGE_FIELD(prevHudVisibilityMode);
    MESSAGE_FIELD(rawBufferValid); MESSAGE_FIELD(decodedBufferValid);
    message["rawBufferFingerprint"] = Hex(m.rawBufferFingerprint, 16);
    message["decodedBufferFingerprint"] = Hex(m.decodedBufferFingerprint, 16);
#undef MESSAGE_FIELD
    json paint;
#define PAINT_FIELD(name) paint[#name] = m.paint.name
    PAINT_FIELD(observed); PAINT_FIELD(entryMode); PAINT_FIELD(entryTextDrawPos); PAINT_FIELD(entryEndType);
    PAINT_FIELD(entryIconBranch); PAINT_FIELD(asciiPathComplete); PAINT_FIELD(displayListLinked);
    PAINT_FIELD(glyphCount); PAINT_FIELD(iconCount); PAINT_FIELD(iconType); PAINT_FIELD(iconX); PAINT_FIELD(iconY);
    PAINT_FIELD(drawFrame);
    paint["glyphFingerprint"] = Hex(m.paint.glyphFingerprint, 16);
    paint["iconFingerprint"] = Hex(m.paint.iconFingerprint, 16);
#undef PAINT_FIELD
    message["paint"] = std::move(paint);
    return {{"schema", 1}, {"hud", std::move(hud)}, {"message", std::move(message)},
            {"settings", {{"text_speed", CVarGetInteger(CVAR_ENHANCEMENT("TextSpeed"), 1)},
                          {"slow_text_speed", CVarGetInteger(CVAR_ENHANCEMENT("SlowTextSpeed"),
                                                           CVarGetInteger(CVAR_ENHANCEMENT("TextSpeed"), 1))},
                          {"skip_text", CVarGetInteger(CVAR_ENHANCEMENT("SkipText"), 0)},
                          {"text_spacing", CVarGetInteger(CVAR_ENHANCEMENT("TextSpacing"), 6)}}}};
}
json State(PlayState* play) {
    json rng = json::object();
    for (const auto& [name, stream] : streams)
        rng[name] = {{"calls", stream.calls}, {"draw_calls", stream.drawCalls},
                     {"state", stream.state}, {"order", Hex(stream.order, 16)}};
    json state = {{"schema", 1}, {"tick", tick}, {"time_q", tick * 6},
                  {"rng", rng}, {"audio", {{"blocks", audioBlocks}, {"samples", audioSamples},
                   {"clock_calls", audioClockCalls}, {"random", gAudioContext.audioRandom},
                   {"task_count", gAudioContext.totalTaskCnt}}}};
    state["audio"]["reset_status"] = static_cast<uint8_t>(gAudioContext.resetStatus);
    state["audio"]["reset_timer"] = static_cast<uint32_t>(gAudioContext.resetTimer);
    state["audio"]["command_write_position"] = gAudioContext.cmdWrPos;
    state["audio"]["command_read_position"] = gAudioContext.cmdRdPos;
    state["audio"]["memory_notes"] = json::array();
    for (const auto& note : sOcarinaSongNotes[OCARINA_SONG_MEMORY_GAME]) {
        state["audio"]["memory_notes"].push_back({{"pitch", note.pitch}, {"length", note.length},
            {"volume", note.volume}, {"vibrato", note.vibrato}, {"bend", note.bend}, {"b_flat_4", note.bFlat4Flag}});
    }
    state["audio"]["sequence_players"] = json::array();
    for (const auto& sequencePlayer : gAudioContext.seqPlayers) {
        state["audio"]["sequence_players"].push_back({
            {"enabled", static_cast<bool>(sequencePlayer.enabled)},
            {"finished", static_cast<bool>(sequencePlayer.finished)},
            {"muted", static_cast<bool>(sequencePlayer.muted)}, {"state", sequencePlayer.state},
            {"sequence", sequencePlayer.seqId}, {"tempo", sequencePlayer.tempo},
            {"tempo_accumulator", sequencePlayer.tempoAcc}, {"delay", sequencePlayer.delay},
            {"fade_timer", sequencePlayer.fadeTimer}, {"script_counter", sequencePlayer.scriptCounter},
            {"skip_ticks", sequencePlayer.skipTicks}, {"fade_volume", Float(sequencePlayer.fadeVolume)},
            {"volume", Float(sequencePlayer.volume)}, {"script_io", sequencePlayer.soundScriptIO}});
    }
    if (!play) return state;
    // Opt-in extension keeps the complete Pass 2 snapshot/trace contract unchanged.
    if (fixture.value("observe_draw_state", false)) state["draw_state"] = DrawState(play);
    state["global"] = {{"scene", play->sceneNum}, {"room", play->roomCtx.curRoom.num},
        {"entrance", gSaveContext.entranceIndex}, {"scene_epoch", sceneEpoch}, {"gameplay_frames", play->gameplayFrames},
        {"state_frames", play->state.frames}, {"day_time", gSaveContext.dayTime},
        {"skybox_time", gSaveContext.skyboxTime}, {"pause_state", play->pauseCtx.state},
        {"cutscene_state", play->csCtx.state}, {"cutscene_frame", play->csCtx.frames},
        {"transition_mode", play->transitionMode}, {"transition_trigger", play->transitionTrigger},
        {"update_rate", R_UPDATE_RATE}, {"health", gSaveContext.health}, {"magic", gSaveContext.magic},
        {"rupees", gSaveContext.rupees}, {"timer_state", gSaveContext.timerState},
        {"timer_seconds", gSaveContext.timerSeconds}, {"subtimer_state", gSaveContext.subTimerState},
        {"subtimer_seconds", gSaveContext.subTimerSeconds}, {"message_mode", play->msgCtx.msgMode},
        {"message_timer", play->msgCtx.stateTimer}, {"text_id", play->msgCtx.textId},
        {"text_draw_pos", play->msgCtx.textDrawPos}, {"ocarina_mode", play->msgCtx.ocarinaMode},
        {"switch_flags", play->actorCtx.flags.swch}, {"temp_switch_flags", play->actorCtx.flags.tempSwch},
        {"chest_flags", play->actorCtx.flags.chest}, {"clear_flags", play->actorCtx.flags.clear}};
    state["global"]["event_flags"] = gSaveContext.eventChkInf;
    state["global"]["event_info"] = gSaveContext.eventInf;
    state["global"]["inventory_items"] = gSaveContext.inventory.items;
    state["global"]["ammo"] = gSaveContext.inventory.ammo;
    auto& in = play->state.input[0];
    state["input"] = {{"held", in.cur.button}, {"pressed", in.press.button}, {"released", in.rel.button},
        {"stick_x", in.cur.stick_x}, {"stick_y", in.cur.stick_y},
        {"right_stick_x", in.cur.right_stick_x}, {"right_stick_y", in.cur.right_stick_y},
        {"previous_buttons", in.prev.button}, {"error", in.cur.err_no}};
    state["controllers"] = json::array();
    for (auto& port : play->state.input) {
        state["controllers"].push_back({{"held", port.cur.button}, {"pressed", port.press.button},
            {"released", port.rel.button}, {"stick_x", port.cur.stick_x}, {"stick_y", port.cur.stick_y},
            {"right_stick_x", port.cur.right_stick_x}, {"right_stick_y", port.cur.right_stick_y},
            {"error", port.cur.err_no}});
    }
    state["player"] = GET_PLAYER(play) ? PlayerState(GET_PLAYER(play)) : json(nullptr);
    if (fixture.value("observe_player_state", false)) state["player_detail"] = PlayerDetail(play);
    state["camera"] = CameraState(play->cameraPtrs[play->activeCamera]);
    state["collision"] = {{"at_count", play->colChkCtx.colATCount},
        {"ac_count", play->colChkCtx.colACCount}, {"oc_count", play->colChkCtx.colOCCount}};
    state["actors"] = json::array();
    for (int category = 0; category < ACTORCAT_MAX; ++category) {
        int order = 0;
        for (Actor* actor = play->actorCtx.actorLists[category].head; actor; actor = actor->next) {
            auto a = ActorState(actor);
            a["list_order"] = order++;
            // Base fields are explicit coverage; per-family action/timer serializers come with fixtures.
            a["coverage"] = "base_actor";
            state["actors"].push_back(std::move(a));
        }
    }
    return state;
}

// These bytes never enter a portable hash or a semantic golden. They detect any
// same-process write, including scratch fields and pointer aliases omitted from
// portable snapshots. No live state/context is swapped or restored.
json playerPoseAdmission = json::object();
std::vector<unsigned char> PresentationLiveBytes(PlayState* play, bool playerPose) {
    std::vector<unsigned char> bytes;
    auto append = [&](const void* data, size_t size) {
        const auto* first = static_cast<const unsigned char*>(data);
        bytes.insert(bytes.end(), first, first + size);
    };
    append(play, sizeof(*play)); // includes View, Font, all inputs, interface and message scratch
    append(&gSaveContext, sizeof(gSaveContext));
    append(gGameInfo, sizeof(*gGameInfo));
    append(gSegments, sizeof(gSegments));
    append(&gPadMgr, sizeof(gPadMgr));
    if (play->interfaceCtx.doActionSegment) append(play->interfaceCtx.doActionSegment, 3 * sizeof(char*));
    NativeSimHudObservation hud{};
    Interface_GetNativeSimHudObservation(play, &hud);
    append(&hud, sizeof(hud));
    NativeSimMessageObservation message{};
    Message_GetNativeSimObservation(play, &message);
    append(&message, sizeof(message));
    unsigned char statics[256]{};
    const auto size = Message_CopyPresentationStatics(statics);
    append(statics, size);
    if (playerPose) {
        const auto temporal = PlayerTemporal_Inspect().dump();
        append(temporal.data(), temporal.size());
        append(GET_PLAYER(play), sizeof(Player));
        for (int category = 0; category < ACTORCAT_MAX; ++category) {
            for (Actor* actor = play->actorCtx.actorLists[category].head; actor; actor = actor->next) {
                append(actor, actor->id == ACTOR_EN_KANBAN ? sizeof(EnKanban) : sizeof(Actor));
            }
        }
        append(&sEffectContext, sizeof(sEffectContext));
        append(&sEffectSsInfo, sizeof(sEffectSsInfo));
        if (sEffectSsInfo.table) append(sEffectSsInfo.table, sEffectSsInfo.tableSize * sizeof(EffectSs));
        append(statics, Player_CopyPoseStatics(statics));
        for (const auto& entry : *GameInteractor::Instance->GetHookData<GameInteractor::OnVanillaBehavior>()) {
            append(&entry.first, sizeof(entry.first));
            append(&entry.second.calls, sizeof(entry.second.calls));
        }
    }
    return bytes;
}
void WritePurity(const char* status, const std::string& failure = "") {
    json result = {{"schema", 1}, {"status", status}, {"fixture", fixture},
        {"extra_calls", 2}, {"packet_bytes_checked", true},
        {"coverage", purityCoverage}, {"admission_negatives", admissionCoverage},
        {"player_admission", playerPoseAdmission},
        {"first_failure", failure}, {"tick", tick}, {"phase", phase},
        {"negative_control", purityNegativeControl},
        {"comparison", "same-process live bytes plus complete semantic state and event sequence; ordered Gfx words and paint"}};
    std::ofstream file(output / "purity.json");
    file << result.dump(2) << '\n';
    if (!file) Fail("purity receipt write failed");
}
void CheckAdmissionNegatives(const std::string& name, PlayState* play) {
    if (admissionCoverage.contains(name)) return;
    auto copy = std::make_unique<PlayState>();
    if (name == "player") {
        Player player;
        Actor poseProbe{};
        ColliderCylinder contactProbe{};
        int tests = 0;
        auto check = [&](const char* label, auto change) {
            std::memcpy(copy.get(), play, sizeof(*play));
            std::memcpy(&player, GET_PLAYER(play), sizeof(player));
            copy->actorCtx.actorLists[ACTORCAT_PLAYER].head = &player.actor;
            player.skelAnime.jointTable = reinterpret_cast<Vec3s*>(ALIGN16(reinterpret_cast<uintptr_t>(player.jointTable)));
            std::memcpy(player.skelAnime.jointTable, GET_PLAYER(play)->skelAnime.jointTable,
                        player.skelAnime.limbCount * sizeof(Vec3s) + sizeof(s16));
            Collider* oldColliders[] = { &GET_PLAYER(play)->cylinder.base, &GET_PLAYER(play)->meleeWeaponQuads[0].base,
                                        &GET_PLAYER(play)->meleeWeaponQuads[1].base, &GET_PLAYER(play)->shieldQuad.base };
            Collider* newColliders[] = { &player.cylinder.base, &player.meleeWeaponQuads[0].base,
                                        &player.meleeWeaponQuads[1].base, &player.shieldQuad.base };
            for (int n = 0; n < 4; ++n) {
                newColliders[n]->actor = &player.actor;
                for (int i = 0; i < copy->colChkCtx.colATCount; ++i)
                    if (copy->colChkCtx.colAT[i] == oldColliders[n]) copy->colChkCtx.colAT[i] = newColliders[n];
                for (int i = 0; i < copy->colChkCtx.colACCount; ++i)
                    if (copy->colChkCtx.colAC[i] == oldColliders[n]) copy->colChkCtx.colAC[i] = newColliders[n];
            }
            if (!Player_IsPoseProfileAdmitted(copy.get(), &player))
                Fail("Player negative-admission baseline copy is not admitted");
            change(*copy, player);
            if (Player_IsPoseProfileAdmitted(copy.get(), &player)) {
                WritePurity("fail", std::string("player admission: ") + label);
                Fail("unsupported Player pose admitted");
            }
            ++tests;
        };
        check("pause", [](auto& p, auto&) { p.pauseCtx.state = 1; });
        check("transition", [](auto& p, auto&) { p.transitionTrigger = TRANS_TRIGGER_START; });
        check("reflection", [](auto&, auto& p) { p.stateFlags2 |= PLAYER_STATE2_REFLECTION; });
        check("first person", [](auto&, auto& p) { p.unk_6AD = 2; });
        check("crawl", [](auto&, auto& p) { p.stateFlags2 |= PLAYER_STATE2_CRAWLING; });
        check("carry", [](auto&, auto& p) { p.heldActor = &p.actor; });
        check("get item", [](auto&, auto& p) { p.stateFlags1 |= PLAYER_STATE1_GETTING_ITEM; });
        check("weapon", [](auto&, auto& p) { p.heldItemAction = PLAYER_IA_HAMMER; });
        check("shield", [](auto&, auto& p) { p.currentShield = PLAYER_SHIELD_HYLIAN; });
        check("dynamic floor", [](auto&, auto& p) { p.actor.floorBgId = 0; });
        check("airborne", [](auto&, auto& p) { p.actor.bgCheckFlags &= ~BGCHECKFLAG_GROUND; });
        check("frozen", [](auto&, auto& p) { p.stateFlags2 |= PLAYER_STATE2_FROZEN; });
        check("draw disabled", [](auto&, auto& p) { p.stateFlags2 |= PLAYER_STATE2_DISABLE_DRAW; });
        check("owned child", [](auto&, auto& p) { p.actor.child = &p.actor; });
        check("hostile scene", [](auto& p, auto& player) { p.actorCtx.actorLists[ACTORCAT_ENEMY].head = &player.actor; });
        check("projectile", [&](auto& p, auto&) {
            poseProbe.id = ACTOR_EN_ARROW;
            p.actorCtx.actorLists[ACTORCAT_ITEMACTION].head = &poseProbe;
        });
        auto setContactProbe = [&](auto& p, auto& player, bool attack) {
            contactProbe.base.actor = &poseProbe;
            contactProbe.base.shape = COLSHAPE_CYLINDER;
            contactProbe.base.atFlags = AT_ON | AT_TYPE_ENEMY;
            contactProbe.base.acFlags = AC_ON | AC_TYPE_PLAYER;
            contactProbe.dim.pos = { (s16)player.actor.world.pos.x, (s16)player.actor.world.pos.y,
                                     (s16)player.actor.world.pos.z };
            contactProbe.dim.radius = contactProbe.dim.height = 1;
            if (attack) { p.colChkCtx.colATCount = 1; p.colChkCtx.colAT[0] = &contactProbe.base; }
            else { p.colChkCtx.colACCount = 1; p.colChkCtx.colAC[0] = &contactProbe.base; }
        };
        check("incoming foreign attack", [&](auto& p, auto& player) { setContactProbe(p, player, true); });
        check("unadmitted contact target", [&](auto& p, auto& player) { setContactProbe(p, player, false); });
        check("unknown contact geometry", [&](auto& p, auto& player) {
            setContactProbe(p, player, true);
            contactProbe.base.shape = COLSHAPE_INVALID; // predicate only; never dispatched to collision
        });
        // Test registry entry is never executed; this proves unknown limb hooks
        // reject before callbacks, without loading an external modification.
        using Hooks = GameInteractor::RegisteredGameHooks<GameInteractor::OnVanillaBehavior>;
        auto& limbHooks = Hooks::functionsForID[VB_PLAYER_OVERRIDE_LIMB_DRAW];
        const uint32_t probeId = UINT32_MAX;
        if (limbHooks.count(probeId)) Fail("admission probe ID already registered");
        limbHooks.emplace(probeId, [](GIVanillaBehavior, bool*, va_list) {});
        const bool rejected = !Player_IsPoseProfileAdmitted(play, GET_PLAYER(play));
        limbHooks.erase(probeId);
        if (!rejected) Fail("custom limb hook admitted");
        admissionCoverage[name] = tests + 1;
        return;
    }
    int tests = 0;
    auto check = [&](const char* label, auto change) {
        std::memcpy(copy.get(), play, sizeof(*play));
        change(*copy);
        int admitted = name == "countdown" ? Interface_IsCountdownProfileAdmitted(copy.get()) :
                                             Message_IsPlainTextProfileAdmitted(copy.get());
        if (admitted) { WritePurity("fail", name + " admission: " + label); Fail("unsupported presentation admitted"); }
        ++tests;
    };
    check("pause", [](auto& p) { p.pauseCtx.state = 1; });
    check("freeze", [](auto& p) { p.actorCtx.freezeFlashTimer = 2; });
    check("frame advance", [](auto& p) { p.frameAdvCtx.enabled = 1; });
    check("scene", [](auto& p) { p.sceneNum = SCENE_BOMBCHU_BOWLING_ALLEY; });
    check("transition", [](auto& p) { p.transitionTrigger = TRANS_TRIGGER_START; });
    if (name == "message") {
        check("fade fixture", [](auto& p) { p.msgCtx.textId = 0x305F; });
        check("talker", [](auto& p) { p.msgCtx.talkActor = GET_PLAYER(&p) ? &GET_PLAYER(&p)->actor : (Actor*)&p; });
        check("choice", [](auto& p) { p.msgCtx.choiceNum = 2; });
        check("type", [](auto& p) { p.msgCtx.textBoxType = TEXTBOX_TYPE_OCARINA; });
        check("quicktext control", [](auto& p) { p.msgCtx.font.msgBuf[0] = 0x08; });
        check("length", [](auto& p) { p.msgCtx.msgLength = 65; });
        check("end type", [](auto& p) { p.msgCtx.textboxEndType = TEXTBOX_ENDTYPE_FADING; });
        check("mode", [](auto& p) { p.msgCtx.msgMode = MSGMODE_TEXT_CONTINUING; });
    } else {
        check("message gate", [](auto& p) { p.msgCtx.msgMode = MSGMODE_TEXT_DISPLAYING; });
        check("shooting gallery", [](auto& p) { p.shootingGalleryStatus = 1; });
    }
    admissionCoverage[name] = tests;
}
void WriteSnapshot() {
    if (performanceOnly) return; // Separate performance receipt; never a semantic pass.
    if (AuditCanonicalContacts()) phaseContactBoundaries.push_back(
        {{"tick",tick},{"events",phaseContactEvents},{"order",std::to_string(phaseContactOrder)}});
    auto state = State(gPlayState);
    boundaryRing.Push(state);
    try {
        onlineAssertions->Add(state);
        const auto hash=NativeValidation::Hash(state);
        checkpoints.push_back({{"tick",tick},{"time_q",tick*6},{"sha256",hash}});
        if (!expectedCheckpoints.is_null() && (tick>=expectedCheckpoints.size() ||
            expectedCheckpoints.at(tick).at("sha256")!=hash))
            Fail("common-boundary semantic hash mismatch at tick " + std::to_string(tick));
    } catch (const std::exception& error) { Fail(error.what()); }
    if (detailedSnapshots) {
        snapshots << state.dump() << '\n';
        if (!snapshots) Fail("snapshot write failed");
    }
    if (observeTemporal) {
        auto observation = PlayerTemporal_Inspect();
        if (!observation.at("okay").get<bool>()) Fail("temporal lifecycle/clock contract failed");
        observation["tick"] = tick;
        observation["fixture_time_q"] = tick * PlayerTemporal::WorldStepQuanta;
        auto player = PlayerState(GET_PLAYER(gPlayState));
        observation["player"] = {{"action",player["action"]},{"animation",player["animation"]},
            {"sword_history",player["weapon_geometry"]},{"bg_flags",player["bg_flags"]},
            {"floor_bg_id",player["floor_bg_id"]},{"wall_bg_id",player["wall_bg_id"]}};
        observation["camera"] = CameraState(GET_ACTIVE_CAM(gPlayState));
        temporalSnapshots << observation.dump() << '\n';
        if (!temporalSnapshots) Fail("temporal diagnostic write failed");
    }
}
void PlaceAtProgressionShutter(PlayState* play) {
    auto& check = dungeonProgression;
    auto* player = GET_PLAYER(play);
    float nearest = std::numeric_limits<float>::max();
    s16 facing = 0;
    Vec3f placement{};
    const auto kind = fixture.value("test_dungeon_progression", std::string());
    const bool boss = kind == "boss-shutter";
    const bool smallKey = kind == "small-key-shutter";
    const bool roomClear = kind == "room-clear-shutter";
    const bool switchBar = kind == "switch-barred-shutter";
    using Bars = DungeonProgressionCheck::Bars;
    if (roomClear) check.bars = Bars::RoomClear;
    if (switchBar) check.bars = Bars::Switch;
    check.sourceRoom = play->roomCtx.curRoom.num;
    for (auto* actor = play->actorCtx.actorLists[ACTORCAT_DOOR].head; actor; actor = actor->next) {
        if (actor->id != ACTOR_DOOR_SHUTTER || !actor->update || !actor->draw) continue;
        auto* door = reinterpret_cast<DoorShutter*>(actor);
        const bool closedBars = check.bars != Bars::None;
        const bool waiting = roomClear ? door->actionFunc == DoorShutter_WaitClear :
            door->actionFunc == DoorShutter_BarAndWaitSwitchFlag;
        const bool ready = door->actionFunc == DoorShutter_Idle || door->actionFunc == DoorShutter_UnbarredCheckSwitchFlag;
        if ((door->doorType == SHUTTER_BOSS) != boss || (smallKey && door->doorType != SHUTTER_KEY_LOCKED) ||
            door->unlockTimer != (boss || smallKey ? 10 : 0) ||
            door->barsClosedAmount != (closedBars ? 1.0f : 0.0f) || !(closedBars ? waiting : ready)) continue;
        const auto& transition = play->transiActorCtx.list[GET_TRANSITION_ACTOR_INDEX(actor)];
        const bool onPositiveSide = transition.sides[1].room == check.sourceRoom;
        if (!onPositiveSide && transition.sides[0].room != check.sourceRoom) continue;
        const int destination = transition.sides[onPositiveSide ? 0 : 1].room;
        if (destination < 0 || destination == check.sourceRoom) continue;
        if ((smallKey || closedBars) && destination != fixture.value("shutter_destination_room", -1)) continue;
        const float distance = Math_Vec3f_DistXYZ(&player->actor.world.pos, &actor->world.pos);
        if (distance >= nearest) continue;
        const s16 yaw = actor->shape.rot.y;
        const float offset = onPositiveSide ? 36.0f : -36.0f;
        Vec3f floorProbe = actor->world.pos;
        floorProbe.x += offset * Math_SinS(yaw);
        floorProbe.z += offset * Math_CosS(yaw);
        floorProbe.y += 20.0f;
        CollisionPoly* floorPoly = nullptr;
        s32 bgId = BGCHECK_SCENE;
        const float floor = BgCheck_EntityRaycastFloor5(play, &play->colCtx, &floorPoly, &bgId, &player->actor, &floorProbe);
        if (!floorPoly || std::abs(floor - actor->world.pos.y) >= 10.0f) continue;
        const auto* support = smallKey && bgId != BGCHECK_SCENE ? DynaPoly_GetActor(&play->colCtx, bgId) : nullptr;
        if (bgId != BGCHECK_SCENE && (!support || support->actor.id != ACTOR_BG_MORI_HINERI)) continue;
        nearest = distance;
        check.actor = actor;
        check.approachFloorActor = support ? support->actor.id : -1;
        if (boss || smallKey) check.unlockSwitch = actor->params & 0x3F;
        if (switchBar) check.barSwitch = actor->params & 0x3F;
        check.destinationRoom = destination;
        placement = {floorProbe.x, floor, floorProbe.z};
        facing = onPositiveSide ? yaw - 0x8000 : yaw;
    }
    if (!check.actor) Fail("no authored shutter of the requested type connects the starting room to another room");
    if (boss) gSaveContext.inventory.dungeonItems[gSaveContext.mapIndex] &= ~gBitFlags[DUNGEON_KEY_BOSS];
    if (smallKey) gSaveContext.inventory.dungeonKeys[gSaveContext.mapIndex] = 0;
    player->actor.world.pos = player->actor.prevPos = player->actor.home.pos = placement;
    player->yaw = player->actor.shape.rot.y = player->actor.world.rot.y = facing;
    Camera_InitPlayerSettings(GET_ACTIVE_CAM(play), player);
}

void SpawnProgressionChest(PlayState* play, bool large) {
    auto& check = dungeonProgression;
    auto* player = GET_PLAYER(play);
    if (Flags_GetTreasure(play, ProgressionChestFlag)) Fail("fixture chest already collected");
    const auto& pos = player->actor.world.pos;
    const auto yaw = player->actor.shape.rot.y;
    const int chestType = large ? ENBOX_TYPE_BIG_DEFAULT : ENBOX_TYPE_SMALL;
    const int reward = large ? GI_BOMB_BAG_20 : GI_RUPEE_RED;
    check.actor = Actor_Spawn(&play->actorCtx, play, ACTOR_EN_BOX, pos.x + 38.0f * Math_SinS(yaw), pos.y,
        pos.z + 38.0f * Math_CosS(yaw), 0, yaw, 0, ENBOX_PARAMS(chestType, reward, ProgressionChestFlag));
    if (!check.actor) Fail("fixture chest did not spawn");
}

void SetupDungeonProgression(PlayState* play) {
    auto& check = dungeonProgression;
    check.kind = fixture.value("test_dungeon_progression", std::string());
    if (check.kind.empty()) return;
    auto* player = GET_PLAYER(play);
    if (check.bars != DungeonProgressionCheck::Bars::None) return;
    if (check.kind == "floor-web") {
        for (auto* actor = play->actorCtx.actorLists[ACTORCAT_BG].head; actor; actor = actor->next) {
            if (actor->id != ACTOR_BG_YDAN_SP || actor->params != 0 || !actor->update) continue;
            auto* web = reinterpret_cast<BgYdanSp*>(actor);
            check.webSwitch = web->isDestroyedSwitchFlag;
            check.webY = actor->home.pos.y;
            auto& body = player->actor;
            body.world.pos = actor->home.pos;
            body.world.pos.y += 780.0f;
            body.prevPos = body.home.pos = body.world.pos;
            body.velocity = {};
            body.bgCheckFlags = 0;
            body.floorBgId = BGCHECK_SCENE;
            body.floorPoly = nullptr;
            player->fallStartHeight = static_cast<s16>(body.world.pos.y);
            return;
        }
        Fail("fixture did not find the authored Deku Tree floor web");
    }
    if (check.kind == "baba-damage") {
        if (!check.actor) Fail("fixture Deku Baba missing");
        check.initialHealth = check.minimumHealth = gSaveContext.health;
        return;
    }
    if (check.kind == "chest-wall") return;
    if (check.kind == "boss-shutter" || check.kind == "small-key-shutter") {
        const bool boss = check.kind == "boss-shutter";
        const auto map = gSaveContext.mapIndex;
        if (!check.keyRequired) {
            Vec3f relative{};
            Actor_WorldToActorCoords(check.actor, &relative, &player->actor.world.pos);
            Fail("locked shutter did not refuse Link without the required key: " +
                 json{{"relative", Vec(relative)}, {"navi_text", player->naviTextId},
                      {"door_type", player->doorType}, {"door_timer", player->doorTimer},
                      {"unlock_timer", reinterpret_cast<DoorShutter*>(check.actor)->unlockTimer},
                      {"boss_key", CHECK_DUNGEON_ITEM(DUNGEON_KEY_BOSS, map)},
                      {"small_keys", gSaveContext.inventory.dungeonKeys[map]}}.dump());
        }
        check.keyMap = map;
        // Stage an acquired key and leave the switch and door action untouched.
        if (boss) gSaveContext.inventory.dungeonItems[map] |= gBitFlags[DUNGEON_KEY_BOSS];
        else gSaveContext.inventory.dungeonKeys[map] = 1;
        check.startingSmallKeys = gSaveContext.inventory.dungeonKeys[map];
        return;
    }
    if (check.kind == "shutter") {
        Vec3f relative{};
        Actor_WorldToActorCoords(check.actor, &relative, &player->actor.world.pos);
        if (player->doorActor != check.actor || player->doorType != PLAYER_DOORTYPE_SLIDING ||
            player->doorTimer != 0 || Player_InCsMode(play)) {
            Fail("fixture did not settle at authored shutter: " + json{{"relative", {relative.x, relative.y, relative.z}},
                {"door_type", player->doorType}, {"door_timer", player->doorTimer}, {"in_cs", Player_InCsMode(play)},
                {"transition", GET_TRANSITION_ACTOR_INDEX(check.actor)}, {"room", play->roomCtx.curRoom.num}}.dump());
        }
    } else {
        const bool large = check.kind == "large-chest";
        if (!check.actor || player->interactRangeActor != check.actor ||
            player->getItemId != (large ? -GI_BOMB_BAG_20 : -GI_RUPEE_RED))
            Fail("fixture did not settle at the uncollected chest offer");
        if (large) {
            // The debug save normally owns the item. First acquisition selects
            // the authored long opening through Player's normal item check.
            Inventory_ChangeUpgrade(UPG_BOMB_BAG, 0);
            INV_CONTENT(ITEM_BOMB) = ITEM_NONE;
            AMMO(ITEM_BOMB) = 0;
        } else {
            gSaveContext.rupees = 0;
            gSaveContext.rupeeAccumulator = 0;
        }
    }
}

void ObserveDungeonProgressionPlayer(const char* site, PlayState* play) {
    auto& check = dungeonProgression;
    if (!measuring || check.kind.empty() || check.acceptedQ != UINT64_MAX) return;
    const bool world = !std::strcmp(site, "actor.update.end");
    if (!world && std::strcmp(site, "player_step.end")) return;
    auto* player = GET_PLAYER(play);
    if (check.kind == "baba-damage") {
        check.minimumHealth = std::min(check.minimumHealth, static_cast<int>(gSaveContext.health));
        return;
    }
    if (check.kind == "chest-wall") {
        const auto& actor = player->actor;
        const auto bgId = reinterpret_cast<EnBox*>(check.actor)->dyna.bgId;
        if ((actor.bgCheckFlags & BGCHECKFLAG_WALL) && actor.wallBgId == bgId) ++check.chestWallSteps;
        if ((actor.bgCheckFlags & BGCHECKFLAG_GROUND) && actor.floorBgId == bgId) ++check.chestFloorSteps;
        return;
    }
    if (check.IsShutter()) {
        if (!world && check.bars != DungeonProgressionCheck::Bars::None && !check.triggerTick && !check.deniedTick) {
            const auto time = PlayerTemporal_Observe();
            if (time.high && time.consumingStep == time.step + 1 && (time.pressed & BTN_A)) {
                check.deniedTick = tick + 1;
                check.deniedQ = tick * 6 + time.start % 6;
            }
        }
        if (std::strcmp(NativeSimTest_PlayerActionName(player), "Player_Action_80845CA4") ||
            player->doorActor != check.actor) return;
        if (check.bars != DungeonProgressionCheck::Bars::None && !check.offerTick) {
            Fail("Player started opening the shutter before it offered the unbarred door");
        }
    } else {
        if (!(player->stateFlags1 & PLAYER_STATE1_GETTING_ITEM) || player->interactRangeActor != check.actor) return;
        check.chestStart = reinterpret_cast<EnBox*>(check.actor)->unk_1F4;
    }
    check.acceptedQ = tick * 6 + (world ? 0 : PlayerTemporal_Observe().start % 6);
}

void ObserveDungeonProgressionBoundary(PlayState* play) {
    auto& check = dungeonProgression;
    if (check.kind == "baba-damage") {
        auto* baba = reinterpret_cast<EnDekubaba*>(check.actor);
        auto& context = play->colChkCtx;
        for (int i = 0; i < context.colATCount; ++i) {
            if (context.colAT[i] != &baba->collider.base) continue;
            ++check.attackWorldTicks;
            const auto& head = baba->collider.elements[0].dim.worldSphere.center;
            const auto& player = GET_PLAYER(play)->actor.world.pos;
            check.closestAttackXZ = std::min(check.closestAttackXZ, std::hypot(player.x - head.x, player.z - head.z));
            break;
        }
    }
    if (check.kind == "large-chest" && GET_PLAYER(play)->unk_862) check.itemShown = true;
    if (!check.IsShutter()) return;
    if (check.kind == "small-key-shutter" && fixture.contains("exit_move_q")) {
        const auto edge = fixture.at("exit_move_q").get<uint64_t>();
        auto* camera = GET_ACTIVE_CAM(play);
        const auto& pos = GET_PLAYER(play)->actor.world.pos;
        if (tick + 1 == edge / 6) {
            check.exitReady = play->roomCtx.curRoom.num == check.destinationRoom && play->roomCtx.status == 0 &&
                play->roomCtx.prevRoom.num == -1 && !Player_InCsMode(play) && play->activeCamera == CAM_ID_MAIN;
            check.exitStart = pos;
            check.exitEye = camera->eye;
        } else if (check.exitReady && tick * 6 >= edge && play->activeCamera == CAM_ID_MAIN) {
            check.exitDistance = std::max(check.exitDistance, std::hypot(pos.x - check.exitStart.x, pos.z - check.exitStart.z));
            if (PlayerCamera_ProfileRejection(play))
                check.exitCameraTravel = std::max(check.exitCameraTravel, Math_Vec3f_DistXYZ(&check.exitEye, &camera->eye));
        }
    }
    if (check.kind == "boss-shutter") {
        if (check.bossArrivalTick || play->sceneNum != SCENE_FIRE_TEMPLE) return;
        check.bossRoomReached |= play->roomCtx.curRoom.num == check.destinationRoom;
    }
    if (check.unlockSwitch >= 0) check.shutterUnlocked |= Flags_GetSwitch(play, check.unlockSwitch) != 0;
    for (auto* actor = play->actorCtx.actorLists[ACTORCAT_DOOR].head; actor; actor = actor->next) {
        if (actor != check.actor || actor->id != ACTOR_DOOR_SHUTTER || !actor->update) continue;
        check.shutterRise = std::max(check.shutterRise, actor->world.pos.y - actor->home.pos.y);
    }
}

void ObserveBarredShutter(PlayState* play, Actor* actor) {
    auto& check = dungeonProgression;
    using Bars = DungeonProgressionCheck::Bars;
    if (check.bars == Bars::None || actor != check.actor || check.acceptedQ != UINT64_MAX) return;
    const auto* door = reinterpret_cast<const DoorShutter*>(actor);
    const auto* player = GET_PLAYER(play);
    const bool offer = player->doorType == PLAYER_DOORTYPE_SLIDING && player->doorActor == actor;
    const bool released = check.bars == Bars::RoomClear ? Flags_GetClear(play, check.sourceRoom) :
                                                         Flags_GetSwitch(play, check.barSwitch);
    if (!check.triggerTick) {
        if (offer || released || door->barsClosedAmount != 1.0f) Fail("the shutter gave way before its release condition");
        if ((play->state.input[0].press.button & BTN_A) && !check.deniedTick) {
            check.deniedTick = tick + 1;
            check.deniedQ = tick * 6;
        }
        if (tick + 1 != 12) return;
        if (!check.deniedTick) Fail("the barred shutter replay did not sample the initial press");
        if (check.bars == Bars::RoomClear) {
            auto& enemies = play->actorCtx.actorLists[ACTORCAT_ENEMY];
            auto* wolfos = enemies.head;
            if (enemies.length != 1 || !wolfos || wolfos->id != ACTOR_EN_WF || wolfos->room != check.sourceRoom || !wolfos->update) {
                Fail("room-clear replay requires the room's live White Wolfos");
            }
            // Arrange the final enemy's removal. Actor teardown owns TEMP_CLEAR.
            Actor_Kill(wolfos);
        } else {
            // Present the same switch input that the authored plate publishes.
            Flags_SetSwitch(play, check.barSwitch);
        }
        check.triggerTick = tick + 1;
        return;
    }
    if (check.bars == Bars::RoomClear && Flags_GetTempClear(play, check.sourceRoom)) check.observedTempClear = true;
    const float retract = check.previousBars - door->barsClosedAmount;
    if (retract < 0.0f || retract > 0.201f || (retract > 0.0f && !released)) {
        Fail("shutter retracted outside its normal world step");
    }
    if (retract > 0.001f) ++check.retractUpdates;
    check.previousBars = door->barsClosedAmount;
    if (!check.unbarredTick && door->barsClosedAmount == 0.0f) check.unbarredTick = tick + 1;
    if (offer && !check.offerTick) {
        if (!check.unbarredTick || !released) Fail("shutter offered entry with the bars still closed");
        check.offerTick = tick + 1;
    }
}

void FinishDungeonProgression(PlayState* play) {
    const auto& check = dungeonProgression;
    if (check.kind.empty()) return;
    if (check.kind == "floor-web") {
        const bool passed = check.webSwitch >= 0 && Flags_GetSwitch(play, check.webSwitch) &&
            GET_PLAYER(play)->actor.world.pos.y < check.webY - 20.0f;
        const json report = {{"web_switch", check.webSwitch}, {"player_y", GET_PLAYER(play)->actor.world.pos.y},
                             {"passed", passed}};
        { std::ofstream file(output / "floor-web.json"); file << report.dump(2) << '\n'; }
        if (!passed) Fail("Deku Tree floor web did not break and release Player: " + report.dump());
        return;
    }
    if (check.kind == "baba-damage") {
        const bool passed = check.attackWorldTicks > 0 && check.minimumHealth < check.initialHealth;
        const json report = {{"starting_health", check.initialHealth}, {"minimum_health", check.minimumHealth},
                             {"attack_world_ticks", check.attackWorldTicks}, {"closest_attack_xz", check.closestAttackXZ},
                             {"passed", passed}};
        { std::ofstream file(output / "baba-damage.json"); file << report.dump(2) << '\n'; }
        if (!passed) Fail("Deku Baba did not damage Player: " + report.dump());
        return;
    }
    if (check.kind == "chest-wall") {
        const bool passed = check.chestWallSteps != 0 && check.chestFloorSteps == 0;
        const json report = {{"chest_wall_steps", check.chestWallSteps}, {"chest_floor_steps", check.chestFloorSteps},
                             {"passed", passed}};
        { std::ofstream file(output / "chest-wall.json"); file << report.dump(2) << '\n'; }
        if (!passed) Fail("small chest walking collision: " + report.dump());
        return;
    }
    const unsigned hz = fixture.value("player_hz", 20);
    const bool ready = !Player_InCsMode(play) && !(GET_PLAYER(play)->stateFlags1 & PLAYER_STATE1_GETTING_ITEM);
    const uint64_t openPressQ = fixture.value("shutter_press_q", 19u);
    bool passed = check.acceptedQ == (hz == 120 ? openPressQ : ((openPressQ + 5) / 6) * 6) &&
        (ready || check.kind == "boss-shutter");
    json report = {{"kind", check.kind}, {"accepted_q", check.acceptedQ}, {"controls_released", ready}};
    if (check.IsShutter()) {
        passed &= check.shutterRise >= 199.0f && play->roomCtx.prevRoom.num == -1 && play->roomCtx.status == 0;
        report.update({{"source_room", check.sourceRoom}, {"expected_room", check.destinationRoom},
            {"final_room", play->roomCtx.curRoom.num}, {"previous_room", play->roomCtx.prevRoom.num},
            {"shutter_rise", check.shutterRise}});
        if (check.kind == "boss-shutter") {
            const bool retainedKey = CHECK_DUNGEON_ITEM(DUNGEON_KEY_BOSS, check.keyMap) != 0;
            const int smallKeysSpent = check.startingSmallKeys - gSaveContext.inventory.dungeonKeys[check.keyMap];
            passed &= check.keyRequired && check.shutterUnlocked && check.bossRoomReached &&
                check.bossArrivalTick && play->sceneNum == SCENE_FIRE_TEMPLE_BOSS && retainedKey && smallKeysSpent == 0;
            report.update({{"refused_without_boss_key", check.keyRequired}, {"unlock_switch", check.shutterUnlocked},
                           {"approach_room_reached", check.bossRoomReached}, {"boss_arrival_tick", check.bossArrivalTick},
                           {"final_scene", play->sceneNum}, {"boss_key_retained", retainedKey},
                           {"small_keys_spent", smallKeysSpent}});
        } else {
            passed &= play->roomCtx.curRoom.num == check.destinationRoom;
            using Bars = DungeonProgressionCheck::Bars;
            if (check.bars != Bars::None) {
                const bool released = check.bars == Bars::RoomClear ? Flags_GetClear(play, check.sourceRoom) :
                                                                     Flags_GetSwitch(play, check.barSwitch);
                passed &= check.deniedQ == (hz == 120 ? 19 : 24) && check.deniedTick && check.triggerTick > check.deniedTick &&
                    check.unbarredTick > check.triggerTick &&
                    check.offerTick >= check.unbarredTick && check.retractUpdates == 5 && released &&
                    (check.bars != Bars::RoomClear || check.observedTempClear);
                report.update({{"denied_q", check.deniedQ}, {"denied_tick", check.deniedTick}, {"trigger_tick", check.triggerTick},
                               {"unbarred_tick", check.unbarredTick}, {"offer_tick", check.offerTick},
                               {"retract_updates", check.retractUpdates}, {"release_flag", released},
                               {"temporary_room_clear", check.observedTempClear}, {"switch_flag", check.barSwitch}});
            } else if (check.kind == "small-key-shutter") {
                const int spent = check.startingSmallKeys - gSaveContext.inventory.dungeonKeys[check.keyMap];
                passed &= check.keyRequired && check.shutterUnlocked && spent == 1;
                if (fixture.contains("exit_move_q")) {
                    passed &= check.exitReady && check.exitDistance > 5 && check.exitCameraTravel > 1;
                    report.update({{"ready_before_move", check.exitReady}, {"exit_distance", check.exitDistance},
                                   {"world_camera_travel", check.exitCameraTravel}});
                }
                report.update({{"refused_without_small_key", check.keyRequired}, {"unlock_switch", check.shutterUnlocked},
                               {"small_keys_spent", spent}, {"approach_floor_actor", check.approachFloorActor}});
            }
        }
    } else {
        const bool opened = Flags_GetTreasure(play, ProgressionChestFlag);
        passed &= opened && Message_GetState(&play->msgCtx) == TEXT_STATE_NONE;
        report.update({{"opening_trigger", check.chestStart}, {"treasure_flag", opened}, {"message_mode", play->msgCtx.msgMode}});
        if (check.kind == "large-chest") {
            const bool bombBagGranted = CUR_UPG_VALUE(UPG_BOMB_BAG) == 1 && INV_CONTENT(ITEM_BOMB) == ITEM_BOMB;
            passed &= check.chestStart == 1 && check.itemShown && bombBagGranted && AMMO(ITEM_BOMB) == 20;
            report.update({{"held_item_model_selected", check.itemShown}, {"bomb_bag_granted", bombBagGranted},
                {"bomb_ammo", AMMO(ITEM_BOMB)}});
        } else {
            passed &= check.chestStart == -1 && gSaveContext.rupees == 20 && gSaveContext.rupeeAccumulator == 0;
            report["rupees"] = gSaveContext.rupees;
        }
    }
    report["passed"] = passed;
    { std::ofstream file(output / "dungeon-progression.json"); file << report.dump(2) << '\n'; }
    if (!passed) Fail("dungeon progression incomplete: " + report.dump());
}

void SetupPickupSwitch(PlayState* play) {
    if (!fixture.value("check_pickup_switch", false)) return;
    if (play->sceneNum != SCENE_DODONGOS_CAVERN || Flags_GetSwitch(play, RouteSwitchFlag) ||
        Flags_GetCollectible(play, RouteRupeeFlag)) Fail("pickup/switch fixture requires the untriggered dungeon route");
    for (auto* actor = play->actorCtx.actorLists[ACTORCAT_SWITCH].head; actor; actor = actor->next) {
        if (actor->id == ACTOR_OBJ_SWITCH && actor->update && !actor->init &&
            actor->params == ((RouteSwitchFlag << 8) | OBJSWITCH_TYPE_FLOOR | (OBJSWITCH_SUBTYPE_FLOOR_0 << 4))) {
            pickupSwitch.floorSwitch = actor;
            break;
        }
    }
    auto* player = GET_PLAYER(play);
    auto pos = player->actor.world.pos;
    pos.x += 40.0f;
    pos.y += 20.0f;
    CollisionPoly* floorPoly = nullptr;
    s32 bgId = BGCHECK_SCENE;
    pos.y = BgCheck_EntityRaycastFloor5(play, &play->colCtx, &floorPoly, &bgId, &player->actor, &pos);
    if (!pickupSwitch.floorSwitch || !floorPoly || bgId != BGCHECK_SCENE ||
        std::abs(pos.y - player->actor.world.pos.y) > 5.0f ||
        !Actor_Spawn(&play->actorCtx, play, ACTOR_EN_ITEM00, pos.x, pos.y, pos.z, 0, 0, 0,
                     (RouteRupeeFlag << 8) | ITEM00_RUPEE_GREEN)) Fail("pickup/switch route did not settle on the upper floor");
    gSaveContext.rupees = 0;
    gSaveContext.rupeeAccumulator = 0;
}

std::array<int, 3> PickupSwitchState(PlayState* play) {
    return {gSaveContext.rupees + gSaveContext.rupeeAccumulator, Flags_GetCollectible(play, RouteRupeeFlag),
            Flags_GetSwitch(play, RouteSwitchFlag)};
}

void ObservePickupSwitchPlayer(const char* site, PlayState* play) {
    if (!measuring || !pickupSwitch.floorSwitch) return;
    if (std::strcmp(site, "player_step.begin") == 0) {
        pickupSwitch.beforePlayerStep = PickupSwitchState(play);
    } else if (std::strcmp(site, "player_step.end") == 0) {
        if (PickupSwitchState(play) != pickupSwitch.beforePlayerStep) Fail("Player-only step changed the pickup or latch");
        ++pickupSwitch.intermediateChecks;
    }
}

void ObservePickupSwitchBoundary(PlayState* play) {
    if (!pickupSwitch.floorSwitch) return;
    const auto frame = static_cast<unsigned>(tick + 1);
    const bool pickedUp = Flags_GetCollectible(play, RouteRupeeFlag);
    const bool switched = Flags_GetSwitch(play, RouteSwitchFlag);
    const int credit = gSaveContext.rupees + gSaveContext.rupeeAccumulator;
    if (credit != (pickedUp ? 1 : 0) || (pickupSwitch.pickupTick && !pickedUp) || (pickupSwitch.switchTick && !switched))
        Fail("pickup credit, collectible flag or latch changed unexpectedly");
    if (pickedUp && !pickupSwitch.pickupTick) pickupSwitch.pickupTick = frame;
    if (switched && !pickupSwitch.switchTick) pickupSwitch.switchTick = frame;
    for (auto* actor = play->actorCtx.actorLists[ACTORCAT_SWITCH].head; actor; actor = actor->next) {
        if (actor != pickupSwitch.floorSwitch || !actor->update) continue;
        const auto* plate = reinterpret_cast<const ObjSwitch*>(actor);
        const auto* player = GET_PLAYER(play);
        if ((player->actor.bgCheckFlags & BGCHECKFLAG_GROUND) && player->actor.floorBgId == plate->dyna.bgId)
            ++pickupSwitch.supportTicks;
        else if (switched && pickupSwitch.supportTicks && player->actor.world.pos.x > actor->world.pos.x + 35.0f)
            ++pickupSwitch.offSwitchTicks;
        return;
    }
    Fail("authored floor switch disappeared before the fixture ended");
}

void FinishPickupSwitch() {
    if (!pickupSwitch.floorSwitch) return;
    const auto& check = pickupSwitch;
    const bool passed = check.pickupTick && check.switchTick > check.pickupTick && check.offSwitchTicks >= 5 &&
        gSaveContext.rupees == 1 && gSaveContext.rupeeAccumulator == 0 &&
        (fixture.value("player_hz", 20) == 20 || check.intermediateChecks);
    const json report = {{"passed", passed}, {"pickup_tick", check.pickupTick}, {"switch_tick", check.switchTick},
        {"rupees", gSaveContext.rupees}, {"switch_support_ticks", check.supportTicks},
        {"latched_off_switch_ticks", check.offSwitchTicks}, {"player_only_checks", check.intermediateChecks}};
    { std::ofstream file(output / "pickup-switch.json"); file << report.dump(2) << '\n'; }
    if (!passed) Fail("pickup/switch route incomplete: " + report.dump());
}

int ArrowSwitchProjectile(int item) {
    switch (item) {
        case ITEM_BOW: return ARROW_NORMAL;
        case ITEM_ARROW_FIRE: return ARROW_FIRE;
        case ITEM_ARROW_ICE: return ARROW_ICE;
        case ITEM_ARROW_LIGHT: return ARROW_LIGHT;
        default: return -1;
    }
}

void SetupArrowSwitch(PlayState* play) {
    if (!fixture.contains("arrow_switch_position")) return;
    if (Flags_GetSwitch(play, ArrowSwitchFlag) || AMMO(ITEM_BOW) < 1) Fail("arrow switch fixture requires an open eye and ammo");
    auto& check = arrowSwitch;
    check.arrowType = ArrowSwitchProjectile(fixture.at("setup_aim_item").get<int>());
    check.magicCost = check.arrowType == ARROW_LIGHT ? 8 : check.arrowType == ARROW_NORMAL ? 0 : 4;
    check.initialMagic = gSaveContext.magic;
    if (check.magicCost && check.initialMagic < check.magicCost) Fail("elemental arrow fixture requires magic");
    const auto& pos = fixture.at("arrow_switch_position");
    arrowSwitch.eye = Actor_Spawn(&play->actorCtx, play, ACTOR_OBJ_SWITCH, pos.at(0).get<float>(), pos.at(1).get<float>(),
        pos.at(2).get<float>(), 0, -0x4000, 0, (ArrowSwitchFlag << 8) | OBJSWITCH_TYPE_EYE);
    if (!arrowSwitch.eye) Fail("arrow switch fixture could not spawn the eye");
    arrowSwitch.initialAmmo = AMMO(ITEM_BOW);
}

void ObserveArrowSwitchActor(const char* site, PlayState* play, Actor* actor) {
    if (!measuring || !arrowSwitch.eye) return;
    auto& check = arrowSwitch;
    const auto frame = static_cast<unsigned>(tick + 1);
    const bool before = std::strcmp(site, "actor.update.begin") == 0;
    if (actor == check.eye) {
        const auto* eye = reinterpret_cast<const ObjSwitch*>(actor);
        const bool set = Flags_GetSwitch(play, ArrowSwitchFlag);
        if (before) {
            check.beforeSwitchUpdate = set;
            const auto& collider = eye->tris.col.base;
            if ((collider.acFlags & AC_HIT) && collider.ac && collider.ac->id == ACTOR_EN_ARROW &&
                collider.ac->params == check.arrowType) {
                if (!check.hitTick) check.hitTick = frame;
                ++check.hits;
            }
        } else {
            ++check.worldUpdates;
            if (!check.beforeSwitchUpdate && set) {
                if (check.setTick || check.hitTick != frame) Fail("eye latch did not belong to its arrow collision update");
                check.setTick = frame;
            }
        }
    } else if (!before && actor->id == ACTOR_EN_ARROW && actor->params == check.arrowType && !actor->parent) {
        if (!check.detachedTick) {
            check.detachedTick = frame;
            check.flightStart = actor->world.pos;
        } else if (!check.haveMovement && !Equal(check.flightStart, actor->world.pos)) {
            check.firstMovement = actor->world.pos;
            check.haveMovement = true;
        }
    }
}

void FinishArrowSwitch(PlayState* play) {
    const auto& check = arrowSwitch;
    if (!check.eye) return;
    int eyeTexture = -1;
    for (auto* actor = play->actorCtx.actorLists[ACTORCAT_SWITCH].head; actor; actor = actor->next) {
        if (actor == check.eye && actor->update) eyeTexture = reinterpret_cast<const ObjSwitch*>(actor)->eyeTexIndex;
    }
    const int ammoUsed = check.initialAmmo - AMMO(ITEM_BOW);
    const int magicUsed = check.initialMagic - gSaveContext.magic;
    const bool latched = Flags_GetSwitch(play, ArrowSwitchFlag);
    const bool passed = check.detachedTick && check.haveMovement && check.hitTick > check.detachedTick &&
        check.setTick == check.hitTick && check.hits == 1 && latched && eyeTexture == 3 && ammoUsed == 1 &&
        magicUsed == check.magicCost && check.worldUpdates + check.pausedTicks == tick &&
        (!fixture.value("pause_aim", false) ||
         (check.menuTicks && check.resumedTick && check.resumedTick < check.detachedTick));
    json report = {{"passed", passed}, {"detached_tick", check.detachedTick}, {"hit_tick", check.hitTick},
        {"set_tick", check.setTick}, {"arrow_hits", check.hits}, {"ammo_used", ammoUsed}, {"eye_texture", eyeTexture},
        {"latched", latched}, {"world_updates", check.worldUpdates}, {"projectile", check.arrowType},
        {"paused_ticks", check.pausedTicks}, {"menu_ticks", check.menuTicks}, {"resumed_tick", check.resumedTick},
        {"magic_used", magicUsed}};
    if (!passed) {
        report["flight_start"] = Vec(check.flightStart);
        report["first_movement"] = Vec(check.firstMovement);
    }
    { std::ofstream file(output / "arrow-switch.json"); file << report.dump(2) << '\n'; }
    if (!passed) Fail("arrow switch incomplete: " + report.dump());
}

void SetupCombatItem(PlayState* play) {
    if (!fixture.value("check_combat_item", false)) return;
    auto& check = combatItem;
    auto* player = GET_PLAYER(play);
    check.item = fixture.at("setup_aim_item").get<int>();
    if (check.item == ITEM_NUT) {
        check.receiver = dungeonProgression.actor;
        if (!check.receiver || check.receiver->id != ACTOR_EN_DEKUBABA)
            Fail("nut fixture requires a live authored Deku Baba");
        // The debug save carries nuts without the matching capacity upgrade.
        Inventory_ChangeUpgrade(UPG_NUTS, 1);
        INV_CONTENT(ITEM_NUT) = ITEM_NUT;
        AMMO(ITEM_NUT) = 5;
        check.initialAmmo = AMMO(ITEM_NUT);
        check.initialHealth = check.minimumHealth = check.receiver->colChkInfo.health;
    } else {
        for (auto* actor = play->actorCtx.actorLists[ACTORCAT_SWITCH].head; actor; actor = actor->next) {
            if (actor->id == ACTOR_OBJ_SWITCH && (actor->params & 7) == OBJSWITCH_TYPE_FLOOR_RUSTY &&
                actor->update && Math_Vec3f_DistXYZ(&actor->world.pos, &player->actor.world.pos) < 90.0f) {
                check.receiver = actor;
                check.switchFlag = (actor->params >> 8) & 0x3F;
                break;
            }
        }
        if (!check.receiver || Flags_GetSwitch(play, check.switchFlag))
            Fail("hammer fixture requires an unpressed authored rusty floor switch");
    }
}

void ObserveCombatItem(const char* site, PlayState* play, Actor* actor) {
    auto& check = combatItem;
    if (!measuring || !check.receiver || actor != check.receiver) return;
    const auto frame = static_cast<unsigned>(tick + 1);
    const bool before = std::strcmp(site, "actor.update.begin") == 0;
    if (check.item == ITEM_NUT) {
        const auto* baba = reinterpret_cast<const EnDekubaba*>(actor);
        const auto& collider = baba->collider.base;
        if (before && (collider.acFlags & AC_HIT) && collider.ac && collider.ac->id == ACTOR_EN_M_FIRE1) {
            if (!check.hitTick) check.hitTick = frame;
            ++check.hits;
        } else if (!before) {
            check.minimumHealth = std::min(check.minimumHealth, static_cast<int>(actor->colChkInfo.health));
            if (baba->actionFunc == EnDekubaba_StunnedVertical) {
                if (!check.responseTick) check.responseTick = frame;
                ++check.stunWorldUpdates;
            }
        }
    } else {
        const auto& collider = reinterpret_cast<const ObjSwitch*>(actor)->tris.col.base;
        if (before && (collider.acFlags & AC_HIT) && collider.ac == &GET_PLAYER(play)->actor) {
            if (!check.hitTick) check.hitTick = frame;
            ++check.hits;
        } else if (!before && !check.responseTick && Flags_GetSwitch(play, check.switchFlag)) {
            check.responseTick = frame;
        }
    }
}

void FinishCombatItem(PlayState* play) {
    const auto& check = combatItem;
    if (!check.receiver) return;
    const bool nut = check.item == ITEM_NUT;
    const int spent = nut ? check.initialAmmo - AMMO(ITEM_NUT) : 0;
    const bool passed = check.hitTick && check.responseTick >= check.hitTick &&
        (nut ? spent == 1 && check.projectiles == 1 && check.minimumHealth == check.initialHealth &&
               check.stunWorldUpdates >= 35 :
               check.responseTick == check.hitTick && Flags_GetSwitch(play, check.switchFlag));
    const json report = {{"passed", passed}, {"item", check.item}, {"projectiles", check.projectiles},
        {"hits", check.hits}, {"hit_tick", check.hitTick}, {"response_tick", check.responseTick},
        {"stun_world_updates", check.stunWorldUpdates}, {"ammo_used", spent},
        {"health_lost", check.initialHealth - check.minimumHealth}, {"switch_flag", check.switchFlag}};
    { std::ofstream file(output / "combat-item.json"); file << report.dump(2) << '\n'; }
    if (!passed) Fail("item interaction incomplete: " + report.dump());
}

void PlaceGohmaOnFloor(PlayState* play) {
    for (auto* actor = play->actorCtx.actorLists[ACTORCAT_BOSS].head; actor; actor = actor->next) {
        if (actor->id != ACTOR_BOSS_GOMA || !actor->update) continue;
        auto* boss = reinterpret_cast<BossGoma*>(actor);
        // Stage a normal sword opening. The boss's actual eye collider,
        // hit filter, health and damaged animation run during the replay.
        actor->world.pos.y = -640.0f;
        actor->world.rot = actor->shape.rot = {};
        boss->disableGameplayLogic = false;
        boss->framesUntilNextAction = 90;
        BossGoma_SetupFloorStunned(boss);
        gohmaContact.boss = boss;
        return;
    }
    Fail("Gohma fixture requires the authored boss actor");
}

void SetupGohmaContact(PlayState* play) {
    auto& check = gohmaContact;
    if (!check.boss) return;
    auto* player = GET_PLAYER(play);
    auto& actor = player->actor;
    const auto& eye = check.boss->collider.elements[0].dim.worldSphere.center;
    const bool heavy = fixture.value("gohma_bgs", false);
    if (heavy && (!LINK_IS_ADULT || player->heldItemAction != PLAYER_IA_SWORD_BIGGORON || !gSaveContext.bgsFlag))
        Fail("Biggoron Sword was not drawn during setup");
    const float distance = heavy ? 72.0f : (fixture.value("gohma_jump", false) ? 78.0f : 39.0f);
    Vec3f probe{float(eye.x), float(eye.y) + 45.0f, float(eye.z) + distance};
    CollisionPoly* floor = nullptr;
    s32 bgId = BGCHECK_SCENE;
    const float y = BgCheck_EntityRaycastFloor5(play, &play->colCtx, &floor, &bgId, &actor, &probe);
    if (!floor || bgId != BGCHECK_SCENE || std::abs(y + 640.0f) > 15.0f)
        Fail("Gohma fixture could not reach the eye from the authored arena floor");
    actor.world.pos = actor.prevPos = actor.home.pos = {probe.x, y, probe.z};
    player->yaw = actor.shape.rot.y = actor.world.rot.y = -0x8000;
    actor.velocity = {};
    player->linearVelocity = actor.speedXZ = 0;
    Camera_InitPlayerSettings(GET_ACTIVE_CAM(play), player);
    check.initialHealth = check.finalHealth = check.boss->actor.colChkInfo.health;
}

void ObserveGohmaContact(const char* site, Actor* actor) {
    auto& check = gohmaContact;
    if (!measuring || !check.boss || actor != &check.boss->actor || std::strcmp(site, "actor.update.end")) return;
    const int health = actor->colChkInfo.health;
    if (health < check.finalHealth) {
        if (!check.firstDamageTick) check.firstDamageTick = static_cast<unsigned>(tick + 1);
        check.lastDamageTick = static_cast<unsigned>(tick + 1);
        if (fixture.value("gohma_repeat", false) &&
            (check.finalHealth - health != 4 || (check.damageUpdates == 0) != (tick < 30)))
            Fail("expected four damage once on each side of the second B press");
        ++check.damageUpdates;
    }
    check.finalHealth = health;
}

void FinishGohmaContact() {
    const auto& check = gohmaContact;
    if (!check.boss) return;
    const int damage = check.initialHealth - check.finalHealth;
    const int expectedDamage = fixture.value("gohma_bgs", false) ? 4 : (fixture.value("gohma_jump", false) ? 2 : 1);
    const bool heavy120 = fixture.value("gohma_bgs", false) && fixture.value("player_hz", 20) == 120;
    const unsigned swings = fixture.value("gohma_repeat", false) ? 2 : 1;
    const bool passed = damage == expectedDamage * int(swings) && check.damageUpdates == swings && check.firstDamageTick &&
                        (!heavy120 || check.frozenFrames == swings);
    const json report = {{"passed", passed}, {"hit_stop_frames",check.frozenFrames}, {"damage", damage}, {"damage_updates", check.damageUpdates},
                         {"first_damage_tick", check.firstDamageTick}, {"last_damage_tick", check.lastDamageTick}};
    { std::ofstream file(output / "gohma-eye-contact.json"); file << report.dump(2) << '\n'; }
    if (!passed) Fail("unexpected Gohma eye sequence, expected damage per hit " + std::to_string(expectedDamage) + " damage: " + report.dump());
}

struct RangedContactCheck {
    Actor* nut = nullptr;
    Actor* target = nullptr;
    int health = 0;
    int shieldHits = 0, deflections = 0, flightUpdates = 0, latches = 0, returns = 0;
    uint64_t firstFlightTick = 0, latchTick = 0, returnTick = 0;
    unsigned highPullSamples = 0;
    unsigned movingAnchorUpdates = 0, terminalMotionSamples = 0;
    bool reflected = false, incomingShieldHit = false, attached = false, movingTarget = false, terminalMotionOpen = false;
    Vec3f heading{}, reflectedPosition{}, firstFlight{}, lastFlight{}, latchPlayer{}, returnPlayer{};
    Vec3f targetPosition{}, targetAtFirstFlight{}, targetAtLatch{}, lastAnchorTarget{}, returnAnchor{};
    Vec3f terminalExpected{};
    float reflectedTravel = 0, maxAnchorError = 0, terminalError = 0, terminalAnchorDistance = 0;
} rangedContact;

void SetupRangedContact(PlayState* play) {
    auto& check = rangedContact;
    if (fixture.value("check_nut_deflection", false)) {
        const int object = Object_GetIndex(&play->objectCtx, OBJECT_DEKUNUTS);
        if (object < 0 || !Object_IsLoaded(&play->objectCtx, object))
            Fail("nut deflection requires the meadow's Deku Scrub object");
        const auto* p = GET_PLAYER(play);
        const auto pos = p->actor.world.pos;
        const s16 yaw = p->actor.shape.rot.y;
        check.heading = {Math_SinS(yaw), 0.0f, Math_CosS(yaw)};
        check.nut = Actor_Spawn(&play->actorCtx, play, ACTOR_EN_NUTSBALL,
            pos.x + 155.0f * check.heading.x, pos.y + 27.0f, pos.z + 155.0f * check.heading.z,
            0, yaw + 0x8000, 0, 0);
        if (!check.nut) Fail("could not spawn the normal Deku Scrub projectile");
        check.health = gSaveContext.health;
    }
    check.movingTarget = fixture.contains("hookshot_freezard");
    const char* hookTarget = check.movingTarget ? "hookshot_freezard" : "hookshot_torch";
    if (fixture.contains(hookTarget)) {
        const auto& location = fixture.at(hookTarget);
        Vec3f pos{location.at(0).get<float>(), location.at(1).get<float>(), location.at(2).get<float>()};
        const auto category = check.movingTarget ? ACTORCAT_ENEMY : ACTORCAT_PROP;
        const auto id = check.movingTarget ? ACTOR_EN_FZ : ACTOR_OBJ_SYOKUDAI;
        for (auto* a = play->actorCtx.actorLists[category].head; a; a = a->next) {
            if (a->id == id && a->update && Equal(a->home.pos, pos)) {
                check.target = a;
                break;
            }
        }
        if (!check.target || (check.movingTarget && check.target->params >= 0))
            Fail("hookshot replay could not find its authored target");
        check.targetPosition = check.target->world.pos;
    }
}

void ObserveRangedContact(const char* site, PlayState* play, Actor* actor) {
    if (!measuring) return;
    auto& check = rangedContact;
    const bool before = std::strcmp(site, "actor.update.begin") == 0;
    if (check.movingTarget && actor == check.target && actor->id == ACTOR_EN_FZ && !before) {
        check.targetPosition = actor->world.pos;
    }
    if (check.nut && actor == check.nut && actor->id == ACTOR_EN_NUTSBALL) {
        const auto& collider = reinterpret_cast<const EnNutsball*>(actor)->collider.base;
        if (before) {
            const int flags = AT_TYPE_ENEMY | AT_HIT | AT_BOUNCED;
            check.incomingShieldHit = (collider.atFlags & flags) == flags && collider.at == &GET_PLAYER(play)->actor;
            check.shieldHits += check.incomingShieldHit;
        } else if ((collider.atFlags & AT_TYPE_PLAYER) && actor->update) {
            if (!check.reflected && check.incomingShieldHit) {
                check.reflected = true;
                check.reflectedPosition = actor->world.pos;
                ++check.deflections;
            }
            if (check.reflected) {
                const auto& pos = actor->world.pos;
                const float distance = (pos.x - check.reflectedPosition.x) * check.heading.x +
                    (pos.z - check.reflectedPosition.z) * check.heading.z;
                check.reflectedTravel = std::max(check.reflectedTravel, distance);
            }
        }
    }
    if (check.target && actor->id == ACTOR_ARMS_HOOK && !before) {
        const auto* hook = reinterpret_cast<const ArmsHook*>(actor);
        const auto* p = GET_PLAYER(play);
        if (hook->actionFunc == ArmsHook_Shoot && hook->timer > 0) {
            if (!check.flightUpdates) {
                check.firstFlight = actor->world.pos;
                check.firstFlightTick = tick + 1;
                if (check.movingTarget) check.targetAtFirstFlight = check.targetPosition;
            }
            ++check.flightUpdates;
            check.lastFlight = actor->world.pos;
        }
        if (check.movingTarget && check.attached && hook->grabbed == check.target) {
            auto target = check.target->world.pos;
            const auto offset = hook->grabbedDistDiff;
            Vec3f expected{target.x - offset.x, target.y - offset.y, target.z - offset.z};
            check.maxAnchorError = std::max(check.maxAnchorError, Math_Vec3f_DistXYZ(&actor->world.pos, &expected));
            if (Math_Vec3f_DistXZ(&check.lastAnchorTarget, &target) > 0.01f) ++check.movingAnchorUpdates;
            check.lastAnchorTarget = target;
        }
        if (!check.attached && hook->grabbed == check.target && p->actor.parent == actor) {
            check.attached = true;
            ++check.latches;
            check.latchTick = tick + 1;
            if (fixture.value("underwater_pull", false) &&
                (p->currentBoots != PLAYER_BOOTS_IRON || p->actor.yDistToWater < 80.0f))
                Fail("hook latched without submerged Iron Boots setup");
            check.latchPlayer = p->actor.world.pos;
            if (check.movingTarget) check.targetAtLatch = check.lastAnchorTarget = check.targetPosition;
        }
        if (check.attached && !p->actor.parent && p->heldActor == actor) {
            check.attached = false;
            ++check.returns;
            check.returnTick = tick + 1;
            check.returnPlayer = p->actor.world.pos;
            check.returnAnchor = actor->world.pos;
        }
    }
}

void FinishRangedContact() {
    auto& check = rangedContact;
    if (!check.nut && !check.target) return;
    const float pullDistance = Math_Vec3f_DistXZ(&check.latchPlayer, &check.returnPlayer);
    const float targetTravel = Math_Vec3f_DistXZ(&check.targetAtFirstFlight, &check.targetAtLatch);
    const bool passed = check.nut ?
        check.shieldHits == 1 && check.deflections == 1 && check.reflectedTravel >= 50.0f && gSaveContext.health == check.health :
        check.flightUpdates > 1 && check.latches == 1 && check.returns == 1 && pullDistance >= 80.0f &&
            (!fixture.value("check_pull_landing", false) ||
             (check.terminalMotionSamples == 1 && check.terminalError < 0.01f &&
              // The hook's earlier world sample isn't the Player's motion origin.
              // Require a landing within contact range of the radius-12 torch stand.
              fixture.contains("hookshot_torch") &&
              Math_Vec3f_DistXZ(&check.targetPosition, &GET_PLAYER(gPlayState)->actor.world.pos) <=
                  12.0f + GET_PLAYER(gPlayState)->cylinder.dim.radius + 1.0f &&
              (GET_PLAYER(gPlayState)->actor.bgCheckFlags & BGCHECKFLAG_GROUND) && !Player_InCsMode(gPlayState))) &&
            (!check.movingTarget || (targetTravel >= 5.0f && check.movingAnchorUpdates > 0 &&
                check.maxAnchorError < 0.01f && check.terminalMotionSamples == 1 && check.terminalError < 0.01f)) &&
            (fixture.value("player_hz", 20) == 20 || check.highPullSamples > 0);
    json report = {{"passed", passed}};
    if (check.nut) {
        report.update({{"shield_hits", check.shieldHits}, {"deflections", check.deflections},
                       {"reflected_travel", check.reflectedTravel}, {"health_lost", check.health - gSaveContext.health}});
    } else {
        report.update({{"flight_updates", check.flightUpdates}, {"first_flight_tick", check.firstFlightTick},
                       {"latches", check.latches}, {"latch_tick", check.latchTick}, {"returns", check.returns},
                       {"return_tick", check.returnTick}, {"pull_distance", pullDistance},
                       {"high_pull_samples", check.highPullSamples}});
        if (fixture.value("check_pull_landing", false)) {
            auto* p = GET_PLAYER(gPlayState);
            report.update({{"terminal_samples", check.terminalMotionSamples}, {"correction_error", check.terminalError},
                           {"anchor_gap_xz", check.terminalAnchorDistance},
                           {"final_distance_xz", Math_Vec3f_DistXZ(&check.latchPlayer, &p->actor.world.pos)},
                           {"final_target_gap", Math_Vec3f_DistXZ(&check.targetPosition, &p->actor.world.pos)},
                           {"action", NativeSimTest_PlayerActionName(p)}});
        }
        if (check.movingTarget) {
            report.update({{"target_flight_travel", targetTravel}, {"moving_anchor_updates", check.movingAnchorUpdates},
                           {"max_anchor_error", check.maxAnchorError}, {"target_at_first_flight", Vec(check.targetAtFirstFlight)},
                           {"target_at_latch", Vec(check.targetAtLatch)}, {"terminal_motion_samples", check.terminalMotionSamples},
                           {"terminal_displacement_error", check.terminalError},
                           {"terminal_anchor_distance_xz", check.terminalAnchorDistance}});
        }
        if (!passed) report.update({{"first_flight", Vec(check.firstFlight)}, {"last_flight", Vec(check.lastFlight)}});
    }
    { std::ofstream file(output / "ranged-contact.json"); file << report.dump(2) << '\n'; }
    if (!passed) Fail("ranged contact incomplete: " + report.dump());
}

struct GalleryProgressCheck {
    const EnSyatekiItm* gallery = nullptr;
    int startingRupees = 0, activeWorldTicks = 0, roundsSpawned = 0;
    int highestAmmo = 0, lowestAmmo = 0, seedContacts = 0;
    uint64_t shotTick = 0, contactTick = 0;
    Vec3f shotStart{}, lastSeedPosition{}, firstTargetPosition{};
    unsigned highStepsAfterResults = 0;
    bool targetsWereActive = false, accepted = false, resultsShown = false, closed = false;
    bool checkPrize = false;
    uint64_t stagedWinTick = 0, winnerTextTick = 0, offerTick = 0, parentTick = 0, upgradeTick = 0, claimTick = 0;
    int prizeItem = GI_NONE, upgradeChanges = 0, previousBag = 0;
    Vec3f controlReturnPosition{};
} galleryProgress;

void SetupGalleryProgress(PlayState* play) {
    if (!fixture.value("check_gallery_rounds", false)) return;
    for (auto* a = play->actorCtx.actorLists[ACTORCAT_PROP].head; a; a = a->next) {
        if (a->id == ACTOR_EN_SYATEKI_ITM && a->update) {
            galleryProgress.gallery = reinterpret_cast<const EnSyatekiItm*>(a);
            gSaveContext.rupees = galleryProgress.startingRupees = 50;
            if (fixture.value("check_gallery_prize", false)) {
                if (LINK_IS_ADULT || !galleryProgress.gallery->man || Flags_GetItemGetInf(ITEMGETINF_0D)) {
                    Fail("gallery prize replay requires a child with an unclaimed prize");
                }
                Inventory_ChangeUpgrade(UPG_BULLET_BAG, 1);
                galleryProgress.previousBag = CUR_UPG_VALUE(UPG_BULLET_BAG);
                galleryProgress.checkPrize = true;
            }
            return;
        }
    }
    Fail("gallery replay requires the authored shooting gallery");
}

void ObserveGalleryProgress(const char* site, PlayState* play, Actor* actor) {
    auto& check = galleryProgress;
    if (!measuring || !check.gallery) return;
    const bool before = std::strcmp(site, "actor.update.begin") == 0;
    const auto& gallery = *check.gallery;
    if (check.checkPrize && actor == &gallery.man->actor && !before) {
        const auto* player = GET_PLAYER(play);
        if (!check.winnerTextTick && play->msgCtx.textId == 0x71AF) check.winnerTextTick = tick + 1;
        if (!check.offerTick && gallery.man->tempGallery == &gallery.actor && actor->parent != &gallery.actor) {
            check.offerTick = tick + 1;
            check.prizeItem = gallery.man->getItemId;
        }
        if (!check.parentTick && actor->parent == &player->actor) check.parentTick = tick + 1;
        const int bag = CUR_UPG_VALUE(UPG_BULLET_BAG);
        if (bag != check.previousBag) {
            if (!check.upgradeTick) check.upgradeTick = tick + 1;
            ++check.upgradeChanges;
            check.previousBag = bag;
        }
        if (!check.claimTick && Flags_GetItemGetInf(ITEMGETINF_0D) && actor->parent == &gallery.actor) {
            check.claimTick = tick + 1;
        }
    }
    if (actor->id == ACTOR_EN_G_SWITCH && actor->parent == &gallery.actor && before) {
        const auto* target = reinterpret_cast<const EnGSwitch*>(actor);
        if (target->type == ENGSWITCH_TARGET_RUPEE) {
            if (gallery.roundNum == 1) check.firstTargetPosition = actor->world.pos;
            const auto& collider = target->collider.base;
            if (collider.acFlags & AC_HIT && collider.ac && collider.ac->id == ACTOR_EN_ARROW &&
                collider.ac->params == ARROW_SEED) {
                if (!check.contactTick) check.contactTick = tick + 1;
                ++check.seedContacts;
            }
        }
    }
    if (actor->id == ACTOR_EN_ARROW && actor->params == ARROW_SEED && !before &&
        !actor->parent && actor->speedXZ > 0.0f && play->shootingGalleryStatus > 0) {
        if (!check.shotTick) {
            check.shotTick = tick + 1;
            check.shotStart = actor->world.pos;
        }
        check.lastSeedPosition = actor->world.pos;
    }
    if (actor != &gallery.actor || before) return;
    if (play->shootingGalleryStatus > 0) {
        check.accepted = true;
        ++check.activeWorldTicks;
        const int ammo = play->shootingGalleryStatus;
        check.highestAmmo = std::max(check.highestAmmo, ammo);
        check.lowestAmmo = check.lowestAmmo == 0 ? ammo : std::min(check.lowestAmmo, ammo);
        const bool haveTargets = gallery.actionFunc == EnSyatekiItm_CheckTargets;
        if (haveTargets && !check.targetsWereActive) ++check.roundsSpawned;
        check.targetsWereActive = haveTargets;
    }
    if (gallery.signal == ENSYATEKI_END && check.accepted) {
        check.resultsShown = true;
        if (check.checkPrize && !check.stagedWinTick) {
            if (check.roundsSpawned != 6 || gallery.roundNum != 7 || gallery.hitCount != 1) {
                Fail("gallery prize staging requires six finished rounds and one real hit");
            }
            // Seed only the score at the entrance to the prize handoff. The
            // host still selects, offers, grants and records the actual prize.
            reinterpret_cast<EnSyatekiItm*>(actor)->hitCount = 10;
            check.stagedWinTick = tick + 1;
        }
    }
    const auto* player = GET_PLAYER(play);
    if (!check.closed && check.resultsShown && gallery.signal == ENSYATEKI_NONE &&
        Message_GetState(&play->msgCtx) == TEXT_STATE_NONE &&
        (!check.checkPrize || (check.claimTick && player->actor.freezeTimer == 0))) {
        check.closed = true;
        check.controlReturnPosition = player->actor.world.pos;
    }
}

void FinishGalleryProgress() {
    auto& check = galleryProgress;
    if (!check.gallery) return;
    const int fee = check.startingRupees - gSaveContext.rupees;
    const int expectedHits = fixture.value("expected_gallery_hits", 0);
    const int spent = check.highestAmmo - check.lowestAmmo;
    const auto& markers = check.gallery->markers;
    const auto marked = std::count_if(std::begin(markers), std::end(markers),
                                      [](const auto* marker) { return marker && marker->galleryFlag; });
    const float movedAfterPrize = check.checkPrize && check.closed ?
        Math_Vec3f_DistXZ(&check.controlReturnPosition, &GET_PLAYER(gPlayState)->actor.world.pos) : 0.0f;
    const bool prizePassed = check.stagedWinTick && check.winnerTextTick >= check.stagedWinTick &&
        check.offerTick > check.winnerTextTick && check.parentTick >= check.offerTick &&
        check.upgradeTick >= check.parentTick && check.claimTick >= check.upgradeTick && check.upgradeChanges == 1 &&
        check.prizeItem == GI_BULLET_BAG_40 && CUR_CAPACITY(UPG_BULLET_BAG) == 40 && movedAfterPrize >= 20.0f;
    const bool passed = check.accepted && check.roundsSpawned == 6 && check.resultsShown && check.closed &&
        fee == 20 && check.gallery->hitCount == (check.checkPrize ? 10 : expectedHits) && marked == expectedHits &&
        (!check.checkPrize || prizePassed) &&
        check.seedContacts == expectedHits && spent == expectedHits &&
        (expectedHits == 0 || (check.shotTick && check.contactTick > check.shotTick)) &&
        (fixture.value("player_hz", 20) == 20 || check.highStepsAfterResults > 0);
    json report = {{"passed", passed}, {"accepted",check.accepted}, {"rounds",check.roundsSpawned},
        {"active_world_ticks",check.activeWorldTicks}, {"results",check.resultsShown}, {"closed",check.closed},
        {"rupees_spent",fee}, {"targets_hit", check.gallery->hitCount}, {"high_steps_after_results", check.highStepsAfterResults},
        {"shots_spent", spent}, {"seed_contacts", check.seedContacts}, {"markers_set", marked},
        {"first_shot_tick", check.shotTick}, {"first_contact_tick", check.contactTick}};
    if (check.checkPrize) {
        report.update({{"staged_win_tick", check.stagedWinTick}, {"winner_text_tick", check.winnerTextTick},
            {"offer_tick", check.offerTick}, {"player_parent_tick", check.parentTick}, {"upgrade_tick", check.upgradeTick},
            {"claim_tick", check.claimTick}, {"prize_item", check.prizeItem}, {"upgrade_changes", check.upgradeChanges},
            {"bullet_capacity", CUR_CAPACITY(UPG_BULLET_BAG)}, {"moved_after_prize", movedAfterPrize},
            {"message_id", gPlayState->msgCtx.textId}, {"message_mode", gPlayState->msgCtx.msgMode}});
    }
    if (!passed) report.update({{"shot_start", Vec(check.shotStart)}, {"last_seed_position", Vec(check.lastSeedPosition)},
                                {"first_target_position", Vec(check.firstTargetPosition)}});
    { std::ofstream file(output / "gallery-progression.json"); file << report.dump(2) << '\n'; }
    if (!passed) Fail("gallery progression incomplete: " + report.dump());
}

struct FishingSessionCheck {
    bool enabled = false, rodIssued = false;
    unsigned casts = 0, waterEntries = 0, retrieves = 0, reelTicks = 0, shorelineTicks = 0, playerSteps = 0;
    uint64_t castTick = 0, splashTick = 0, returnTick = 0, lastSample = UINT64_MAX;
    int previousState = 0;
    float previousLine = 195.0f, maxReelStep = 0.0f;
} fishingSession;

void SetupFishingSession(PlayState* play) {
    if (!fixture.value("check_fishing_session", false)) return;
    if (play->sceneNum != SCENE_FISHING_POND) Fail("paid fishing requires the authored pond");
    gSaveContext.rupees = 50;
    fishingSession.enabled = true;
}

void FinishFishingSession() {
    const auto& check = fishingSession;
    if (!check.enabled) return;
    const int fee = 50 - gSaveContext.rupees;
    const bool passed = fee == 20 && check.rodIssued && check.casts == 1 && check.waterEntries == 1 &&
        check.retrieves == 1 && check.reelTicks >= 10 &&
        (fixture.value("player_hz", 20) == 20 || check.playerSteps > 0);
    json report = {{"passed", passed}, {"rupees_spent", fee}, {"rod_issued", check.rodIssued},
        {"casts", check.casts}, {"cast_tick", check.castTick}, {"water_entries", check.waterEntries},
        {"splash_tick", check.splashTick}, {"retrieves", check.retrieves}, {"return_tick", check.returnTick},
        {"reel_world_ticks", check.reelTicks}, {"shoreline_world_ticks", check.shorelineTicks},
        {"maximum_reel_step", check.maxReelStep},
        {"high_rod_steps", check.playerSteps}};
    if (!passed) {
        auto* player = GET_PLAYER(gPlayState);
        const auto& message = gPlayState->msgCtx;
        report.update({{"player_position", Vec(player->actor.world.pos)}, {"player_yaw", player->yaw},
            {"message", message.textId}, {"message_mode", message.msgMode}, {"choice", message.choiceIndex},
            {"rod_state", check.previousState}, {"line_spooled", check.previousLine}});
    }
    { std::ofstream file(output / "fishing-session.json"); file << report.dump(2) << '\n'; }
    if (!passed) Fail("fishing session incomplete: " + report.dump());
}

void ObserveHookshotPull(const char* site, PlayState* play) {
    auto& check = rangedContact;
    if (!measuring || !check.target) return;
    const bool motionEnd = std::strcmp(site, "hookshot.motion.end") == 0;
    if (check.attached && motionEnd) {
        const auto clock = PlayerTemporal_Observe();
        if (clock.high && clock.end - clock.start == 1) ++check.highPullSamples;
    } else if (check.returns && (check.movingTarget || fixture.value("check_pull_landing", false))) {
        auto* player = GET_PLAYER(play);
        if (!std::strcmp(site, "hookshot.terminal.begin")) {
            if (check.terminalMotionOpen || player->actor.parent || !player->heldActor ||
                player->actor.child != player->heldActor || player->heldActor->id != ACTOR_ARMS_HOOK)
                Fail("hookshot terminal correction did not follow its return handoff");
            check.terminalMotionOpen = true;
            Math_Vec3f_Sum(&player->actor.world.pos, &player->actor.velocity, &check.terminalExpected);
        } else if (motionEnd && check.terminalMotionOpen) {
            check.terminalMotionOpen = false;
            ++check.terminalMotionSamples;
            check.terminalError = Math_Vec3f_DistXYZ(&player->actor.world.pos, &check.terminalExpected);
            check.terminalAnchorDistance = Math_Vec3f_DistXZ(&player->actor.world.pos, &check.returnAnchor);
        }
    }
}

void ObserveBoomerangActor(const char* site, PlayState* play, Actor* actor) {
    if (!measuring || !boomerang.enabled || !actor || actor != boomerang.projectile ||
        std::strcmp(site, "actor.update.end")) return;

    const auto& projectile = *reinterpret_cast<const EnBoom*>(actor);
    const auto* player = GET_PLAYER(play);
    const auto frame = static_cast<unsigned>(tick + 1);
    ++boomerang.worldUpdates;
    if (boomerang.lastUpdateTick == frame || projectile.activeTimer != static_cast<u8>(boomerang.worldUpdates))
        Fail("boomerang flight did not advance once on its world update");
    boomerang.lastUpdateTick = frame;
    if (projectile.moveTo == &player->actor && !boomerang.returnTick) {
        boomerang.returnTick = frame;
        boomerang.returnUpdate = boomerang.worldUpdates;
    }
    if (!actor->update) {
        if (!boomerang.returnTick || (player->stateFlags1 & PLAYER_STATE1_BOOMERANG_THROWN))
            Fail("boomerang disappeared outside its return handoff");
        boomerang.catchTick = frame;
        boomerang.catchSpeed = std::abs(player->linearVelocity);
        boomerang.projectile = nullptr;
    }
}

void FinishBoomerang(PlayState* play) {
    if (!boomerang.enabled) return;
    const auto& check = boomerang;
    const auto* player = GET_PLAYER(play);
    const bool equipped = player->heldItemAction == PLAYER_IA_BOOMERANG;
    const bool passed = check.spawns == 1 && check.returnTick && check.catchTick > check.returnTick &&
        check.catchSpeed > 0.0f && !check.projectile && equipped &&
        !(player->stateFlags1 & PLAYER_STATE1_BOOMERANG_THROWN);
    const json report = {{"passed", passed}, {"spawns", check.spawns}, {"world_updates", check.worldUpdates},
        {"return_tick", check.returnTick}, {"return_update", check.returnUpdate}, {"catch_tick", check.catchTick},
        {"catch_speed", check.catchSpeed}, {"equipped", equipped}};
    { std::ofstream file(output / "boomerang.json"); file << report.dump(2) << '\n'; }
    if (!passed) Fail("boomerang launch/return/moving catch incomplete: " + report.dump());
}

void PlaceAtKokiriCounter(PlayState* play) {
    auto* player = GET_PLAYER(play);
    for (auto* actor = play->actorCtx.actorLists[ACTORCAT_NPC].head; actor; actor = actor->next) {
        if (actor->id != ACTOR_EN_OSSAN || actor->params != OSSAN_TYPE_KOKIRI || !actor->update || !actor->draw) continue;
        const s16 facing = actor->shape.rot.y;
        auto pos = actor->world.pos;
        pos.x += 70.0f * Math_SinS(facing);
        pos.z += 70.0f * Math_CosS(facing);
        pos.y += 40.0f;
        CollisionPoly* floor = nullptr;
        s32 bgId = BGCHECK_SCENE;
        pos.y = BgCheck_EntityRaycastFloor5(play, &play->colCtx, &floor, &bgId, &player->actor, &pos);
        if (!floor || bgId != BGCHECK_SCENE || std::abs(pos.y - actor->world.pos.y) > 50.0f) break;
        shopPurchase.keeper = actor;
        player->actor.world.pos = player->actor.prevPos = player->actor.home.pos = pos;
        player->yaw = player->actor.shape.rot.y = player->actor.world.rot.y = facing + 0x8000;
        Camera_InitPlayerSettings(GET_ACTIVE_CAM(play), player);
        return;
    }
    Fail("fixture could not find a walkable spot at the Kokiri counter");
}

struct MilkCheck {
    bool enabled = false, drinking = false;
    int health = 0, item = ITEM_MILK_BOTTLE;
    unsigned sips = 0, fills = 0, changes = 0, voices = 0, breaths = 0, heals = 0;
    uint64_t firstQ = 0, secondQ = 0, lastVoiceQ = 0;
    int voiceOffset = 0;
} milk;

void SetupMilk(PlayState* play) {
    milk.enabled = fixture.value("check_milk", false);
    if (!milk.enabled) return;
    milk.voiceOffset = GET_PLAYER(play)->ageProperties->unk_92;
    gSaveContext.healthCapacity = 14 * FULL_HEART_HEALTH;
    milk.health = gSaveContext.health = 4 * FULL_HEART_HEALTH;
    gSaveContext.inventory.items[SLOT_BOTTLE_1] = gSaveContext.equips.buttonItems[1] = ITEM_MILK_BOTTLE;
    gSaveContext.equips.cButtonSlots[0] = SLOT_BOTTLE_1;
}

void ObserveMilkPlayer(const char* site, PlayState* play) {
    if (!milk.enabled || !measuring) return;
    const bool world = !std::strcmp(site, "actor.update.end");
    if (!world && std::strcmp(site, "player_step.end")) return;
    auto* player = GET_PLAYER(play);
    const bool drinking = !std::strcmp(NativeSimTest_PlayerActionName(player), "Player_Action_8084EAC0");
    if (drinking && !milk.drinking) {
        if (++milk.sips > 2) Fail("unexpected third milk action");
        const uint64_t now = tick * 6 + (world ? 0 : PlayerTemporal_Observe().start % 6);
        (milk.sips == 1 ? milk.firstQ : milk.secondQ) = now;
        milk.lastVoiceQ = 0;
    }
    milk.drinking = drinking;
    const int item = gSaveContext.inventory.items[SLOT_BOTTLE_1];
    if (item != milk.item) {
        ++milk.changes;
        if (!drinking || milk.changes != milk.sips || item != (milk.changes == 1 ? ITEM_MILK_HALF : ITEM_BOTTLE) ||
            gSaveContext.equips.buttonItems[1] != item || gSaveContext.healthAccumulator != 0 ||
            gSaveContext.health != (4 + 5 * milk.sips) * FULL_HEART_HEALTH)
            Fail("milk did not heal five hearts before changing the bottle");
        milk.item = item;
    }
}

void ObserveMilkBoundary() {
    if (!milk.enabled || milk.health == gSaveContext.health) return;
    if (gSaveContext.health != milk.health + 4 || !milk.drinking) Fail("milk healing changed outside its world tick");
    milk.health = gSaveContext.health;
    ++milk.heals;
}

void ObserveMilkSound(uint32_t value) {
    if (value == NA_SE_VO_LI_DRINK - SFX_FLAG + milk.voiceOffset) {
        const auto t = PlayerTemporal_Observe();
        const uint64_t now = tick * 6 + (t.high ? t.start % 6 : 0);
        if (!milk.drinking || (milk.lastVoiceQ && now != milk.lastVoiceQ + 6))
            Fail("drink voice refresh did not follow the 50 ms interval");
        if (!milk.lastVoiceQ) ++milk.fills;
        milk.lastVoiceQ = now;
        ++milk.voices;
    } else if (value == NA_SE_VO_LI_BREATH_DRINK + milk.voiceOffset) {
        if (++milk.breaths != milk.changes) Fail("milk breath did not follow one bottle change");
    }
}

void FinishMilk(PlayState* play) {
    if (!milk.enabled) return;
    const bool high = fixture.at("player_hz") == 120;
    const auto* action = NativeSimTest_PlayerActionName(GET_PLAYER(play));
    const bool passed = milk.sips == 2 && milk.fills == 2 && milk.changes == 2 && milk.item == ITEM_BOTTLE &&
        milk.heals == 40 && milk.health == gSaveContext.healthCapacity && milk.voices == 40 && milk.breaths == 2 &&
        milk.firstQ == (high ? 61 : 66) && milk.secondQ == (high ? 903 : 906) &&
        (!high || nextFrameResponses.size() == 2) && !Player_InCsMode(play) && !std::strcmp(action, "Player_Action_Idle");
    const json report = {{"passed", passed}, {"first_q", milk.firstQ}, {"second_q", milk.secondQ},
        {"sips", milk.sips}, {"fills", milk.fills}, {"changes", milk.changes}, {"item", milk.item},
        {"healing_ticks", milk.heals}, {"health", milk.health}, {"voice_requests", milk.voices},
        {"breaths", milk.breaths}, {"action", action}};
    { std::ofstream file(output / "milk.json"); file << report.dump(2) << '\n'; }
    if (!passed) Fail("milk consumption incomplete: " + report.dump());
}

struct RutoSwitchCheck {
    bool active = false;
    uint64_t lifted = 0, released = 0, weighted = 0, through = 0;
    Vec3f pos{};
    Vec3f eye{}, arrival{};
    float travel = 0;
} rutoSwitch;

void CheckRutoSwitch(PlayState* play, bool finish) {
    auto& c = rutoSwitch;
    if (!c.active) return;
    auto* p = GET_PLAYER(play);
    for (Actor* a = play->actorCtx.actorLists[ACTORCAT_NPC].head; a; a = a->next) {
        if (a->id != ACTOR_EN_RU1 || !a->update) continue;
        c.pos = a->world.pos;
        if (!c.lifted && p->heldActor == a && a->parent == &p->actor) c.lifted = tick + 1;
        if (c.lifted && !c.released && !a->parent && !p->heldActor) c.released = tick + 1;
        if (c.released && !c.weighted && !a->parent && (a->bgCheckFlags & BGCHECKFLAG_GROUND) &&
            a->floorBgId != BGCHECK_SCENE && p->actor.floorBgId != a->floorBgId && Flags_GetSwitch(play, 0x38)) {
            auto* floor = DynaPoly_GetActor(&play->colCtx, a->floorBgId);
            if (floor && floor->actor.id == ACTOR_BG_BDAN_SWITCH && ((floor->actor.params >> 8) & 63) == 0x38)
                c.weighted = tick + 1;
        }
    }
    if (c.weighted == tick + 1) c.eye = play->mainCamera.eye;
    if (c.weighted && play->activeCamera == CAM_ID_MAIN && !Player_InCsMode(play)) {
        if (play->roomCtx.curRoom.num == 7 && PlayerCamera_ProfileRejection(play))
            c.travel = std::max(c.travel, Math_Vec3f_DistXYZ(&c.eye, &GET_ACTIVE_CAM(play)->eye));
    }
    if (!c.through && play->roomCtx.curRoom.num == 10 && play->roomCtx.prevRoom.num == -1 &&
        !play->roomCtx.status && !Player_InCsMode(play)) {
        c.through = tick + 1;
        c.arrival = p->actor.world.pos;
    }
    if (!finish) return;
    const auto& pos = p->actor.world.pos;
    json report = {{"lift", c.lifted}, {"release", c.released}, {"weighted", c.weighted}, {"through", c.through},
                   {"eye_travel", c.travel}, {"walk", Math_Vec3f_DistXZ(&c.arrival, &p->actor.world.pos)},
                   {"ruto", {c.pos.x,c.pos.y,c.pos.z}}, {"link", {pos.x,pos.y,pos.z}}, {"room", play->roomCtx.curRoom.num}};
    std::ofstream(output / "ruto-switch.json") << report.dump();
    if (!c.lifted || c.released <= c.lifted || c.weighted < c.released || c.through <= c.weighted ||
        p->heldActor || play->roomCtx.curRoom.num != 10 || PlayerTemporal_RateStatus().effective != 120 ||
        c.through > 500 || Math_Vec3f_DistXZ(&c.arrival, &p->actor.world.pos) < 10)
        Fail("Ruto switch incomplete " + report.dump());
}

struct RutoCarryCheck {
    bool cross = false;
    uint64_t identity = 0, arrival = 0, lost = 0;
    bool enabled = false;
    uint64_t talked = 0, sitting = 0, lifted = 0, released = 0, liftedAgain = 0, held = 0;
} rutoCarry;

void ObserveRutoCarry(PlayState* play) {
    auto& c = rutoCarry;
    if (!c.enabled) return;
    const auto frame = tick + 1;
    if (c.cross && c.liftedAgain) {
        auto* p = GET_PLAYER(play);
        const auto id = actorIds.find(p->heldActor);
        if (id == actorIds.end() || id->second != c.identity || p->heldActor->parent != &p->actor)
            ++c.lost;
        if (!c.arrival && play->roomCtx.curRoom.num == 14 && play->roomCtx.prevRoom.num == -1 &&
            play->roomCtx.status == 0 && !Player_InCsMode(play)) c.arrival = frame;
    }
    if (!c.talked && Flags_GetInfTable(INFTABLE_RUTO_IN_JJ_TALK_FIRST_TIME)) c.talked = frame;
    if (!c.sitting && Flags_GetInfTable(INFTABLE_143)) c.sitting = frame;
    auto* player = GET_PLAYER(play);
    for (auto* a = play->actorCtx.actorLists[ACTORCAT_NPC].head; a; a = a->next) {
        if (a->id != ACTOR_EN_RU1 || !a->update) continue;
        if (player->heldActor == a && a->parent == &player->actor) {
            if (!c.lifted) c.lifted = frame;
            if (c.released && !c.liftedAgain) {
                c.liftedAgain = frame;
                if (c.cross && actorIds.count(a)) c.identity = actorIds.at(a);
            }
            ++c.held;
        } else if (c.lifted && !c.released && !a->parent && !player->heldActor) {
            c.released = frame;
        }
    }
}

void FinishRutoCarry(PlayState* play) {
    const auto& c = rutoCarry;
    if (!c.enabled) return;
    auto* p = GET_PLAYER(play);
    const bool crossed = c.identity && !c.lost && c.arrival > c.liftedAgain && play->roomCtx.curRoom.num == 14;
    const bool pass = (!c.cross || crossed) && c.talked && c.sitting > c.talked && c.lifted > c.sitting && c.released > c.lifted &&
        c.liftedAgain > c.released && c.held > 20 && p->heldActor && p->heldActor->id == ACTOR_EN_RU1 &&
        p->heldActor->parent == &p->actor && (p->stateFlags1 & PLAYER_STATE1_CARRYING_ACTOR);
    json report = {{"passed", pass}, {"talked", c.talked}, {"sitting", c.sitting},
        {"lift", c.lifted}, {"release", c.released}, {"second_lift", c.liftedAgain}, {"held_ticks", c.held},
        {"text", play->msgCtx.textId}, {"action", NativeSimTest_PlayerActionName(p)}};
    if (c.cross) report.update({{"arrival", c.arrival}, {"lost", c.lost}, {"room", play->roomCtx.curRoom.num},
                                {"identity", c.identity}, {"position", Vec(p->actor.world.pos)}});
    std::ofstream(output / "ruto-carry.json") << report.dump(2);
    if (!pass) Fail("Ruto carry incomplete " + report.dump());
}

struct LensCheck {
    bool enabled = false, active = false;
    bool reachedWhileActive = false;
    int magic = 0, toggles = 0;
    uint64_t on = 0, off = 0;
    Vec3f goal{}, eye{};
    float travel = 0;
} lensCheck;

void ObserveLens(const char* site, PlayState* play) {
    auto& c = lensCheck;
    if (!c.enabled || !measuring) return;
    const bool world = !std::strcmp(site, "actor.update.end");
    if (!world && std::strcmp(site, "player_step.end")) return;
    if (c.active != bool(play->actorCtx.lensActive)) {
        c.active = play->actorCtx.lensActive;
        ++c.toggles;
        (c.active ? c.on : c.off) = tick * 6 + (world ? 0 : PlayerTemporal_Observe().start % 6);
    }
    if (world && c.active && play->activeCamera == CAM_ID_MAIN) {
        c.travel = std::max(c.travel, Math_Vec3f_DistXYZ(&c.eye, &play->mainCamera.eye));
        const auto& pos = GET_PLAYER(play)->actor.world.pos;
        c.reachedWhileActive |= std::hypot(pos.x - c.goal.x, pos.z - c.goal.z) <= 25;
    }
}

void FinishLens(PlayState* play) {
    const auto& c = lensCheck;
    if (!c.enabled) return;
    const auto& pos = GET_PLAYER(play)->actor.world.pos;
    const int cost = c.magic - gSaveContext.magic;
    json report = {{"on", c.on}, {"off", c.off}, {"changes", c.toggles}, {"spent", cost},
                   {"pos", {pos.x, pos.y, pos.z}}, {"eye", c.travel}};
    std::ofstream(output / "lens.json") << report.dump();
    if (c.on != 7 || c.off != 607 || c.toggles != 2 || play->actorCtx.lensActive || cost != 1 || !c.reachedWhileActive ||
        std::hypot(pos.x - c.goal.x, pos.z - c.goal.z) > 25 || PlayerTemporal_RateStatus().effective != 120)
        Fail("Lens traversal incomplete " + report.dump());
}

struct PedestalCheck {
    bool enabled = false, child = false;
    uint64_t arrival = 0, ready = 0;
    Vec3f start{}, eye{};
    float travel = 0;
} pedestal;

void CheckPedestal(PlayState* play, bool finish) {
    auto& c = pedestal;
    if (!c.enabled) return;
    auto* p = GET_PLAYER(play);
    if (c.arrival && !c.ready && !play->transitionMode && !Player_InCsMode(play) &&
        play->activeCamera == CAM_ID_MAIN && !std::strcmp(NativeSimTest_PlayerActionName(p), "Player_Action_Idle")) {
        c.ready = tick + 1;
        c.start = p->actor.world.pos;
        c.eye = play->mainCamera.eye;
    }
    if (c.ready && play->activeCamera == CAM_ID_MAIN)
        c.travel = std::max(c.travel, Math_Vec3f_DistXYZ(&c.eye, &play->mainCamera.eye));
    if (!finish) return;
    const float walk = Math_Vec3f_DistXZ(&c.start, &p->actor.world.pos);
    const auto& items = gSaveContext.equips.buttonItems;
    json result = {{"arrival", c.arrival}, {"ready", c.ready}, {"age", gSaveContext.linkAge},
                   {"b", items[0]}, {"c_left", items[1]}, {"walk", walk}, {"eye", c.travel},
                   {"action", NativeSimTest_PlayerActionName(p)}, {"scene", play->sceneNum}};
    std::ofstream(output / "pedestal.json") << result.dump();
    if (!c.arrival || c.ready <= c.arrival || c.ready > 420 || walk < 10 || bool(LINK_IS_CHILD) == c.child ||
        play->sceneNum != SCENE_TEMPLE_OF_TIME || PlayerTemporal_RateStatus().effective != 120 ||
        items[0] != (c.child ? ITEM_SWORD_MASTER : ITEM_SWORD_KOKIRI) ||
        CUR_EQUIP_VALUE(EQUIP_TYPE_SWORD) != (c.child ? EQUIP_VALUE_SWORD_MASTER : EQUIP_VALUE_SWORD_KOKIRI) ||
        items[1] != (c.child ? ITEM_BOW : ITEM_SLINGSHOT)) Fail("Age handoff incomplete " + result.dump());
}

struct CourtyardCheck {
    bool active = false;
    uint64_t caught = 0, arrival = 0, ready = 0;
    Vec3f start{};
    Vec3f eye{};
    float travel = 0;
} courtyard;

void CheckCourtyard(PlayState* play, bool finish) {
    auto& c = courtyard;
    if (!c.active) return;
    auto& pos = GET_PLAYER(play)->actor.world.pos;
    if (!c.caught && Flags_GetEventChkInf(EVENTCHKINF_CAUGHT_BY_CASTLE_GUARDS)) c.caught = tick + 1;
    if (c.arrival && !c.ready && play->sceneNum == SCENE_HYRULE_CASTLE && !play->transitionMode &&
        !Player_InCsMode(play) && play->activeCamera == CAM_ID_MAIN &&
        !std::strcmp(NativeSimTest_PlayerActionName(GET_PLAYER(play)), "Player_Action_Idle")) {
        c.ready = tick + 1;
        c.start = pos;
        c.eye = GET_ACTIVE_CAM(play)->eye;
    }
    if (c.ready && play->activeCamera == CAM_ID_MAIN)
        c.travel = std::max(c.travel, Math_Vec3f_DistXYZ(&c.eye, &GET_ACTIVE_CAM(play)->eye));
    if (!finish) return;
    float distance = Math_Vec3f_DistXZ(&c.start, &pos);
    json result = {{"caught", c.caught}, {"arrival", c.arrival}, {"ready", c.ready}, {"distance", distance},
                   {"eye_travel", c.travel},
                   {"scene", play->sceneNum}, {"camera", GET_ACTIVE_CAM(play)->camDataIdx},
                   {"pos", {pos.x, pos.y, pos.z}}, {"vy", GET_PLAYER(play)->actor.velocity.y}};
    std::ofstream(output / "courtyard.json") << result.dump();
    if (!c.caught || c.arrival <= c.caught || c.ready <= c.arrival || c.ready > 240 || distance < 10 ||
        c.travel <= 1 || Player_InCsMode(play) || PlayerTemporal_RateStatus().effective != fixture.value("player_hz", 20))
        Fail("Courtyard capture or control recovery incomplete " + result.dump());
}

struct JabuEntryCheck {
    bool enabled = false;
    uint64_t pourQ = 0, drops = 0, offered = 0, arrival = 0, ready = 0, stepsAtReady = 0;
} jabuEntry;

void SetupJabuEntry(PlayState* play) {
    if (!fixture.value("check_jabu_entry", false)) return;
    if (play->sceneNum != SCENE_ZORAS_FOUNTAIN || !LINK_IS_CHILD ||
        Flags_GetEventChkInf(EVENTCHKINF_OFFERED_FISH_TO_JABU_JABU))
        Fail("requires child at fountain before feeding");
    jabuEntry.enabled = true;
    gSaveContext.inventory.items[SLOT_BOTTLE_1] = ITEM_FISH;
    gSaveContext.equips.buttonItems[1] = ITEM_FISH;
    gSaveContext.equips.cButtonSlots[0] = SLOT_BOTTLE_1;
}

void ObserveJabuEntry(PlayState* play) {
    auto& j = jabuEntry;
    if (!j.enabled) return;
    if (!j.offered && Flags_GetEventChkInf(EVENTCHKINF_OFFERED_FISH_TO_JABU_JABU)) j.offered = tick + 1;
    if (j.arrival && !j.ready && play->sceneNum == SCENE_JABU_JABU && play->csCtx.state == 0 &&
        play->transitionMode == 0 && play->activeCamera == CAM_ID_MAIN && !Player_InCsMode(play) &&
        !std::strcmp(NativeSimTest_PlayerActionName(GET_PLAYER(play)), "Player_Action_Idle")) {
        j.ready = tick + 1;
        j.stepsAtReady = highSteps;
    }
}

void FinishJabuEntry(PlayState* play) {
    const auto& j = jabuEntry;
    if (!j.enabled) return;
    const bool high = fixture.value("player_hz", 20) == 120;
    const bool empty = gSaveContext.inventory.items[SLOT_BOTTLE_1] == ITEM_BOTTLE &&
        gSaveContext.equips.buttonItems[1] == ITEM_BOTTLE && gSaveContext.equips.cButtonSlots[0] == SLOT_BOTTLE_1;
    const bool passed = j.pourQ && j.drops == 1 && empty && j.offered > j.pourQ / 6 &&
        j.arrival > j.offered && j.ready >= j.arrival && play->sceneNum == SCENE_JABU_JABU &&
        Flags_GetEventChkInf(EVENTCHKINF_OFFERED_FISH_TO_JABU_JABU) && (!high || highSteps > j.stepsAtReady);
    const json report = {{"passed", passed}, {"pour_q", j.pourQ}, {"drops", j.drops}, {"empty", empty},
        {"offered", j.offered}, {"arrival", j.arrival}, {"ready", j.ready}, {"scene", play->sceneNum},
        {"action", NativeSimTest_PlayerActionName(GET_PLAYER(play))}, {"high_steps_after_idle", highSteps - j.stepsAtReady}};
    std::ofstream(output / "jabu-entry.json") << report.dump(2);
    if (!passed) Fail("Jabu entry incomplete " + report.dump());
}

struct BottleFishCheck {
    bool enabled = false;
    Actor* source = nullptr;
    Actor* dropped = nullptr;
    uint64_t swingQ = 0, catchQ = 0, messageTick = 0, readyTick = 0, pourQ = 0, releaseQ = 0;
    unsigned offers = 0, handoffs = 0, changes = 0, drops = 0, dropUpdates = 0;
    uint64_t scoopQ = 0;
    float beforeFrame = 0, catchFrame = 0, releaseFrame = 0;
    int item = ITEM_BOTTLE;
} bottleFish;

void SetupBottleFish(PlayState* play) {
    auto& c = bottleFish;
    c.enabled = fixture.value("check_bottle_fish", false);
    if (!c.enabled) return;
    const auto& pos = GET_PLAYER(play)->actor.world.pos;
    if (motionEffectChecks.kind != "scoop" || gSaveContext.inventory.items[SLOT_BOTTLE_1] != ITEM_BOTTLE)
        Fail("fish catch requires the shoreline scoop setup");
    c.source = Actor_Spawn(&play->actorCtx, play, ACTOR_EN_FISH, pos.x, pos.y + 10.0f, pos.z + 16.0f,
                           0, 0, 0, FISH_SWIMMING_UNIQUE);
    if (!c.source || !c.source->update) Fail("shoreline fish failed to spawn");
}

void ObserveBottleFishPlayer(const char* site, PlayState* play) {
    if (jabuEntry.enabled && measuring && !jabuEntry.pourQ &&
        (!std::strcmp(site, "actor.update.end") || !std::strcmp(site, "player_step.end")) &&
        play->isPlayerDroppingFish(play))
        jabuEntry.pourQ = tick * 6 + (!std::strcmp(site, "actor.update.end") ? 0 : PlayerTemporal_Observe().start % 6);
    auto& c = bottleFish;
    if (!c.enabled || !measuring) return;
    auto* p = GET_PLAYER(play);
    if (!std::strcmp(site, "actor.update.begin") || !std::strcmp(site, "player_step.begin")) {
        c.beforeFrame = p->skelAnime.curFrame;
        return;
    }
    const bool world = !std::strcmp(site, "actor.update.end");
    if (!world && std::strcmp(site, "player_step.end")) return;
    const uint64_t now = tick * 6 + (world ? 0 : PlayerTemporal_Observe().start % 6);
    const auto* action = NativeSimTest_PlayerActionName(p);
    const bool swing = !std::strcmp(action, "Player_Action_SwingBottle");
    const bool pour = !std::strcmp(action, "Player_Action_8084EFC0");
    if (swing && !c.swingQ) c.swingQ = now;
    if (pour && !c.pourQ) c.pourQ = now;
    const int item = gSaveContext.inventory.items[SLOT_BOTTLE_1];
    if (item == c.item) return;
    if (gSaveContext.equips.buttonItems[1] != item || gSaveContext.equips.cButtonSlots[0] != SLOT_BOTTLE_1)
        Fail("fish bottle and C-left diverged");
    c.item = item;
    if (++c.changes == 1 && item == ITEM_FISH && swing && c.source && c.source->parent == &p->actor) {
        // SwingBottle selects the catch clip immediately. Recover the triggering
        // frame from the outgoing water swing, which advances one frame per 50 ms.
        const auto time = PlayerTemporal_Observe();
        c.catchFrame = c.beforeFrame + (time.high ? (time.end - time.start) / 6.0f : 1.0f);
        // This fish is already in range. Require the first authored frame,
        // independently of how the gameplay code rounds fractional frames.
        if (!c.offers || now != c.swingQ + 30 || c.scoopQ != now || std::abs(c.catchFrame - 5.0f) > 0.00001f)
            Fail("fish or scoop sound missed the 250 ms opening: swing=" + std::to_string(c.swingQ) +
                 " sound=" + std::to_string(c.scoopQ) + " catch=" + std::to_string(now));
        c.catchQ = now;
    } else if (c.changes == 2 && item == ITEM_BOTTLE && pour && c.readyTick && c.drops == 1) {
        c.releaseFrame = p->skelAnime.curFrame;
        if (c.beforeFrame >= 76.0f || c.releaseFrame < 76.0f) Fail("fish release missed frame 76");
        c.releaseQ = now;
    } else Fail("unexpected fish bottle inventory transition");
}

void ObserveBottleFishBoundary(PlayState* play) {
    auto& c = bottleFish;
    if (!c.enabled) return;
    const auto state = Message_GetState(&play->msgCtx);
    if (play->msgCtx.textId == 0x47 && state == TEXT_STATE_DONE && !c.messageTick) c.messageTick = tick + 1;
    if (c.messageTick && !c.readyTick && state == TEXT_STATE_NONE && !Player_InCsMode(play) &&
        !std::strcmp(NativeSimTest_PlayerActionName(GET_PLAYER(play)), "Player_Action_Idle"))
        c.readyTick = tick + 1;
}

void FinishBottleFish(PlayState* play) {
    const auto& c = bottleFish;
    if (!c.enabled) return;
    const auto* action = NativeSimTest_PlayerActionName(GET_PLAYER(play));
    const bool high = fixture.at("player_hz") == 120;
    const bool passed = c.swingQ && c.catchQ > c.swingQ && c.handoffs == 1 && !c.source &&
        c.pourQ == (high ? 1621 : 1626) && (!high || nextFrameResponses.size() == 2) &&
        c.messageTick && c.readyTick > c.messageTick && c.pourQ >= c.readyTick * 6 && c.releaseQ > c.pourQ &&
        c.drops == 1 && c.dropUpdates && c.changes == 2 && c.item == ITEM_BOTTLE &&
        gSaveContext.equips.buttonItems[1] == ITEM_BOTTLE && !Player_InCsMode(play) &&
        Message_GetState(&play->msgCtx) == TEXT_STATE_NONE && !std::strcmp(action, "Player_Action_Idle");
    const json report = {{"passed", passed}, {"offers", c.offers}, {"swing_q", c.swingQ}, {"catch_q", c.catchQ},
        {"catch_frame", c.catchFrame}, {"scoop_q", c.scoopQ}, {"handoffs", c.handoffs}, {"source_removed", !c.source},
        {"message_tick", c.messageTick}, {"ready_tick", c.readyTick}, {"pour_q", c.pourQ},
        {"release_q", c.releaseQ}, {"release_frame", c.releaseFrame}, {"drops", c.drops},
        {"drop_updates", c.dropUpdates}, {"changes", c.changes}, {"item", c.item}, {"action", action},
        {"message", play->msgCtx.textId}, {"state", Message_GetState(&play->msgCtx)}};
    { std::ofstream file(output / "bottle-fish.json"); file << report.dump(2) << '\n'; }
    if (!passed) Fail("bottle catch/release incomplete: " + report.dump());
}

void FaceExchangeActor(PlayState* play, Actor* actor) {
    auto* player = GET_PLAYER(play);
    const auto yaw = actor->shape.rot.y;
    auto pos = actor->world.pos;
    pos.x += Math_SinS(yaw) * 40.0f;
    pos.z += Math_CosS(yaw) * 40.0f;
    player->actor.world.pos = player->actor.prevPos = player->actor.home.pos = pos;
    player->yaw = player->actor.shape.rot.y = player->actor.world.rot.y = yaw - 0x8000;
    Camera_InitPlayerSettings(GET_ACTIVE_CAM(play), player);
}

struct GateLetterCheck {
    Actor* guard = nullptr;
    unsigned updates = 0, events = 0, advances = 0;
    uint64_t exchange = UINT64_MAX, accepted = 0, opened = 0, completed = 0, recovered = 0;
} gateLetter;

Actor* TrailGate(PlayState* play) {
    for (auto* a = play->actorCtx.actorLists[ACTORCAT_ITEMACTION].head; a; a = a->next)
        if (a->id == ACTOR_BG_GATE_SHUTTER && a->update) return a;
    return nullptr;
}

void PlaceAtGuard(PlayState* play) {
    auto* gate = TrailGate(play);
    if (!gate || gate->world.pos.x < 80 || Flags_GetInfTable(INFTABLE_SHOWED_ZELDAS_LETTER_TO_GATE_GUARD)) {
        Fail("requires closed Death Mountain gate");
        return;
    }
    Flags_SetEventChkInf(EVENTCHKINF_OBTAINED_ZELDAS_LETTER);
    for (auto* a = play->actorCtx.actorLists[ACTORCAT_NPC].head; a; a = a->next) {
        if (a->id != ACTOR_EN_HEISHI2 || (a->params & 0xff) != 5 || !a->update) continue;
        gateLetter.guard = a;
        FaceExchangeActor(play, a);
        return;
    }
    Fail("missing Kakariko gate guard");
}

void ObserveGateLetter(PlayState* play) {
    auto& g = gateLetter;
    if (!g.guard) return;
    auto* gate = TrailGate(play);
    const auto frame = tick + 1;
    const auto state = Message_GetState(&play->msgCtx);
    if (!g.accepted && state != TEXT_STATE_NONE && play->msgCtx.textId == 0x2010) g.accepted = frame;
    if (!g.opened && gate && gate->world.pos.x <= -89) g.opened = frame;
    if (!g.completed && Flags_GetInfTable(INFTABLE_SHOWED_ZELDAS_LETTER_TO_GATE_GUARD)) g.completed = frame;
    if (g.completed && !g.recovered && state == TEXT_STATE_NONE && !Player_InCsMode(play) &&
        !(GET_PLAYER(play)->stateFlags1 & PLAYER_STATE1_TALKING)) g.recovered = frame;
}

void FinishGateLetter(PlayState* play) {
    const auto& g = gateLetter;
    if (!g.guard) return;
    auto* gate = TrailGate(play);
    const bool passed = g.exchange == (fixture.value("player_hz", 20) == 120 ? 61 : 66) &&
        g.accepted && g.opened > g.accepted && g.completed > g.opened && g.recovered >= g.completed &&
        INV_CONTENT(ITEM_LETTER_ZELDA) == ITEM_LETTER_ZELDA && gate && gate->world.pos.x <= -89 &&
        Flags_GetInfTable(INFTABLE_SHOWED_ZELDAS_LETTER_TO_GATE_GUARD);
    const json result = {{"passed", passed}, {"exchange_q", g.exchange}, {"accepted", g.accepted},
        {"guard_updates", g.updates}, {"events", g.events}, {"advances", g.advances},
        {"state", Message_GetState(&play->msgCtx)}, {"mode", play->msgCtx.msgMode},
        {"opened", g.opened}, {"completed", g.completed}, {"recovered", g.recovered},
        {"text", play->msgCtx.textId}, {"action", NativeSimTest_PlayerActionName(GET_PLAYER(play))}};
    std::ofstream(output / "gate-letter.json") << result.dump(2);
    if (!passed) Fail("gate exchange incomplete " + result.dump());
}

void PlaceAtAnju(PlayState* play) {
    anju.wrong = fixture.at("anju_trade") == "wrong";
    anju.decline = fixture.at("anju_trade") == "decline";
    Flags_SetItemGetInf(ITEMGETINF_2C); // Received the Pocket Egg.
    if (!anju.wrong) Flags_SetEventChkInf(EVENTCHKINF_TALON_WOKEN_IN_KAKARIKO);
    for (auto* actor = play->actorCtx.actorLists[ACTORCAT_NPC].head; actor; actor = actor->next) {
        if (actor->id != ACTOR_EN_NIW_LADY || !actor->update || !actor->draw) continue;
        anju.npc = actor;
        FaceExchangeActor(play, actor);
        return;
    }
    Fail("Kakariko trade requires the live Cucco Lady");
}

void SetupAnjuTrade(PlayState* play) {
    if (!anju.npc) return;
    const auto* player = GET_PLAYER(play);
    if (player->talkActor != anju.npc || player->exchangeItemId != EXCH_ITEM_POCKET_CUCCO ||
        Flags_GetItemGetInf(ITEMGETINF_2E))
        Fail("Anju did not offer a fresh Pocket Cucco exchange: " +
             json({{"cs", play->csCtx.state}, {"distance", anju.npc->xzDistToPlayer},
                   {"offered", player->exchangeItemId}, {"done", Flags_GetItemGetInf(ITEMGETINF_2E)}}).dump());
    anju.item = anju.initialItem();
    INV_CONTENT(ITEM_POCKET_EGG) = anju.item;
    gSaveContext.equips.buttonItems[1] = anju.item;
    gSaveContext.equips.cButtonSlots[0] = SLOT_TRADE_ADULT;
}

void ObserveExchangePlayer(const char* site, PlayState* play) {
    if ((!anju.npc && !gateLetter.guard) || !measuring) return;
    const bool world = !std::strcmp(site, "actor.update.end");
    if (!world && std::strcmp(site, "player_step.end")) return;
    auto* player = GET_PLAYER(play);
    const uint64_t now = tick * 6 + (world ? 0 : PlayerTemporal_Observe().start % 6);
    const char* action = NativeSimTest_PlayerActionName(player);
    const bool exchange = !std::strcmp(action, "Player_Action_ExchangeItem");
    if (gateLetter.guard) {
        if (exchange && gateLetter.exchange == UINT64_MAX && player->talkActor == gateLetter.guard &&
            player->exchangeItemId == EXCH_ITEM_LETTER_ZELDA) gateLetter.exchange = now;
        return;
    }
    if (anju.exchangeQ == UINT64_MAX && exchange) {
        if (player->talkActor != anju.npc ||
            player->exchangeItemId != (anju.wrong ? EXCH_ITEM_POCKET_EGG : EXCH_ITEM_POCKET_CUCCO))
            Fail("exchange started without the intended actor and item");
        anju.exchangeQ = now;
    }
    if (exchange && player->av2.actionVar2 == 1 && anju.textQ == UINT64_MAX) anju.textQ = now;
    if (anju.prompt && anju.receiveQ == UINT64_MAX && !std::strcmp(action, "Player_Action_WaitForPutAway") &&
        player->getItemId == GI_COJIRO)
        anju.receiveQ = now;
    const int item = INV_CONTENT(ITEM_POCKET_EGG);
    if (item != anju.item) {
        if (anju.wrong || anju.decline || item != ITEM_COJIRO || !anju.prompt)
            Fail("unexpected adult trade inventory change");
        anju.item = item;
        ++anju.inventoryChanges;
        anju.grant = tick + 1;
        anju.grantQ = now;
    }
}

void ObserveAnjuBoundary(PlayState* play) {
    if (!anju.npc) return;
    const auto frame = tick + 1;
    const auto state = Message_GetState(&play->msgCtx);
    if (play->msgCtx.textId == 0x5043 && state == TEXT_STATE_DONE_HAS_NEXT && !anju.introduction)
        anju.introduction = frame;
    if (state == TEXT_STATE_CHOICE && !anju.prompt) {
        anju.choiceText = play->msgCtx.textId;
        anju.prompt = frame;
    }
    if (state != TEXT_STATE_NONE && play->msgCtx.textId == (anju.wrong ? 0xCF : 0x5045) && !anju.refusal)
        anju.refusal = frame;
    if (Flags_GetItemGetInf(ITEMGETINF_2E)) {
        if (!anju.grant) Fail("adult trade completion flag preceded the grant");
        if (!anju.completion) anju.completion = frame;
    } else if (anju.completion) Fail("adult trade lost its completion flag");
    if ((anju.completion || anju.refusal) && state == TEXT_STATE_NONE && !Player_InCsMode(play) &&
        !(GET_PLAYER(play)->stateFlags1 & (PLAYER_STATE1_GETTING_ITEM | PLAYER_STATE1_TALKING)) && !anju.recovery)
        anju.recovery = frame;
}

void FinishAnjuTrade(PlayState* play) {
    if (!anju.npc) return;
    const bool accept = !anju.wrong && !anju.decline;
    const int expected = accept ? ITEM_COJIRO : anju.initialItem();
    const bool passed = anju.exchangeQ == (fixture.value("player_hz", 20) == 120 ? 61 : 66) &&
        anju.textQ == anju.exchangeQ + (anju.wrong ? 26 : 32) * 6 &&
        (accept ? anju.receiveQ != UINT64_MAX && anju.grantQ == anju.receiveQ + 22 * 6 :
                  anju.receiveQ == UINT64_MAX && anju.grantQ == UINT64_MAX) &&
        anju.requests == (anju.wrong ? 0 : 1) &&
        (anju.wrong ? !anju.introduction && !anju.prompt :
                      anju.introduction && anju.prompt > anju.introduction && anju.choiceText == 0x5044) &&
        anju.handoffs == unsigned(accept) && anju.inventoryChanges == unsigned(accept) &&
        INV_CONTENT(ITEM_POCKET_EGG) == expected && gSaveContext.equips.buttonItems[1] == expected &&
        (accept ? !anju.refusal && anju.grant > anju.prompt && anju.completion > anju.grant &&
                      anju.recovery > anju.completion :
                  !anju.completion && anju.refusal > anju.prompt && anju.recovery > anju.refusal) &&
        !Player_InCsMode(play) && Message_GetState(&play->msgCtx) == TEXT_STATE_NONE;
    const json report = {{"passed", passed}, {"exchange_q", anju.exchangeQ}, {"requests", anju.requests},
        {"text_q", anju.textQ}, {"receive_q", anju.receiveQ == UINT64_MAX ? json(nullptr) : json(anju.receiveQ)},
        {"grant_q", anju.grantQ == UINT64_MAX ? json(nullptr) : json(anju.grantQ)},
        {"introduction_tick", anju.introduction}, {"choice_text", anju.choiceText},
        {"choice_tick", anju.prompt}, {"refusal_tick", anju.refusal}, {"item_handoffs", anju.handoffs},
        {"inventory_changes", anju.inventoryChanges}, {"grant_tick", anju.grant}, {"completion_tick", anju.completion},
        {"recovery_tick", anju.recovery}, {"item", INV_CONTENT(ITEM_POCKET_EGG)},
        {"c_left", gSaveContext.equips.buttonItems[1]}, {"text_id", play->msgCtx.textId},
        {"message_state", Message_GetState(&play->msgCtx)}, {"action", NativeSimTest_PlayerActionName(GET_PLAYER(play))}};
    { std::ofstream file(output / "anju-trade.json"); file << report.dump(2) << '\n'; }
    if (!passed) Fail("Kakariko exchange incomplete: " + report.dump());
}

void SetupShopPurchase(PlayState* play) {
    if (!fixture.value("check_shop_purchase", false)) return;
    auto* keeper = reinterpret_cast<EnOssan*>(shopPurchase.keeper);
    if (!keeper || keeper->stateFlag != OSSAN_STATE_IDLE || GET_PLAYER(play)->talkActor != &keeper->actor ||
        !keeper->shelfSlots[1] || keeper->shelfSlots[1]->actor.params != SI_DEKU_NUTS_5)
        Fail("fixture did not settle at the stocked Kokiri counter");
    auto& check = shopPurchase;
    check.fanfare = fixture.value("check_shop_fanfare", false);
    Inventory_ChangeUpgrade(UPG_NUTS, check.fanfare ? 0 : 1);
    const auto refusal = fixture.value("shop_refusal", std::string());
    if (refusal == "short") {
        check.initialRupees = ShopNutPrice - 1;
        check.refusalText = 0x85;
    } else if (refusal == "full") {
        check.initialNuts = CUR_CAPACITY(UPG_NUTS);
        check.refusalText = 0x86;
    }
    gSaveContext.rupees = check.initialRupees;
    gSaveContext.rupeeAccumulator = 0;
    INV_CONTENT(ITEM_NUT) = check.fanfare ? ITEM_NONE : ITEM_NUT;
    AMMO(ITEM_NUT) = check.fanfare ? 0 : check.initialNuts;
}

void ObserveShopPurchase(const char* site, PlayState* play, Actor* actor) {
    if (!measuring || !shopPurchase.keeper || actor != shopPurchase.keeper) return;
    auto& check = shopPurchase;
    const auto* keeper = reinterpret_cast<const EnOssan*>(actor);
    const auto frame = static_cast<unsigned>(tick + 1);
    if (std::strcmp(site, "actor.update.begin") == 0) {
        check.beforeState = keeper->stateFlag;
    } else {
        if (keeper->stateFlag != check.lastState || keeper->cursorIndex != check.lastCursor) {
            if (check.route.size() < 16)
                check.route.push_back({{"tick", frame}, {"state", keeper->stateFlag}, {"cursor", keeper->cursorIndex},
                                       {"text_id", play->msgCtx.textId}});
            check.lastState = keeper->stateFlag;
            check.lastCursor = keeper->cursorIndex;
        }
        if (check.refusalText) {
            if (gSaveContext.rupees != check.initialRupees || gSaveContext.rupeeAccumulator != 0 ||
                AMMO(ITEM_NUT) != check.initialNuts || INV_CONTENT(ITEM_NUT) != ITEM_NUT || CUR_UPG_VALUE(UPG_NUTS) != 1 ||
                keeper->stateFlag == OSSAN_STATE_QUICK_BUY || keeper->stateFlag == OSSAN_STATE_GIVE_ITEM_FANFARE)
                Fail("refused shop purchase granted an item or charged the wallet");
            if (keeper->stateFlag == OSSAN_STATE_CANT_GET_ITEM && check.beforeState != keeper->stateFlag) {
                const auto* item = keeper->shelfSlots[1];
                if (check.beforeState != OSSAN_STATE_SELECT_ITEM || keeper->cursorIndex != 1 ||
                    !item || item->actor.params != SI_DEKU_NUTS_5 || item->basePrice != ShopNutPrice ||
                    item->itemCount != ShopNutCount || play->msgCtx.textId != check.refusalText)
                    Fail("unexpected Kokiri Shop refusal: " + check.route.dump());
                ++check.refusals;
                check.checkoutTick = frame;
                check.selectedPrice = item->basePrice;
                check.selectedCount = item->itemCount;
            }
            if (check.beforeState == OSSAN_STATE_CANT_GET_ITEM && keeper->stateFlag != check.beforeState &&
                keeper->stateFlag == keeper->tempStateFlag && keeper->cursorIndex == 1)
                check.resumedTick = frame;
        }
        const int purchaseState = check.fanfare ? OSSAN_STATE_GIVE_ITEM_FANFARE : OSSAN_STATE_QUICK_BUY;
        if (check.beforeState == OSSAN_STATE_SELECT_ITEM && keeper->stateFlag == purchaseState) {
            const auto* item = keeper->shelfSlots[keeper->cursorIndex];
            ++check.purchases;
            check.checkoutTick = frame;
            check.selectedPrice = item->basePrice;
            check.selectedCount = item->itemCount;
            const int charge = check.fanfare ? 0 : ShopNutPrice;
            const int nuts = check.fanfare ? 0 : ShopStartingNuts + ShopNutCount;
            if (item->actor.params != SI_DEKU_NUTS_5 || check.selectedPrice != ShopNutPrice || check.selectedCount != ShopNutCount ||
                gSaveContext.rupees + gSaveContext.rupeeAccumulator != ShopStartingRupees - charge || AMMO(ITEM_NUT) != nuts)
                Fail("shop selection did not apply the expected grant and charge timing");
        }
        if (check.fanfare && check.beforeState == OSSAN_STATE_GIVE_ITEM_FANFARE &&
            keeper->stateFlag == OSSAN_STATE_ITEM_PURCHASED) {
            check.itemHandoffTick = frame;
        }
        if (check.fanfare && check.beforeState == OSSAN_STATE_ITEM_PURCHASED &&
            keeper->stateFlag == OSSAN_STATE_CONTINUE_SHOPPING_PROMPT) {
            ++check.charges;
            check.chargeTick = frame;
            if (gSaveContext.rupees + gSaveContext.rupeeAccumulator != ShopStartingRupees - ShopNutPrice ||
                AMMO(ITEM_NUT) != ShopNutCount || INV_CONTENT(ITEM_NUT) != ITEM_NUT || CUR_UPG_VALUE(UPG_NUTS) != 1) {
                Fail("fanfare checkout did not keep the first nut pack and debit its price once");
            }
        }
        if (check.checkoutTick && check.beforeState != OSSAN_STATE_IDLE && keeper->stateFlag == OSSAN_STATE_IDLE)
            check.exitTick = frame;
    }
}

void FinishShopPurchase(PlayState* play) {
    const auto& check = shopPurchase;
    if (!check.keeper) return;
    const int rupees = gSaveContext.rupees;
    const int nuts = AMMO(ITEM_NUT);
    const auto* player = GET_PLAYER(play);
    const bool controlsRestored = !(player->stateFlags2 & PLAYER_STATE2_DISABLE_DRAW) && !Player_InCsMode(play) &&
        Message_GetState(&play->msgCtx) == TEXT_STATE_NONE;
    const bool fanfarePassed = check.itemHandoffTick > check.checkoutTick && check.chargeTick > check.itemHandoffTick &&
        check.exitTick > check.chargeTick && check.charges == 1 &&
        (fixture.value("player_hz", 20) == 20 || check.highStepsAfterExit > 0);
    const bool refusalPassed = check.refusals == 1 && check.purchases == 0 && check.checkoutTick &&
        check.resumedTick > check.checkoutTick && check.exitTick > check.resumedTick && controlsRestored &&
        rupees == check.initialRupees && nuts == check.initialNuts && gSaveContext.rupeeAccumulator == 0;
    const bool passed = check.refusalText ? refusalPassed :
        check.purchases == 1 && check.exitTick > check.checkoutTick && controlsRestored &&
        rupees == ShopStartingRupees - ShopNutPrice && nuts == (check.fanfare ? ShopNutCount : ShopStartingNuts + ShopNutCount) &&
        gSaveContext.rupeeAccumulator == 0 && (!check.fanfare || fanfarePassed);
    json report = {{"passed", passed}, {"purchases", check.purchases}, {"checkout_tick", check.checkoutTick},
        {"exit_tick", check.exitTick}, {"rupees", rupees}, {"nuts", nuts}, {"controls_restored", controlsRestored},
        {"price", check.selectedPrice}, {"quantity", check.selectedCount}, {"last_text_id", play->msgCtx.textId},
        {"last_message_state", Message_GetState(&play->msgCtx)}, {"route", check.route}};
    if (check.refusalText) {
        report.update({{"refusal_text", check.refusalText}, {"refusals", check.refusals},
                       {"browse_resumed_tick", check.resumedTick}});
    }
    if (check.fanfare) {
        report.update({{"item_handoff_tick", check.itemHandoffTick}, {"charge_tick", check.chargeTick},
                       {"charges", check.charges}, {"high_steps_after_exit", check.highStepsAfterExit}});
    }
    { std::ofstream f(output / "shop-purchase.json"); f << report.dump(2) << '\n'; }
    if (!passed) Fail("Kokiri purchase incomplete: " + report.dump());
}

void PlaceAtStaticLedge(PlayState* play) {
    auto* player = GET_PLAYER(play);
    const auto* header = play->colCtx.colHeader;
    // Find a dry step down with enough clearance for both the walk-off and
    // climb-up. Only the starting position is supplied by the fixture.
    auto probeFloor = [&](Vec3f probe, float& height) {
        CollisionPoly* floor = nullptr;
        s32 bgId = BGCHECK_SCENE;
        height = BgCheck_EntityRaycastFloor5(play, &play->colCtx, &floor, &bgId, &player->actor, &probe);
        float waterY = height;
        WaterBox* water = nullptr;
        return floor && bgId == BGCHECK_SCENE && COLPOLY_GET_NORMAL(floor->normal.y) > 0.99f &&
            func_80041EA4(&play->colCtx, floor, bgId) == FLOOR_PROPERTY_0 &&
            SurfaceType_GetSceneExitIndex(&play->colCtx, floor, bgId) == 0 &&
            !WaterBox_GetSurface1(play, &play->colCtx, probe.x, probe.z, &waterY, &water);
    };
    for (int i = 0; i < header->numPolygons; ++i) {
        auto* wall = &header->polyList[i];
        const Vec3f outward{COLPOLY_GET_NORMAL(wall->normal.x), 0.0f, COLPOLY_GET_NORMAL(wall->normal.z)};
        if (std::abs(wall->normal.y) >= 300 || std::max(std::abs(outward.x), std::abs(outward.z)) < 0.99f ||
            SurfaceType_GetWallFlags(&play->colCtx, wall, BGCHECK_SCENE) != 0) continue;
        Vec3f v[3];
        CollisionPoly_GetVerticesByBgId(wall, BGCHECK_SCENE, &play->colCtx, v);
        for (int j = 0; j < 3; ++j) {
            const auto& a = v[j];
            const auto& b = v[(j + 1) % 3];
            if (a.y != b.y || a.y <= v[(j + 2) % 3].y || std::hypot(b.x - a.x, b.z - a.z) < 64.0f) continue;
            const Vec3f edge{(a.x + b.x) * 0.5f, a.y, (a.z + b.z) * 0.5f};
            auto probe = [&](float offset) {
                return Vec3f{edge.x + outward.x * offset, edge.y + 8.0f, edge.z + outward.z * offset};
            };
            float upper, landing, clearance;
            if (!probeFloor(probe(-6.0f), upper) || std::abs(upper - edge.y) > 1.0f ||
                !probeFloor(probe(-26.0f), clearance) || std::abs(clearance - upper) > 1.0f ||
                !probeFloor(probe(6.0f), landing) || upper - landing < 80.0f || upper - landing > 180.0f) continue;
            auto from = probe(4.0f);
            auto to = probe(-4.0f);
            from.y = to.y = edge.y - 2.0f;
            Vec3f wallHit{};
            CollisionPoly* hit = nullptr;
            s32 bgId = BGCHECK_SCENE;
            if (!BgCheck_EntityLineTest1(&play->colCtx, &from, &to, &wallHit, &hit, true, false, false, true, &bgId) ||
                hit != wall || bgId != BGCHECK_SCENE) continue;
            auto start = probe(-6.0f);
            start.y = upper;
            player->actor.world.pos = player->actor.prevPos = player->actor.home.pos = start;
            player->yaw = player->actor.shape.rot.y = player->actor.world.rot.y = Math_Atan2S(outward.z, outward.x);
            Camera_InitPlayerSettings(GET_ACTIVE_CAM(play), player);
            ledgeTraversal.wallIndex = i;
            ledgeTraversal.edge = edge;
            ledgeTraversal.outward = outward;
            return;
        }
    }
    Fail("fixture did not find a dry, climbable static ledge");
}

void ObserveLedgeTraversal(PlayState* play) {
    auto& check = ledgeTraversal;
    if (check.wallIndex < 0) return;
    auto* player = GET_PLAYER(play);
    const auto frame = static_cast<unsigned>(tick + 1);
    const char* action = NativeSimTest_PlayerActionName(player);
    const bool hanging = std::strcmp(action, "Player_Action_8084BBE4") == 0 &&
        (player->stateFlags1 & PLAYER_STATE1_HANGING_OFF_LEDGE);
    const bool climbing = std::strcmp(action, "Player_Action_8084BDFC") == 0;
    if (hanging && !check.grabTick) check.grabTick = frame;
    if (hanging && player->av1.actionVar1 != 0) {
        if (!check.readyTick) {
            check.readyTick = frame;
            check.hangY = player->actor.world.pos.y;
        }
        ++check.heldTicks;
        check.maxHangDrift = std::max(check.maxHangDrift, std::abs(player->actor.world.pos.y - check.hangY));
    }
    if (climbing && !check.climbTick) check.climbTick = frame;
    if (!climbing && check.climbTick && !check.finishTick && (player->actor.bgCheckFlags & BGCHECKFLAG_GROUND) &&
        player->actor.floorBgId == BGCHECK_SCENE && std::abs(player->actor.world.pos.y - check.edge.y) < 2.0f)
        check.finishTick = frame;
}

void FinishLedgeTraversal(PlayState* play) {
    const auto& check = ledgeTraversal;
    if (check.wallIndex < 0) return;
    auto* player = GET_PLAYER(play);
    const auto& pos = player->actor.world.pos;
    const bool passed = check.grabTick && check.readyTick > check.grabTick && check.heldTicks >= 4 &&
        check.climbTick > check.readyTick && check.finishTick > check.climbTick && check.maxHangDrift < 0.1f &&
        (fixture.value("player_hz", 20) == 20 || check.immediateClimbs == 1) &&
        std::abs(pos.y - check.edge.y) < 2.0f && gSaveContext.health == check.initialHealth;
    const json report = {{"passed", passed}, {"ledge_polygon", check.wallIndex}, {"edge", Vec(check.edge)},
        {"outward", Vec(check.outward)}, {"grab_tick", check.grabTick}, {"ready_tick", check.readyTick},
        {"climb_tick", check.climbTick}, {"finish_tick", check.finishTick}, {"held_ticks", check.heldTicks},
        {"max_hang_drift", check.maxHangDrift}, {"immediate_climbs", check.immediateClimbs},
        {"end_position", Vec(pos)}, {"action", NativeSimTest_PlayerActionName(player)}};
    { std::ofstream file(output / "ledge-traversal.json"); file << report.dump(2) << '\n'; }
    if (!passed) Fail("ledge route incomplete: " + report.dump());
}

void PlaceLandingFixture(PlayState* play, int height) {
    auto* player = GET_PLAYER(play);
    if (!(player->actor.bgCheckFlags & BGCHECKFLAG_GROUND) || player->actor.floorBgId != BGCHECK_SCENE)
        Fail("hard landing fixture requires settled static ground");
    Player_ZeroSpeedXZ(player);
    player->actor.velocity.y = 0.0f;
    player->actor.world.pos.y += height;
    player->actor.prevPos = player->actor.world.pos;
    player->fallStartHeight = static_cast<s32>(player->actor.world.pos.y);
    player->actor.bgCheckFlags &= ~(BGCHECKFLAG_GROUND | BGCHECKFLAG_GROUND_TOUCH);
    func_80837B9C(player, play);
}

void SetupHardLanding(PlayState* play) {
    hardLanding.height = fixture.value("hard_landing_height", 0);
    if (!hardLanding.height) return;
    hardLanding.initialHealth = gSaveContext.health;
    PlaceLandingFixture(play, hardLanding.height);
}

struct FairyRevivalCheck {
    bool enabled = false;
    unsigned deathTick = 0, recoveryTick = 0, movementTick = 0, resumedHz = 0;
    unsigned stages = 0;
    uint64_t stepsAtDeath = 0;
} fairyRevival;

void SetupFairyRevival(PlayState* play) {
    fairyRevival.enabled = fixture.value("check_fairy_revival", false);
    if (!fairyRevival.enabled) return;
    // Start with one heart and one unequipped fairy. The engine applies the
    // ordinary hard-landing damage and handles death and bottle consumption.
    gSaveContext.health = 16;
    gSaveContext.inventory.items[SLOT_BOTTLE_1] = ITEM_FAIRY;
    PlaceLandingFixture(play, 900);
}

void ObserveFairyRevival(PlayState* play) {
    auto& check = fairyRevival;
    if (!check.enabled) return;
    auto* player = GET_PLAYER(play);
    const auto state = play->gameOverCtx.state;
    const auto frame = static_cast<unsigned>(tick + 1);
    const auto rate = PlayerTemporal_RateStatus();
    if (!check.deathTick && state != GAMEOVER_INACTIVE) {
        if (state < GAMEOVER_REVIVE_START || gSaveContext.health != 0 ||
            gSaveContext.inventory.items[SLOT_BOTTLE_1] != ITEM_BOTTLE ||
            !(player->stateFlags1 & PLAYER_STATE1_DEAD))
            Fail("fatal landing did not enter the fairy revival path");
        check.deathTick = frame;
        check.stepsAtDeath = highSteps;
        // The legacy draw path continues to advance the pose counter while
        // Player120 is suspended. Resume comparisons from the new high sample.
        havePreviousStep = false;
    }
    if (!check.deathTick) return;
    if (gSaveContext.inventory.items[SLOT_BOTTLE_1] != ITEM_BOTTLE)
        Fail("revival did not leave the consumed fairy bottle empty");
    if (state >= GAMEOVER_REVIVE_START && state <= GAMEOVER_REVIVE_FADE_OUT)
        check.stages |= 1u << (state - GAMEOVER_REVIVE_START);
    if (state != GAMEOVER_INACTIVE || (player->stateFlags1 & PLAYER_STATE1_DEAD)) {
        if (check.recoveryTick || (frame > check.deathTick && highSteps != check.stepsAtDeath))
            Fail("Player advanced at high rate during fairy revival");
        return;
    }
    if (!check.recoveryTick) check.recoveryTick = frame;
    if (!check.movementTick && play->state.input[0].cur.stick_y && player->linearVelocity > 0.1f) {
        check.movementTick = frame;
        check.resumedHz = rate.effective;
    }
}

void FinishFairyRevival() {
    const auto& check = fairyRevival;
    if (!check.enabled) return;
    const unsigned expected = fixture.value("player_hz", 20u);
    const bool passed = check.deathTick && check.recoveryTick > check.deathTick &&
        check.movementTick > check.recoveryTick && check.resumedHz == expected &&
        (expected == 20 || check.stepsAtDeath > 0) && gSaveContext.health == gSaveContext.healthCapacity &&
        (check.stages & (1u << (GAMEOVER_REVIVE_WAIT_FAIRY - GAMEOVER_REVIVE_START))) &&
        (check.stages & (1u << (GAMEOVER_REVIVE_FADE_OUT - GAMEOVER_REVIVE_START)));
    const json report = {{"passed", passed}, {"death_tick", check.deathTick}, {"recovery_tick", check.recoveryTick},
        {"movement_tick", check.movementTick}, {"resumed_hz", check.resumedHz}, {"stages", check.stages},
        {"high_steps_at_death", check.stepsAtDeath}, {"final_health", gSaveContext.health}};
    { std::ofstream file(output / "fairy-revival.json"); file << report.dump(2) << '\n'; }
    if (!passed) Fail("fairy revival incomplete: " + report.dump());
}

struct GameOverCheck {
    bool enabled = false;
    unsigned death = 0, savePrompt = 0, continuePrompt = 0, departure = 0, arrival = 0, movement = 0;
    unsigned resumedHz = 0;
    int initialDeaths = 0;
    int entrance = -1;
    uint64_t stepsAtDeath = 0;
} gameOverCheck;

void SetupGameOver(PlayState* play) {
    auto& check = gameOverCheck;
    check.enabled = fixture.value("check_game_over", false);
    if (!check.enabled) return;
    for (int slot = SLOT_BOTTLE_1; slot <= SLOT_BOTTLE_4; ++slot)
        if (gSaveContext.inventory.items[slot] == ITEM_FAIRY) Fail("game-over fixture requires no bottled fairy");
    check.entrance = gSaveContext.entranceIndex;
    check.initialDeaths = gSaveContext.deaths;
    gSaveContext.health = 16;
    PlaceLandingFixture(play, 900);
}

void ObserveGameOver(PlayState* play) {
    auto& check = gameOverCheck;
    if (!check.enabled) return;
    const auto frame = static_cast<unsigned>(tick + 1);
    auto* player = GET_PLAYER(play);
    if (!check.death && play->gameOverCtx.state != GAMEOVER_INACTIVE) {
        if (play->gameOverCtx.state >= GAMEOVER_REVIVE_START || gSaveContext.health != 0 ||
            !(player->stateFlags1 & PLAYER_STATE1_DEAD)) Fail("fatal landing did not enter game over");
        check.death = frame;
        check.stepsAtDeath = highSteps;
    }
    if (!check.death) return;
    if (!check.arrival) {
        if (highSteps != check.stepsAtDeath) Fail("high-rate Player update during game over");
        if (!check.savePrompt && play->pauseCtx.state == 0xE) check.savePrompt = frame;
        if (!check.continuePrompt && play->pauseCtx.state == 0x10) check.continuePrompt = frame;
        if (!check.departure && play->transitionTrigger == TRANS_TRIGGER_START) {
            if (!check.continuePrompt || gSaveContext.respawnFlag != -2 || play->nextEntranceIndex != check.entrance ||
                gSaveContext.health != STARTING_HEALTH || gSaveContext.deaths != check.initialDeaths + 1)
                Fail("Continue did not request the expected restart");
            check.departure = frame;
        }
    } else if (!check.movement && play->gameOverCtx.state == GAMEOVER_INACTIVE && !play->pauseCtx.state &&
               !player->csAction && !(player->stateFlags1 & PLAYER_STATE1_DEAD) &&
               (player->actor.bgCheckFlags & BGCHECKFLAG_GROUND) && play->state.input[0].cur.stick_y &&
               player->linearVelocity > 0.1f) {
        check.movement = frame;
        check.resumedHz = PlayerTemporal_RateStatus().effective;
    }
}

void FinishGameOver() {
    const auto& c = gameOverCheck;
    if (!c.enabled) return;
    const unsigned requested = fixture.value("player_hz", 20u);
    const bool passed = c.death && c.savePrompt > c.death && c.continuePrompt > c.savePrompt &&
        c.departure > c.continuePrompt && c.arrival > c.departure && c.movement > c.arrival &&
        c.resumedHz == requested && (requested == 20 || c.stepsAtDeath > 0);
    const json report = {{"passed", passed}, {"death_tick", c.death}, {"save_prompt_tick", c.savePrompt},
        {"continue_prompt_tick", c.continuePrompt}, {"restart_tick", c.departure}, {"arrival_tick", c.arrival},
        {"movement_tick", c.movement}, {"resumed_hz", c.resumedHz}, {"entrance", c.entrance}};
    { std::ofstream file(output / "game-over.json"); file << report.dump(2) << '\n'; }
    if (!passed) Fail("game-over route incomplete: " + report.dump());
}

struct BombReleaseCheck {
    bool enabled = false;
    bool drop = false;
    unsigned spawn = 0, release = 0, blast = 0, hit = 0;
    int initialTimer = 0, lastTimer = 0, health = 0, hitProtection = 0;
    bool held = false;
    float launchSpeed = 0.0f, blastDistance = 0.0f;
} bombRelease;

// Observe persistent puzzle switches and actual traversal independently.
// An open flag alone does not prove that dynamic collision was removed.
struct PuzzleRoute {
    u32 mask = 0;
    uint64_t opened = 0;
    Vec3f goal{}, eye{};
    float radius = 0, travel = 0;
} puzzleRoute;

void CheckPuzzleRoute(PlayState* play, bool finish) {
    auto& c = puzzleRoute;
    if (!c.mask) return;
    const auto flags = play->actorCtx.flags.swch & c.mask;
    if (!c.opened && flags == c.mask) {
        c.opened = tick + 1;
        c.eye = play->mainCamera.eye;
    }
    if (c.opened && play->activeCamera == CAM_ID_MAIN && !Player_InCsMode(play))
        c.travel = std::max(c.travel, Math_Vec3f_DistXYZ(&c.eye, &play->mainCamera.eye));
    if (!finish) return;
    auto& pos = GET_PLAYER(play)->actor.world.pos;
    json result = {{"flags", flags}, {"expected", c.mask}, {"opened", c.opened},
                   {"pos", {pos.x, pos.y, pos.z}}, {"eye_travel", c.travel}};
    std::ofstream(output / "puzzle-route.json") << result.dump();
    if (fixture.value("setup_aim_item", -1) == ITEM_BLUE_FIRE &&
        (gSaveContext.inventory.items[SLOT_BOTTLE_1] != ITEM_BOTTLE ||
         gSaveContext.equips.buttonItems[1] != ITEM_BOTTLE || gSaveContext.equips.cButtonSlots[0] != SLOT_BOTTLE_1))
        Fail("Expected empty bottle on C-left after melting ice");
    if (!c.opened || flags != c.mask || Math_Vec3f_DistXYZ(&pos, &c.goal) > c.radius ||
        Player_InCsMode(play) || PlayerTemporal_RateStatus().effective != fixture.value("player_hz", 20))
        Fail("Puzzle traversal incomplete " + result.dump());
}

struct StairRoute {
    Actor* stairs = nullptr;
    uint64_t lift = 0, drop = 0, lowered = 0, ready = 0;
    Vec3f released{};
} stairRoute;

void CheckStairRoute(PlayState* play, bool finish) {
    auto& s = stairRoute;
    if (!s.stairs) return;
    auto* p = GET_PLAYER(play);
    for (Actor* a = play->actorCtx.actorLists[ACTORCAT_EXPLOSIVE].head; a; a = a->next) {
        if (a->id != ACTOR_EN_BOMBF || a->params != BOMBFLOWER_BODY || !a->update) continue;
        if (!s.lift && a->parent == &p->actor && p->heldActor == a) s.lift = tick + 1;
        if (s.lift && !s.drop && !p->heldActor && !a->parent) {
            s.drop = tick + 1;
            s.released = a->world.pos;
        }
    }
    const float descent = s.stairs->home.pos.y - s.stairs->world.pos.y;
    if (!s.lowered && descent == 220 && Flags_GetSwitch(play, s.stairs->params)) s.lowered = tick + 1;
    if (s.lowered && !s.ready && !Player_InCsMode(play) && play->activeCamera == CAM_ID_MAIN &&
        !std::strcmp(NativeSimTest_PlayerActionName(p), "Player_Action_Idle")) s.ready = tick + 1;
    if (!finish) return;
    const auto& pos = p->actor.world.pos;
    json report = {{"lift", s.lift}, {"drop", s.drop}, {"lowered", s.lowered}, {"ready", s.ready},
                   {"release", {s.released.x, s.released.y, s.released.z}}, {"descent", descent},
                   {"end", {pos.x, pos.y, pos.z}}};
    std::ofstream(output / "stairs.json") << report.dump();
    if (!s.lift || s.drop <= s.lift || s.lowered <= s.drop || !s.ready || descent != 220 ||
        PlayerTemporal_RateStatus().effective != 120) Fail("Stair puzzle incomplete " + report.dump());
}

struct FlowerRoute {
    Actor* plant = nullptr;
    uint64_t offer = 0, lift = 0, release = 0, held = 0, freeTicks = 0;
    int fuse = -1;
    bool cavern = false;
    uint64_t opened = 0, recovered = 0;
    Vec3f lastBody = {};
    float throwSpeed = 0;
    json firstFreeUpdate;
} flowerRoute;

void PlaceAtFlower(PlayState* play) {
    flowerRoute.cavern = fixture.value("open_cavern", false);
    if (flowerRoute.cavern && Flags_GetEventChkInf(EVENTCHKINF_BOMBED_DODONGOS_CAVERN_ENTRANCE))
        Fail("cavern entrance already open");
    auto* p = GET_PLAYER(play);
    Inventory_ChangeUpgrade(UPG_STRENGTH, 1);
    for (auto* a = play->actorCtx.actorLists[ACTORCAT_PROP].head; a; a = a->next) {
        if (a->id != ACTOR_EN_BOMBF || !a->update || a->params != BOMBFLOWER_FLOWER) continue;
        for (int i = 0; i < 8; ++i) {
            const s16 yaw = i * 0x2000;
            Vec3f pos = {a->world.pos.x - 29 * Math_SinS(yaw), a->world.pos.y + 35,
                         a->world.pos.z - 29 * Math_CosS(yaw)};
            CollisionPoly* floor = nullptr;
            s32 bgId = BGCHECK_SCENE;
            pos.y = BgCheck_EntityRaycastFloor5(play, &play->colCtx, &floor, &bgId, &p->actor, &pos);
            if (!floor || bgId != BGCHECK_SCENE || std::abs(pos.y - a->world.pos.y) > 5) continue;
            flowerRoute.plant = a;
            p->actor.world.pos = p->actor.prevPos = p->actor.home.pos = pos;
            p->yaw = p->actor.world.rot.y = p->actor.shape.rot.y = yaw;
            Camera_InitPlayerSettings(GET_ACTIVE_CAM(play), p);
            return;
        }
    }
    Fail("no accessible Bomb Flower at entrance");
}

void ObserveFlower(PlayState* play) {
    auto& c = flowerRoute;
    if (!c.plant) return;
    auto* p = GET_PLAYER(play);
    if (c.cavern && Flags_GetEventChkInf(EVENTCHKINF_BOMBED_DODONGOS_CAVERN_ENTRANCE)) {
        if (!c.opened) c.opened = tick + 1;
        if (!c.recovered && !Player_InCsMode(play) && play->activeCamera == CAM_ID_MAIN)
            c.recovered = tick + 1;
    }
    if (p->interactRangeActor == c.plant) ++c.offer;
    for (auto* a = play->actorCtx.actorLists[ACTORCAT_EXPLOSIVE].head; a; a = a->next) {
        if (a->id != ACTOR_EN_BOMBF || !a->update || a->params != BOMBFLOWER_BODY) continue;
        if (a->parent == &p->actor && p->heldActor == a) {
            if (!c.lift) c.lift = tick + 1;
            ++c.held;
        } else if (c.lift && !a->parent && !p->heldActor) {
            if (!c.release) {
                c.release = tick + 1;
                c.throwSpeed = a->speedXZ;
            }
            c.lastBody = a->world.pos;
            ++c.freeTicks;
        } else continue;
        const int fuse = reinterpret_cast<EnBombf*>(a)->timer;
        if (c.fuse >= 0 && c.fuse - fuse != 1) Fail("Bomb Flower fuse drift");
        c.fuse = fuse;
    }
}

void FinishFlower() {
    const auto& c = flowerRoute;
    if (!c.plant) return;
    const bool pass = c.offer && c.lift && c.lift < 35 && c.held > 5 && c.release > 35 && c.freeTicks > 5 &&
        (!c.cavern || (c.throwSpeed > 0 && c.opened > c.release && c.recovered > c.opened &&
                       Flags_GetEventChkInf(EVENTCHKINF_BOMBED_DODONGOS_CAVERN_ENTRANCE)));
    json report = {{"passed", pass}, {"offers", c.offer}, {"lift", c.lift}, {"held", c.held},
                   {"release", c.release}, {"free", c.freeTicks}, {"fuse", c.fuse}};
    if (c.cavern) {
        report["speed"] = c.throwSpeed;
        report["first_free_update"] = c.firstFreeUpdate;
        report["last_body"] = {c.lastBody.x, c.lastBody.y, c.lastBody.z};
        report["opened"] = c.opened;
        report["recovered"] = c.recovered;
    }
    std::ofstream(output / "flower.json") << report.dump(2);
    if (!pass) Fail("Bomb Flower handoff incomplete: " + report.dump());
}

void SetupBombRelease() {
    bombRelease.drop = fixture.value("check_bomb_drop", false);
    bombRelease.enabled = bombRelease.drop || fixture.value("check_bomb_throw", false);
    if (!bombRelease.enabled) return;
    Inventory_ChangeUpgrade(UPG_BOMB_BAG, 1);
    INV_CONTENT(ITEM_BOMB) = ITEM_BOMB;
    AMMO(ITEM_BOMB) = 3;
    gSaveContext.equips.buttonItems[1] = ITEM_BOMB;
    gSaveContext.equips.cButtonSlots[0] = SLOT_BOMB;
    bombRelease.health = gSaveContext.health;
}

void ObserveBombRelease(PlayState* play) {
    auto& c = bombRelease;
    if (!c.enabled) return;
    auto* player = GET_PLAYER(play);
    const auto frame = static_cast<unsigned>(tick + 1);
    for (auto* actor = play->actorCtx.actorLists[ACTORCAT_EXPLOSIVE].head; actor; actor = actor->next) {
        if (actor->id != ACTOR_EN_BOM || !actor->update) continue;
        const auto* bomb = reinterpret_cast<const EnBom*>(actor);
        if (actor->params == BOMB_BODY) {
            if (!c.spawn) {
                c.spawn = frame;
                c.initialTimer = bomb->timer;
                if (c.initialTimer != 69 && c.initialTimer != 70) Fail("bomb did not start with the original fuse");
            } else if (c.lastTimer - bomb->timer != 1) {
                Fail("bomb fuse did not decrement once per world update");
            }
            c.lastTimer = bomb->timer;
            c.held |= actor->parent == &player->actor && player->heldActor == actor;
            if (c.held && !c.release && !actor->parent && !player->heldActor) {
                c.release = frame;
                c.launchSpeed = actor->speedXZ;
                if (c.drop ? (c.launchSpeed != 0.0f || actor->velocity.y > 0.0f) :
                             (c.launchSpeed <= 1.0f || actor->velocity.y <= 0.0f))
                    Fail(c.drop ? "bomb was thrown instead of dropped" : "bomb was dropped instead of thrown");
            }
        } else if (actor->params == BOMB_EXPLOSION && !c.blast) {
            c.blast = frame;
            c.blastDistance = Math_Vec3f_DistXYZ(&actor->world.pos, &player->actor.world.pos);
            if (!c.release || c.lastTimer != 1 || bomb->timer != 10 || c.blast - c.spawn != c.initialTimer)
                Fail("bomb did not explode on the original fuse boundary");
        }
    }
    if (gSaveContext.health != c.health && !c.hit) {
        // This blast gives Link 20 world ticks of damage protection in Original20.
        c.hitProtection = player->invincibilityTimer;
        if (!c.blast || gSaveContext.health != c.health - 8 || c.hitProtection != 20)
            Fail("bomb damage or protection mismatch: " +
                 json({{"health_lost", c.health - gSaveContext.health}, {"blast_tick", c.blast},
                       {"invincibility", c.hitProtection},
                       {"action", NativeSimTest_PlayerActionName(player)}}).dump());
        c.hit = frame;
    }
    if (c.hit) {
        if (gSaveContext.health != c.health - 8) Fail("health changed again after the bomb hit");
        const int remaining = std::max(0, c.hitProtection - static_cast<int>(frame - c.hit));
        if (player->invincibilityTimer != remaining) Fail("bomb hit protection did not count down at world cadence");
    }
}

void FinishBombRelease() {
    const auto& c = bombRelease;
    if (!c.enabled) return;
    const auto* player = GET_PLAYER(gPlayState);
    const bool passed = c.spawn && c.release > c.spawn && c.blast > c.release && c.hit > c.blast &&
        AMMO(ITEM_BOMB) == 2 && player->invincibilityTimer == 0;
    const json report = {{"passed", passed}, {"spawn_tick", c.spawn}, {"initial_fuse", c.initialTimer},
        {"release_tick", c.release}, {"release_speed", c.launchSpeed}, {"blast_tick", c.blast},
        {"blast_distance", c.blastDistance}, {"hit_tick", c.hit}, {"hit_protection", c.hitProtection},
        {"ammo_spent", 3 - AMMO(ITEM_BOMB)}};
    { std::ofstream file(output / (c.drop ? "bomb-drop.json" : "bomb-throw.json")); file << report.dump(2) << '\n'; }
    if (!passed) Fail("bomb release route incomplete: " + report.dump());
}

struct BombchuCheck {
    bool enabled = false, held = false;
    unsigned spawn = 0, release = 0, firstPerson = 0, cameraReturn = 0, burst = 0, blast = 0;
    unsigned flatSteps = 0;
    int timer = 0, lastLiveTimer = 0, initialHealth = 0;
    Vec3f position{};
    CollisionPoly* floor = nullptr;
} bombchu;

void SetupBombchu(PlayState* play) {
    bombchu.enabled = fixture.value("check_bombchu", false);
    if (!bombchu.enabled) return;
    const auto& actor = GET_PLAYER(play)->actor;
    if (!(actor.bgCheckFlags & BGCHECKFLAG_GROUND) || actor.floorBgId != BGCHECK_SCENE || !actor.floorPoly)
        Fail("Bombchu fixture requires settled static floor");
    INV_CONTENT(ITEM_BOMBCHU) = ITEM_BOMBCHU;
    AMMO(ITEM_BOMBCHU) = 3;
    gSaveContext.equips.buttonItems[1] = ITEM_BOMBCHU;
    gSaveContext.equips.cButtonSlots[0] = SLOT_BOMBCHU;
    bombchu.initialHealth = gSaveContext.health;
}

void ObserveBombchu(PlayState* play) {
    auto& c = bombchu;
    if (!c.enabled) return;
    const auto* player = GET_PLAYER(play);
    const auto frame = static_cast<unsigned>(tick + 1);
    const bool firstPerson = GET_ACTIVE_CAM(play)->mode == CAM_MODE_FIRST_PERSON;
    if (!c.firstPerson && firstPerson) c.firstPerson = frame;
    if (c.firstPerson && !firstPerson && !c.cameraReturn) c.cameraReturn = frame;
    for (auto* a = play->actorCtx.actorLists[ACTORCAT_EXPLOSIVE].head; a; a = a->next) {
        if (!a->update) continue;
        if (a->id == ACTOR_EN_BOM && a->params == BOMB_EXPLOSION && !c.blast) c.blast = frame;
        if (a->id != ACTOR_EN_BOM_CHU) continue;
        const auto* chu = reinterpret_cast<const EnBomChu*>(a);
        if (!c.spawn) {
            c.spawn = frame;
            if (chu->timer != 119 && chu->timer != 120) Fail("Bombchu did not start with its original fuse");
        } else if (!c.burst && chu->timer == 1 && a->speedXZ == 0.0f && c.release) {
            c.burst = frame;
            c.lastLiveTimer = c.timer;
        } else if (!c.burst && c.timer - chu->timer != 1) {
            Fail("Bombchu fuse did not decrement once per world update");
        }
        c.held |= a->parent == &player->actor && player->heldActor == a;
        if (!c.release && !a->parent && a->speedXZ == 8.0f) {
            if (!c.held || player->heldActor == a) Fail("Bombchu released without completing the held item handoff");
            c.release = frame;
        }
        if (c.release && frame > c.release && !c.burst && a->speedXZ == 8.0f &&
            a->floorPoly == c.floor && chu->axisUp.y == 1.0f) {
            // Actor_UpdatePos applies R_UPDATE_RATE / 2 to the speed of eight.
            const float step = Math_Vec3f_DistXYZ(&c.position, &a->world.pos);
            if (std::abs(step - 12.0f) > 0.05f)
                Fail("Bombchu did not advance twelve units on a flat world update: " + std::to_string(step));
            ++c.flatSteps;
        }
        c.timer = chu->timer;
        c.position = a->world.pos;
        c.floor = a->floorPoly;
    }
}

void FinishBombchu() {
    const auto& c = bombchu;
    if (!c.enabled) return;
    const bool passed = c.spawn && c.release > c.spawn && c.firstPerson >= c.release && c.cameraReturn > c.firstPerson &&
        c.flatSteps >= 10 && c.burst > c.release && c.blast >= c.burst && c.blast <= c.burst + 1 &&
        AMMO(ITEM_BOMBCHU) == 2 && gSaveContext.health == c.initialHealth;
    const json report = {{"passed", passed}, {"spawn_tick", c.spawn}, {"release_tick", c.release},
        {"first_person_tick", c.firstPerson}, {"camera_return_tick", c.cameraReturn}, {"flat_steps", c.flatSteps},
        {"detonation_tick", c.burst}, {"explosion_tick", c.blast}, {"last_live_timer", c.lastLiveTimer},
        {"ammo_spent", 3 - AMMO(ITEM_BOMBCHU)}, {"health_lost", c.initialHealth - gSaveContext.health}};
    { std::ofstream file(output / "bombchu.json"); file << report.dump(2) << '\n'; }
    if (!passed) Fail("Bombchu route incomplete: " + report.dump());
}

struct RedeadGrabCheck {
    Actor* enemy = nullptr;
    bool open = false;
    bool analog = false;
    uint16_t pressed = 0;
    int score = 0, health = 0;
    unsigned grab = 0, firstDamage = 0, lastDamage = 0, pulses = 0, edges = 0, freshEdges = 0, moved = 0;
    unsigned analogSamples = 0, intermediateHolds = 0;
    uint64_t analogSignature = 0;
    int scoreBeforeRelease = 0;
    uint64_t releaseQ = 0;
    Vec3f releasedAt{};
} redeadGrab;

void SetupRedeadGrab(PlayState* play) {
    if (!fixture.value("check_redead_grab", false)) return;
    redeadGrab.analog = fixture.value("check_redead_analog", false);
    auto* p = GET_PLAYER(play);
    const int object = Object_GetIndex(&play->objectCtx, OBJECT_RD);
    if (!(p->actor.bgCheckFlags & BGCHECKFLAG_GROUND) || p->actor.floorBgId != BGCHECK_SCENE ||
        p->actor.freezeTimer || (p->stateFlags2 & PLAYER_STATE2_GRABBED_BY_ENEMY) ||
        object < 0 || !Object_IsLoaded(&play->objectCtx, object) || play->sceneNum != SCENE_MARKET_RUINS)
        Fail("ReDead fixture requires a settled Market Ruins entrance: " +
             json({{"scene", play->sceneNum}, {"object", object}, {"floor", p->actor.floorBgId},
                   {"bg_flags", p->actor.bgCheckFlags}, {"frozen", p->actor.freezeTimer}}).dump());
    const auto& pos = p->actor.world.pos;
    const s16 yaw = p->actor.shape.rot.y;
    redeadGrab.enemy = Actor_Spawn(&play->actorCtx, play, ACTOR_EN_RD, pos.x - 40.0f * Math_SinS(yaw),
                                   pos.y, pos.z - 40.0f * Math_CosS(yaw), 0, yaw, 0, 0);
    if (!redeadGrab.enemy) Fail("could not spawn grounded ReDead");
    redeadGrab.health = gSaveContext.health;
}

void ObserveRedeadPlayer(const char* site, PlayState* play) {
    auto& c = redeadGrab;
    if (!measuring || !c.enemy) return;
    auto* p = GET_PLAYER(play);
    const bool grabbed = (p->stateFlags2 & PLAYER_STATE2_GRABBED_BY_ENEMY) != 0;
    const bool world = !std::strncmp(site, "actor.update.", 13);
    const auto t = PlayerTemporal_Observe();
    if (!std::strcmp(site, world ? "actor.update.begin" : "player_step.begin")) {
        c.open = grabbed && !c.releaseQ;
        if (c.open) {
            c.score = p->av2.actionVar2;
            c.pressed = t.high ? (t.consumingStep == t.step + 1 ? t.pressed : 0) : play->state.input[0].press.button;
        }
        return;
    }
    if (!c.open || std::strcmp(site, world ? "actor.update.end" : "player_step.end")) return;
    c.open = false;
    const uint64_t q = tick * 6 + (t.high ? t.start % 6 : 0);
    const int delta = grabbed ? p->av2.actionVar2 - c.score : 5;
    const bool button = (c.pressed & (BTN_A | BTN_B)) != 0;
    if (c.analog) {
        if (button || delta < 0 || delta > 5 || (!world && delta != 0))
            Fail("ReDead analog struggle escaped its world-sample clock");
        if (!world) ++c.intermediateHolds;
        if (grabbed && delta > 0) {
            ++c.analogSamples;
            c.analogSignature = c.analogSignature * 131u + static_cast<unsigned>(delta);
        }
        // Release clears the action score. The last observable score must be
        // close enough to cross 100 on the next legal world input sample.
        if (!grabbed && (c.score < 96 || c.score > 100))
            Fail("ReDead released Link below the analog escape threshold");
    } else {
        if (delta != (button ? 5 : 0)) Fail("ReDead struggle score did not match its fresh button edge");
        if (!grabbed && (c.score != 100 || c.edges != 20)) Fail("ReDead released Link before the escape score was met");
        if (button) {
            ++c.edges;
            if (!world) ++c.freshEdges;
        }
    }
    if (!grabbed) {
        c.scoreBeforeRelease = c.score;
        c.releaseQ = q;
        c.releasedAt = p->actor.world.pos;
    }
}

void ObserveRedeadGrab(PlayState* play) {
    auto& c = redeadGrab;
    if (!c.enemy) return;
    auto* p = GET_PLAYER(play);
    const auto frame = static_cast<unsigned>(tick + 1);
    // ReDead gaze can suspend Player120 for a world pose before the grab.
    if (p->actor.freezeTimer) havePreviousStep = false;
    if (!c.grab && (p->stateFlags2 & PLAYER_STATE2_GRABBED_BY_ENEMY)) {
        for (auto* a = play->actorCtx.actorLists[ACTORCAT_ENEMY].head; a; a = a->next) {
            if (a == c.enemy && a->update && reinterpret_cast<const EnRd*>(a)->grabDamageTimer == 200) c.grab = frame;
        }
        if (!c.grab) Fail("a different enemy grabbed Link");
    }
    if (gSaveContext.health != c.health - 8 * static_cast<int>(c.pulses)) {
        if (!c.grab || c.releaseQ || gSaveContext.health != c.health - 8 * static_cast<int>(c.pulses + 1) ||
            (c.pulses && frame - c.lastDamage != (c.pulses == 1 ? 19u : 20u)))
            Fail("ReDead grab damage did not follow its world pulse cadence");
        if (!c.firstDamage) c.firstDamage = frame;
        c.lastDamage = frame;
        ++c.pulses;
    }
    if (c.releaseQ && !c.moved && !(p->stateFlags2 & PLAYER_STATE2_GRABBED_BY_ENEMY) &&
        play->state.input[0].cur.stick_y && Math_Vec3f_DistXYZ(&p->actor.world.pos, &c.releasedAt) > 12.0f)
        c.moved = frame;
}

void FinishRedeadGrab() {
    const auto& c = redeadGrab;
    if (!c.enemy) return;
    const bool high = fixture.value("player_hz", 20u) == 120;
    const bool gesture = c.analog ? c.analogSamples >= 20 && (!high || c.intermediateHolds > 0) :
        c.edges == 21 && (!high || c.freshEdges > 0);
    const bool passed = c.grab && c.firstDamage > c.grab && c.pulses >= 2 && c.releaseQ && c.moved && gesture;
    const json report = {{"passed", passed}, {"grab_tick", c.grab}, {"first_damage_tick", c.firstDamage},
        {"last_damage_tick", c.lastDamage}, {"damage_pulses", c.pulses}, {"escape_edges", c.edges},
        {"intermediate_edges", c.freshEdges}, {"analog_samples", c.analogSamples}, {"analog_signature", c.analogSignature},
        {"intermediate_analog_holds", c.intermediateHolds}, {"score_before_release", c.scoreBeforeRelease},
        {"release_q", c.releaseQ}, {"movement_tick", c.moved}};
    { std::ofstream file(output / "redead-grab.json"); file << report.dump(2) << '\n'; }
    if (!passed) Fail("ReDead grab route incomplete: " + report.dump());
}

struct LikeLikeGrabCheck {
    Actor* enemy = nullptr;
    unsigned grab = 0, release = 0, messageClosed = 0, moved = 0;
    unsigned timerSteps = 0;
    int timer = 0, initialHealth = 0;
    Vec3f releasePos{};
} likeLikeGrab;

const unsigned LikeLikeGear = OWNED_EQUIP_FLAG(EQUIP_TYPE_SHIELD, EQUIP_VALUE_SHIELD_HYLIAN - 1) |
    OWNED_EQUIP_FLAG(EQUIP_TYPE_TUNIC, EQUIP_VALUE_TUNIC_GORON - 1);

void SetupLikeLikeGrab(PlayState* play) {
    if (!fixture.value("check_like_like_grab", false)) return;
    auto* p = GET_PLAYER(play);
    if (!(p->actor.bgCheckFlags & BGCHECKFLAG_GROUND) || p->actor.floorBgId != BGCHECK_SCENE ||
        !p->actor.floorPoly || p->csAction) Fail("Like Like fixture requires settled static floor");
    gSaveContext.inventory.equipment |= LikeLikeGear;
    Inventory_ChangeEquipment(EQUIP_TYPE_SHIELD, EQUIP_VALUE_SHIELD_HYLIAN);
    Inventory_ChangeEquipment(EQUIP_TYPE_TUNIC, EQUIP_VALUE_TUNIC_GORON);
    Player_SetEquipmentData(play, p);
    const auto& pos = p->actor.world.pos;
    const s16 yaw = p->actor.shape.rot.y;
    likeLikeGrab.enemy = Actor_Spawn(&play->actorCtx, play, ACTOR_EN_RR, pos.x + 35.0f * Math_SinS(yaw),
                                    pos.y, pos.z + 35.0f * Math_CosS(yaw), 0, yaw + 0x8000, 0, 0);
    if (!likeLikeGrab.enemy) Fail("could not spawn the Like Like fixture actor");
    likeLikeGrab.initialHealth = gSaveContext.health;
}

void ObserveLikeLikeGrab(PlayState* play) {
    auto& c = likeLikeGrab;
    if (!c.enemy) return;
    auto* p = GET_PLAYER(play);
    const auto frame = static_cast<unsigned>(tick + 1);
    const EnRr* enemy = nullptr;
    for (auto* a = play->actorCtx.actorLists[ACTORCAT_ENEMY].head; a; a = a->next)
        if (a == c.enemy && a->update) enemy = reinterpret_cast<const EnRr*>(a);
    if (!enemy) Fail("Like Like disappeared during the grab fixture");
    const auto gear = gSaveContext.inventory.equipment & LikeLikeGear;
    if (enemy->hasPlayer) {
        if (c.release || p->actor.parent != c.enemy || !(p->stateFlags2 & PLAYER_STATE2_GRABBED_BY_ENEMY) ||
            gear != LikeLikeGear) Fail("Like Like did not retain the Player and equipment until release");
        if (!c.grab) {
            c.grab = frame;
            if (enemy->grabTimer != 100) Fail("Like Like started with the wrong grab timer");
        } else {
            if (enemy->grabTimer + 1 != c.timer) Fail("Like Like grab timer missed a world decrement");
            ++c.timerSteps;
        }
        c.timer = enemy->grabTimer;
    } else if (c.grab && !c.release) {
        if (p->actor.parent || gear || c.timer != 1 || enemy->grabTimer ||
            enemy->eatenShield != EQUIP_VALUE_SHIELD_HYLIAN || enemy->eatenTunic != EQUIP_VALUE_TUNIC_GORON ||
            CUR_EQUIP_VALUE(EQUIP_TYPE_TUNIC) != EQUIP_VALUE_TUNIC_KOKIRI ||
            CUR_EQUIP_VALUE(EQUIP_TYPE_SHIELD) != 0 || play->msgCtx.textId != 0x3061)
            Fail("Like Like did not release Link and steal both equipment items at the timer boundary");
        c.release = frame;
        c.releasePos = p->actor.world.pos;
    }
    if (c.release) {
        if (gear) Fail("stolen equipment was restored before defeating the Like Like");
        if (!c.messageClosed && Message_GetState(&play->msgCtx) == TEXT_STATE_NONE) c.messageClosed = frame;
        if (c.messageClosed && !c.moved && play->state.input[0].cur.stick_y && !p->actor.parent &&
            !(p->stateFlags2 & PLAYER_STATE2_GRABBED_BY_ENEMY) && p->linearVelocity > 0.1f &&
            Math_Vec3f_DistXYZ(&p->actor.world.pos, &c.releasePos) > 12.0f) c.moved = frame;
    }
}

void FinishLikeLikeGrab() {
    const auto& c = likeLikeGrab;
    if (!c.enemy) return;
    const int damage = c.initialHealth - gSaveContext.health;
    const bool passed = c.grab && c.release == c.grab + 100 && c.timerSteps == 99 &&
        c.messageClosed > c.release && c.moved >= c.messageClosed && damage == 8;
    const json report = {{"passed", passed}, {"grab_tick", c.grab}, {"release_tick", c.release},
        {"timer_steps", c.timerSteps}, {"message_closed_tick", c.messageClosed}, {"movement_tick", c.moved},
        {"health_lost", damage}};
    { std::ofstream file(output / "like-like-grab.json"); file << report.dump(2) << '\n'; }
    if (!passed) Fail("Like Like grab route incomplete: " + report.dump());
}

void ObserveHardLanding(const char* site, PlayState* play) {
    auto& check = hardLanding;
    if (!measuring || !check.height) return;
    const bool world = !std::strncmp(site, "actor.update.", 13);
    const bool begin = std::strcmp(site, world ? "actor.update.begin" : "player_step.begin") == 0;
    if (!begin && std::strcmp(site, world ? "actor.update.end" : "player_step.end")) return;
    const auto frame = static_cast<unsigned>(tick + 1);
    auto* player = GET_PLAYER(play);
    const bool idle = std::strcmp(NativeSimTest_PlayerActionName(player), "Player_Action_Idle") == 0;
    const int stun = idle ? player->av2.fallDamageStunTimer : 0;
    if (begin) {
        check.healthBefore = gSaveContext.health;
        check.stunBefore = stun;
        return;
    }
    if (gSaveContext.health != check.healthBefore) {
        ++check.damageEvents;
        check.impactTick = frame;
        const int expectedStun = check.height < 800 ? 10 : 20;
        const int expectedDamage = check.height < 800 ? 8 : 16;
        if (check.damageEvents != 1 || stun != expectedStun ||
            gSaveContext.health != check.initialHealth - expectedDamage)
            Fail("hard landing did not deliver its expected damage and initial stun");
    } else if (check.stunBefore != 0) {
        if (stun != check.stunBefore) {
            if (!world || check.stunBefore - stun != 1) Fail("fall stun changed outside one world decrement");
            if (!check.firstDecrementTick) check.firstDecrementTick = frame;
            ++check.worldDecrements;
            if (!stun) check.recoveryTick = frame;
        } else if (!world) {
            ++check.heldSubsteps;
        }
        if (stun && player->linearVelocity != 0.0f) Fail("movement interrupted hard landing stun");
    }
    if (check.recoveryTick && (player->actor.bgCheckFlags & BGCHECKFLAG_GROUND) && player->linearVelocity > 0.0f)
        check.movedAfterRecovery = true;
}

void FinishHardLanding() {
    const auto& check = hardLanding;
    if (!check.height) return;
    const unsigned expectedStun = check.height < 800 ? 10 : 20;
    const int expectedDamage = check.height < 800 ? 8 : 16;
    const bool passed = check.damageEvents == 1 && check.firstDecrementTick > check.impactTick &&
        check.worldDecrements == expectedStun && check.recoveryTick == check.firstDecrementTick + expectedStun - 1 &&
        check.movedAfterRecovery && check.initialHealth - gSaveContext.health == expectedDamage &&
        (fixture.value("player_hz", 20) == 20 || check.heldSubsteps > 0);
    const json report = {{"passed", passed}, {"starting_height", check.height}, {"damage_events", check.damageEvents},
        {"health_lost", check.initialHealth - gSaveContext.health}, {"impact_tick", check.impactTick},
        {"first_decrement_tick", check.firstDecrementTick}, {"recovery_tick", check.recoveryTick},
        {"world_decrements", check.worldDecrements}, {"held_substeps", check.heldSubsteps},
        {"moved_after_recovery", check.movedAfterRecovery}};
    { std::ofstream file(output / "hard-landing.json"); file << report.dump(2) << '\n'; }
    if (!passed) Fail("hard landing recovery incomplete: " + report.dump());
}

struct ForestGreeting {
    bool enabled = false;
    bool returning = false;
    uint64_t crawl = 0, camera = 0, treasure = 0, sword = 0;
    uint64_t arrival = 0, cue = 0, greeted = 0, control = 0;
    Vec3f origin{};
    float travel = 0;
} greeting;

void ObserveForestGreeting(PlayState* play, bool finish) {
    auto& g = greeting;
    if (!g.enabled) return;
    if (g.returning) {
        if (!g.arrival && !finish) return;
        auto* p = GET_PLAYER(play);
        const auto& pos = p->actor.world.pos;
        if (play->sceneNum != SCENE_KOKIRI_FOREST || !Flags_GetInfTable(INFTABLE_GREETED_BY_SARIA) ||
            play->csCtx.state != CS_STATE_IDLE)
            Fail("Forest restart lost greeting or triggered another cutscene");
        if (!finish) {
            if (p->stateFlags2 & PLAYER_STATE2_CRAWLING) ++g.crawl;
            if (GET_ACTIVE_CAM(play)->setting == CAM_SET_CRAWLSPACE) ++g.camera;
            if (!g.treasure && Flags_GetTreasure(play, 0)) g.treasure = tick + 1;
            if (!g.sword && (gSaveContext.inventory.equipment &
                             OWNED_EQUIP_FLAG(EQUIP_TYPE_SWORD, EQUIP_INV_SWORD_KOKIRI))) g.sword = tick + 1;
        } else {
            const bool acquired = g.treasure > g.arrival && g.sword >= g.treasure &&
                Message_GetState(&play->msgCtx) == TEXT_STATE_NONE && !Player_InCsMode(play);
            const bool passed = g.arrival && g.crawl && g.camera && !(p->stateFlags2 & PLAYER_STATE2_CRAWLING) &&
                pos.z >= 1400 && PlayerTemporal_RateStatus().effective == 120 &&
                (!fixture.value("check_kokiri_sword", false) || acquired);
            json result = {{"arrival", g.arrival}, {"crawl", g.crawl}, {"camera", g.camera},
                           {"treasure", g.treasure}, {"sword", g.sword},
                           {"pos", {pos.x, pos.y, pos.z}}, {"passed", passed}};
            std::ofstream(output / "forest-path.json") << result.dump();
            if (!passed) Fail("Forest path incomplete " + result.dump());
        }
        return;
    }
    if (finish) {
        const bool passed = g.arrival && g.cue >= g.arrival && g.greeted > g.cue && g.control >= g.greeted &&
            g.travel > 10 && Flags_GetInfTable(INFTABLE_GREETED_BY_SARIA) && play->sceneNum == SCENE_KOKIRI_FOREST;
        json report = {{"arrival", g.arrival}, {"cue", g.cue}, {"greeted", g.greeted}, {"control", g.control},
                       {"travel", g.travel}, {"passed", passed}};
        std::ofstream(output / "forest-greeting.json") << report.dump();
        if (!passed) Fail("Forest greeting incomplete " + report.dump());
        return;
    }
    if (!g.arrival) return;
    if (!g.cue && play->csCtx.state != CS_STATE_IDLE) g.cue = tick + 1;
    if (!g.greeted && Flags_GetInfTable(INFTABLE_GREETED_BY_SARIA)) g.greeted = tick + 1;
    if (!g.greeted || play->csCtx.state != CS_STATE_IDLE || Player_InCsMode(play) ||
        play->activeCamera != CAM_ID_MAIN || PlayerTemporal_RateStatus().effective != 120) return;
    auto& pos = GET_PLAYER(play)->actor.world.pos;
    if (!g.control) {
        g.control = tick + 1;
        g.origin = pos;
    }
    if (play->state.input[0].cur.stick_y) g.travel = std::max(g.travel, Math_Vec3f_DistXZ(&pos, &g.origin));
}

struct CastleApproach {
    bool enabled = false;
    bool restart = false;
    uint64_t cue = 0, built = 0, released = 0, supported = 0, landed = 0, arrival = 0;
    Vec3f eye{}, pos{};
    float travel = 0;
    int floor = -1;
} castle;

void ObserveCastleApproach(PlayState* play, bool finish) {
    auto& c = castle;
    if (c.restart) {
        auto* cam = GET_ACTIVE_CAM(play);
        if (play->sceneNum != SCENE_INSIDE_GANONS_CASTLE || play->activeCamera != CAM_ID_MAIN ||
            !Flags_GetEventChkInf(EVENTCHKINF_RAINBOW_BRIDGE_BUILT))
            Fail("Castle restart lost the scene, camera or bridge");
        if (!tick) {
            c.eye = cam->eye;
            c.pos = GET_PLAYER(play)->actor.world.pos;
        }
        if (cam->setting == CAM_SET_DUNGEON1 && PlayerCamera_ProfileRejection(play))
            c.travel = std::max(c.travel, Math_Vec3f_DistXYZ(&c.eye, &cam->eye));
        if (finish) {
            const float walked = Math_Vec3f_DistXZ(&c.pos, &GET_PLAYER(play)->actor.world.pos);
            if (walked < 20 || PlayerTemporal_RateStatus().effective != 120)
                Fail("Expected Player120 movement after castle restart");
            std::ofstream(output / "castle-restart.json") << json{{"walked", walked}, {"world_camera", c.travel}};
        }
        return;
    }
    if (!c.enabled) return;
    const bool built = Flags_GetEventChkInf(EVENTCHKINF_RAINBOW_BRIDGE_BUILT);
    if (finish) {
        const bool passed = c.cue && c.built >= c.cue && c.released > c.built && c.supported &&
            c.landed > c.released && c.arrival > c.landed && built && play->sceneNum == SCENE_INSIDE_GANONS_CASTLE;
        json result = {{"passed", passed}, {"cue", c.cue}, {"built", c.built}, {"released", c.released},
            {"support_ticks", c.supported}, {"landed", c.landed}, {"arrival", c.arrival},
            {"pos", {c.pos.x, c.pos.y, c.pos.z}}, {"floor", c.floor}, {"camera", c.travel}};
        std::ofstream(output / "castle-approach.json") << result.dump();
        if (!passed) Fail("Castle approach incomplete " + result.dump());
        return;
    }
    if (c.arrival) return;
    auto* a = play->actorCtx.actorLists[ACTORCAT_PROP].head;
    while (a && a->id != ACTOR_BG_GJYO_BRIDGE) a = a->next;
    if (!a || play->sceneNum != SCENE_OUTSIDE_GANONS_CASTLE) Fail("Missing castle bridge");
    const int id = reinterpret_cast<DynaPolyActor*>(a)->bgId;
    if (!DynaPoly_IsBgIdBgActor(id) || (play->colCtx.dyna.bgActorFlags[id] & 5) != (built ? 1 : 5) ||
        (a->draw != nullptr) != built) Fail("Bridge flag, collision and draw state disagree");
    auto* p = GET_PLAYER(play);
    c.pos = p->actor.world.pos;
    c.floor = p->actor.floorBgId;
    if (!tick) {
        if (built || !CHECK_QUEST_ITEM(QUEST_MEDALLION_SHADOW) || !CHECK_QUEST_ITEM(QUEST_MEDALLION_SPIRIT) ||
            INV_CONTENT(ITEM_ARROW_LIGHT) != ITEM_ARROW_LIGHT) Fail("Invalid bridge prerequisites");
        c.eye = GET_ACTIVE_CAM(play)->eye;
    }
    if (!c.cue && play->csCtx.state != CS_STATE_IDLE) c.cue = tick + 1;
    if (!c.cue && PlayerCamera_ProfileRejection(play))
        c.travel = std::max(c.travel, Math_Vec3f_DistXYZ(&c.eye, &GET_ACTIVE_CAM(play)->eye));
    if (!c.built && built) c.built = tick + 1;
    if (!c.released && c.built && play->csCtx.state == CS_STATE_IDLE && !Player_InCsMode(play) &&
        play->activeCamera == CAM_ID_MAIN) c.released = tick + 1;
    if (c.released && (p->actor.bgCheckFlags & BGCHECKFLAG_GROUND)) {
        if (c.floor == id && c.pos.z < 1350 && c.pos.z > 700 &&
            PlayerTemporal_RateStatus().effective == fixture.value("player_hz", 20u)) ++c.supported;
        if (!c.landed && c.supported && c.floor == BGCHECK_SCENE && c.pos.z < 645 && c.pos.y > 1600)
            c.landed = tick + 1;
    }
}

struct BossExitCheck {
    int quest = -1, event = 0, entrance = 0, scene = 0;
    uint64_t entered = 0, reward = 0, arrived = 0;
    Vec3f eye{};
    float cameraTravel = 0;
    uint64_t talking = 0, warping = 0;
} bossExit;

bool BossExitFlag(const BossExitCheck& c) {
    if (c.quest == QUEST_MEDALLION_SPIRIT || c.quest == QUEST_MEDALLION_SHADOW)
        return Flags_GetRandomizerInf(static_cast<RandomizerInf>(c.event));
    return Flags_GetEventChkInf(c.event);
}

void SetupBossExit(PlayState* play) {
    auto& c = bossExit;
    if (!fixture.value("boss_exit", 0)) return;
    switch (play->sceneNum) {
        case SCENE_DEKU_TREE_BOSS:
            c = { QUEST_KOKIRI_EMERALD, EVENTCHKINF_USED_DEKU_TREE_BLUE_WARP,
                  ENTR_KOKIRI_FOREST_0, SCENE_KOKIRI_FOREST };
            break;
        case SCENE_DODONGOS_CAVERN_BOSS:
            c = { QUEST_GORON_RUBY, EVENTCHKINF_USED_DODONGOS_CAVERN_BLUE_WARP,
                  ENTR_DEATH_MOUNTAIN_TRAIL_BOTTOM_EXIT, SCENE_DEATH_MOUNTAIN_TRAIL };
            break;
        case SCENE_JABU_JABU_BOSS:
            c = { QUEST_ZORA_SAPPHIRE, EVENTCHKINF_USED_JABU_JABUS_BELLY_BLUE_WARP,
                  ENTR_ZORAS_FOUNTAIN_JABU_JABU_BLUE_WARP, SCENE_ZORAS_FOUNTAIN };
            break;
        case SCENE_FOREST_TEMPLE_BOSS:
            c = { QUEST_MEDALLION_FOREST, EVENTCHKINF_USED_FOREST_TEMPLE_BLUE_WARP,
                  ENTR_CHAMBER_OF_THE_SAGES_0, SCENE_CHAMBER_OF_THE_SAGES };
            break;
        case SCENE_FIRE_TEMPLE_BOSS:
            c = { QUEST_MEDALLION_FIRE, EVENTCHKINF_USED_FIRE_TEMPLE_BLUE_WARP,
                  ENTR_KAKARIKO_VILLAGE_FRONT_GATE, SCENE_KAKARIKO_VILLAGE };
            break;
        case SCENE_WATER_TEMPLE_BOSS:
            c = { QUEST_MEDALLION_WATER, EVENTCHKINF_USED_WATER_TEMPLE_BLUE_WARP,
                  ENTR_CHAMBER_OF_THE_SAGES_0, SCENE_CHAMBER_OF_THE_SAGES };
            break;
        case SCENE_SHADOW_TEMPLE_BOSS:
            c = { QUEST_MEDALLION_SHADOW, RAND_INF_DUNGEONS_DONE_SHADOW_TEMPLE,
                  ENTR_CHAMBER_OF_THE_SAGES_0, SCENE_CHAMBER_OF_THE_SAGES };
            break;
        case SCENE_SPIRIT_TEMPLE_BOSS:
            c = { QUEST_MEDALLION_SPIRIT, RAND_INF_DUNGEONS_DONE_SPIRIT_TEMPLE,
                  ENTR_CHAMBER_OF_THE_SAGES_0, SCENE_CHAMBER_OF_THE_SAGES };
            break;
        default: Fail("Unexpected boss exit scene");
    }
    const int room = play->sceneNum == SCENE_SPIRIT_TEMPLE_BOSS ? 3 : 1;
    if (CHECK_QUEST_ITEM(c.quest) || BossExitFlag(c) ||
        play->roomCtx.curRoom.num != room || !Flags_GetClear(play, room))
        Fail("Expected cleared room without first portal reward");
    c.eye = GET_ACTIVE_CAM(play)->eye;
}

void ObserveBossExit(PlayState* play, bool finish) {
    auto& c = bossExit;
    if (c.quest < 0) return;
    const bool granted = CHECK_QUEST_ITEM(c.quest) && BossExitFlag(c);
    const bool ruto = c.quest == QUEST_ZORA_SAPPHIRE;
    if (finish) {
        const bool passed = c.entered && c.reward > c.entered && c.arrived > c.reward && granted &&
                            (!ruto || (c.talking > c.entered && c.warping > c.talking && c.reward > c.warping)) &&
                            play->sceneNum == c.scene;
        json result = {{"passed", passed}, {"entered", c.entered}, {"reward", c.reward}, {"arrival", c.arrived},
                       {"scene", play->sceneNum}, {"quest", c.quest}, {"camera", c.cameraTravel}};
        if (ruto) {
            result["talking"] = c.talking;
            result["warping"] = c.warping;
        }
        std::ofstream(output / "boss-exit.json") << result.dump();
        if (!passed) Fail("Boss exit incomplete " + result.dump());
        return;
    }
    if (c.arrived) return;
    if (!c.entered || (ruto && !c.warping)) {
        auto* a = play->actorCtx.actorLists[ACTORCAT_ITEMACTION].head;
        const int type = ruto ? WARP_BLUE_RUTO : (LINK_IS_CHILD ? WARP_DUNGEON_CHILD : WARP_DUNGEON_ADULT);
        while (a && (a->id != ACTOR_DOOR_WARP1 || a->params != type))
            a = a->next;
        if (!a) Fail("Cleared room did not spawn its portal");
        if (ruto) {
            const auto state = reinterpret_cast<DoorWarp1*>(a)->rutoWarpState;
            if (!tick && (state != WARP_BLUE_RUTO_STATE_READY || !a->parent || a->parent->id != ACTOR_EN_RU1))
                Fail("Expected Ruto and her ready portal");
            if (!c.talking && state == WARP_BLUE_RUTO_STATE_TALKING && play->msgCtx.textId == 0x4022)
                c.talking = tick + 1;
            if (state == WARP_BLUE_RUTO_STATE_WARPING) c.warping = tick + 1;
        }
        auto& pos = GET_PLAYER(play)->actor.world.pos;
        if (PlayerCamera_ProfileRejection(play))
            c.cameraTravel = std::max(c.cameraTravel, Math_Vec3f_DistXYZ(&c.eye, &GET_ACTIVE_CAM(play)->eye));
        if (!c.entered && Math_Vec3f_DistXZ(&pos, &a->world.pos) < 60 && std::abs(pos.y - a->world.pos.y) < 20) {
            if (!tick) Fail("Started inside portal");
            c.entered = tick + 1;
        }
    }
    if (!c.reward && granted && play->transitionTrigger == TRANS_TRIGGER_START &&
        play->nextEntranceIndex == c.entrance) c.reward = tick + 1;
}

struct PairedBlockCheck {
    int flag = -1;
    Vec3f from{}, to{};
    uint64_t song = 0, swapped = 0, moved = 0;
    Vec3f eye{}, start{};
    bool ready = false;
    float cameraTravel = 0;
} pairedBlock;

void ObservePairedBlock(PlayState* play, bool finish) {
    auto& c = pairedBlock;
    if (c.flag < 0) return;
    auto* actor = play->actorCtx.actorLists[ACTORCAT_ITEMACTION].head;
    while (actor && (actor->id != ACTOR_OBJ_WARP2BLOCK || (actor->params & 0x803F) != (0x8000 | c.flag)))
        actor = actor->next;
    if (!actor || !actor->child || actor->child->id != ACTOR_OBJ_WARP2BLOCK)
        Fail("Missing paired Song of Time block");
    const int id = reinterpret_cast<DynaPolyActor*>(actor)->bgId;
    if (!DynaPoly_IsBgIdBgActor(id) || (play->colCtx.dyna.bgActorFlags[id] & 5) != 1)
        Fail("Paired block has no active collision");
    auto supports = [&](Vec3f pos) {
        pos.y += 110;
        CollisionPoly* poly = nullptr;
        s32 bgId = -1;
        const auto floor = BgCheck_EntityRaycastFloor3(&play->colCtx, &poly, &bgId, &pos);
        return poly && bgId == id && std::abs(pos.y - floor - 10) < 2;
    };
    if (!tick) {
        c.from = actor->world.pos;
        c.to = actor->child->world.pos;
        if (Flags_GetSwitch(play, c.flag) || !supports(c.from) || supports(c.to))
            Fail("Wrong initial paired block support");
    }
    if (!c.song && play->msgCtx.lastPlayedSong == OCARINA_SONG_TIME) c.song = tick + 1;
    if (Flags_GetSwitch(play, c.flag) && !c.swapped) {
        if (!c.song || Math_Vec3f_DistXYZ(&actor->world.pos, &c.to) > 0.01f ||
            Math_Vec3f_DistXYZ(&actor->child->world.pos, &c.from) > 0.01f)
            Fail("Paired block did not exchange endpoints");
        c.swapped = tick + 1;
    }
    if (c.swapped && tick + 1 > c.swapped && (!supports(c.to) || supports(c.from)))
        Fail("Paired block collision did not follow its destination");
    auto* p = GET_PLAYER(play);
    if (c.swapped && !Player_InCsMode(play) && play->activeCamera == CAM_ID_MAIN) {
        auto* camera = GET_ACTIVE_CAM(play);
        if (!c.moved && p->linearVelocity == 0) {
            c.ready = true;
            c.eye = camera->eye;
            c.start = p->actor.world.pos;
        }
        if (c.ready && p->linearVelocity > 0 && Math_Vec3f_DistXZ(&p->actor.world.pos, &c.start) > 8 &&
            PlayerTemporal_RateStatus().effective == fixture.value("player_hz", 20u)) {
            if (!c.moved) c.moved = tick + 1;
            if (PlayerCamera_ProfileRejection(play))
                c.cameraTravel = std::max(c.cameraTravel, Math_Vec3f_DistXYZ(&c.eye, &camera->eye));
        }
    }
    if (!finish) return;
    const bool passed = c.song && c.swapped > c.song && c.moved > c.swapped && Flags_GetSwitch(play, c.flag);
    json result = {{"passed", passed}, {"song", c.song}, {"swap", c.swapped}, {"move", c.moved},
                   {"camera", c.cameraTravel}, {"action", NativeSimTest_PlayerActionName(p)}};
    std::ofstream(output / "paired-block.json") << result.dump();
    if (!passed) Fail("Paired block incomplete " + result.dump());
}

struct TimeBlockCheck {
    bool enabled = false;
    uint64_t song = 0, removed = 0, inside = 0, crossed = 0;
    float along = 0, across = 0, cameraTravel = 0;
    bool ready = false;
    Vec3f eye{};
} timeBlock;

void ObserveTimeBlock(PlayState* play, bool finish) {
    auto& c = timeBlock;
    if (!c.enabled) return;
    const int room = play->roomCtx.curRoom.num;
    if (play->sceneNum != SCENE_FOREST_TEMPLE) Fail("Left Forest Temple during block passage");
    if (room != 2 && c.inside && !c.crossed && room >= 0) c.crossed = tick + 1;
    if (finish) {
        const bool passed = c.song && c.removed > c.song && c.inside > c.removed && c.crossed > c.inside &&
                            Flags_GetSwitch(play, 0x19) && room >= 0 && room != 2 && play->roomCtx.status == 0 &&
                            play->roomCtx.prevRoom.num == -1 && !Player_InCsMode(play);
        json result = {{"passed", passed}, {"song", c.song}, {"removed", c.removed}, {"inside", c.inside},
                       {"crossed", c.crossed}, {"along", c.along}, {"across", c.across}, {"camera", c.cameraTravel},
                       {"room", room}, {"prev", play->roomCtx.prevRoom.num}, {"door", GET_PLAYER(play)->doorType}};
        std::ofstream(output / "time-block.json") << result.dump();
        if (!passed) Fail("Time block passage incomplete " + result.dump());
        return;
    }
    if (c.crossed) return;
    auto* a = play->actorCtx.actorLists[ACTORCAT_ITEMACTION].head;
    while (a && (a->id != ACTOR_OBJ_TIMEBLOCK || (a->params & 63) != 0x19)) a = a->next;
    if (!a || a->room != 2) Fail("Missing Forest Temple time block");
    auto* block = reinterpret_cast<ObjTimeblock*>(a);
    const auto id = block->dyna.bgId;
    if (!DynaPoly_IsBgIdBgActor(id) || !(play->colCtx.dyna.bgActorFlags[id] & 1))
        Fail("Time block lost its dynamic collision registration");
    const bool solid = !(play->colCtx.dyna.bgActorFlags[id] & 4);
    if (solid != !!block->isVisible) Fail("Time block visibility and collision disagree");
    auto* p = GET_PLAYER(play);
    const auto& pos = p->actor.world.pos;
    const float x = pos.x - a->world.pos.x, z = pos.z - a->world.pos.z;
    c.along = (x + z) * 0.70710678f;
    c.across = (x - z) * 0.70710678f;
    if (!tick && (!solid || c.along < 60 || Flags_GetSwitch(play, 0x19))) Fail("Invalid time block approach");
    if (!c.song && play->msgCtx.lastPlayedSong == OCARINA_SONG_TIME) c.song = tick + 1;
    if (!solid && !c.removed) c.removed = tick + 1;
    if (c.removed && solid) Fail("Time block unexpectedly returned");
    if (c.removed && !Player_InCsMode(play) && play->activeCamera == CAM_ID_MAIN) {
        auto* camera = GET_ACTIVE_CAM(play);
        if (!c.inside && p->linearVelocity == 0) {
            c.ready = true;
            c.eye = camera->eye;
        }
        if (c.ready && p->linearVelocity > 0 && PlayerCamera_ProfileRejection(play))
            c.cameraTravel = std::max(c.cameraTravel, Math_Vec3f_DistXYZ(&c.eye, &camera->eye));
        if (std::abs(c.across) < 40 && std::abs(pos.y - a->world.pos.y) < 10 &&
            PlayerTemporal_RateStatus().effective == fixture.value("player_hz", 20u)) {
            if (!c.inside && std::abs(c.along) < 10) c.inside = tick + 1;
        }
    }
}

struct WaterPanelCheck {
    int target = 0, previous = 0, steps = 0;
    uint64_t triggered = 0, reached = 0, moved = 0;
    Vec3f position{};
    Vec3f movementEye{};
    bool ready = false;
    float worldCameraTravel = 0;
} waterPanel;

void ObserveWaterPanel(PlayState* play, bool finish) {
    auto& check = waterPanel;
    if (!check.target) return;
    constexpr int levels[] = { 765, -15, 445, 765 };
    const int goal = levels[check.target];
    const int start = levels[check.target - 1];
    const int flag = 27 + check.target;
    auto* header = play->colCtx.colHeader;
    if (play->sceneNum != SCENE_WATER_TEMPLE || !header || header->numWaterBoxes < 23)
        Fail("Missing Water Temple collision");
    const int height = header->waterBoxes[2].ySurface;
    for (int index : { 3, 5, 7, 12, 20, 21, 22 }) {
        if (header->waterBoxes[index].ySurface != height) Fail("Water Temple surfaces diverged");
    }
    auto* p = GET_PLAYER(play);
    if (finish) {
        const bool passed = check.triggered && check.reached > check.triggered && check.moved > check.reached &&
            height == goal && check.steps * 5 == std::abs(goal - start) && Flags_GetSwitch(play, flag) &&
            !Flags_GetSwitch(play, check.target == 1 ? 30 : flag - 1);
        json result = {{"passed", passed}, {"switch_tick", check.triggered}, {"level_tick", check.reached},
                       {"move_tick", check.moved}, {"steps", check.steps}, {"height", height},
                       {"world_camera_travel", check.worldCameraTravel},
                       {"action", NativeSimTest_PlayerActionName(p)}, {"mode", play->msgCtx.ocarinaMode}};
        std::ofstream(output / "water-panel.json") << result.dump();
        if (!passed) Fail("Water panel incomplete " + result.dump());
        return;
    }
    if (!tick) {
        if (height != start || Flags_GetSwitch(play, flag))
            Fail("Wrong initial water height " + std::to_string(height));
        check.previous = start;
    }
    if (!check.triggered && Flags_GetSwitch(play, flag)) check.triggered = tick + 1;
    if (height != check.previous) {
        if (!check.triggered || height - check.previous != (goal > start ? 5 : -5))
            Fail("Unexpected water level step");
        ++check.steps;
        check.previous = height;
    }
    if (!check.reached && height == goal) {
        check.reached = tick + 1;
        check.position = p->actor.world.pos;
    }
    if (check.reached && !Player_InCsMode(play) && play->activeCamera == CAM_ID_MAIN) {
        auto* camera = GET_ACTIVE_CAM(play);
        if (!check.moved && p->linearVelocity == 0) {
            check.ready = true;
            check.movementEye = camera->eye;
            check.position = p->actor.world.pos;
        }
        if (check.ready && p->linearVelocity > 0 && Math_Vec3f_DistXZ(&p->actor.world.pos, &check.position) > 8 &&
            PlayerTemporal_RateStatus().effective == fixture.value("player_hz", 20u)) {
            if (!check.moved) check.moved = tick + 1;
            if (PlayerCamera_ProfileRejection(play))
                check.worldCameraTravel = std::max(check.worldCameraTravel,
                    Math_Vec3f_DistXYZ(&check.movementEye, &camera->eye));
        }
    }
}

void ObserveSongWarpArrivalBoundary(PlayState* play, unsigned frame) {
    auto* player = GET_PLAYER(play);
    if (play->sceneNum != warpPad->scene || gSaveContext.entranceIndex != warpPad->entrance)
        Fail("Song warp arrival did not load its destination");

    if (!songWarp.arrivalEffectTick) {
        for (const auto& list : play->actorCtx.actorLists) {
            for (auto* actor = list.head; actor; actor = actor->next) {
                if (actor->id == ACTOR_DEMO_KANKYO && actor->params == DEMOKANKYO_WARP_IN && actor->update)
                    songWarp.arrivalEffectTick = frame;
            }
        }
    }
    if (!player->actor.draw && player->av2.actionVar2 > 0 &&
        !std::strcmp(NativeSimTest_PlayerActionName(player), "Player_Action_WaitForCutscene")) {
        if (songWarp.hiddenWaitUpdates >= 40 || player->av2.actionVar2 != 40 - songWarp.hiddenWaitUpdates)
            Fail("Song warp arrival wait did not advance once per hidden world update");
        ++songWarp.hiddenWaitUpdates;
    }
    if (!player->actor.draw) return;
    if (!songWarp.revealTick) songWarp.revealTick = frame;
    if (!(player->actor.bgCheckFlags & BGCHECKFLAG_GROUND)) return;
    if (!songWarp.groundedTick) songWarp.groundedTick = frame;
    if (play->csCtx.state != CS_STATE_IDLE || (player->stateFlags1 & PLAYER_STATE1_IN_CUTSCENE) ||
        play->transitionMode != TRANS_MODE_OFF) return;
    if (!songWarp.controlTick) {
        songWarp.controlTick = frame;
        songWarp.controlPosition = player->actor.world.pos;
    }
    if (!songWarp.movementTick && player->linearVelocity > 0.0f &&
        Math_Vec3f_DistXYZ(&player->actor.world.pos, &songWarp.controlPosition) > 8.0f) {
        songWarp.movementTick = frame;
        songWarp.resumedHz = PlayerTemporal_RateStatus().effective;
    }
}

void ObserveSongWarpBoundary(PlayState* play) {
    const auto frame = static_cast<unsigned>(tick + 1);
    if (songWarp.arrivalTick) {
        ObserveSongWarpArrivalBoundary(play, frame);
        return;
    }
    const auto& message = play->msgCtx;
    const auto& destination = gSaveContext.respawn[RESPAWN_MODE_RETURN];
    if (!songWarp.promptTick && message.textId == 0x88D + warpPad->song && Message_GetState(&play->msgCtx) == TEXT_STATE_CHOICE &&
        message.lastPlayedSong == warpPad->song)
        songWarp.promptTick = frame;
    if (!songWarp.destinationTick && destination.playerParams == 0x5FF &&
        destination.entranceIndex == warpPad->entrance && destination.data == warpPad->song)
        songWarp.destinationTick = frame;
    if (!songWarp.playerHiddenTick && songWarp.destinationTick && !GET_PLAYER(play)->actor.draw)
        songWarp.playerHiddenTick = frame;
    unsigned departures = 0;
    for (auto& list : play->actorCtx.actorLists) {
        for (auto* actor = list.head; actor; actor = actor->next) {
            if (actor->id != ACTOR_DEMO_KANKYO || actor->params != DEMOKANKYO_WARP_OUT || !actor->update) continue;
            ++departures;
            if (!songWarp.firstWarpUpdateTick && !actor->init && reinterpret_cast<const DemoKankyo*>(actor)->warpTimer == 34)
                songWarp.firstWarpUpdateTick = frame;
        }
    }
    songWarp.maxDepartureActors = std::max(songWarp.maxDepartureActors, departures);
    if (!songWarp.transitionTick && gSaveContext.respawnFlag == -3 &&
        play->nextEntranceIndex == warpPad->entrance && play->transitionTrigger == TRANS_TRIGGER_START)
        songWarp.transitionTick = frame;
}

void FinishSongWarpCheck() {
    const bool departed = songWarp.promptTick && songWarp.destinationTick > songWarp.promptTick && songWarp.maxDepartureActors == 1 &&
        songWarp.firstWarpUpdateTick >= songWarp.destinationTick && songWarp.playerHiddenTick == songWarp.firstWarpUpdateTick + 20 &&
        songWarp.transitionTick > songWarp.playerHiddenTick;
    const bool arrived = songWarp.arrivalTick > songWarp.transitionTick && songWarp.arrivalEffectTick >= songWarp.arrivalTick &&
        songWarp.hiddenWaitUpdates == 40 && songWarp.revealTick > songWarp.arrivalEffectTick &&
        songWarp.groundedTick >= songWarp.revealTick && songWarp.controlTick >= songWarp.groundedTick &&
        songWarp.movementTick > songWarp.controlTick && songWarp.resumedHz == fixture.value("player_hz", 20u);
    const bool passed = departed && (!songWarp.verifyArrival || arrived);
    json report = {{"passed", passed}, {"prompt_tick", songWarp.promptTick}, {"destination_tick", songWarp.destinationTick},
        {"first_warp_update_tick", songWarp.firstWarpUpdateTick}, {"player_hidden_tick", songWarp.playerHiddenTick},
        {"transition_tick", songWarp.transitionTick},
        {"peak_departure_actors", songWarp.maxDepartureActors}};
    if (songWarp.verifyArrival) {
        report["arrival"] = {{"tick", songWarp.arrivalTick}, {"effect_tick", songWarp.arrivalEffectTick},
            {"hidden_wait_updates", songWarp.hiddenWaitUpdates}, {"reveal_tick", songWarp.revealTick},
            {"grounded_tick", songWarp.groundedTick}, {"control_tick", songWarp.controlTick},
            {"control_position", Vec(songWarp.controlPosition)}, {"movement_tick", songWarp.movementTick},
            {"resumed_hz", songWarp.resumedHz}};
    }
    { std::ofstream file(output / (std::string(warpPad->name) + ".json")); file << report.dump(2) << '\n'; }
    if (!passed) Fail("Song warp coverage incomplete: " + report.dump());
}

void ObserveLessonCue(const char* site, PlayState* play) {
    auto& check = minuetLesson;
    if (!measuring || !check.enabled) return;
    const auto* player = GET_PLAYER(play);
    if (!std::strcmp(site, "actor.update.begin")) {
        check.cueBefore = player->cueId;
        return;
    }
    if (std::strcmp(site, "actor.update.end") || play->csCtx.state == CS_STATE_IDLE ||
        play->csCtx.state == CS_STATE_UNSKIPPABLE_INIT || player->csAction != PLAYER_CSACTION_6) return;
    // Sample the cue consumed by Player before the script publishes its next one.
    const auto* cue = play->csCtx.linkAction;
    if (!cue) return;
    if (PlayerTemporal_Observe().high || PlayerTemporal_RateStatus().effective != 20)
        Fail("Minuet scene cue executed outside the world update");
    ++check.scriptedUpdates;
    if (player->cueId == check.cueBefore || player->cueId == PLAYER_CUEID_NONE) return;
    if (player->cueId != cue->action) Fail("Minuet Player consumed a different cue from the scene");
    const auto& pos = player->actor.world.pos;
    const bool placed = pos.x == cue->startPos.x && pos.z == cue->startPos.z;
    if (placed) ++check.cuePlacements;
    if (check.cueChanges.size() >= 64) Fail("unexpected repeated Minuet cue changes");
    check.cueChanges.push_back({{"cue", cue->action}, {"placed", placed}});
}

void ObserveMinuetLesson(PlayState* play) {
    auto& check = minuetLesson;
    if (!check.enabled) return;
    const auto frame = static_cast<unsigned>(tick + 1);
    const bool ownsSong = CHECK_QUEST_ITEM(QUEST_SONG_MINUET);
    if (ownsSong != static_cast<bool>(Flags_GetEventChkInf(EVENTCHKINF_LEARNED_MINUET_OF_FOREST)) ||
        (check.grantTick && !ownsSong))
        Fail("Minuet lesson grant and learned event diverged");
    if (ownsSong && !check.grantTick) check.grantTick = frame;

    if (play->csCtx.state != CS_STATE_IDLE) {
        if (!check.startTick) check.startTick = frame;
        check.cutsceneFrames = std::max(check.cutsceneFrames, static_cast<unsigned>(play->csCtx.frames));
        if (play->state.input[0].press.button & BTN_A) ++check.advanceEdges;
        if (play->msgCtx.msgMode == MSGMODE_SONG_PLAYBACK_SUCCESS &&
            play->msgCtx.ocarinaAction == OCARINA_ACTION_PLAYBACK_MINUET &&
            play->msgCtx.lastPlayedSong == OCARINA_SONG_MINUET && !check.playbackSuccessTick)
            check.playbackSuccessTick = frame;
        return;
    }
    auto* player = GET_PLAYER(play);
    if (!check.startTick || !player->actor.draw || player->csAction ||
        (player->stateFlags1 & PLAYER_STATE1_IN_CUTSCENE) || !(player->actor.bgCheckFlags & BGCHECKFLAG_GROUND)) return;
    if (!check.controlTick) {
        check.controlTick = frame;
        check.controlPosition = player->actor.world.pos;
    }
    if (!check.movementTick && play->state.input[0].cur.stick_y && player->linearVelocity > 0.0f &&
        Math_Vec3f_DistXYZ(&player->actor.world.pos, &check.controlPosition) > 8.0f) {
        check.movementTick = frame;
        check.resumedHz = PlayerTemporal_RateStatus().effective;
    }
}

// Terminal only. LoadFile reinitializes global save state, so never resume
// gameplay or sample the replay after this check.
void VerifyProgressSave() {
    namespace fs = std::filesystem;
    const auto work = fs::canonical(fs::current_path());
    const auto dir = fs::canonical(Ship::Context::GetPathRelativeToAppDirectory("Save"));
    const auto file = dir / "file1.sav";
    const bool privateCopy = fixture.contains("continue_from") && fs::is_regular_file(fs::symlink_status(file)) &&
        fs::hard_link_count(file) == 1 && fs::is_regular_file(work / "progress-source.json");
    if (work.filename() != "work" || fs::canonical(output) != work.parent_path() / "output" ||
        dir != work / "Save" || (!privateCopy && fs::exists(fs::symlink_status(file))) ||
        fs::exists(fs::symlink_status(dir / "file1.temp")))
        Fail("Save check requires a fresh corpus work directory and unused or privately copied slot");

    auto progress = [] {
        return json{{"items", gSaveContext.inventory.items}, {"equipment", gSaveContext.inventory.equipment},
                    {"quest", gSaveContext.inventory.questItems}, {"events", gSaveContext.eventChkInf},
                    {"info", gSaveContext.infTable}, {"received", gSaveContext.itemGetInf}};
    };
    const auto before = progress();
    auto* manager = SaveManager::Instance;
    gSaveContext.fileNum = 0;
    if (privateCopy || castle.enabled || fixture.value("new_game_opening", 0)) {
        Play_PerformSave(gPlayState);
    } else {
        manager->SaveFile(0);
    }
    manager->ThreadPoolWait();
    if (!fs::is_regular_file(file) || !fs::file_size(file)) Fail("No disposable save written");
    manager->InitFile(false);
    // New-game inventory can match a blank slot exactly. Distinguish a no-op
    // load with a marker in the discarded in-memory state only.
    if (fixture.value("new_game_opening", 0)) gSaveContext.inventory.questItems |= 1u << QUEST_KOKIRI_EMERALD;
    if (before == progress()) Fail("Save check did not clear progression before loading");
    manager->LoadFile(0);
    if (greeting.enabled && gSaveContext.savedSceneNum != SCENE_KOKIRI_FOREST)
        Fail("Forest save lost the destination scene");
    if (fixture.value("check_kokiri_sword", false) && !(gSaveContext.sceneFlags[SCENE_KOKIRI_FOREST].chest & 1))
        Fail("Forest save lost the Kokiri Sword chest");
    if (castle.enabled && gSaveContext.savedSceneNum != SCENE_INSIDE_GANONS_CASTLE)
        Fail("Castle save lost the dungeon restart scene");
    const auto after = progress();
    json changed = json::array();
    for (const auto& entry : before.items()) {
        if (entry.value() != after.at(entry.key())) changed.push_back(entry.key());
    }
    if (!changed.empty() || !fs::is_regular_file(file)) Fail("Save round trip failed: " + changed.dump());
    std::ofstream(output / "progress-save.json") << json{{"passed", true}, {"bytes", fs::file_size(file)}};
}

void FinishMinuetLesson(PlayState* play) {
    const auto& check = minuetLesson;
    if (!check.enabled) return;
    const bool passed = check.grantTick && check.startTick >= check.grantTick && check.cutsceneFrames >= 1612 &&
        check.advanceEdges && check.playbackSuccessTick > check.startTick &&
        check.controlTick > check.playbackSuccessTick && check.movementTick > check.controlTick &&
        check.resumedHz == fixture.value("player_hz", 20u) &&
        check.scriptedUpdates && check.cuePlacements &&
        check.handoffHolds == (check.resumedHz == 120 ? 5 : 0);
    const json report = {{"passed", passed}, {"grant_tick", check.grantTick}, {"start_tick", check.startTick},
        {"cutscene_frames", check.cutsceneFrames}, {"advance_edges", check.advanceEdges},
        {"playback_success_tick", check.playbackSuccessTick},
        {"world_cue_placements", check.cuePlacements}, {"cue_changes", check.cueChanges},
        {"scripted_updates", check.scriptedUpdates}, {"handoff_holds", check.handoffHolds},
        {"control_tick", check.controlTick}, {"movement_tick", check.movementTick},
        {"resumed_hz", check.resumedHz}, {"final_text_id", play->msgCtx.textId},
        {"final_message_mode", play->msgCtx.msgMode}};
    { std::ofstream file(output / "minuet-lesson.json"); file << report.dump(2) << '\n'; }
    if (!passed) Fail("Minuet lesson incomplete: " + report.dump());
}

void ObserveFaroreReturnBoundary(PlayState* play) {
    auto& check = faroreReturn;
    if (!check.enabled) return;
    auto* player = GET_PLAYER(play);
    const uint64_t frame = tick + 1;
    if (!check.arrivalTick) {
        if (!check.choiceTick && play->msgCtx.textId == 0x3B && Message_GetState(&play->msgCtx) == TEXT_STATE_CHOICE)
            check.choiceTick = frame;
        if (!check.departureTick && play->transitionTrigger == TRANS_TRIGGER_START) {
            auto& point = gSaveContext.respawn[RESPAWN_MODE_TOP];
            if (!check.choiceTick || !gSaveContext.fw.set || point.data <= 0 || gSaveContext.respawnFlag != 3 ||
                play->nextEntranceIndex != point.entranceIndex || play->transitionType != TRANS_TYPE_FADE_WHITE_FAST ||
                Math_Vec3f_DistXYZ(&player->actor.world.pos, &point.pos) < 20.0f)
                Fail("Farore departure did not use the saved point after the Return choice");
            check.departureTick = frame;
            check.entrance = point.entranceIndex;
            check.room = point.roomIndex;
            check.anchor = point.pos;
        }
        return;
    }

    if (!check.revealTick) {
        if (!player->actor.draw) {
            ++check.hiddenUpdates;
            if (std::strcmp(NativeSimTest_PlayerActionName(player), "Player_Action_8085076C") ||
                player->av2.actionVar2 != check.hiddenUpdates)
                Fail("Farore arrival wait did not advance once per world update");
        } else {
            if (check.hiddenUpdates != 21 || play->roomCtx.curRoom.num != check.room)
                Fail("Farore arrival revealed Link outside its saved room or authored wait");
            check.revealTick = frame;
        }
    }
    const float distance = Math_Vec3f_DistXYZ(&player->actor.world.pos, &check.anchor);
    if (check.revealTick && (player->actor.bgCheckFlags & BGCHECKFLAG_GROUND)) {
        if (!check.groundedTick && distance < 1.0f) check.groundedTick = frame;
        if (check.groundedTick && distance > 8.0f && player->linearVelocity > 0.0f) {
            check.movedAfterArrival = true;
            check.resumedHz = PlayerTemporal_RateStatus().effective;
        }
    }
}

void FinishFaroreReturn() {
    const auto& check = faroreReturn;
    if (!check.enabled) return;
    const bool pointConsumed = !gSaveContext.fw.set && gSaveContext.respawn[RESPAWN_MODE_TOP].data == 0;
    const bool passed = check.choiceTick && check.departureTick && check.arrivalTick && check.revealTick &&
        check.groundedTick && check.movedAfterArrival && pointConsumed &&
        check.resumedHz == fixture.value("player_hz", 20u);
    const json report = {{"passed", passed}, {"choice_tick", check.choiceTick}, {"departure_tick", check.departureTick},
        {"arrival_tick", check.arrivalTick}, {"hidden_updates", check.hiddenUpdates}, {"reveal_tick", check.revealTick},
        {"grounded_tick", check.groundedTick}, {"moved_after_arrival", check.movedAfterArrival},
        {"resumed_hz", check.resumedHz}, {"point_consumed", pointConsumed},
        {"entrance", check.entrance}, {"room", check.room}, {"anchor", Vec(check.anchor)}};
    { std::ofstream file(output / "farore-return.json"); file << report.dump(2) << '\n'; }
    if (!passed) Fail("Farore return did not reach the saved point and restore control: " + report.dump());
}

void ApplyInitialPlayer() {
    if (fixture.value("underwater_pull", false)) {
        auto* p = GET_PLAYER(gPlayState);
        if (LINK_IS_CHILD || gPlayState->sceneNum != SCENE_WATER_TEMPLE || !fixture.contains("hookshot_torch"))
            Fail("underwater pull requires adult Link in Water Temple");
        gSaveContext.inventory.equipment |= OWNED_EQUIP_FLAG(EQUIP_TYPE_BOOTS, EQUIP_VALUE_BOOTS_IRON - 1) |
                                            OWNED_EQUIP_FLAG(EQUIP_TYPE_TUNIC, EQUIP_VALUE_TUNIC_ZORA - 1);
        Inventory_ChangeEquipment(EQUIP_TYPE_BOOTS, EQUIP_VALUE_BOOTS_IRON);
        Inventory_ChangeEquipment(EQUIP_TYPE_TUNIC, EQUIP_VALUE_TUNIC_ZORA);
        Player_SetEquipmentData(gPlayState, p);
        Player_SetBootData(gPlayState, p);
    }
    if (fixture.value("check_ruto_switch", false)) {
        // Return visit after leaving Ruto at the blue switch. The room
        // initializes its own Ruto and pressure plate from these story flags.
        Flags_SetInfTable(INFTABLE_RUTO_IN_JJ_MEET_RUTO);
        Flags_SetInfTable(INFTABLE_RUTO_IN_JJ_TALK_FIRST_TIME);
        Flags_SetInfTable(INFTABLE_143);
        Flags_SetInfTable(INFTABLE_147);
        Flags_SetInfTable(INFTABLE_140);
        Flags_UnsetInfTable(INFTABLE_145);
        rutoSwitch.active = true;
    }
    if (fixture.value("check_ruto_carry", false)) {
        if (gPlayState->sceneNum != SCENE_JABU_JABU || !LINK_IS_CHILD ||
            Flags_GetInfTable(INFTABLE_RUTO_IN_JJ_TALK_FIRST_TIME) || Flags_GetInfTable(INFTABLE_143))
            Fail("requires child before Ruto basement dialogue");
        Flags_SetInfTable(INFTABLE_RUTO_IN_JJ_MEET_RUTO);
        rutoCarry.enabled = true;
        rutoCarry.cross = fixture.value("ruto_cross", false);
    }
    if (fixture.value("check_gate_letter", false)) {
        PlaceAtGuard(gPlayState);
        return;
    }
    if (fixture.contains("anju_trade")) {
        PlaceAtAnju(gPlayState);
        return;
    }
    if (fixture.value("test_dungeon_progression", std::string()) == "boss-shutter") {
        // The actual route reaches this shutter after Darunia's introduction.
        Flags_SetInfTable(INFTABLE_SPOKE_TO_DARUNIA_IN_FIRE_TEMPLE);
        gSaveContext.inventory.equipment |= OWNED_EQUIP_FLAG(EQUIP_TYPE_TUNIC, EQUIP_VALUE_TUNIC_GORON - 1);
        Inventory_ChangeEquipment(EQUIP_TYPE_TUNIC, EQUIP_VALUE_TUNIC_GORON);
        Player_SetEquipmentData(gPlayState, GET_PLAYER(gPlayState));
    }
    if (fixture.contains("initial_room")) {
        auto* play = gPlayState;
        const auto room = fixture.at("initial_room").get<int>();
        if (room < 0 || room >= play->numRooms) Fail("fixture initial room is outside the authored scene");
        if (play->roomCtx.curRoom.num != room) {
            if (!Room_RequestNewRoom(play, &play->roomCtx, room) || !func_800973FC(play, &play->roomCtx)) {
                Fail("fixture initial room did not load");
            }
            Room_FinishRoomChange(play, &play->roomCtx);
        }
    }
    if (fixture.value("check_stair_chain", false)) Inventory_ChangeUpgrade(UPG_STRENGTH, 1);
    if (fixture.value("check_ledge_traversal", false)) {
        PlaceAtStaticLedge(gPlayState);
        return;
    }
    if (fixture.value("check_courtyard", false)) {
        if (!LINK_IS_CHILD || gPlayState->sceneNum != SCENE_CASTLE_COURTYARD_GUARDS_DAY ||
            Flags_GetEventChkInf(EVENTCHKINF_CAUGHT_BY_CASTLE_GUARDS)) Fail("Expected fresh daytime courtyard");
        for (Actor* a = gPlayState->actorCtx.actorLists[ACTORCAT_NPC].head; a; a = a->next) {
            if (a->id != ACTOR_EN_HEISHI1 || (a->params & 0xff) != 0 || !a->update) continue;
            auto& link = GET_PLAYER(gPlayState)->actor;
            Vec3f spot = a->world.pos;
            spot.x += 40 * Math_SinS(a->shape.rot.y);
            spot.z += 40 * Math_CosS(a->shape.rot.y);
            link.world.pos = link.prevPos = link.home.pos = spot;
            courtyard.active = true;
            return;
        }
        Fail("Missing first patrol");
    }
    if (fixture.value("check_flower", false)) {
        PlaceAtFlower(gPlayState);
        return;
    }
    if (fixture.value("check_shop_purchase", false)) {
        PlaceAtKokiriCounter(gPlayState);
        return;
    }
    if (fixture.value("test_dungeon_progression", std::string()) == "shutter") {
        PlaceAtProgressionShutter(gPlayState);
        return;
    }
    if (fixture.value("test_motion_effect",std::string()) == "scoop") {
        // Bottles scoop while wading, not swimming. Find a real shoreline at18 units depth.
        auto* play=gPlayState; auto* p=GET_PLAYER(play); auto* h=play->colCtx.colHeader;
        for(int w=0;w<h->numWaterBoxes;++w) {
            const float level=h->waterBoxes[w].ySurface, floor=level-18;
            for(int i=0;i<h->numPolygons;++i) {
                auto* poly=&h->polyList[i]; if(COLPOLY_GET_NORMAL(poly->normal.y)<0.5f) continue;
                Vec3f v[3],cuts[3];int n=0;
                CollisionPoly_GetVerticesByBgId(poly,BGCHECK_SCENE,&play->colCtx,v);
                for(int j=0;j<3;++j) {
                    const auto& a=v[j];const auto& b=v[(j+1)%3];
                    if((a.y<=floor && b.y>floor)||(b.y<=floor && a.y>floor)) {
                        const float t=(floor-a.y)/(b.y-a.y);
                        cuts[n++]={a.x+t*(b.x-a.x),floor,a.z+t*(b.z-a.z)};
                    }
                }
                if(n!=2) continue;
                Vec3f pos={(cuts[0].x+cuts[1].x)*0.5f,floor,(cuts[0].z+cuts[1].z)*0.5f};
                WaterBox* water=nullptr;float surface=pos.y;
                if(!WaterBox_GetSurface1(play,&play->colCtx,pos.x,pos.z,&surface,&water) || surface!=level) continue;
                p->actor.world.pos=p->actor.prevPos=p->actor.home.pos=pos;
                p->yaw=p->actor.shape.rot.y=p->actor.world.rot.y=0;
                Camera_InitPlayerSettings(GET_ACTIVE_CAM(play),p);
                return;
            }
        }
        Fail("scoop fixture requires a real shallow shoreline");
    }
    if (fixture.value("test_action_wait", std::string()) == "bean") {
        auto* bean = FindBean(gPlayState);
        auto* p = GET_PLAYER(gPlayState);
        p->actor.world.pos = bean->world.pos;
        p->actor.world.pos.z -= 20.0f;
        p->actor.prevPos = p->actor.home.pos = p->actor.world.pos;
        p->yaw = p->actor.world.rot.y = p->actor.shape.rot.y = 0;
        Camera_InitPlayerSettings(GET_ACTIVE_CAM(gPlayState), p);
        return;
    }
    if (fixture.contains("initial_waterbox")) {
        const auto index = fixture.at("initial_waterbox").get<int>();
        const auto* header = gPlayState->colCtx.colHeader;
        if (index < 0 || index >= header->numWaterBoxes) Fail("invalid swim waterbox");
        const auto& water = header->waterBoxes[index];
        auto* player = GET_PLAYER(gPlayState);
        player->actor.world.pos = {water.xMin + water.xLength * 0.5f, water.ySurface - 30.0f,
                                   water.zMin + water.zLength * 0.5f};
        player->actor.prevPos = player->actor.home.pos = player->actor.world.pos;
        Camera_InitPlayerSettings(GET_ACTIVE_CAM(gPlayState), player);
    }
    if (!fixture.contains("initial_player")) return;
    auto& init = fixture.at("initial_player");
    Player* player = GET_PLAYER(gPlayState);
    if (init.contains("pos")) {
        auto& pos = init.at("pos");
        player->actor.world.pos = {pos.at(0).get<float>(),pos.at(1).get<float>(),pos.at(2).get<float>()};
        player->actor.prevPos = player->actor.world.pos;
        if (fixture.value("settle_initial_player",false)) player->actor.home.pos = player->actor.world.pos;
    }
    if (init.contains("yaw")) {
        player->yaw = init.at("yaw").get<int16_t>();
        player->actor.world.rot.y = player->actor.shape.rot.y = player->yaw;
    }
    if (fixture.value("align_camera", false)) Camera_InitPlayerSettings(GET_ACTIVE_CAM(gPlayState), player);
    const auto progression = fixture.value("test_dungeon_progression", std::string());
    if (fixture.value("check_gohma_eye", false)) PlaceGohmaOnFloor(gPlayState);
    if (progression == "baba-damage" ||
        (fixture.value("check_combat_item", false) && fixture.value("setup_aim_item", -1) == ITEM_NUT)) {
        auto* play = gPlayState;
        float nearest = std::numeric_limits<float>::max();
        for (auto* actor = play->actorCtx.actorLists[ACTORCAT_ENEMY].head; actor; actor = actor->next) {
            if (actor->id != ACTOR_EN_DEKUBABA || !actor->update) continue;
            const float distance = Math_Vec3f_DistXYZ(&player->actor.world.pos, &actor->home.pos);
            if (distance >= nearest) continue;
            nearest = distance;
            dungeonProgression.actor = actor;
        }
        if (!dungeonProgression.actor) Fail("no authored Deku Baba in the starting room");
        Vec3f home = dungeonProgression.actor->home.pos;
        const s16 yaw = Math_Vec3f_Yaw(&player->actor.world.pos, &home);
        Vec3f pos = {home.x - 42.0f * Math_SinS(yaw), home.y + 40.0f, home.z - 42.0f * Math_CosS(yaw)};
        CollisionPoly* floor = nullptr;
        s32 bgId = BGCHECK_SCENE;
        pos.y = BgCheck_EntityRaycastFloor5(play, &play->colCtx, &floor, &bgId, &player->actor, &pos);
        if (!floor || bgId != BGCHECK_SCENE || std::abs(pos.y - home.y) > 15.0f)
            Fail("no level approach to the fixture Deku Baba");
        player->actor.world.pos = player->actor.prevPos = player->actor.home.pos = pos;
        player->yaw = player->actor.world.rot.y = player->actor.shape.rot.y = yaw;
        Camera_InitPlayerSettings(GET_ACTIVE_CAM(play), player);
    }
    if (progression == "chest" || progression == "large-chest" || progression == "chest-wall") SpawnProgressionChest(gPlayState, progression == "large-chest");
}
void ApplySetup() {
    if (fixture.value("check_lens", false)) {
        if (gPlayState->actorCtx.lensActive || gSaveContext.magic < 2 || fixture.value("setup_aim_item", -1) != ITEM_LENS)
            Fail("Expected inactive Lens with magic");
        lensCheck.enabled = true;
        lensCheck.magic = gSaveContext.magic;
        lensCheck.eye = gPlayState->mainCamera.eye;
        const auto target = fixture.at("walk_toward_xz").get<std::array<float, 2>>();
        lensCheck.goal = {target[0], 0, target[1]};
        gSaveContext.inventory.items[SLOT_LENS] = ITEM_LENS;
        gSaveContext.equips.cButtonSlots[0] = SLOT_LENS;
    }
    if (fixture.contains("puzzle_route")) {
        const auto& route = fixture.at("puzzle_route");
        for (int flag : route.at("switches").get<std::vector<int>>()) {
            if (flag < 0 || flag >= 32 || Flags_GetSwitch(gPlayState, flag)) Fail("Expected clear puzzle switch");
            puzzleRoute.mask |= 1u << flag;
        }
        const auto point = route.at("goal").get<std::array<float, 3>>();
        puzzleRoute.goal = {point[0], point[1], point[2]};
        puzzleRoute.radius = route.at("radius").get<float>();
        if (!puzzleRoute.mask || !(puzzleRoute.radius > 0) ||
            Math_Vec3f_DistXYZ(&GET_PLAYER(gPlayState)->actor.world.pos, &puzzleRoute.goal) <= puzzleRoute.radius)
            Fail("Expected an uncompleted puzzle route");
    }
    if (fixture.value("check_pedestal", false)) {
        auto* p = GET_PLAYER(gPlayState);
        if (!p->interactRangeActor || p->interactRangeActor->id != ACTOR_BG_TOKI_SWD)
            Fail("Expected pedestal offer");
        pedestal.enabled = true;
        pedestal.child = LINK_IS_CHILD;
    }
    greeting.enabled = fixture.value("continue_from", "") == "new-game-opening-120";
    greeting.returning = fixture.value("continue_from", "") == "forest-greeting-120";
    if (greeting.returning) {
        if (gPlayState->sceneNum != SCENE_LINKS_HOUSE || !LINK_IS_CHILD ||
            !Flags_GetInfTable(INFTABLE_GREETED_BY_SARIA) || gSaveContext.inventory.questItems ||
            (gSaveContext.inventory.equipment & OWNED_EQUIP_FLAG(EQUIP_TYPE_SWORD, EQUIP_INV_SWORD_KOKIRI)))
            Fail("Expected greeted child before Kokiri Sword acquisition");
        greeting.enabled = true;
    }
    if (greeting.enabled && !greeting.returning && (gPlayState->sceneNum != SCENE_LINKS_HOUSE || !LINK_IS_CHILD ||
                             Flags_GetInfTable(INFTABLE_GREETED_BY_SARIA) || gSaveContext.inventory.questItems))
        Fail("Expected the child opening save before Saria's greeting");
    castle.enabled = fixture.value("castle_approach", false);
    castle.restart = fixture.value("continue_from", "") == "castle-approach-120";
    if (castle.restart &&
        (gPlayState->sceneNum != SCENE_INSIDE_GANONS_CASTLE ||
         gSaveContext.savedSceneNum != SCENE_INSIDE_GANONS_CASTLE ||
         !Flags_GetEventChkInf(EVENTCHKINF_RAINBOW_BRIDGE_BUILT) ||
         !CHECK_QUEST_ITEM(QUEST_MEDALLION_SHADOW) || !CHECK_QUEST_ITEM(QUEST_MEDALLION_SPIRIT) ||
         INV_CONTENT(ITEM_ARROW_LIGHT) != ITEM_ARROW_LIGHT))
        Fail("Castle restart lost the bridge, prerequisites or dungeon");
    SetupBossExit(gPlayState);
    timeBlock.enabled = fixture.value("check_time_block", false);
    pairedBlock.flag = fixture.value("paired_block_switch", -1);
    waterPanel.target = fixture.value("water_panel", 0);
    if (waterPanel.target < 0 || waterPanel.target > 3) Fail("Invalid Water Temple panel");
    if (fixture.value("mechanic_case", std::string()) == "c-up-look") gSaveContext.health = 16;
    SetupDungeonProgression(gPlayState);
    SetupPickupSwitch(gPlayState);
    SetupArrowSwitch(gPlayState);
    SetupCombatItem(gPlayState);
    SetupGohmaContact(gPlayState);
    SetupRangedContact(gPlayState);
    SetupGalleryProgress(gPlayState);
    SetupFishingSession(gPlayState);
    boomerang.enabled = fixture.value("check_boomerang", false);
    if (gateLetter.guard) {
        auto* player = GET_PLAYER(gPlayState);
        if (player->talkActor != gateLetter.guard || player->exchangeItemId != EXCH_ITEM_LETTER_ZELDA)
            Fail("guard did not offer letter exchange");
        INV_CONTENT(ITEM_LETTER_ZELDA) = ITEM_LETTER_ZELDA;
        gSaveContext.equips.buttonItems[1] = ITEM_LETTER_ZELDA;
        gSaveContext.equips.cButtonSlots[0] = SLOT_TRADE_CHILD;
    }
    SetupAnjuTrade(gPlayState);
    SetupShopPurchase(gPlayState);
    if (ledgeTraversal.wallIndex >= 0) ledgeTraversal.initialHealth = gSaveContext.health;
    SetupHardLanding(gPlayState);
    SetupFairyRevival(gPlayState);
    SetupGameOver(gPlayState);
    SetupBombRelease();
    if (fixture.value("check_stair_chain", false)) {
        for (Actor* a = gPlayState->actorCtx.actorLists[ACTORCAT_BG].head; a; a = a->next)
            if (a->id == ACTOR_BG_DDAN_KD && a->update) stairRoute.stairs = a;
        if (!stairRoute.stairs || Flags_GetSwitch(gPlayState, stairRoute.stairs->params))
            Fail("Expected raised Dodongo stairs");
    }
    SetupBombchu(gPlayState);
    SetupRedeadGrab(gPlayState);
    SetupLikeLikeGrab(gPlayState);
    if (warpPad) {
        songWarp.verifyArrival = fixture.contains("warp_song") || fixture.value("check_minuet_arrival", false);
        if (fixture.contains("continue_from")) {
            if (!CHECK_QUEST_ITEM(warpPad->quest) || !Flags_GetEventChkInf(warpPad->learned) ||
                gSaveContext.equips.buttonItems[3] != gSaveContext.inventory.items[SLOT_OCARINA] ||
                gSaveContext.equips.cButtonSlots[2] != SLOT_OCARINA)
                Fail("Missing learned song or saved C-right ocarina binding");
        } else {
            gSaveContext.inventory.questItems |= 1u << warpPad->quest;
            if (songWarp.verifyArrival) Flags_SetEventChkInf(warpPad->learned);
        }
    }
    minuetLesson.enabled = fixture.value("check_minuet_lesson", false);
    if (minuetLesson.enabled) {
        if (Flags_GetEventChkInf(EVENTCHKINF_LEARNED_MINUET_OF_FOREST))
            Fail("Minuet lesson requires a save before Sheik's teaching event");
        gSaveContext.inventory.questItems &= ~(1u << QUEST_SONG_MINUET);
    }
    SetupDynaChecks();
    SetupActionClocks();
    SetupMotionEffects();
    SetupJabuEntry(gPlayState);
    SetupBottleFish(gPlayState);
    SetupMilk(gPlayState);
    spellWaitChecks = {};
    spellWaitChecks.kind = fixture.value("test_spell_wait", std::string());
    spellWaitChecks.initialMagic = gSaveContext.magic;
    faroreReturn.enabled = fixture.value("check_farore_return", false);
    actionRateChecks = {};
    actionRateChecks.kind = fixture.value("test_action_rate", std::string());
    actionRateChecks.analogStruggle = fixture.value("test_analog_struggle", 0) != 0;
    actionWaitChecks = {};
    actionWaitChecks.kind = fixture.value("test_action_wait", std::string());
    actionWaitChecks.initialHealth = gSaveContext.health;
    if (actionWaitChecks.kind == "bean") {
        actionWaitChecks.bean = FindBean(gPlayState);
        if (Flags_GetSwitch(gPlayState, actionWaitChecks.bean->params & 0x3f)) Fail("soil is already planted");
        INV_CONTENT(ITEM_BEAN) = ITEM_BEAN;
        Inventory_ChangeAmmo(ITEM_BEAN, 2 - AMMO(ITEM_BEAN));
        gSaveContext.equips.buttonItems[1] = ITEM_BEAN;
        gSaveContext.equips.cButtonSlots[0] = SLOT_BEAN;
        actionWaitChecks.initialAmmo = AMMO(ITEM_BEAN);
    }
    playerItemTimerChecks.kind = fixture.value("test_item_timer", std::string());
    if (playerItemTimerChecks.kind == "hover") {
        Inventory_ChangeEquipment(EQUIP_TYPE_BOOTS, EQUIP_VALUE_BOOTS_HOVER);
        Player_SetEquipmentData(gPlayState, GET_PLAYER(gPlayState));
    } else if (playerItemTimerChecks.kind == "stick") {
        Inventory_ChangeAmmo(ITEM_STICK, 2 - AMMO(ITEM_STICK));
        gSaveContext.equips.buttonItems[1] = ITEM_STICK;
    }
    if (fixture.contains("setup_aim_item")) {
        const auto item = fixture.at("setup_aim_item").get<uint8_t>();
        if (item == ITEM_BLUE_FIRE && puzzleRoute.mask) {
            gSaveContext.inventory.items[SLOT_BOTTLE_1] = item;
            gSaveContext.equips.cButtonSlots[0] = SLOT_BOTTLE_1;
        }
        gSaveContext.equips.buttonItems[1] = item;
    }
    if (fixture.value("surface_probe", false)) {
        json surfaces = json::array();
        auto* header = gPlayState->colCtx.colHeader;
        for (int i = 0; i < header->numPolygons && surfaces.size() < 128; ++i) {
            auto* poly = &header->polyList[i];
            auto flags = SurfaceType_GetWallFlags(&gPlayState->colCtx, poly, BGCHECK_SCENE);
            if (!(flags & (WALL_FLAG_CLIMBABLE | WALL_FLAG_LADDER | WALL_FLAG_CRAWLSPACE))) continue;
            Vec3f vertices[3];
            CollisionPoly_GetVerticesByBgId(poly, BGCHECK_SCENE, &gPlayState->colCtx, vertices);
            surfaces.push_back({{"index",i},{"flags",flags},{"vertices",{Vec(vertices[0]),Vec(vertices[1]),Vec(vertices[2])}},
                {"normal",{COLPOLY_GET_NORMAL(poly->normal.x),COLPOLY_GET_NORMAL(poly->normal.y),COLPOLY_GET_NORMAL(poly->normal.z)}}});
        }
        std::ofstream file(output / "traversal-surfaces.json"); file << surfaces.dump(2) << '\n';
    }
    if (fixture.value("observe_roll",false)) Player_SetupRoll(GET_PLAYER(gPlayState),gPlayState);
    if (fixture.value("stalfos_arena",0)) {
        for (auto* a=gPlayState->actorCtx.actorLists[ACTORCAT_ENEMY].head;a;a=a->next)
            if(a->id==ACTOR_EN_TEST && a->update &&
               (a->params==STALFOS_TYPE_1 || StalfosTemporal_GroundArenaActor(a))) {
                if(stalfosTestActor) Fail("arena spawned more than one duel opponent");
                stalfosTestActor=reinterpret_cast<EnTest*>(a);
            }
        const bool outdoor=fixture.value("stalfos_arena",0)==2;
        if(!stalfosTestActor || (outdoor ? gPlayState->sceneNum!=SCENE_HYRULE_FIELD : gPlayState->roomCtx.curRoom.num!=6))
            Fail("Stalfos arena unavailable");
        if (fixture.value("stalfos_force_culled",false)) {
            // Exercise the real culling decision without changing camera/input
            // or bypassing the selected actor's movement/contact scheduler.
            stalfosTestActor->actor.uncullZoneForward=-100000.0f;
            stalfosTestActor->actor.uncullZoneScale=0;
            stalfosTestActor->actor.uncullZoneDownward=0;
        }
        // A real slash entry gives an exact animation/window timing oracle before
        // ordinary decisions resume. Keep the initial attack out of reach.
        if (!fixture.value("stalfos_contact_mode",std::string()).empty()) {
            auto* p=GET_PLAYER(gPlayState);
            auto& a=stalfosTestActor->actor;
            a.world.pos=p->actor.world.pos; a.world.pos.z-=fixture.value("stalfos_test_distance",70.0f);
            a.prevPos=a.world.pos; a.home.pos.y=a.world.pos.y;
            a.shape.rot.y=a.world.rot.y=0;
            a.speedXZ=0; a.velocity={};
            p->actor.shape.rot.y=p->actor.world.rot.y=p->yaw=-0x8000;
            Camera_InitPlayerSettings(GET_ACTIVE_CAM(gPlayState),p);
        }
        EnTest_SetupSlashDown(stalfosTestActor);
        stalfosInitialHealth=stalfosTestActor->actor.colChkInfo.health;
        stalfosPlayerHealth=gSaveContext.health;
    }
    mechanicHealth = gSaveContext.health;
    if (fixture.value("mechanic_case", std::string()) == "bomb") {
        const auto pos = GET_PLAYER(gPlayState)->actor.world.pos;
        auto* bomb = reinterpret_cast<EnBom*>(Actor_Spawn(&gPlayState->actorCtx, gPlayState,
            ACTOR_EN_BOM, pos.x, pos.y, pos.z + 15.0f, 0, 0, 0, BOMB_BODY));
        if (!bomb) Fail("bomb fixture could not spawn bomb");
        bomb->timer = 30; // Shorten only the test's wait; use the real fuse/explosion/collision path.
    }
    if (fixture.value("validate_world_contacts", false)) {
        const auto result = PlayerContact::ValidateWorldContacts();
        { std::ofstream file(output / "world-contact-checks.json"); file << result.dump(2) << '\n'; }
        if (result.at("failures") != 0) Fail("native world contact checks failed");
    }
    if (fixture.contains("setup_shield")) {
        Inventory_ChangeEquipment(EQUIP_TYPE_SHIELD, fixture.at("setup_shield").get<uint16_t>());
        Player_SetEquipmentData(gPlayState, GET_PLAYER(gPlayState));
    }
    if (fixture.contains("setup_navi_timer")) gSaveContext.naviTimer = fixture.at("setup_navi_timer").get<uint16_t>();
    if (fixture.contains("message_text_id")) {
        Message_StartTextbox(gPlayState, fixture.at("message_text_id").get<uint16_t>(), nullptr);
    }
    if (fixture.value("spawn_ice_keese", false)) {
        // Fixture construction through the real spawn path, with its scene object
        // already loaded. The actor's unchanged limb draw consumes gameplay RNG.
        int objectIndex = Object_GetIndex(&gPlayState->objectCtx, OBJECT_FIREFLY);
        if (objectIndex < 0 || !Object_IsLoaded(&gPlayState->objectCtx, objectIndex))
            Fail("ice Keese fixture requires the loaded Firefly object bank");
        Camera* camera = GET_ACTIVE_CAM(gPlayState);
        if (!camera || !Actor_Spawn(&gPlayState->actorCtx, gPlayState, ACTOR_EN_FIREFLY,
                camera->at.x, camera->at.y + 30.0f, camera->at.z, 0, 0, 0, 4))
            Fail("ice Keese fixture spawn failed");
    }
    if (fixture.contains("hud_timer_seconds")) {
        // Use the real HUD state-machine entry. Interface_Draw owns subsequent
        // preview, movement and per-second countdown; the runner never ticks it.
        Interface_SetTimer(fixture.at("hud_timer_seconds").get<int16_t>());
    }
    if (fixture.contains("ocarina_memory_round")) {
        // This is the real three-note memory-game initialization, including its
        // audio RNG coupling and nonrepeat rule, not synthetic random draws.
        AudioOcarina_MemoryGameInit(fixture.at("ocarina_memory_round").get<uint8_t>());
    }
    if (!fixture.value("settle_initial_player",false)) ApplyInitialPlayer();
    interactionKind = fixture.value("world_interaction", std::string());
    if (!interactionKind.empty()) {
        auto* p = GET_PLAYER(gPlayState);
        s16 id = ACTOR_EN_KUSA, params = 0;
        float distance = 40.0f;
        if (interactionKind == "body" && fixture.value("blocking_mido", false)) {
            Flags_UnsetEventChkInf(EVENTCHKINF_SHOWED_MIDO_SWORD_SHIELD);
            Flags_UnsetEventChkInf(EVENTCHKINF_SPOKE_TO_MIDO_AFTER_DEKU_TREES_DEATH);
            Flags_UnsetEventChkInf(EVENTCHKINF_OBTAINED_ZELDAS_LETTER);
            for (Actor* a = gPlayState->actorCtx.actorLists[ACTORCAT_NPC].head; a; a = a->next)
                if (a->id == ACTOR_EN_MD && a->update) { interactionTarget = a; break; }
            if (!interactionTarget) Fail("body fixture requires the scene's blocking Mido");
        } else if (interactionKind == "npc" || interactionKind == "body") {
            id = ACTOR_EN_KO; params = -1; distance = 45.0f;
            for (Actor* a = gPlayState->actorCtx.actorLists[ACTORCAT_NPC].head; a; a = a->next)
                if (a->id == ACTOR_EN_KO && a->update && (a->params & 0xff) < 3) {
                    params = 0xff00 | (a->params & 0xff); break;
                }
            if (params == -1) Fail("NPC interaction needs an existing ordinary Kokiri model in this scene");
        } else if (interactionKind != "grass") Fail("unknown world interaction fixture");
        if (!interactionTarget) interactionTarget = Actor_Spawn(&gPlayState->actorCtx, gPlayState, id,
            p->actor.world.pos.x + Math_SinS(p->yaw) * distance, p->actor.world.pos.y,
            p->actor.world.pos.z + Math_CosS(p->yaw) * distance, 0, p->yaw + 0x8000, 0, params);
        if (!interactionTarget || !interactionTarget->update) Fail("world interaction target could not spawn");
        interactionBushes = gSaveContext.ship.stats.count[COUNT_BUSHES_CUT];
        interactionContacts = PlayerContact::Inspect().at("world_contacts").get<uint64_t>();
    }
    if (fixture.value("spawn_cuttable_sign", false) || fixture.value("spawn_distant_target", false)) {
        int objectIndex = Object_GetIndex(&gPlayState->objectCtx, OBJECT_KANBAN);
        if (objectIndex < 0 || !Object_IsLoaded(&gPlayState->objectCtx, objectIndex))
            Fail("cuttable sign fixture requires the loaded Kanban object bank");
        Player* p = GET_PLAYER(gPlayState);
        const bool distant = fixture.value("spawn_distant_target", false);
        const float distance = distant ? 450.0f : 45.0f;
        Actor* sign = Actor_Spawn(&gPlayState->actorCtx, gPlayState, ACTOR_EN_KANBAN,
                p->actor.world.pos.x + Math_SinS(p->yaw) * distance, p->actor.world.pos.y,
                p->actor.world.pos.z + Math_CosS(p->yaw) * distance, 0, p->yaw + 0x8000, 0, 0);
        if (!sign) Fail("cuttable sign fixture spawn failed");
        // Construct a no-contact friendly target with the engine's 700-unit
        // attention range. Default signs only acquire within 70 units, inside
        // the deliberately conservative unbridged-contact exclusion region.
        // No target lock, camera state, actor update or damage is synthesized.
        if (distant) { sign->targetMode = 4; distantTarget = sign; }
        if (fixture.value("validate_contact_bridge",false)) bridgeTarget = sign;
    }
    SetupDoorLockChecks();
}
} // namespace

const json& NativeSimTest_GetFixture() { return fixture; }

extern "C" void NativeSimTest_PlayerStepCommitted(PlayState* play) {
    if (!enabled || !measuring || NativeSimTest_ConfigInt("player_hz",20) == 20) return;
    const auto t=PlayerTemporal_Observe();
    if (fixture.value("bridge_invalidate_target",false) && !bridgeInvalidated &&
        PlayerContact::Inspect().at("pending").get<unsigned>()) {
        if (!bridgeTarget) Fail("contact invalidation requires the controlled live target");
        // Normal actor-lifetime operation, never a fault or stale-pointer dereference.
        Actor_Kill(bridgeTarget); bridgeTarget = nullptr; bridgeInvalidated = true;
    }
    if (!t.okay) Fail("Player scheduler contract failure: " + PlayerTemporal_Inspect().dump());
    for (const char* owner : {"actors", "collision", "blink", "scripts", "environment", "hud", "message", "audio"})
        if (worldOpportunities[owner] != 1) Fail(std::string("world opportunity missing or multiplied: ") + owner);
    Player* player=GET_PLAYER(play);
    if (fishingSession.enabled && player->heldItemAction == PLAYER_IA_FISHING_POLE) ++fishingSession.playerSteps;
    ObserveLiveIndicators(player);
    if (fixture.value("observe_live_indicators",false) &&
        (worldOpportunities["player_world_indicators"] != 1 || worldOpportunities["idle_choice"] > 1))
        Fail("world hint/idle producer opportunity multiplied");
    Actor* target=player->focusActor;
    StepObservation current;
    current.temporal=t;current.player=*player;current.worldTick=tick;
    current.cameraInput=GET_ACTIVE_CAM(play)->inputDir;current.cameraMode=GET_ACTIVE_CAM(play)->mode;
    if (target) { current.targetPosition=target->world.pos;current.targetFocus=target->focus.pos; }
    stepRing.Push(current); // Before validation, so the offending observation is retained.
    const unsigned q=120/NativeSimTest_ConfigInt("player_hz",20);
    ObserveSpin(player, highSteps * q);
    if (fixture.contains("mount_response_q") && highSteps * q <= fixture.at("mount_response_q").get<uint64_t>()) {
        const bool expectedMounted = highSteps * q == fixture.at("mount_response_q").get<uint64_t>();
        const bool mounted = (player->stateFlags1 & PLAYER_STATE1_ON_HORSE) && player->actor.parent;
        if (mounted != expectedMounted) Fail("horse mount did not start on the pressed Player step");
    }
    if (interactionKind == "npc" && interactionTalkQ == UINT64_MAX &&
        player->talkActor == interactionTarget && (player->actor.flags & ACTOR_FLAG_TALK))
        interactionTalkQ = highSteps * q;
    if (interactionKind == "npc" && interactionTextboxQ == UINT64_MAX &&
        play->msgCtx.talkActor == interactionTarget && play->msgCtx.msgMode != MSGMODE_NONE)
        interactionTextboxQ = highSteps * q;
    const bool intermediate=t.start%6!=0;
    // Warp-out clears the draw callback and shop browsing suppresses its
    // skeleton branch. The affected world steps commit without a traversal.
    const bool hiddenWorldStep = !intermediate && (!player->actor.draw || (player->stateFlags2 & PLAYER_STATE2_DISABLE_DRAW));
    hiddenWorldSteps += hiddenWorldStep;
    const unsigned poseAdvances = intermediate ? PlayerTemporal_PresentationPacket() != nullptr : !hiddenWorldStep;
    if (posePending || poseChecks != committedPoseChecks + !hiddenWorldStep ||
        (!hiddenWorldStep && t.pose != poseSerialBeforeStep + poseAdvances))
        Fail("missing or repeated authoritative pose for the committed Player step");
    committedPoseChecks = poseChecks;
    if (galleryProgress.closed) ++galleryProgress.highStepsAfterResults;
    if (shopPurchase.fanfare && shopPurchase.exitTick) ++shopPurchase.highStepsAfterExit;
    Actor* expectedTarget = distantTarget ? distantTarget :
        (fixture.value("bridge_z_target",false) ? bridgeTarget : nullptr);
    if (expectedTarget && t.consumingStep==t.step && (t.pressed&BTN_Z) &&
        (target!=expectedTarget || current.cameraMode!=2 || GET_ACTIVE_CAM(play)->target!=target))
        Fail("friendly target/camera not acquired at next Player boundary");
    // During a world-owned freeze or pause, canonical draws can still publish
    // poses. Compare per-step deltas only between adjacent high-rate samples.
    if (havePreviousStep && t.start < previousStep.temporal.end) Fail("Player step observation moved backwards");
    if (havePreviousStep && t.start > previousStep.temporal.end) ++highObservationGaps;
    if (havePreviousStep && t.start == previousStep.temporal.end) {
        const auto& a=previousStep.player;const auto& b=*player;
        if (t.pose!=previousStep.temporal.pose+poseAdvances) Fail("missing or repeated authoritative pose");
        // Traversal can explicitly align to a wall or attach to a parent after
        // free integration. In particular, grabbed Dyna walls use func_8083F524
        // even without BGCHECKFLAG_WALL. Dyna fixtures separately check the real
        // actor's world intent/motion and unchanged intermediate ownership.
        const bool traversal = (a.stateFlags2 | b.stateFlags2) &
            (PLAYER_STATE2_CRAWLING | PLAYER_STATE2_GRABBING_DYNAPOLY) ||
            (a.stateFlags1 | b.stateFlags1) & (PLAYER_STATE1_CLIMBING_LADDER | PLAYER_STATE1_ON_HORSE);
        // func_808529D0 can place Link directly at a newly consumed cue.
        // In that case the XZ endpoint is the authored cue, not a velocity integration.
        // func_8006450C leaves linkAction unset in an idle context. A one-point
        // camera can put Link in a cutscene action without a running cue script.
        // Only inspect the cue for the scripted action that consumes it.
        const auto* cue = b.csAction == PLAYER_CSACTION_6 && play->csCtx.state != CS_STATE_IDLE &&
                          play->csCtx.state != CS_STATE_UNSKIPPABLE_INIT ? play->csCtx.linkAction : nullptr;
        const bool cuePlacement = intermediate && a.csAction == PLAYER_CSACTION_6 && b.csAction == PLAYER_CSACTION_6 &&
            a.cueId != b.cueId && cue && b.cueId == cue->action &&
            b.actor.world.pos.x == cue->startPos.x && b.actor.world.pos.z == cue->startPos.z;
        if (minuetLesson.enabled && intermediate && play->csCtx.state != CS_STATE_IDLE &&
            (play->csCtx.linkAction || gSaveContext.cutsceneIndex >= 0xFFF0))
            Fail("intermediate Player step ran during a scripted Minuet cue");
        if (!traversal && !cuePlacement && a.actionFunc == b.actionFunc && !a.skelAnime.movementFlags && !b.skelAnime.movementFlags &&
            !((a.actor.bgCheckFlags|b.actor.bgCheckFlags)&8) && intermediate) {
            const float dx=b.actor.velocity.x*(q*.25f),dz=b.actor.velocity.z*(q*.25f);
            const auto contact = PlayerContact::ObserveBodyMotion();
            const float x = contact.evaluated ? contact.before[0] : b.actor.world.pos.x;
            const float z = contact.evaluated ? contact.before[2] : b.actor.world.pos.z;
            if (a.actor.world.pos.x+dx!=x || a.actor.world.pos.z+dz!=z ||
                (contact.evaluated && (contact.after[0]!=b.actor.world.pos.x || contact.after[2]!=b.actor.world.pos.z)))
                Fail("horizontal velocity map mismatch");
            ++motionChecks;if (!Equal(a.actor.world.pos,b.actor.world.pos)) ++movingChecks;
        }
        const auto& x=a.skelAnime;const auto& y=b.skelAnime;
        if (!(b.stateFlags1 & PLAYER_STATE1_ON_HORSE) &&
            previousStep.temporal.animation==t.animation && x.morphWeight==0 && y.morphWeight==0 && (y.mode==0 || y.mode==2)) {
            // C-Up and weapon first person hold the base animation:
            // Player_Action_8084B1D8 never calls LinkAnimation_Update on it.
            // Check that hold exactly instead of imposing the idle/slash advance rule.
            const bool heldFirstPerson = a.actionFunc == b.actionFunc &&
                !std::strcmp(NativeSimTest_PlayerActionName(player), "Player_Action_8084B1D8");
            // Freeze deliberately holds its base pose until struggle releases it;
            // the release opportunity itself still executes the frozen branch.
            const bool heldFrozen = a.actionFunc == b.actionFunc && a.av1.actionVar1 >= 0 &&
                !std::strcmp(NativeSimTest_PlayerActionName(player), "Player_Action_8084FB10");
            // Talk closure holds until its world handoff, rather than advancing
            // the base animation on the intervening Player-only opportunities.
            const bool heldTalkClosing = intermediate && a.actionFunc == b.actionFunc &&
                !std::strcmp(NativeSimTest_PlayerActionName(player), "Player_Action_Talk") &&
                Message_GetState(&play->msgCtx) == TEXT_STATE_CLOSING;
            // Handle-door release changes endFrame only after updating against
            // the old zero endpoint. This step must hold zero, then advance next time.
            const bool heldDoorRelease = !intermediate && a.actionFunc == b.actionFunc &&
                !std::strcmp(NativeSimTest_PlayerActionName(player), "Player_Action_80845EF8") &&
                x.mode == 2 && y.mode == 2 && x.curFrame == 0.0f && x.endFrame == 0.0f &&
                y.endFrame == y.animLength - 1.0f && a.av2.actionVar2 == 0 && b.av2.actionVar2 == 1 &&
                a.doorTimer == 1 && b.doorTimer == 0;
            // Parallel/hostile guard blends authored samples through unk_868;
            // func_808401B0 does not advance skelAnime.curFrame after entry.
            const bool heldGuardBlend = a.actionFunc == b.actionFunc && a.av2.actionVar2 == 0 &&
                !std::strcmp(NativeSimTest_PlayerActionName(player), "Player_Action_80840450");
            // Both running actions sample their lower-body pose through unk_868
            // in func_80841EE4. The base animation's curFrame holds.
            const char* action = NativeSimTest_PlayerActionName(player);
            const bool heldRunBlend = a.actionFunc == b.actionFunc &&
                (!std::strcmp(action, "Player_Action_80842180") || !std::strcmp(action, "Player_Action_8084227C"));
            // The moving shutter walk samples locomotion through unk_868.
            // The locked wait and stationary exit instead advance skelAnime.
            const bool heldShutterWalkBlend = a.actionFunc == b.actionFunc && a.av2.actionVar2 != 0 &&
                a.linearVelocity != 0.0f &&
                !std::strcmp(NativeSimTest_PlayerActionName(player), "Player_Action_80845CA4");
            // The closing shutter can hand control to its surprise cutscene
            // after Player's world update. That handoff retains the final pose
            // until the cutscene action initializes its own animation.
            const bool heldShutterCutsceneHandoff = b.csAction == 2 &&
                !std::strcmp(NativeSimTest_PlayerActionName(const_cast<Player*>(&a)), "Player_Action_80845CA4") &&
                !std::strcmp(NativeSimTest_PlayerActionName(player), "Player_Action_CsAction");
            // The interrupted knockback action returns PLAYER_INTERRUPT_NEW_ACTION
            // from Player_TryActionInterrupt and skips LinkAnimation_Update.
            // The attention camera initializes its own animation on the next call.
            const bool heldAttentionInterrupt = a.csAction == PLAYER_CSACTION_1 && b.csAction == PLAYER_CSACTION_1 &&
                play->csCtx.state == CS_STATE_IDLE && x.curFrame >= x.endFrame - 16.0f &&
                !std::strcmp(NativeSimTest_PlayerActionName(const_cast<Player*>(&a)), "Player_Action_8084370C") &&
                !std::strcmp(action, "Player_Action_CsAction");
            // Both exit paths return before advancing the last pose. The pose
            // continues to hold until func_80852944 completes action 7 and clears it.
            const bool heldCutsceneExit = a.actionFunc == b.actionFunc && b.csAction == PLAYER_CSACTION_7 &&
                !std::strcmp(action, "Player_Action_CsAction") &&
                (a.csAction == PLAYER_CSACTION_7 ||
                 (a.csAction == PLAYER_CSACTION_49 && play->csCtx.state == CS_STATE_IDLE) ||
                 (b.prevCsAction == PLAYER_CSACTION_6 && play->csCtx.state == CS_STATE_UNSKIPPABLE_INIT &&
                  b.cueId == PLAYER_CUEID_NONE));
            // No cue holds the pose. Scripted walks sample unk_868 in func_80845964
            // and can initialize a stop animation without advancing the outgoing base frame.
            const bool heldCutsceneBase = a.actionFunc == b.actionFunc && b.csAction == PLAYER_CSACTION_6 &&
                a.csAction == PLAYER_CSACTION_6 && !std::strcmp(action, "Player_Action_CsAction") &&
                ((!cue && intermediate) || b.cueId == PLAYER_CUEID_1 || b.cueId == PLAYER_CUEID_2);
            // Standing shield recoil advances only upperSkelAnime, including
            // the world damage handoff into it and its return to guard.
            const bool heldShieldRecoil =
                (b.av1.actionVar1 == 0 && !std::strcmp(NativeSimTest_PlayerActionName(player), "Player_Action_808435C4")) ||
                (a.av1.actionVar1 == 0 && !std::strcmp(NativeSimTest_PlayerActionName(const_cast<Player*>(&a)), "Player_Action_808435C4"));
            // The idle action extends the landing animation after its update
            // has already reached the held frame on the last stun opportunity.
            const bool releasedLandingHold = !std::strcmp(action, "Player_Action_Idle") &&
                a.av2.fallDamageStunTimer == 1 && b.av2.fallDamageStunTimer == 0 &&
                x.curFrame == x.endFrame && y.endFrame > x.endFrame;
            // WaitForCutscene polls the script without advancing the skeleton.
            // As soon as the script starts it changes action and consumes a cue.
            const bool waitingForScript = a.actionFunc == b.actionFunc &&
                !std::strcmp(action, "Player_Action_WaitForCutscene");
            float expected=(waitingForScript || releasedLandingHold || heldFirstPerson || heldFrozen || heldTalkClosing || heldDoorRelease || heldGuardBlend ||
                heldRunBlend || heldShutterWalkBlend || heldShutterCutsceneHandoff || heldAttentionInterrupt ||
                heldCutsceneExit || heldCutsceneBase || heldShieldRecoil ||
                (y.mode==2 && x.curFrame==y.endFrame)) ?
                x.curFrame : x.curFrame+y.playSpeed*(q*.25f);
            if (y.mode==2 && (expected-y.endFrame)*y.playSpeed>0) expected=y.endFrame;
            else if (expected<0) expected+=y.animLength;
            else if (expected>=y.animLength) expected-=y.animLength;
            if (expected!=y.curFrame) Fail("authored animation phase mismatch: " +
                json({{"action",NativeSimTest_PlayerActionName(player)},
                      {"previous_action",NativeSimTest_PlayerActionName(const_cast<Player*>(&a))},
                      {"previous_frame",x.curFrame},{"expected",expected},{"actual",y.curFrame},
                      {"av1",b.av1.actionVar1},{"av2",b.av2.actionVar2},
                      {"previous_cs_action",a.csAction},{"cs_action",b.csAction},
                      {"cs_state",play->csCtx.state},{"consumed_cue",b.cueId},
                      {"script_cue",cue ? cue->action : 0}}).dump());
            ++animationChecks;
        }
        if (intermediate && std::memcmp(&current.cameraInput,&previousStep.cameraInput,sizeof(Vec3s))) ++cameraChanges;
        if (!intermediate && fixture.value("check_wall_slash", false) &&
            std::memcmp(&current.cameraInput, &previousStep.cameraInput, sizeof(Vec3s))) {
            const char* reason = PlayerCamera_ProfileRejection(gPlayState);
            if (reason && !std::strcmp(reason, "dynamic camera geometry")) ++wallSlash.worldCameraChanges;
        }
        if (interactionKind == "body" && highSteps * q >= 120 && highSteps * q < 240) {
            const float dx = b.actor.world.pos.x-a.actor.world.pos.x, dz = b.actor.world.pos.z-a.actor.world.pos.z;
            const float distance = std::sqrt(dx*dx+dz*dz);
            if (distance > mechanicBodyMaxStep) {
                mechanicBodyMaxStep = distance;
                const auto contact = PlayerContact::ObserveBodyMotion();
                mechanicBodyPeak = {{"q",t.start},{"old",Vec(a.actor.world.pos)},{"new",Vec(b.actor.world.pos)},
                    {"before_contact",{contact.before[0],contact.before[1],contact.before[2]}},
                    {"after_contact",{contact.after[0],contact.after[1],contact.after[2]}},
                    {"world_displacement",Vec(b.actor.colChkInfo.displacement)},
                    {"constraints",PlayerContact::Inspect().at("body_constraints")}};
            }
            ++mechanicBodySteps;
        }
        // A scripted camera can replace its focus actor during a Player step.
        if (target && a.focusActor && previousStep.worldTick==tick && a.csAction == PLAYER_CSACTION_NONE &&
            b.csAction == PLAYER_CSACTION_NONE) {
            if (a.focusActor!=target) Fail("held target identity changed between world boundaries");
            // Only the explicitly converted enemy advances between world boundaries.
            // Its motion/pose and world-owned decisions have separate Stalfos checks.
            if (!StalfosTemporal_IsActor(target) &&
                (!Equal(current.targetPosition,previousStep.targetPosition) ||
                 !Equal(current.targetFocus,previousStep.targetFocus)))
                Fail("held world target changed between world boundaries");
            ++targetChecks;
        }
        // Input fixture times are relative to the first measured interval.
        if (fixture.contains("aim_response_q") && highSteps * q == fixture.at("aim_response_q").get<uint64_t>()) {
            if (a.actor.focus.rot.x == b.actor.focus.rot.x && a.actor.focus.rot.y == b.actor.focus.rot.y)
                Fail("aim did not respond on the first due Player step");
            void* projectionKey = nullptr;
            void* viewingKey = nullptr;
            MtxF projection, viewing;
            PlayerTemporal_PreparedView(&projectionKey, &viewingKey, projection.mf, viewing.mf);
            if (!viewingKey || !std::memcmp(&current.cameraInput, &previousStep.cameraInput, sizeof(Vec3s))) {
                const char* reason = PlayerCamera_ProfileRejection(play);
                Fail(std::string("aiming camera did not prepare the first due Player view: ") +
                     (reason ? reason : "no profile rejection") + (viewingKey ? "; view present" : "; view absent"));
            }
            ++aimResponseChecks;
        }
        const auto& events = fixture.at("input");
        for (size_t index = 0; index < events.size(); ++index) {
            const auto& event = events[index];
            const uint64_t n=event.at("time_num").get<uint64_t>()*120,d=event.at("time_den").get<uint64_t>();
            if (n%d || event.at("buttons")!=0 || (event.value("stick_x",0)==0 && event.value("stick_y",0)==0)) continue;
            const uint64_t edge=n/d,due=(edge+q-1)/q*q;
            // Replay input follows world time even when hit stop skipped
            // Player steps. Use the current offset within the replay tick.
            if (!(edge%6) || !(due%6) || tick * 6 + t.start % 6 != due) continue;
            // Escape actions consume fresh stick samples without ordinary yaw/
            // speed changes. Their integer gesture score has its own world clock.
            const bool escapeHold = (a.stateFlags2 | b.stateFlags2) &
                (PLAYER_STATE2_FROZEN | PLAYER_STATE2_GRABBED_BY_ENEMY);
            if (t.sequence!=event.at("sequence").get<uint64_t>() || t.consumingStep!=t.step)
                Fail("control input was not consumed at next intermediate Player boundary");
            // Releasing a button with the stick held is a button edge. During
            // a throw it must arrive immediately, without restarting movement.
            if (index && events[index - 1].value("stick_x", 0) == event.value("stick_x", 0) &&
                events[index - 1].value("stick_y", 0) == event.value("stick_y", 0) &&
                events[index - 1].at("buttons") != 0) {
                const auto released = events[index - 1].at("buttons").get<uint16_t>();
                if ((t.released & released) != released) Fail("missing held-stick button release");
                controlChecks.push_back({{"edge_q", edge}, {"response_q", due}, {"released", released},
                                         {"movement_expected", false}});
                continue;
            }
            const bool ledgeClimbInput = ledgeTraversal.wallIndex >= 0 &&
                (a.stateFlags1 & PLAYER_STATE1_HANGING_OFF_LEDGE) && a.av1.actionVar1 != 0;
            if (ledgeClimbInput) {
                if (std::strcmp(NativeSimTest_PlayerActionName(player), "Player_Action_8084BDFC"))
                    Fail("ledge climb did not start on its first due Player step");
                ++ledgeTraversal.immediateClimbs;
            }
            if (!escapeHold && a.actionFunc==b.actionFunc && a.yaw==b.yaw && a.linearVelocity==b.linearVelocity)
                Fail("control did not respond at next intermediate Player boundary");
            // Starting a climb changes the action immediately. Its authored
            // body displacement happens later and need not move the camera.
            const bool lookInput = current.cameraMode == CAM_MODE_FIRST_PERSON;
            controlChecks.push_back({{"edge_q",edge},{"response_q",due},{"movement_expected",!escapeHold && !ledgeClimbInput && !lookInput}});
        }
    }
    previousStep=current;havePreviousStep=true;++highSteps;
    if (observeTemporal) {
    const auto state = PlayerTemporal_Inspect();
    if (!playerStepSnapshots.is_open()) playerStepSnapshots.open(output / "player-steps.jsonl");
    if (!playerStepSnapshots) Fail("cannot open Player step observations");
    json heldTarget = target ? json{{"identity",ActorId(target)},{"type",target->id},
        {"position",Vec(target->world.pos)},{"focus",Vec(target->focus.pos)}} : json(nullptr);
    playerStepSnapshots << json{{"tick",tick},{"temporal",state},{"player",PlayerState(GET_PLAYER(play))},
        {"held_target",heldTarget},
        {"camera",CameraState(GET_ACTIVE_CAM(play))},{"world_gameplay_frames",play->gameplayFrames},
        {"world_opportunities",worldOpportunities}}.dump() << '\n';
    playerStepSnapshots.flush();
    if (!playerStepSnapshots) Fail("Player step observation write failed");
    } else if (t.consumingStep==t.step && (t.pressed || t.released)) {
        if (!playerInputEvents.is_open()) playerInputEvents.open(output / "player-events.jsonl");
        playerInputEvents << json{{"tick",tick},{"player_step_id",t.step},{"input_sequence",t.sequence},
            {"pressed",t.pressed},{"released",t.released},{"action",NativeSimTest_PlayerActionName(player)}}.dump() << '\n';
        if (!playerInputEvents) Fail("Player input event write failed");
    }
    if (singleStepControl && !qaPlayerControl.Commit(t.end % 6 == 0)) Fail("Player QA commit without a grant");
}

extern "C" void NativeSimTest_WorldOpportunity(const char* owner) {
    if (enabled && measuring && NativeSimTest_ConfigInt("player_hz",20) != 20 && ++worldOpportunities[owner] != 1)
        Fail(std::string("duplicate world opportunity: ") + owner);
}

extern "C" void* NativeSimTest_Present(const char* helper, PlayState* play, const void* packet, size_t packetSize,
                                       void* outputBuffer, void* paint, size_t paintSize, int visible,
                                       NativeSimPresentationHelper emit) {
    if (!verifyPresentationPurity) return emit(packet, outputBuffer, paint);
    CheckAdmissionNegatives(helper, play);
    const auto beforeBytes = PresentationLiveBytes(play, std::strcmp(helper, "player") == 0);
    const auto beforeState = State(play);
    const auto beforeDrawState = DrawState(play); // also required when fixture observation is off
    const auto beforeSequence = sequence;
    // Both packet builders initialize their entire stack object. These bytes
    // stay process-local, just like the live-state comparison; no pointer or
    // padding is admitted into a portable hash or canonical reference.
    const std::vector<unsigned char> beforePacket(static_cast<const unsigned char*>(packet),
                                                  static_cast<const unsigned char*>(packet) + packetSize);
    const std::vector<unsigned char> initialPaint(static_cast<unsigned char*>(paint),
                                                 static_cast<unsigned char*>(paint) + paintSize);
    auto fail = [&](const std::string& reason) {
        WritePurity("fail", std::string(helper) + ": " + reason);
        Fail(std::string("presentation purity: ") + helper + ": " + reason);
    };
    auto checkLive = [&]() {
        if (std::memcmp(packet, beforePacket.data(), packetSize)) fail("packet mutated");
        if (PresentationLiveBytes(play, std::strcmp(helper, "player") == 0) != beforeBytes || State(play) != beforeState ||
            DrawState(play) != beforeDrawState || sequence != beforeSequence) fail("live state mutated");
    };
    auto* begin = static_cast<Gfx*>(outputBuffer);
    auto* end = static_cast<Gfx*>(emit(packet, outputBuffer, paint));
    checkLive();
    const auto count = end - begin;
    // Both bounded packet schemas emit fewer than 4096 commands. Extra buffers
    // have their own storage; they are never submitted or registered for replay.
    if (count < 0 || count >= 4096) fail("emission exceeds packet command bound");
    for (int repetition = 0; repetition < 2; ++repetition) {
        std::vector<Gfx> scratch(4096);
        auto scratchPaint = initialPaint;
        auto* scratchEnd = static_cast<Gfx*>(emit(packet, scratch.data(), scratchPaint.data()));
        // Explicit test-only detector control exits gracefully, without rendering
        // or another transaction. It is never enabled by an ordinary fixture.
        if (purityNegativeControl && repetition == 0 &&
            (!fixture.value("observe_player_state", false) || std::strcmp(helper, "player") == 0)) {
            if (std::strcmp(helper, "player") == 0) ++GET_PLAYER(play)->unk_845;
            else ++play->msgCtx.stateTimer;
        }
        checkLive();
        if (scratchEnd - scratch.data() != count || std::memcmp(paint, scratchPaint.data(), paintSize))
            fail("paint or command count changed");
        for (ptrdiff_t i = 0; i < count; ++i)
            if (begin[i].words.w0 != scratch[i].words.w0 || begin[i].words.w1 != scratch[i].words.w1)
                fail("ordered command emission changed at " + std::to_string(i));
    }
    NativeSimRecordPresentationCoverage(purityCoverage, helper, measuring, visible, static_cast<uint64_t>(count));
    return end;
}

extern "C" void NativeSimTest_PlayerPoseAdmission(PlayState* play, const char* rejection) {
    if (!verifyPresentationPurity || !measuring || !NativeSimTest_ObservePlayerState()) return;
    const std::string key = rejection ? rejection : "admitted";
    playerPoseAdmission[key] = playerPoseAdmission.value(key, 0u) + 1;
}

extern "C" int NativeSimTest_IsEnabled() { return enabled; }
void NativeSimTest_RecordInputPoll() {
    if (enabled && measuring && performanceOnly) lastInputPoll = std::chrono::duration<double>(
        std::chrono::steady_clock::now().time_since_epoch()).count();
}
void NativeSimTest_RecordPresentation(double seconds) {
    if (!enabled || !performanceOnly) return;
    const auto shaderStats = Fast::gShaderCompilationStats;
    if (enabled && measuring && performanceOnly) {
        frameTiming.Add(seconds);
        const bool compiled = shaderStats.compilations != previousShaderStats.compilations;
        // Exclude only directly observed compiler work and its one recovery
        // interval. Keep every raw interval; never classify arbitrary stalls as
        // compilation. A window spanning either interval is not a steady window.
        steadyFrameTiming.Add(seconds, compiled || previousFrameCompiled);
        previousFrameCompiled = compiled;
        measuredShaderCompilations += shaderStats.compilations - previousShaderStats.compilations;
        measuredShaderCacheHits += shaderStats.cacheHits - previousShaderStats.cacheHits;
        measuredShaderCompileMs += shaderStats.milliseconds - previousShaderStats.milliseconds;
        if (lastInputPoll) {
            const double ms = (seconds - lastInputPoll) * 1000;
            maxInputToPresentMs = std::max(maxInputToPresentMs, ms);
            totalInputToPresentMs += ms;
            ++inputToPresentSamples;
            inputToPresentOverBudget += ms > 1000.0 / 120;
        }
    }
    previousShaderStats = shaderStats;
}
extern "C" void NativeSimTest_Presented(int rendered) {
    if (!enabled || !measuring) return;
    if (performanceOnly) completionTiming.Add(
        std::chrono::duration<double>(std::chrono::steady_clock::now().time_since_epoch()).count());
    const bool packet120 = fixture.value("player_hz", 20) == 120 && fixture.value("presentation_fps", 20) == 120 &&
        PlayerTemporal_PresentationPacket();
    if (packet120 && !PlayerTemporal_Observe().high) {
        // A scene script can take control after the first Player submission.
        // RevokeHigh keeps the same world-slot packet until the next boundary.
        // These renders must hold it and cannot count as fresh input responses.
        const auto rate = PlayerTemporal_RateStatus();
        const auto t = PlayerTemporal_Observe();
        const auto* packet = static_cast<const PlayerPosePacket*>(PlayerTemporal_PresentationPacket());
        if (!rate.fallbackLatched || rate.effective != 20 || std::strcmp(rate.rejection, "scripted Player cutscene") ||
            gPlayState->csCtx.state == CS_STATE_IDLE || !t.okay || t.start % 6 || renderAttempts % 6 == 0 ||
            PlayerTemporal_NextPlayerOffset() != 6 || !havePreviousStep || previousStep.worldTick != tick ||
            previousStep.temporal.step != t.step || previousStep.temporal.pose != t.pose || !havePresentedPose ||
            std::memcmp(packet, &previousPresentedPose, sizeof(*packet)))
            Fail("unexpected Player submission after a mid-frame cadence change");
        if (minuetLesson.enabled) ++minuetLesson.handoffHolds;
    } else if (packet120) {
        // At equal 120-Hz rates each submission must include its own Player
        // update, with no repeated old pose or skipped intermediate update.
        if (PlayerTemporal_NextPlayerOffset() != renderAttempts % 6 + 1)
            Fail("render submitted before its due Player input/update or skipped a Player pose");
        ++currentPlayerPoseSubmissions;
        const auto* packet = static_cast<const PlayerPosePacket*>(PlayerTemporal_PresentationPacket());
        auto* player = GET_PLAYER(gPlayState);
        if (fixture.value("verify_next_frame_response", false)) {
            for (const auto& event : fixture.at("input")) {
                if (!event.value("check_response", false)) continue;
                const uint64_t n = event.at("time_num").get<uint64_t>() * 120;
                const uint64_t d = event.at("time_den").get<uint64_t>();
                if (n % d || n / d != renderAttempts) continue;
                const auto t = PlayerTemporal_Observe();
                const bool poseChanged = havePresentedPose && (packet->matrixCount != previousPresentedPose.matrixCount ||
                    std::memcmp(packet->matrices, previousPresentedPose.matrices, packet->matrixCount * sizeof(Mtx)) != 0);
                const unsigned buttons = event.at("buttons").get<unsigned>();
                bool response;
                std::ptrdiff_t shieldAC = 0, shieldAT = 0;
                const bool checkShield = fixture.value("shield_transition_check", false);
                if (checkShield) {
                    // The visual blend can continue after the guard becomes effective.
                    const bool held = (buttons & BTN_R) != 0;
                    const auto& c = gPlayState->colChkCtx;
                    auto* shield = &player->shieldQuad.base;
                    shieldAC = std::count(c.colAC, c.colAC + c.colACCount, shield);
                    shieldAT = std::count(c.colAT, c.colAT + c.colATCount, shield);
                    response = ((previousPresentedPlayer.stateFlags1 & PLAYER_STATE1_SHIELDING) != 0) != held &&
                               ((player->stateFlags1 & PLAYER_STATE1_SHIELDING) != 0) == held &&
                               shieldAC == int(held) && shieldAT == int(held);
                } else if (event.contains("response_action")) {
                    response = player->actionFunc != previousPresentedPlayer.actionFunc &&
                               event.at("response_action") == NativeSimTest_PlayerActionName(player);
                } else if ((buttons & BTN_CLEFT) && bottleFish.enabled && !bottleFish.catchQ) {
                    // An empty bottle draws before swinging.
                    response = player->heldItemId == ITEM_BOTTLE && previousPresentedPlayer.heldItemId != ITEM_BOTTLE &&
                               player->upperActionFunc != previousPresentedPlayer.upperActionFunc;
                } else if (buttons & BTN_B) {
                    response = player->actionFunc != previousPresentedPlayer.actionFunc;
                } else {
                    response = player->linearVelocity != previousPresentedPlayer.linearVelocity ||
                               player->yaw != previousPresentedPlayer.yaw ||
                               !Equal(player->actor.world.pos, previousPresentedPlayer.actor.world.pos);
                }
                json receipt = {{"input_q",n/d},{"submission",renderAttempts},{"sequence",t.sequence},
                    {"consumed_this_step",t.consumingStep == t.step},{"response",response},
                    {"pose_changed",poseChanged},{"rendered",rendered != 0}};
                if (checkShield) {
                    receipt["shield"] = {{"holding_r", (buttons & BTN_R) != 0},
                        {"shielding", (player->stateFlags1 & PLAYER_STATE1_SHIELDING) != 0},
                        {"ac", shieldAC}, {"at", shieldAT}};
                }
                if (event.contains("response_action")) receipt["action"] = NativeSimTest_PlayerActionName(player);
                if (!response) receipt["state"] = {{"before_action",NativeSimTest_PlayerActionName(&previousPresentedPlayer)},
                    {"after_action",NativeSimTest_PlayerActionName(player)},
                    {"before_animation",Animation(previousPresentedPlayer.skelAnime)},
                    {"after_animation",Animation(player->skelAnime)},
                    {"before_speed",previousPresentedPlayer.linearVelocity},{"after_speed",player->linearVelocity},
                    {"bg_flags",player->actor.bgCheckFlags},{"flags1",player->stateFlags1},
                    {"flags2",player->stateFlags2},{"flags3",player->stateFlags3}};
                nextFrameResponses.push_back(receipt);
                { std::ofstream file(output / "next-frame-responses.json"); file << nextFrameResponses.dump(2); }
                if (t.sequence != event.at("sequence").get<uint64_t>() || t.consumingStep != t.step ||
                    !response || !poseChanged || !rendered)
                    Fail("next-frame input response did not reach the first due rendered Player pose");
            }
        }
        std::memcpy(&previousPresentedPose, packet, sizeof(*packet));
        previousPresentedPlayer = *player;
        havePresentedPose = true;
    }
    if (!renderAttempts) renderStart = std::chrono::steady_clock::now();
    ++renderAttempts;
    renderedFrames += rendered != 0;
}
extern "C" int NativeSimTest_IsMeasuring() { return enabled && measuring; }
extern "C" void NativeSimTest_RiderPresentation(const Actor* support, float correction) {
    auto& check = dynaChecks;
    if (check.target && !check.removed && support == &check.target->actor && correction > 0.001f) {
        ++check.presentationCorrections;
        check.maximumCorrection = std::max(check.maximumCorrection, correction);
    }
}
void SteerCastleApproach(OSContPad& pad) {
    if (!castle.enabled || !castle.released || castle.arrival || !gPlayState ||
        gPlayState->sceneNum != SCENE_OUTSIDE_GANONS_CASTLE || gPlayState->transitionTrigger != TRANS_TRIGGER_OFF)
        return;
    const auto& pos = GET_PLAYER(gPlayState)->actor.world.pos;
    const float x = pos.z > 1060 ? -197.0f : (pos.z > 790 ? -305.0f : -373.0f);
    const float z = pos.z > 1060 ? 1037.0f : (pos.z > 790 ? 760.0f : 470.0f);
    const float yaw = Camera_GetInputDirYaw(GET_ACTIVE_CAM(gPlayState)) * (3.14159265f / 32768.0f);
    const float angle = std::atan2(x - pos.x, z - pos.z) - yaw;
    pad.stick_x = static_cast<int8_t>(-80 * std::sin(angle));
    pad.stick_y = static_cast<int8_t>(80 * std::cos(angle));
}

extern "C" int NativeSimTest_OpenProgressSave() {
    if (!fixture.contains("continue_from")) return 0;
    namespace fs = std::filesystem;
    const auto work = fs::canonical(fs::current_path());
    const auto slot = fs::canonical(Ship::Context::GetPathRelativeToAppDirectory("Save")) / "file1.sav";
    if (work.filename() != "work" || fs::canonical(output) != work.parent_path() / "output" ||
        slot != work / "Save" / "file1.sav" || !fs::is_regular_file(fs::symlink_status(slot)) ||
        fs::hard_link_count(slot) != 1 || !fs::exists(work / "progress-source.json"))
        Fail("Expected a private copy of a completed corpus save");
    gSaveContext.fileNum = 0;
    Sram_OpenSave();
    if (gSaveContext.entranceIndex != fixture.at("entrance").get<int>() ||
        gSaveContext.linkAge != fixture.at("age").get<int>())
        Fail("Unexpected restart entrance or age");
    return 1;
}

extern "C" int NativeSimTest_ConfigInt(const char* key, int fallback) {
    return enabled ? fixture.value(key, fallback) : fallback;
}
extern "C" uint64_t NativeSimTest_TimeQ() { return tick * 6; }
extern "C" uint64_t NativeSimTest_SetupFrame() { return setupFrames; }
extern "C" uint32_t NativeSimTest_Seed() { return fixture.value("seed", 1u); }
extern "C" int NativeSimTest_ObserveDrawState() {
    return enabled && fixture.value("observe_draw_state", false);
}
extern "C" int NativeSimTest_ObservePlayerState() {
    return enabled && fixture.value("observe_player_state", false);
}
extern "C" void NativeSimTest_PlayerSample(const char* site, PlayState* play) {
    if (std::strcmp(site,"collision.begin") == 0) NativeSimTest_WorldOpportunity("collision");
    PlayerTemporal_Sample(site, play);
    ObservePlayerStatus(site, play);
    ObserveActionWait(site, play);
    ObserveActionRate(site, play);
    ObserveHookshotPull(site, play);
    ObserveRedeadPlayer(site, play);
    ObserveSpellWait(site, play);
    ObserveActionClocks(site, play);
    ObserveExchangePlayer(site, play);
    ObserveBottleFishPlayer(site, play);
    ObserveMilkPlayer(site, play);
    ObserveLens(site, play);
    ObserveDungeonProgressionPlayer(site, play);
    ObserveMotionEffects(site, play);
    ObserveHardLanding(site, play);
    if (enabled && measuring && fixture.value("stalfos_arena",0)) {
        static uint64_t beforeRng=0;
        if (!std::strcmp(site,"stalfos.step.begin")) beforeRng=streams["gameplay"].calls;
        if (!std::strcmp(site,"stalfos.step.end") && beforeRng!=streams["gameplay"].calls)
            Fail("Stalfos intermediate work consumed world RNG");
    }
    if (play) ObserveDyna(site,play,&GET_PLAYER(play)->actor);
    ObservePlayerItemTimer(site, play);
    ObserveDoorLockPlayer(site, play);
    if (enabled && measuring && fixture.value("test_talk_closing", false)) {
        auto* p = GET_PLAYER(play);
        if (!std::strcmp(site, "player_step.begin")) {
            if (!dialogueCloseInjected && tick >= 30) {
                if (!(p->actor.flags & ACTOR_FLAG_TALK) || !play->msgCtx.msgLength)
                    Fail("closing fixture did not enter a conversation");
                // Model the automatic offer retained by a Poe until its next update.
                interactionTarget->flags |= ACTOR_FLAG_TALK_OFFER_AUTO_ACCEPTED;
                Message_CloseTextbox(play);
                dialogueCloseInjected = true;
            }
            dialogueClosingStep = Message_GetState(&play->msgCtx) == TEXT_STATE_CLOSING &&
                (p->actor.flags & ACTOR_FLAG_TALK);
        } else if (!std::strcmp(site, "player_step.end") && dialogueClosingStep) {
            ++dialogueClosingChecks;
            if (!(p->actor.flags & ACTOR_FLAG_TALK))
                Fail("intermediate step released the closing world talk offer");
        }
    }
    if (measuring && interactionKind == "body" && !std::strcmp(site, "collision.after_oc") &&
        GET_PLAYER(play)->cylinder.base.oc == interactionTarget &&
        (GET_PLAYER(play)->cylinder.base.ocFlags1 & OC1_HIT)) ++interactionOverlaps;
    if (!NativeSimTest_ObservePlayerState() || !play || !GET_PLAYER(play)) return;
    if (measuring && fixture.value("observe_action_transitions", false) &&
        (!std::strcmp(site,"pose.end") || !std::strcmp(site,"player_step.end"))) {
        Player* p = GET_PLAYER(play);
        if (!haveTransitionPlayer || p->actionFunc != previousTransitionPlayer.actionFunc ||
            p->skelAnime.animation != previousTransitionPlayer.skelAnime.animation ||
            p->meleeWeaponAnimation != previousTransitionPlayer.meleeWeaponAnimation) {
            if (!actionTransitions.is_open()) actionTransitions.open(output / "action-transitions.jsonl");
            const auto t = PlayerTemporal_Observe();
            const uint64_t now = t.high ? t.start : tick * 6;
            if (haveTransitionPlayer && p->actionFunc != previousTransitionPlayer.actionFunc &&
                !std::strcmp(NativeSimTest_PlayerActionName(&previousTransitionPlayer), "Player_Action_808502D0") &&
                now - transitionActionStart < fixture.value("minimum_attack_quanta", uint64_t(0))) {
                Fail("melee attack completed before its authored terminal interval");
            }
            if (!haveTransitionPlayer || p->actionFunc != previousTransitionPlayer.actionFunc)
                transitionActionStart = now;
            actionTransitions << json{{"time_q",t.high ? t.start : tick*6},
                {"action",NativeSimTest_PlayerActionName(p)},
                {"animation",Animation(GET_PLAYER(play)->skelAnime)},
                {"previous_frame",previousTransitionPlayer.skelAnime.curFrame},
                {"previous_end",previousTransitionPlayer.skelAnime.endFrame},
                {"melee_animation",p->meleeWeaponAnimation},{"melee_state",p->meleeWeaponState},
                {"flags3",p->stateFlags3},{"velocity",p->linearVelocity}}.dump() << std::endl;
        }
        previousTransitionPlayer = *p;
        haveTransitionPlayer = true;
    }
    if (std::strcmp(site, "pose.end") == 0 || std::strcmp(site,"player_step.end") == 0) {
        if (measuring && fixture.value("check_wall_slash", false)) {
            const auto* p = GET_PLAYER(play);
            auto& w = wallSlash;
            const float speed = p->linearVelocity;
            if (speed < 0 && !w.recoiling) {
                if (!p->meleeWeaponState) Fail("wall recoil outside sword swing");
                ++w.starts;
                w.strikeX = p->actor.world.pos.x;
            }
            w.minimumSpeed = std::min(w.minimumSpeed, speed);
            if (w.recoiling && speed == 0) w.recovered = true;
            if (w.recovered && !w.moved && speed == 0) w.restX = p->actor.world.pos.x;
            w.recoiling = speed < 0;
            if (w.starts && !w.moved) w.retreat = std::max(w.retreat, w.strikeX - p->actor.world.pos.x);
            if (w.recovered && speed > 0) w.moved = true;
        }
        ++playerPoseGeneration;
        if (measuring && fixture.value("check_targeted_strafe", false)) {
            const Player* player = GET_PLAYER(play);
            const Actor* target = !std::strcmp(NativeSimTest_PlayerActionName(GET_PLAYER(play)), "Player_Action_8084193C")
                ? player->focusActor : nullptr;
            if (target && target == strafe.target) {
                const float speedChange = player->linearVelocity - strafe.speed;
                strafe.maxAcceleration = std::max(strafe.maxAcceleration, speedChange);
                strafe.maxBrake = std::max(strafe.maxBrake, -speedChange);
                strafe.maxBlendStep = std::max(strafe.maxBlendStep, std::abs(player->unk_870 - strafe.blend));
                ++strafe.samples;
            }
            strafe.target = target;
            strafe.speed = player->linearVelocity;
            strafe.blend = player->unk_870;
        }
    }
    CheckPose(site,GET_PLAYER(play));
    ObservePickupSwitchPlayer(site, play);
    AuditContactSample(site,GET_PLAYER(play));
    if (!measuring || !verbose) return;
    NativeSimTest_TraceJson({{"kind", "player_sample"}, {"site", site},
        {"player", PlayerState(GET_PLAYER(play))}, {"detail", PlayerDetail(play)},
        {"camera", CameraState(GET_ACTIVE_CAM(play))},
        {"input", {{"pressed", play->state.input[0].press.button}, {"held", play->state.input[0].cur.button}}}});
}
extern "C" void NativeSimTest_FishingSample(PlayState* play, int playing, int castState, float lineSpooled) {
    auto& check = fishingSession;
    if (!measuring || !check.enabled) return;
    if (check.lastSample == tick) Fail("pond owner advanced more than once in the same world transaction");
    check.lastSample = tick;
    check.rodIssued |= playing != 0;
    if (check.previousState == 0 && castState == 1) {
        ++check.casts;
        if (!check.castTick) check.castTick = tick + 1;
    }
    if (check.previousState == 1 && castState == 2) {
        ++check.waterEntries;
        if (!check.splashTick) check.splashTick = tick + 1;
    }
    if (check.previousState == 3 && castState == 0 && lineSpooled == 195.0f) {
        ++check.retrieves;
        if (!check.returnTick) check.returnTick = tick + 1;
    }
    const unsigned held = play->state.input[0].cur.button;
    if (check.previousState == 3 && castState == 3 && (held & (BTN_A | BTN_R)) == (BTN_A | BTN_R)) {
        const float advance = lineSpooled - check.previousLine;
        if (std::abs(advance - 1.5f) < 0.0001f) {
            ++check.reelTicks;
        } else if (check.previousLine > 150.0f && std::abs(advance - 3.5f) < 0.0001f) {
            // The raised lure spools two additional segments near shore.
            ++check.shorelineTicks;
        } else {
            Fail("unexpected world reel increment: " + std::to_string(advance));
        }
        check.maxReelStep = std::max(check.maxReelStep, advance);
    }
    check.previousState = castState;
    check.previousLine = lineSpooled;
}

extern "C" void NativeSimTest_PlayerActorSample(const char* site, PlayState* play, Actor* actor) {
    // Player can detach the flower between world updates. Compare the same
    // actor boundary at both rates, before drag and any wall rebound.
    if (measuring && flowerRoute.cavern && flowerRoute.lift && actor && actor->id == ACTOR_EN_BOMBF &&
        actor->params == BOMBFLOWER_BODY && !actor->parent && flowerRoute.firstFreeUpdate.size() < 2 &&
        (!std::strcmp(site, "actor.update.begin") || !std::strcmp(site, "actor.update.end"))) {
        const auto& pos = actor->world.pos;
        flowerRoute.firstFreeUpdate.push_back({{"site", site}, {"tick", tick + 1}, {"pos", {pos.x, pos.y, pos.z}},
                                              {"speed", actor->speedXZ}, {"yaw", actor->world.rot.y},
                                              {"wall", bool(actor->bgCheckFlags & BGCHECKFLAG_WALL)}});
    }
    if (measuring && actor && actor == dungeonProgression.actor && !std::strcmp(site, "actor.update.end")) {
        ObserveBarredShutter(play, actor);
    }
    if (enabled && !measuring && actor && actor == dungeonProgression.actor &&
        dungeonProgression.unlockSwitch >= 0 && !std::strcmp(site, "actor.update.end")) {
        const auto* player = GET_PLAYER(play);
        const bool offer = player->doorType == PLAYER_DOORTYPE_SLIDING && player->doorActor == actor;
        const bool boss = reinterpret_cast<const DoorShutter*>(actor)->doorType == SHUTTER_BOSS;
        const bool noKey = boss ? !CHECK_DUNGEON_ITEM(DUNGEON_KEY_BOSS, gSaveContext.mapIndex) :
                                  gSaveContext.inventory.dungeonKeys[gSaveContext.mapIndex] == 0;
        dungeonProgression.keyRequired |= player->naviTextId == (boss ? -0x204 : -0x203) && !offer && noKey &&
            !Flags_GetSwitch(play, dungeonProgression.unlockSwitch);
    }
    ObserveDyna(site,play,actor);
    ObserveArrowSwitchActor(site, play, actor);
    ObserveCombatItem(site, play, actor);
    ObserveGohmaContact(site, actor);
    ObserveRangedContact(site, play, actor);
    ObserveGalleryProgress(site, play, actor);
    ObserveBoomerangActor(site, play, actor);
    if (measuring && bottleFish.enabled && actor && actor->id == ACTOR_EN_FISH) {
        if (!std::strcmp(site, "actor.update.begin")) {
            if (actor == bottleFish.source && actor->parent == &GET_PLAYER(play)->actor) ++bottleFish.handoffs;
            if (actor == bottleFish.dropped) ++bottleFish.dropUpdates;
        } else if (!std::strcmp(site, "actor.update.end") && actor == bottleFish.source &&
                   GET_PLAYER(play)->interactRangeActor == actor && GET_PLAYER(play)->getItemId == GI_MAX) {
            ++bottleFish.offers;
        }
    }
    ObserveNayruProtection(site, play, actor);
    if (measuring && gateLetter.guard && actor == gateLetter.guard && !std::strcmp(site, "actor.update.begin")) {
        ++gateLetter.updates;
        if (Message_GetState(&play->msgCtx) == TEXT_STATE_EVENT) {
            ++gateLetter.events;
            if (play->state.input[0].press.button & BTN_A) ++gateLetter.advances;
        }
    }
    if (measuring && anju.npc && actor == anju.npc && !std::strcmp(site, "actor.update.begin")) {
        if (actor->flags & ACTOR_FLAG_TALK) ++anju.requests;
        const bool parented = actor->parent == &GET_PLAYER(play)->actor;
        if (parented && !anju.gettingItem) ++anju.handoffs;
        anju.gettingItem = parented;
    }
    ObserveShopPurchase(site, play, actor);
    if (play && actor && actor == (Actor*)GET_PLAYER(play)) {
        PlayerTemporal_Sample(site, play);
        ObserveLessonCue(site, play);
        ObservePlayerStatus(site, play);
        ObserveActionWait(site, play);
        ObserveActionRate(site, play);
        ObserveRedeadPlayer(site, play);
        ObserveSpellWait(site, play);
        ObserveActionClocks(site, play);
        ObserveExchangePlayer(site, play);
        ObserveBottleFishPlayer(site, play);
        ObserveMilkPlayer(site, play);
        ObserveLens(site, play);
        ObserveDungeonProgressionPlayer(site, play);
        ObserveMotionEffects(site, play);
        ObserveHardLanding(site, play);
        ObservePlayerItemTimer(site, play);
        ObserveDoorLockPlayer(site, play);
    }
    ObserveDoorLockActor(site, play, actor);
    if (!NativeSimTest_ObservePlayerState() || !actor) return;
    if (measuring && actor == interactionTarget && fixture.value("test_talk_closing", false) &&
        !std::strcmp(site, "actor.update.begin") && Message_GetState(&play->msgCtx) == TEXT_STATE_CLOSING) {
        // The controlled actor withdraws its automatic offer when its world
        // update observes closure, as the Poe's soul-disappear transition does.
        actor->flags &= ~ACTOR_FLAG_TALK_OFFER_AUTO_ACCEPTED;
    }
    if (measuring && actor == interactionTarget && !std::strcmp(site, "actor.update.end")) ++interactionUpdates;
    if(measuring && actor==reinterpret_cast<Actor*>(stalfosTestActor) && !std::strcmp(site,"actor.update.end"))
        ++stalfosWorldUpdates;
    if (measuring && actor == bridgeTarget && std::strcmp(site,"actor.update.end") == 0) {
        auto* sign = reinterpret_cast<EnKanban*>(actor);
        ++bridgeTargetUpdates;
        if (sign->partFlags != bridgeParts) {
            ++bridgeCuts;
            if (fixture.value("measure_sign_latency", false)) {
                // World collision and the sign update run at the interval's start.
                bridgeCutWorldQ = PlayerTemporal_Inspect().at("time_q").get<uint64_t>();
                bridgeCutReplayQ = tick * 6;
            }
            if (sign->invincibilityTimer != 6) Fail("sign cut did not set six world-tick cooldown");
        } else if (bridgeCooldown > 0 && sign->invincibilityTimer != bridgeCooldown - 1) {
            Fail("sign cooldown did not advance once at world opportunity");
        }
        bridgeParts = sign->partFlags; bridgeCooldown = sign->invincibilityTimer;
    }
    if (measuring && actor==distantTarget && std::strcmp(site,"actor.update.end")==0) ++targetWorldUpdates;
    if (actor == &GET_PLAYER(play)->actor || actor->id == ACTOR_EN_KANBAN)
        AuditContactSample(site,GET_PLAYER(play));
    if (!verbose) return;
    if (actor == &GET_PLAYER(play)->actor || actor->id == ACTOR_EN_KANBAN) {
        // Avoid dispatching the production temporal seam twice for the Player.
        if (measuring) NativeSimTest_TraceJson({{"kind", "player_sample"}, {"site", site},
            {"player", PlayerState(GET_PLAYER(play))}, {"detail", PlayerDetail(play)},
            {"camera", CameraState(GET_ACTIVE_CAM(play))},
            {"input", {{"pressed", play->state.input[0].press.button}, {"held", play->state.input[0].cur.button}}}});
    }
}
extern "C" void NativeSimTest_PlayerRegistration(PlayState* play, const char* category, const void* collider, int index) {
    if (!NativeSimTest_ObservePlayerState() || !measuring) return;
    const auto& c = *static_cast<const Collider*>(collider);
    if (c.actor != &GET_PLAYER(play)->actor) return;
    if (PlayerTemporal_Observe().high) {
        const auto* p = GET_PLAYER(play);
        if (collider != &p->cylinder.base && collider != &p->shieldQuad.base)
            Fail("high-rate sword bypassed retained-sweep contact path");
        const auto& ctx = play->colChkCtx;
        auto count = [&](Collider* const* list, int size) {
            int total = 0; for (int i = 0; i < size; ++i) total += list[i] == collider; return total;
        };
        if (count(ctx.colAT, ctx.colATCount) > 1 || count(ctx.colAC, ctx.colACCount) > 1 ||
            count(ctx.colOC, ctx.colOCCount) > 1) Fail("Player collider registered repeatedly within one world");
    }
    if (AuditCanonicalContacts()) AuditContactRecord({{"kind","player_registration"},{"category",category},
        {"index",index},{"collider",ColliderState(c,play)}});
    if (!verbose) return;
    NativeSimTest_TraceJson({{"kind", "player_registration"}, {"category", category}, {"index", index},
        {"collider", ColliderState(c, play)}});
}
extern "C" void NativeSimTest_PlayerContact(PlayState* play, const void* attack, const void* defense,
                                            uint32_t damageFlags, float x, float y, float z) {
    if (!NativeSimTest_ObservePlayerState()) return;
    const auto& at = *static_cast<const Collider*>(attack);
    const auto& ac = *static_cast<const Collider*>(defense);
    if (at.actor != &GET_PLAYER(play)->actor && ac.actor != &GET_PLAYER(play)->actor) return;
    ++playerContacts;
    if (measuring && PlayerTemporal_Observe().high &&
        !(StalfosTemporal_IsContact() &&
          (StalfosTemporal_IsActor(at.actor) || StalfosTemporal_IsActor(ac.actor))))
        Fail("high-rate Player entered legacy contact");
    if (AuditCanonicalContacts()) AuditContactRecord({{"kind","player_contact"},{"ordinal",playerContacts},
        {"attack",ColliderState(at,play)},{"defense",ColliderState(ac,play)},
        {"damage_flags",damageFlags},{"position",Vec(Vec3f{x,y,z})}});
    if (!verbose) return;
    NativeSimTest_TraceJson({{"kind", "player_contact"}, {"ordinal", playerContacts},
        {"attack", ColliderState(at, play)}, {"defense", ColliderState(ac, play)},
        {"damage_flags", damageFlags}, {"position", Vec(Vec3f{x, y, z})}});
}
extern "C" uint32_t NativeSimTest_AudioClock() {
    if (performanceOnly) return osGetCount();
    // Test-only counter clock. No host time or device occupancy enters this stream.
    return 0x12345678u + 781250u * static_cast<uint32_t>(audioBlocks) + audioClockCalls++;
}
void NativeSimTest_TraceJson(const json& record) {
    if (!enabled || !verbose) return;
    json event = record;
    event["schema"] = 1;
    event["sequence"] = sequence++;
    event["tick"] = tick;
    event["time_q"] = tick * 6;
    event["engine_frame"] = engineFrames;
    event["measuring"] = measuring;
    event["phase"] = phase;
    event["actor"] = ActorId(currentActor);
    // Logging initializes after argument validation. Retain any early events,
    // but do not expose replay file handles to startup's console logger.
    if (!trace.is_open()) {
        pendingTrace.push_back(event.dump());
        return;
    }
    trace << event.dump() << '\n';
    if (!trace) Fail("trace write failed");
}
extern "C" void NativeSimTest_Event(const char* kind, const char* site, uint32_t value) {
    if (!enabled || performanceOnly) return;
    if (measuring && motionEffectChecks.kind=="scoop" && !std::strcmp(kind,"audio-sfx-request") &&
        value==NA_SE_IT_SCOOP_UP_WATER) {
        ++motionEffectChecks.scoopSounds;
        const auto t = PlayerTemporal_Observe();
        if (bottleFish.enabled) bottleFish.scoopQ = tick * 6 + (t.high ? t.start % 6 : 0);
    }
    if (measuring && milk.enabled && !std::strcmp(kind, "audio-sfx-request")) ObserveMilkSound(value);
    if (std::strcmp(kind, "rng-seed") == 0) {
        if (std::strcmp(site, "Rand_Seed") == 0) streams["gameplay"].state = value;
        else if (std::strcmp(site, "Rand_Seed_Variable") == 0) streams["variable"].state = value;
    } else if (std::strcmp(site, "ShipUtils::RandInit") == 0) {
        if (std::strcmp(kind, "rng-seed-low") == 0) streams["ship-utils"].state = value;
        else if (std::strcmp(kind, "rng-seed-high") == 0) streams["ship-utils-high"].state = value;
    } else if (std::strcmp(kind, "rng-state-high") == 0 && std::strcmp(site, "ShipUtils::next32") == 0) {
        // Companion state word, not an independently advanced generator.
        streams["ship-utils-high"].state = value;
    }
    static const char* authoritativeKinds[] = {
        "rng-seed", "rng-seed-low", "rng-seed-high", "rng-state-high", "rng-output", "rng-draw",
        "audio_block", "audio-sfx-request", "audio-sfx-queued", "audio-sequence-command", "ocarina-memory-note"
    };
    for (const char* authoritativeKind : authoritativeKinds) {
        if (std::strcmp(kind, authoritativeKind) != 0) continue;
        auto& events = streams["events"];
        ++events.calls;
        events.state = value;
        std::string entry = std::string(kind) + ":" + site + ":" + phase + ":" +
                            ActorId(currentActor).dump() + ":" + std::to_string(value);
        for (unsigned char c : entry) events.order = (events.order ^ c) * 1099511628211ull;
        break;
    }
    if (verbose) NativeSimTest_TraceJson({{"kind", kind}, {"site", site}, {"value", value}});
}
extern "C" void NativeSimTest_Rng(const char* stream, const char* site, uint32_t state) {
    if (!enabled || performanceOnly) return;
    auto& rng = streams[stream];
    ++rng.calls;
    if (phase.rfind("draw", 0) == 0) ++rng.drawCalls;
    rng.state = state;
    // Rolling fingerprint retains draw order even when verbose output is disabled.
    std::string entry = std::string(site) + ":" + phase + ":" + ActorId(currentActor).dump() + ":" + std::to_string(state);
    for (unsigned char c : entry) rng.order = (rng.order ^ c) * 1099511628211ull;
    if (verbose) NativeSimTest_TraceJson({{"kind", "rng"}, {"stream", stream}, {"site", site}, {"ordinal", rng.calls}, {"state", state}});
    NativeSimTest_Event("rng-draw", site, state);
}
extern "C" void NativeSimTest_AudioBlock(int samples) {
    if (!enabled) return;
    ++audioBlocks;
    audioSamples += samples;
    NativeSimTest_Event("audio_block", "AudioMgr_CreateNextAudioBuffer", samples);
}
extern "C" void NativeSimTest_ActorSpawn(Actor* actor) {
    PlayerTemporal_ActorCreated(actor);
    if (!enabled) return;
    actorIds[actor] = ++spawnOrdinal;
    if (measuring && combatItem.item == ITEM_NUT && actor->id == ACTOR_EN_ARROW && actor->params == ARROW_NUT)
        ++combatItem.projectiles;
    if (measuring && jabuEntry.enabled && actor->id == ACTOR_EN_FISH && actor->params == FISH_DROPPED)
        ++jabuEntry.drops;
    if (measuring && bottleFish.enabled && actor->id == ACTOR_EN_FISH && actor->params == FISH_DROPPED) {
        ++bottleFish.drops;
        bottleFish.dropped = actor;
    }
    if (measuring && boomerang.enabled && actor->id == ACTOR_EN_BOOM) {
        if (++boomerang.spawns != 1) Fail("one boomerang input spawned multiple projectiles");
        boomerang.projectile = actor;
    }
    if (verbose) NativeSimTest_TraceJson({{"kind", "spawn"}, {"identity", ActorId(actor)}, {"type", actor->id}});
}
extern "C" void NativeSimTest_ActorDestroy(Actor* actor) {
    PlayerTemporal_ActorDestroyed(actor);
    if (!enabled) return;
    if (actor == reinterpret_cast<Actor*>(stalfosTestActor)) stalfosTestActor=nullptr;
    if (actor == interactionTarget) { interactionTarget = nullptr; interactionDestroyed = true; }
    if (actor == bottleFish.source) bottleFish.source = nullptr;
    if (actor == bottleFish.dropped) bottleFish.dropped = nullptr;
    if (verbose) NativeSimTest_TraceJson({{"kind", "destroy"}, {"identity", ActorId(actor)}, {"type", actor->id}});
}
extern "C" void NativeSimTest_ActorFree(Actor* actor) {
    if (!enabled) return;
    if (verbose) NativeSimTest_TraceJson({{"kind", "free"}, {"identity", ActorId(actor)}});
    actorIds.erase(actor);
}
extern "C" void NativeSimTest_SceneInit() {
    PlayerTemporal_SceneInit();
    if (!enabled) return;
    if (NativeSimTest_ConfigInt("new_game_opening", 0)) {
        constexpr int entrances[] = { ENTR_LINKS_HOUSE_CHILD_SPAWN, ENTR_HYRULE_FIELD_PAST_BRIDGE_SPAWN,
                                      ENTR_KOKIRI_FOREST_0, ENTR_LINKS_HOUSE_CHILD_SPAWN };
        if (sceneEpoch >= 4 || gSaveContext.entranceIndex != entrances[sceneEpoch])
            Fail("Unexpected new-game opening scene order");
    }
    if (measuring) {
        if (greeting.enabled) {
            if (greeting.arrival || gSaveContext.entranceIndex != ENTR_KOKIRI_FOREST_OUTSIDE_LINKS_HOUSE)
                Fail("Unexpected scene after the house");
            greeting.arrival = tick + 1;
        } else if (castle.enabled) {
            if (!castle.landed || castle.arrival || gSaveContext.entranceIndex != ENTR_INSIDE_GANONS_CASTLE_ENTRANCE)
                Fail("Unexpected transition during rainbow bridge crossing");
            castle.arrival = tick + 1;
        } else if (bossExit.quest >= 0) {
            if (!bossExit.reward || bossExit.arrived || gSaveContext.entranceIndex != bossExit.entrance)
                Fail("Unexpected boss exit destination or missing reward");
            bossExit.arrived = tick + 1;
        } else if (pedestal.enabled) {
            if (pedestal.arrival || gSaveContext.entranceIndex != ENTR_TEMPLE_OF_TIME_2)
                Fail("Unexpected age transition");
            pedestal.arrival = tick + 1;
        } else if (courtyard.active) {
            if (!courtyard.caught || courtyard.arrival || gSaveContext.entranceIndex != ENTR_HYRULE_CASTLE_3)
                Fail("Unexpected courtyard exit");
            courtyard.arrival = tick + 1;
        } else if (jabuEntry.enabled) {
            if (!jabuEntry.offered || jabuEntry.arrival || gSaveContext.entranceIndex != ENTR_JABU_JABU_ENTRANCE)
                Fail("unexpected transition during Jabu offering");
            jabuEntry.arrival = tick + 1;
        } else if (dungeonProgression.kind == "boss-shutter") {
            auto& check = dungeonProgression;
            if (check.bossArrivalTick || !check.bossRoomReached || !check.shutterUnlocked ||
                gSaveContext.entranceIndex != ENTR_FIRE_TEMPLE_BOSS_ENTRANCE)
                Fail("unexpected scene transition in the Fire Temple boss shutter replay");
            check.bossArrivalTick = tick + 1;
            check.actor = nullptr;
        } else if (gameOverCheck.enabled) {
            if (!gameOverCheck.departure || gameOverCheck.arrival || gSaveContext.respawnFlag != -2 ||
                gSaveContext.entranceIndex != gameOverCheck.entrance)
                Fail("scene reload outside the observed Continue request");
            gameOverCheck.arrival = static_cast<unsigned>(tick + 1);
        } else if (songWarp.verifyArrival) {
            if (!songWarp.transitionTick || songWarp.arrivalTick || gSaveContext.respawnFlag != -3 ||
                gSaveContext.entranceIndex != warpPad->entrance)
                Fail("scene transition outside the fixture's observed song warp");
            songWarp.arrivalTick = static_cast<unsigned>(tick + 1);
        } else if (faroreReturn.enabled) {
            if (!faroreReturn.departureTick || faroreReturn.arrivalTick ||
                gSaveContext.respawnFlag != 3 || gSaveContext.entranceIndex != faroreReturn.entrance)
                Fail("scene transition outside the fixtureâ€™s observed Farore return");
            faroreReturn.arrivalTick = tick + 1;
        } else {
            Fail("scene transitions are outside the schema-1 canonical fixture envelope");
        }
        havePreviousStep = false;
        haveTransitionPlayer = false;
    }
    ++sceneEpoch;
    spawnOrdinal = 0;
    distantTarget = nullptr;
    actorIds.clear();
    NativeSimTest_Phase("scene_init", nullptr);
}
extern "C" void NativeSimTest_ActorScope(Actor* actor) {
    if (!enabled) return;
    if (actor) actorScope.push_back(actor);
    else if (!actorScope.empty()) actorScope.pop_back();
    currentActor = actorScope.empty() ? nullptr : actorScope.back();
}
extern "C" void NativeSimTest_Phase(const char* next, PlayState* play) {
    if (!enabled) return;
    if (std::strcmp(next,"draw.interface.begin") == 0) NativeSimTest_WorldOpportunity("hud");
    if (std::strcmp(next,"draw.message.begin") == 0) NativeSimTest_WorldOpportunity("message");
    if (std::strcmp(next,"audio.begin") == 0) NativeSimTest_WorldOpportunity("audio");
    if (std::strcmp(next, "update_begin") == 0) ++updateCalls;
    if (std::strcmp(next, "draw_begin") == 0) ++drawCalls;
    if (verbose && play && measuring) {
        auto state = State(play);
        if (!previousPhase.is_null()) {
            auto diff = json::diff(previousPhase, state);
            if (!diff.empty()) NativeSimTest_TraceJson({{"kind", "phase_mutations"}, {"until", next}, {"changes", diff}});
        }
        previousPhase = std::move(state);
    }
    phase = next;
    if (!actorScope.empty()) Fail("unbalanced actor trace scope at phase boundary");
    currentActor = nullptr;
    NativeSimTest_Event("phase", next, 0);
}
extern "C" void NativeSimTest_Init(int argc, char** argv) {
    std::string fixturePath;
    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i];
        if (arg == "--native-validation-unit-test") {
            try {
                if (++i==argc) throw std::runtime_error("validation unit test requires input");
                std::ifstream file(argv[i]);json cases;file>>cases;
                json results=json::array();
                for (const auto& test:cases.at("cases")) {
                    NativeValidation::Assertions assertions(test.at("fixture"));json hashes=json::array();
                    for (const auto& row:test.at("rows")) { assertions.Add(row);hashes.push_back(NativeValidation::Hash(row)); }
                    results.push_back({{"hashes",hashes},{"assertions",assertions.Result()}});
                }
                NativeValidation::Sha256 empty,abc;
                for (auto c:std::string("abc")) abc.Byte(c);
                NativeValidation::Ring<int,4> ring;for (int n=0;n<100;++n) ring.Push(n);
                json retained=json::array();ring.Visit([&](int n){retained.push_back(n);});
                json result={{"cases",results},{"sha_empty",empty.Finish()},{"sha_abc",abc.Finish()},{"ring",retained}};
                std::ofstream receipt(std::filesystem::path(argv[i]).parent_path()/"native-result.json");
                receipt<<result.dump()<<'\n';receipt.close();
                if (!receipt) throw std::runtime_error("validation receipt write failed");
                std::exit(0);
            } catch (const std::exception& error) { fprintf(stderr,"%s\n",error.what());std::exit(2); }
        }
        if (arg == "--native-sim-first-person-view-test") {
            const unsigned failures = FrameInterpolation_TestFirstPersonView();
            printf("First-person endpoint: %s; %u failures\n", failures ? "FAIL" : "PASS", failures);
            std::exit(failures ? 1 : 0);
        }
        if (arg == "--native-sim-skin-interpolation-test") {
            unsigned checks = 0;
            const unsigned failures = FrameInterpolation_TestSkin(&checks);
            printf("Skin vertex interpolation: %s; %u checks; %u failures\n", failures ? "FAIL" : "PASS", checks, failures);
            std::exit(failures ? 2 : 0);
        }
        if (arg == "--native-sim-animation-queue-test") {
            // Asset-free checks of the real queue implementation. All actor,
            // skeleton and frame-table storage belongs to this private test.
            auto play = std::make_unique<PlayState>();
            PlayerAnimationQueue queue{}, other{};
            Vec3s start[2] = {{10, 20, 30}, {40, 50, 60}};
            Vec3s target[2] = {{30, 40, 50}, {60, 70, 80}};
            Vec3s result[2]{};
            Vec3s filtered[2]{};
            u8 select[2] = {1, 0};
            unsigned checks = 0, failures = 0;
            auto check = [&](bool pass) { ++checks; if (!pass) ++failures; };
            // Equivalent ZYX Euler keys must not produce a half-turn between
            // identical physical poses. Ordinary keys must retain their branch.
            const Vec3s rotation{1000, 100, 2000};
            const Vec3s equivalent{int16_t(1000 + 0x8000), int16_t(0x8000 - 100),
                                   int16_t(2000 + 0x8000)};
            const auto nearest = PlayerAnimation_NearestEuler(rotation, equivalent);
            check(nearest.x == rotation.x && nearest.y == rotation.y && nearest.z == rotation.z);
            const auto ordinary = PlayerAnimation_NearestEuler(rotation, Vec3s{1100, 120, 2100});
            check(ordinary.x == 1100 && ordinary.y == 120 && ordinary.z == 2100);
            MtxF authoredMatrix, sampledMatrix;
            SkinMatrix_SetRotateZYX(&authoredMatrix, equivalent.x, equivalent.y, equivalent.z);
            SkinMatrix_SetRotateZYX(&sampledMatrix, nearest.x, nearest.y, nearest.z);
            for (unsigned row = 0; row < 4; ++row)
                for (unsigned col = 0; col < 4; ++col)
                    check(std::fabs(authoredMatrix.mf[row][col] - sampledMatrix.mf[row][col]) < 0.001f);
            AnimationContext_Update(play.get(), &play->animationCtx);
            check(!PlayerAnimation_BeginQueue(nullptr, &queue));
            check(!PlayerAnimation_BeginQueue(play.get(), nullptr));
            AnimationContext_SetCopyAll(play.get(), 2, result, start);
            check(!PlayerAnimation_BeginQueue(play.get(), &queue));
            check(play->animationCtx.animationCount == 1 && result[0].x == 0);
            AnimationContext_Update(play.get(), &play->animationCtx);
            check(result[0].x == 10 && result[1].z == 60);
            AnimationContext_DisableQueue(play.get());
            check(PlayerAnimation_BeginQueue(play.get(), &queue));
            check(!PlayerAnimation_BeginQueue(play.get(), &other));
            check(!PlayerAnimation_EndQueue(&other));
            AnimationContext_SetCopyAll(play.get(), 2, result, start);
            AnimationContext_SetInterp(play.get(), 2, result, target, 0.5f);
            AnimationContext_SetNextQueue(play.get());
            AnimationContext_DisableQueue(play.get());
            AnimationContext_SetCopyAll(play.get(), 2, result, target);
            AnimationContext_SetNextQueue(play.get());
            AnimationContext_SetCopyTrue(play.get(), 2, result, target, select);
            AnimationContext_SetCopyFalse(play.get(), 2, filtered, start, select);
            Actor actor{};
            actor.scale = {1, 1, 1};
            Vec3s root = {0, 12, 0};
            SkelAnime animation{};
            animation.jointTable = &root;
            animation.prevTransl.y = 2;
            animation.movementFlags = ANIM_FLAG_UPDATEY;
            AnimationContext_SetMoveActor(play.get(), &actor, &animation, 1.0f);
            check(play->animationCtx.animationCount == 0 && queue.queue.animationCount == 6);
            check(actor.world.pos.y == 0 && result[0].x == 10);
            check(PlayerAnimation_EndQueue(&queue));
            check(result[0].x == 30 && result[0].z == 50 && result[1].x == 50 && result[1].z == 70);
            check(filtered[0].x == 0 && filtered[1].x == 40 && filtered[1].z == 60);
            check(actor.world.pos.y == 10 && root.y == 0 && animation.prevTransl.y == 12);
            check(queue.queue.animationCount == 0 && play->animationCtx.animationCount == 0);
            check(!PlayerAnimation_EndQueue(&queue) && actor.world.pos.y == 10);
            // The previous world disable mask must survive the private drain.
            AnimationContext_SetCopyAll(play.get(), 2, result, start);
            AnimationContext_Update(play.get(), &play->animationCtx);
            check(result[0].x == 30);
            check(PlayerAnimation_BeginQueue(play.get(), &queue));
            for (unsigned n = 0; n <= ANIMATION_ENTRY_MAX; ++n) {
                AnimationContext_SetCopyAll(play.get(), 2, result, start);
            }
            check(queue.queue.animationCount == ANIMATION_ENTRY_MAX && queue.overflowed);
            check(!PlayerAnimation_EndQueue(&queue));
            check(result[0].x == 10 && queue.queue.animationCount == 0);
            check(PlayerAnimation_BeginQueue(play.get(), &queue));
            check(PlayerAnimation_EndQueue(&queue));
            // The real Player input consumer, with private accumulated samples.
            // No controller/window service or retrace callback is initialized.
            Input pads[4]{};
            Input consumed{};
            pads[0].press.button = pads[0].rel.button = BTN_B;
            pads[0].press.stick_x = 12;
            pads[1].press.button = BTN_START;
            const Input queued = pads[0];
            const Input otherPort = pads[1];
            check(PadMgr_ConsumePlayerSample(&pads[0], &consumed, 0));
            check(std::memcmp(&pads[0], &queued, sizeof(Input)) == 0 && consumed.press.button == BTN_B);
            check(PadMgr_ConsumePlayerSample(&pads[0], &consumed, 1));
            check(consumed.cur.button == 0 && consumed.press.button == BTN_B && consumed.rel.button == BTN_B);
            check(pads[0].press.button == 0 && pads[0].rel.button == 0 && pads[0].press.stick_x == 0);
            check(std::memcmp(&pads[1], &otherPort, sizeof(Input)) == 0);
            check(PadMgr_ConsumePlayerSample(&pads[0], &consumed, 1) && consumed.press.button == 0 && consumed.rel.button == 0);
            pads[0].cur.button = BTN_Z;
            check(PadMgr_ConsumePlayerSample(&pads[0], &consumed, 1) && consumed.cur.button == BTN_Z && pads[0].cur.button == BTN_Z);
            pads[0].press.button = BTN_START | BTN_B;
            const Input blocked = pads[0];
            const Input previousOutput = consumed;
            check(!PadMgr_ConsumePlayerSample(&pads[0], &consumed, 1));
            check(std::memcmp(&pads[0], &blocked, sizeof(Input)) == 0 &&
                  std::memcmp(&consumed, &previousOutput, sizeof(Input)) == 0);
            check(!PadMgr_ConsumePlayerSample(&pads[0], &pads[0], 1));
            check(!PadMgr_ConsumePlayerSample(nullptr, &consumed, 1));
            printf("Player animation queue: %s; %u checks; %u failures\n", failures ? "FAIL" : "PASS", checks, failures);
            std::exit(failures ? 2 : 0);
        }
        if (arg == "--native-sim-test") {
            enabled = true;
            if (++i == argc) Fail("--native-sim-test requires a fixture path");
            fixturePath = argv[i];
        } else if (arg == "--output" && i + 1 < argc) output = argv[++i];
        else if (arg == "--trace") verbose = detailedSnapshots = true;
        else if (arg == "--diagnostic-snapshots") detailedSnapshots = true;
        else if (arg == "--reference-checkpoints") {
            if (++i==argc) Fail("--reference-checkpoints requires a path");
            referenceCheckpoints=argv[i];
        }
        else if (arg == "--verify-presentation-purity") verifyPresentationPurity = true;
        else if (arg == "--presentation-purity-negative-control") purityNegativeControl = true;
        else if (arg == "--observe-temporal") observeTemporal = true;
        else if (arg == "--native-sim-step-control") singleStepControl = observeTemporal = true;
    }
    if ((verifyPresentationPurity || purityNegativeControl) && !enabled)
        Fail("presentation purity options require --native-sim-test");
    if (purityNegativeControl && !verifyPresentationPurity)
        Fail("negative control requires --verify-presentation-purity");
    if ((observeTemporal || singleStepControl || detailedSnapshots || !referenceCheckpoints.empty()) && !enabled)
        Fail("temporal QA options require --native-sim-test");
    if (!enabled) return;
    try {
        if (output.empty()) throw std::runtime_error("test mode requires --output");
        std::filesystem::create_directories(output);
        if (std::filesystem::exists(output / "result.json") || std::filesystem::exists(output / "snapshots.jsonl") ||
            std::filesystem::exists(output / "checkpoints.json") || std::filesystem::exists(output / "player-events.jsonl") ||
            std::filesystem::exists(output / "failure-boundaries.jsonl") ||
            std::filesystem::exists(output / "trace.jsonl") || std::filesystem::exists(output / "temporal.jsonl") ||
            std::filesystem::exists(output / "qa-state.json") || std::filesystem::exists(output / "qa-command.json"))
            throw std::runtime_error("test output already contains results; choose a fresh directory");
        std::ifstream file(fixturePath);
        if (!file) throw std::runtime_error("cannot open fixture");
        file >> fixture;
        if (!fixture.is_object()) throw std::runtime_error("fixture must be a JSON object");
        performanceOnly = fixture.value("performance_only", 0) != 0;
        if (performanceOnly && (verbose || detailedSnapshots || observeTemporal || verifyPresentationPurity ||
            singleStepControl || !referenceCheckpoints.empty() || !fixture.at("assertions").empty()))
            throw std::runtime_error("performance-only runs cannot claim semantic/assertion/trace qualification");
        auto integer = [](const json& object, const char* key, int64_t minimum, int64_t maximum,
                          int64_t fallback, bool required = false) {
            auto item = object.find(key);
            if (item == object.end()) {
                if (required) throw std::runtime_error(std::string("fixture missing ") + key);
                return fallback;
            }
            if (!item->is_number_integer() ||
                (item->is_number_unsigned() && item->get<uint64_t>() > static_cast<uint64_t>(INT64_MAX)))
                throw std::runtime_error(std::string("fixture ") + key + " must be an integer");
            int64_t value = item->get<int64_t>();
            if (value < minimum || value > maximum)
                throw std::runtime_error(std::string("fixture ") + key + " is outside its supported range");
            return value;
        };
        integer(fixture, "schema", 1, 1, 1, true);
        integer(fixture, "rate_hz", 20, 20, 20);
        const auto playerHz = integer(fixture,"player_hz",20,120,20);
        if (playerHz != 20 && playerHz != 60 && playerHz != 120) throw std::runtime_error("unsupported Player rate");
        const auto& id = fixture.at("id");
        if (!id.is_string() || id.get<std::string>().empty()) throw std::runtime_error("fixture id must be nonempty text");
        integer(fixture, "ticks", 1, 100000, 0, true);
        const auto setupTicks = integer(fixture, "setup_ticks", 1, 10000, 60);
        integer(fixture, "initial_player_setup_frame", 0, setupTicks - 1, 10);
        integer(fixture, "seed", 0, UINT32_MAX, 1);
        integer(fixture, "age", 0, 1, 1);
        // Play_Init selects one of four day/age entrance-layer entries.
        integer(fixture, "entrance", 0, ENTR_MAX - 4, ENTR_LINKS_HOUSE_CHILD_SPAWN);
        integer(fixture, "presentation_fps", 20, 360, 20);
        integer(fixture, "hud_timer_seconds", 1, 3599, 1);
        integer(fixture, "ocarina_memory_round", 0, 2, 0);
        integer(fixture, "message_text_id", 0, UINT16_MAX, 0);
        integer(fixture, "setup_navi_timer", 0, 25800, 0);
        integer(fixture, "setup_shield", 0, 2, 1);
        integer(fixture, "unrestricted_player", 0, 1, 0);
        integer(fixture, "visited_death_mountain", 0, 1, 0);
        if (integer(fixture, "test_analog_struggle", 0, 1, 0) &&
            fixture.value("test_action_rate", std::string()) != "freeze")
            throw std::runtime_error("analog struggle fixture requires freeze action check");
        if (fixture.contains("test_action_rate")) {
            const auto kind = fixture.at("test_action_rate").get<std::string>();
            if ((kind != "freeze" && kind != "electric" && kind != "hookshot") || performanceOnly ||
                !fixture.value("observe_player_state",false) || (playerHz != 20 && playerHz != 120))
                throw std::runtime_error("action rate fixture requires observed Player20/120 and freeze, electric or hookshot");
        }
        if (fixture.contains("test_action_wait")) {
            const auto kind = fixture.at("test_action_wait").get<std::string>();
            if ((kind != "bean" && kind != "knockback") || performanceOnly ||
                !fixture.value("observe_player_state", false) || (playerHz != 20 && playerHz != 120))
                throw std::runtime_error("action wait fixture requires observed Player20/120 and bean or knockback");
        }
        if (fixture.contains("test_spell_wait")) {
            const auto kind = fixture.at("test_spell_wait").get<std::string>();
            if ((kind != "din" && kind != "farore" && kind != "nayru") || performanceOnly ||
                !fixture.value("observe_player_state",false) || (playerHz != 20 && playerHz != 120))
                throw std::runtime_error("spell wait fixture requires observed Player20/120 and din, farore or nayru");
        }
        if (fixture.contains("test_dyna")) {
            const auto kind = fixture.at("test_dyna").get<std::string>();
            if ((kind != "push" && kind != "lift" && kind != "rotate" && kind != "collapse") || performanceOnly ||
                !fixture.value("observe_player_state",false) || (playerHz != 20 && playerHz != 120))
                throw std::runtime_error("dyna fixture requires observed Player20/120 and a known platform or push case");
        }
        if (fixture.contains("test_dungeon_progression")) {
            const auto kind = fixture.at("test_dungeon_progression").get<std::string>();
            if ((kind != "chest" && kind != "large-chest" && kind != "shutter" && kind != "boss-shutter" &&
                 kind != "small-key-shutter" && kind != "room-clear-shutter" && kind != "switch-barred-shutter" &&
                 kind != "chest-wall" && kind != "baba-damage" && kind != "floor-web") || !fixture.value("settle_initial_player", false) ||
                !fixture.value("observe_player_state", false) || performanceOnly || (playerHz != 20 && playerHz != 120))
                throw std::runtime_error("dungeon progression requires observed Player20/120 and settled placement");
        }
        if (fixture.contains("test_action_clock")) {
            const auto kind = fixture.at("test_action_clock").get<std::string>();
            if ((kind != "fishing" && kind != "gallery" && kind != "carry" && kind != "heavy" && kind != "lift" &&
                 kind != "void" && kind != "heart") ||
                performanceOnly || !fixture.value("observe_player_state",false) || (playerHz != 20 && playerHz != 120))
                throw std::runtime_error("action clock fixture requires observed Player20/120 and a known action");
        }
        if (fixture.contains("test_motion_effect")) {
            const auto kind=fixture.at("test_motion_effect").get<std::string>();
            if ((kind!="bunny" && kind!="scoop" && kind!="swim" && kind!="slope" && kind!="uphill" && kind!="air" &&
                 kind!="sand" && kind!="ice" && kind!="hot" && kind!="conveyor" && kind!="iron-water" &&
                 kind!="wall-damage") || performanceOnly ||
                !fixture.value("observe_player_state",false) || (playerHz!=20 && playerHz!=120))
                throw std::runtime_error("motion/effect fixture requires observed Player20/120 and a known scenario");
        }
        if (fixture.contains("test_item_timer")) {
            const auto kind = fixture.at("test_item_timer").get<std::string>();
            if ((kind != "hover" && kind != "stick") || performanceOnly ||
                !fixture.value("observe_player_state", false) || (playerHz != 20 && playerHz != 120) ||
                fixture.at("ticks").get<int>() != (kind == "hover" ? 60 : 250))
                throw std::runtime_error("item timer fixture requires observed Player20/120 and60 hover or250 stick ticks");
        }
        for (const char* key : {"observe_player_state", "spawn_cuttable_sign", "spawn_distant_target",
             "validate_contact_bridge", "bridge_invalidate_target", "bridge_require_duplicates", "bridge_z_target",
             "observe_live_indicators", "require_live_indicators", "require_first_person", "test_player_status_cadence",
             "test_door_lock", "check_pickup_switch", "check_shop_purchase", "check_ledge_traversal", "check_boomerang",
             "check_farore_return", "check_minuet_arrival", "check_minuet_lesson", "check_progress_save"})
            if (fixture.contains(key) && !fixture.at(key).is_boolean())
                throw std::runtime_error(std::string(key) + " must be a boolean");
        if (fixture.value("test_player_status_cadence", false) &&
            (performanceOnly || !fixture.value("observe_player_state", false) ||
             fixture.at("ticks").get<int>() != 80 || (playerHz != 20 && playerHz != 120)))
            throw std::runtime_error("Player status cadence requires80 observed world ticks at Player20 or120");
        if (fixture.value("test_door_lock", false) &&
            (performanceOnly || !fixture.value("observe_player_state", false) ||
             fixture.at("ticks").get<int>() != 18 || (playerHz != 20 && playerHz != 120) ||
             fixture.value("entrance", -1) != ENTR_FIRE_TEMPLE_ENTRANCE || fixture.value("age", 1) != 0))
            throw std::runtime_error("door lock fixture requires18 observed adult Fire Temple ticks at Player20 or120");
        if (fixture.value("check_pickup_switch", false) &&
            (performanceOnly || !fixture.value("settle_initial_player", false) || (playerHz != 20 && playerHz != 120) ||
             fixture.value("entrance", -1) != ENTR_DODONGOS_CAVERN_ENTRANCE))
            throw std::runtime_error("pickup/switch fixture requires settled Dodongo’s Cavern at Player20 or120");
        if (fixture.value("check_farore_return", false) &&
            (performanceOnly || !fixture.value("settle_initial_player", false) || (playerHz != 20 && playerHz != 120) ||
             fixture.value("entrance", -1) != ENTR_FIRE_TEMPLE_ENTRANCE || fixture.value("age", 1) != 0 ||
             fixture.value("test_spell_wait", std::string()) != "farore" || fixture.value("setup_aim_item", -1) != ITEM_FARORES_WIND))
            throw std::runtime_error("Farore return fixture requires an observed adult cast in Fire Temple at Player20 or120");
        // Preserve the original Minuet fixtures and receipt name.
        warpPad = nullptr;
        if (fixture.contains("warp_song") || fixture.value("check_minuet", false)) {
            const auto name = fixture.value("warp_song", std::string("minuet"));
            for (const auto& pad : warpPads) {
                if (name == pad.name) warpPad = &pad;
            }
            if (!warpPad || (fixture.contains("warp_song") && fixture.value("check_minuet", false)))
                throw std::runtime_error("Unknown or conflicting warp song");
        }
        if ((fixture.value("check_minuet_arrival", false) || fixture.contains("warp_song")) &&
            (performanceOnly || !warpPad || (playerHz != 20 && playerHz != 120) ||
             fixture.value("check_farore_return", false)))
            throw std::runtime_error("Song warp arrival requires an observed song departure at Player20 or120");
        if (fixture.value("check_minuet_lesson", false) &&
            (performanceOnly || warpPad || (playerHz != 20 && playerHz != 120) ||
             fixture.value("entrance", -1) != ENTR_SACRED_FOREST_MEADOW_SOUTH_EXIT || fixture.value("age", 1) != 0))
            throw std::runtime_error("Minuet lesson requires adult Link entering the Meadow at Player20 or120");
        if (fixture.contains("arrow_switch_position")) {
            const auto& pos = fixture.at("arrow_switch_position");
            if (!pos.is_array() || pos.size() != 3 ||
                !std::all_of(pos.begin(), pos.end(), [](const json& coord) { return coord.is_number() &&
                    std::abs(coord.get<double>()) <= 32767; }) ||
                performanceOnly || !fixture.value("settle_initial_player", false) ||
                fixture.value("entrance", -1) != ENTR_DODONGOS_CAVERN_ENTRANCE || fixture.value("age", 1) != 0 ||
                ArrowSwitchProjectile(fixture.value("setup_aim_item", -1)) < 0 || (playerHz != 20 && playerHz != 120))
                throw std::runtime_error("arrow switch fixture requires an eye position and a settled adult bow profile at Player20 or120");
        }
        if (fixture.value("check_combat_item", false)) {
            const auto item = fixture.value("setup_aim_item", -1);
            if ((item != ITEM_NUT && item != ITEM_HAMMER) || !fixture.contains("initial_player") ||
                !fixture.value("settle_initial_player", false) || performanceOnly || (playerHz != 20 && playerHz != 120))
                throw std::runtime_error("combat item fixture requires a settled Deku Nut or Hammer profile at Player20 or120");
        }
        if (fixture.value("check_gohma_eye", false)) {
            const bool heavy = fixture.value("gohma_bgs", false);
            if (fixture.value("entrance", -1) != ENTR_DEKU_TREE_BOSS_ENTRANCE || fixture.value("age", -1) != (heavy ? 0 : 1) ||
                (heavy && fixture.value("gohma_jump", false)) ||
                !fixture.value("setup_draw_sword", false) || !fixture.contains("initial_player") ||
                !fixture.value("settle_initial_player", false) || performanceOnly || (playerHz != 20 && playerHz != 120))
                throw std::runtime_error("Gohma eye fixture requires the matching age and drawn sword at Player20 or120");
        }
        if (fixture.contains("anju_trade")) {
            const auto mode = fixture.at("anju_trade").get<std::string>();
            if ((mode != "accept" && mode != "decline" && mode != "wrong") || performanceOnly ||
                !fixture.value("settle_initial_player", false) || !fixture.value("observe_player_state", false) ||
                fixture.value("entrance", -1) != ENTR_KAKARIKO_VILLAGE_FRONT_GATE || fixture.value("age", 1) != 0 ||
                (playerHz != 20 && playerHz != 120))
                throw std::runtime_error("Anju trade requires settled adult Link in Kakariko at Player20 or120");
        }
        if (fixture.contains("shop_refusal") &&
            (!fixture.value("check_shop_purchase", false) || fixture.value("check_shop_fanfare", false) ||
             (fixture.at("shop_refusal") != "short" && fixture.at("shop_refusal") != "full")))
            throw std::runtime_error("shop refusal requires a refill attempt with insufficient rupees or a full bag");
        if (fixture.value("check_shop_purchase", false) &&
            (performanceOnly || !fixture.value("settle_initial_player", false) || (playerHz != 20 && playerHz != 120) ||
             fixture.value("entrance", -1) != ENTR_KOKIRI_SHOP_0 || fixture.value("age", 0) != 1))
            throw std::runtime_error("shop fixture requires a settled child in the Kokiri Shop at Player20 or120");
        if (fixture.value("check_boomerang", false) &&
            (performanceOnly || !fixture.value("settle_initial_player", false) || (playerHz != 20 && playerHz != 120) ||
             fixture.value("entrance", -1) != ENTR_KOKIRI_FOREST_0 || fixture.value("age", 0) != 1 ||
             fixture.value("setup_aim_item", -1) != ITEM_BOOMERANG))
            throw std::runtime_error("boomerang fixture requires a settled child with boomerang in Kokiri Forest at Player20 or120");
        if (fixture.value("check_ledge_traversal", false) &&
            (performanceOnly || !fixture.value("settle_initial_player", false) || (playerHz != 20 && playerHz != 120) ||
             fixture.value("entrance", -1) != ENTR_KAKARIKO_VILLAGE_FRONT_GATE || fixture.value("age", 0) != 1))
            throw std::runtime_error("ledge fixture requires a settled child in Kakariko Village at Player20 or120");
        if (fixture.contains("hard_landing_height")) {
            const auto height = integer(fixture, "hard_landing_height", 550, 900, 0);
            if ((height != 550 && height != 900) || performanceOnly || !fixture.value("settle_initial_player", false) ||
                (playerHz != 20 && playerHz != 120))
                throw std::runtime_error("hard landing fixture requires settled Player20 or120 with height 550 or 900");
        }
        if (fixture.value("check_fairy_revival", false) &&
            (performanceOnly || !fixture.value("settle_initial_player", false) || fixture.contains("hard_landing_height") ||
             (playerHz != 20 && playerHz != 120)))
            throw std::runtime_error("fairy revival fixture requires settled Player20 or120 and its own fatal drop");
        if (fixture.value("check_game_over", false) &&
            (performanceOnly || !fixture.value("settle_initial_player", false) || fixture.contains("hard_landing_height") ||
             fixture.value("check_fairy_revival", false) || (playerHz != 20 && playerHz != 120)))
            throw std::runtime_error("game-over fixture requires settled Player20 or120 and its own fatal drop");
        const bool bombThrow = fixture.value("check_bomb_throw", false);
        const bool bombDrop = fixture.value("check_bomb_drop", false);
        if ((bombThrow || bombDrop) && (performanceOnly || !fixture.value("settle_initial_player", false) ||
            (playerHz != 20 && playerHz != 120) || (bombThrow && bombDrop)))
            throw std::runtime_error("bomb release fixture requires settled Player20 or120 and one release mode");
        if (fixture.value("check_bombchu", false) && (performanceOnly || bombThrow || bombDrop ||
            !fixture.value("settle_initial_player", false) || (playerHz != 20 && playerHz != 120)))
            throw std::runtime_error("Bombchu fixture requires settled Player20 or120 and a separate equipment setup");
        if (fixture.value("check_redead_grab", false) && (performanceOnly || (playerHz != 20 && playerHz != 120) ||
            fixture.value("entrance", -1) != ENTR_MARKET_SOUTH_EXIT || fixture.value("age", 1) != 0))
            throw std::runtime_error("ReDead grab fixture requires adult Link at the Market Ruins entrance at Player20 or120");
        if (fixture.value("check_like_like_grab", false) && (performanceOnly || !fixture.value("settle_initial_player", false) ||
            (playerHz != 20 && playerHz != 120) || fixture.value("age", 1) != 0))
            throw std::runtime_error("Like Like grab fixture requires settled adult Link at Player20 or120");
        if (fixture.value("spawn_cuttable_sign", false) && !fixture.value("observe_player_state", false))
            throw std::runtime_error("cuttable sign recipe requires Player observation");
        if (fixture.value("validate_contact_bridge",false)) {
            if (playerHz == 20 || !fixture.value("spawn_cuttable_sign",false) ||
                !fixture.value("observe_player_state",false))
                throw std::runtime_error("contact bridge requires high-rate controlled sign observation");
            integer(fixture,"expected_sign_cut_type",0,5,0,true);
        }
        for (const char* key : {"bridge_invalidate_target", "bridge_require_duplicates", "bridge_z_target"})
            if (fixture.value(key,false) && !fixture.value("validate_contact_bridge",false))
                throw std::runtime_error("contact bridge control requires validate_contact_bridge");
        if (fixture.contains("observe_draw_state") && !fixture.at("observe_draw_state").is_boolean())
            throw std::runtime_error("observe_draw_state must be a boolean");
        if (fixture.contains("spawn_ice_keese") && !fixture.at("spawn_ice_keese").is_boolean())
            throw std::runtime_error("spawn_ice_keese must be a boolean");
        if (fixture.contains("initial_player")) {
            const auto& player = fixture.at("initial_player");
            if (!player.is_object()) throw std::runtime_error("initial_player must be an object");
            integer(player, "yaw", INT16_MIN, INT16_MAX, 0);
            if (player.contains("pos")) {
                const auto& pos = player.at("pos");
                if (!pos.is_array() || pos.size() != 3)
                    throw std::runtime_error("initial_player pos must contain exactly three coordinates");
                for (const auto& coordinate : pos) {
                    if (!coordinate.is_number() || !std::isfinite(coordinate.get<double>()) ||
                        std::abs(coordinate.get<double>()) > 32767.0)
                        throw std::runtime_error("initial_player coordinate is outside the finite scene range");
                }
            }
        }
        NativeSimTest_ValidateInput();
        onlineAssertions=std::make_unique<NativeValidation::Assertions>(fixture);
        if (!referenceCheckpoints.empty()) {
            std::ifstream reference(referenceCheckpoints);json document;reference>>document;
            if (document.at("format")!="semantic-sha256-v1" || document.at("fixture")!=fixture)
                throw std::runtime_error("incompatible reference checkpoints");
            expectedCheckpoints=document.at("snapshots");
            if (expectedCheckpoints.size()!=fixture.at("ticks").get<size_t>()+1)
                throw std::runtime_error("incomplete reference checkpoints");
            for (size_t i=0;i<expectedCheckpoints.size();++i)
                if (expectedCheckpoints[i].at("tick")!=i || expectedCheckpoints[i].at("time_q")!=i*6)
                    throw std::runtime_error("invalid reference checkpoint clock");
        }
    } catch (const std::exception& error) { Fail(error.what()); }
}
extern "C" void NativeSimTest_Configure() {
    if (!enabled) return;
    // Context::InitLogging has replaced the startup logger by this point.
    // Opening before that allowed stale console handles to corrupt JSON output.
    if (observeTemporal) detailedSnapshots=true; // explicit diagnostic/QA request
    if (detailedSnapshots) snapshots.open(output / "snapshots.jsonl");
    if (verbose) trace.open(output / "trace.jsonl");
    if (observeTemporal) temporalSnapshots.open(output / "temporal.jsonl");
    if (observeTemporal && !temporalSnapshots) Fail("cannot open temporal diagnostics");
    if ((detailedSnapshots && !snapshots) || (verbose && !trace)) Fail("cannot open output files");
    for (const auto& event : pendingTrace) trace << event << '\n';
    pendingTrace.clear();
    if (verbose && !trace) Fail("buffered trace write failed");
    CVarSetInteger(CVAR_SETTING("InterpolationFPS"), NativeSimTest_ConfigInt("presentation_fps", 20));
    CVarSetInteger(CVAR_SETTING("MatchRefreshRate"), 0);
    if (!performanceOnly) CVarSetInteger(CVAR_VSYNC_ENABLED, 0);
    CVarSetInteger(CVAR_GENERAL("LetItSnow"), 0);
    CVarSetInteger(CVAR_CHEAT("TimeSync"), 0);
    CVarSetInteger(CVAR_SETTING("EnableMouse"), 0);
    CVarSetInteger(CVAR_SETTING("Mods.AlternateAssetsHotkey"), 0);
    CVarSetInteger(CVAR_CHEAT("SaveStatesEnabled"), 0);
    CVarSetInteger(CVAR_CHEAT("EasyFrameAdvance"), 0);
    CVarSetInteger(CVAR_REMOTE_CROWD_CONTROL("Enabled"), 0);
    CVarSetInteger(CVAR_REMOTE_SAIL("Enabled"), 0);
    CVarSetInteger(CVAR_REMOTE_ANCHOR("Enabled"), 0);
}
extern "C" void NativeSimTest_PumpPausedWindow();
extern "C" void NativeSimTest_WaitPlayer(unsigned offset) {
    if (!enabled || !measuring || !singleStepControl || NativeSimTest_ConfigInt("player_hz",20) == 20) return;
    const auto heldState = State(gPlayState).dump();
    const auto heldTemporal = PlayerTemporal_Inspect().dump();
    bool reported = false;
    for (;;) {
        const auto path = output / "qa-command.json";
        if (std::filesystem::exists(path)) {
            json command;
            { std::ifstream file(path); command = json::parse(file,nullptr,false); }
            if (command.is_object() && command.contains("sequence") && command["sequence"].is_number_unsigned()) {
                const uint64_t seq = command["sequence"].get<uint64_t>();
                if (seq > qaSequence) {
                    if (seq != qaSequence+1 || command.value("tick",UINT64_MAX) != tick ||
                        command.value("player_offset_q",UINT_MAX) != offset)
                        Fail("QA command sequence or Player boundary mismatch");
                    const auto op = command.value("operation",std::string());
                    bool accepted = false;
                    if (op == "step_player") accepted = qaPlayerControl.Step();
                    else if (op == "next_world") accepted = qaPlayerControl.NextWorld(tick+1);
                    else if (op == "run") accepted = qaPlayerControl.Run();
                    else if (op == "pause") accepted = qaPlayerControl.Pause();
                    if (!accepted) Fail("invalid Player QA operation or grant state");
                    qaPlayerCommands.push_back(command);
                    qaSequence = seq; reported = false;
                }
            }
        }
        if (qaPlayerControl.Begin(tick+1)) break;
        if (!reported) {
            ++qaHolds;
            json state = {{"schema",1},{"status","paused"},{"tick",tick},{"player_offset_q",offset},
                {"sequence",qaSequence},{"player_hz",NativeSimTest_ConfigInt("player_hz",20)},
                {"world_gameplay_frames",gPlayState->gameplayFrames},{"temporal",PlayerTemporal_Inspect()},
                {"player",PlayerState(GET_PLAYER(gPlayState))},{"detail",PlayerDetail(gPlayState)},
                {"camera",CameraState(GET_ACTIVE_CAM(gPlayState))}};
            std::ofstream file(output / "qa-state.json"); file << state.dump(2) << '\n';
            if (!file) Fail("cannot write Player QA inspection");
            reported = true;
        }
        NativeSimTest_PumpPausedWindow();
        if (!WindowIsRunning()) Fail("QA window closed before fixture completion");
        std::this_thread::sleep_for(std::chrono::milliseconds(10));
    }
    if (State(gPlayState).dump() != heldState || PlayerTemporal_Inspect().dump() != heldTemporal)
        Fail("Player QA hold changed authoritative state or temporal metadata");
}
extern "C" void NativeSimTest_WaitFrame() {
    if (!enabled || !measuring) return;
    if (singleStepControl && NativeSimTest_ConfigInt("player_hz",20) != 20) {
        NativeSimTest_WaitPlayer(0);
        qaControl.Run();
        if (!qaControl.Begin()) Fail("duplicate world QA grant");
        return;
    }
    if (singleStepControl) {
        const auto heldState = State(gPlayState).dump();
        const auto heldTemporal = PlayerTemporal_Inspect().dump();
        bool reported = false;
        for (;;) {
            auto path = output / "qa-command.json";
            if (std::filesystem::exists(path)) {
                json command;
                { std::ifstream file(path); command = json::parse(file,nullptr,false); }
                if (command.is_object() && command.contains("sequence") && command["sequence"].is_number_unsigned()) {
                    const uint64_t seq = command["sequence"].get<uint64_t>();
                    if (seq > qaSequence) {
                        if (seq != qaSequence+1 || !command.contains("tick") || command["tick"] != tick)
                            Fail("QA command sequence or canonical boundary mismatch");
                        const auto op = command.value("operation",std::string());
                        if (op == "step") { if (!qaControl.Step()) Fail("QA step requires a paused boundary"); }
                        else if (op == "run") qaControl.Run();
                        else if (op == "pause") qaControl.Pause();
                        else Fail("unsupported QA operation");
                        qaSequence = seq; reported = false;
                    }
                }
            }
            if (qaControl.Begin()) break;
            if (!reported) {
                ++qaHolds;
                json state = {{"schema",1},{"status","paused"},{"tick",tick},
                    {"sequence",qaSequence},{"canonical_time_q",qaControl.time.quanta},
                    {"canonical_transaction_id",qaControl.transactionId},{"temporal",PlayerTemporal_Inspect()}};
                std::ofstream file(output / "qa-state.json"); file << state.dump(2) << '\n';
                if (!file) Fail("cannot write QA boundary inspection");
                reported = true;
            }
            NativeSimTest_PumpPausedWindow();
            if (!WindowIsRunning()) Fail("QA window closed before fixture completion");
            std::this_thread::sleep_for(std::chrono::milliseconds(10));
        }
        if (State(gPlayState).dump() != heldState || PlayerTemporal_Inspect().dump() != heldTemporal)
            Fail("QA hold changed authoritative state or temporal metadata");
    } else if (!qaControl.Begin()) Fail("duplicate canonical transaction grant");
}
extern "C" void NativeSimTest_BeginFrame() {
    const auto beforeStatus = PlayerTemporal_RateStatus();
    PlayerTemporal_BeginFrame();
    if (enabled && measuring && fixture.value("observe_live_indicators",false)) {
        const auto afterStatus = PlayerTemporal_RateStatus();
        if (beforeStatus.effective != afterStatus.effective || beforeStatus.admitted != afterStatus.admitted ||
            beforeStatus.fallbackLatched != afterStatus.fallbackLatched)
            Fail("host frame reset changed persistent Player admission status");
        ++liveStatusFrames;
    }
    worldOpportunities.clear();
    if (!enabled) return;
    if (measuring && gohmaContact.boss && fixture.value("gohma_bgs", false)) {
        gohmaContact.hitStop = gPlayState->actorCtx.freezeFlashTimer == 1;
        if (gohmaContact.hitStop) {
            // Original20 can touch the boss again during the same swing.
            if (!gohmaContact.firstDamageTick || tick > gohmaContact.lastDamageTick + 4)
                Fail("unexpected heavy sword hit stop");
            ++gohmaContact.frozenFrames;
            if (fixture.value("player_hz", 20) == 120) {
                const auto before = PlayerTemporal_Inspect();
                gohmaContact.heldEpoch = before.at("attack_epoch").get<uint64_t>();
                if (!before.at("attack_active").get<bool>() || !gohmaContact.heldEpoch)
                    Fail("heavy swing inactive before impact pause");
            }
            // The frozen world still draws, but commits no Player step.
            havePreviousStep = false;
        }
    }
    ++engineFrames;
    updateCalls = drawCalls = 0;
    NativeSimTest_Phase("input_poll", nullptr);
}
extern "C" void NativeSimTest_EndFrame() {
    PlayerTemporal_EndFrame();
    if (!enabled) return;
    NativeSimTest_Phase("transaction_end", gPlayState);
    if (!gPlayState || !GET_PLAYER(gPlayState)) Fail("fixture did not initialize Player");
    if (!measuring) {
        ++setupFrames;
        if (setupFrames == 20 && fixture.value("check_gohma_eye", false) && fixture.value("gohma_bgs", false)) {
            // Equip before the ordinary setup B press at frame 30.
            gSaveContext.inventory.equipment |= OWNED_EQUIP_FLAG(EQUIP_TYPE_SWORD, EQUIP_INV_SWORD_BIGGORON);
            gSaveContext.bgsFlag = true;
            gSaveContext.equips.buttonItems[0] = ITEM_SWORD_BGS;
            Inventory_ChangeEquipment(EQUIP_TYPE_SWORD, EQUIP_VALUE_SWORD_BIGGORON);
            Player_SetEquipmentData(gPlayState, GET_PLAYER(gPlayState));
        }
        // Frame zero requests the earliest boundary with a fully initialized Player.
        const auto placementFrame = std::max(1, NativeSimTest_ConfigInt("initial_player_setup_frame", 10));
        if (fixture.value("settle_initial_player",false) &&
            setupFrames == static_cast<uint64_t>(placementFrame)) ApplyInitialPlayer();
        const auto progression = fixture.value("test_dungeon_progression", std::string());
        if ((progression == "boss-shutter" || progression == "small-key-shutter" ||
             progression == "room-clear-shutter" || progression == "switch-barred-shutter") &&
            setupFrames == static_cast<uint64_t>(placementFrame + 8)) {
            PlaceAtProgressionShutter(gPlayState);
        }
        bool ready = setupFrames >= static_cast<uint64_t>(NativeSimTest_ConfigInt("setup_ticks", 60));
        if (NativeSimTest_ConfigInt("new_game_opening", 0)) {
            static unsigned idleFrames = 0;
            const bool idle = sceneEpoch == 4 && gPlayState->sceneNum == SCENE_LINKS_HOUSE &&
                gPlayState->csCtx.state == CS_STATE_IDLE && !Player_InCsMode(gPlayState) &&
                gPlayState->transitionTrigger == TRANS_TRIGGER_OFF && gPlayState->activeCamera == CAM_ID_MAIN &&
                Message_GetState(&gPlayState->msgCtx) == TEXT_STATE_NONE;
            idleFrames = idle ? idleFrames + 1 : 0;
            if (ready && idleFrames < 30) Fail("Opening did not return control in the house");
            if (ready) {
                openingEye = GET_ACTIVE_CAM(gPlayState)->eye;
                openingAt = GET_ACTIVE_CAM(gPlayState)->at;
            }
            if (ready && (!LINK_IS_CHILD || gSaveContext.healthCapacity != 0x30 ||
                          gSaveContext.inventory.questItems || gSaveContext.inventory.equipment &
                          OWNED_EQUIP_FLAG(EQUIP_TYPE_SWORD, EQUIP_INV_SWORD_KOKIRI)))
                Fail("Expected unequipped new-game child");
        }
        if (ready) {
            if (R_UPDATE_RATE != 3) Fail("setup did not reach canonical world cadence");
            ApplySetup();
            measuring = true;
            if (singleStepControl) { qaControl.Pause(); qaPlayerControl.Pause(); }
            previousPhase = nullptr;
            WriteSnapshot();
        }
        return;
    }
    const bool gameOverMenuClock = gameOverCheck.enabled && !gameOverCheck.arrival &&
        gPlayState->gameOverCtx.state >= GAMEOVER_DEATH_MENU && gPlayState->gameOverCtx.state < GAMEOVER_REVIVE_START &&
        gPlayState->pauseCtx.state >= 8 && gPlayState->pauseCtx.state <= 0x11 && R_UPDATE_RATE == 2;
    const bool pauseAim = fixture.value("pause_aim", false);
    const bool aimMenuClock = pauseAim && gPlayState->pauseCtx.state && R_UPDATE_RATE == 2;
    if ((!gameOverMenuClock && !aimMenuClock && R_UPDATE_RATE != 3) || updateCalls != 1 || drawCalls != 1)
        Fail("fixture left canonical cadence or did not execute exactly one update and CPU draw");
    ObserveDoorLockBoundary(gPlayState);
    if (NativeSimTest_ConfigInt("new_game_opening", 0)) {
        auto* cam = GET_ACTIVE_CAM(gPlayState);
        if (cam->setting != CAM_SET_PREREND_FIXED || !Equal(cam->eye, openingEye) || !Equal(cam->at, openingAt))
            Fail("Expected the fixed house view throughout the first walk");
    }
    ObserveGateLetter(gPlayState);
    ObserveAnjuBoundary(gPlayState);
    ObserveRutoCarry(gPlayState);
    CheckRutoSwitch(gPlayState, false);
    ObserveJabuEntry(gPlayState);
    CheckCourtyard(gPlayState, false);
    CheckPedestal(gPlayState, false);
    ObserveBottleFishBoundary(gPlayState);
    ObserveMilkBoundary();
    ObserveDungeonProgressionBoundary(gPlayState);
    ObservePickupSwitchBoundary(gPlayState);
    ObserveLedgeTraversal(gPlayState);
    if (warpPad) ObserveSongWarpBoundary(gPlayState);
    ObserveMinuetLesson(gPlayState);
    ObserveWaterPanel(gPlayState, false);
    ObserveTimeBlock(gPlayState, false);
    ObservePairedBlock(gPlayState, false);
    ObserveBossExit(gPlayState, false);
    ObserveCastleApproach(gPlayState, false);
    ObserveForestGreeting(gPlayState, false);
    ObserveFairyRevival(gPlayState);
    ObserveGameOver(gPlayState);
    ObserveFlower(gPlayState);
    CheckStairRoute(gPlayState, false);
    CheckPuzzleRoute(gPlayState, false);
    ObserveBombRelease(gPlayState);
    ObserveBombchu(gPlayState);
    ObserveRedeadGrab(gPlayState);
    ObserveLikeLikeGrab(gPlayState);
    ObserveFaroreReturnBoundary(gPlayState);
    ObserveLiveIndicators(GET_PLAYER(gPlayState));
    if (fixture.contains("mechanic_case")) {
        const auto* p = GET_PLAYER(gPlayState);
        if (NativeSimTest_ConfigInt("player_hz",20) == 20) ObserveSpin(GET_PLAYER(gPlayState), tick * 6);
        if (p->heldActor && p->heldActor->id == ACTOR_EN_BOM) {
            ++mechanicHeldBombSteps;
            mechanicHeldExplosionSteps += p->heldActor->params == BOMB_EXPLOSION;
        }
        mechanicDamageSteps += (p->stateFlags1 & PLAYER_STATE1_DAMAGED) != 0;
        mechanicWaterTicks += (p->stateFlags1 & PLAYER_STATE1_IN_WATER) != 0;
        mechanicCurrentTicks += (p->stateFlags1 & PLAYER_STATE1_IN_WATER) && p->pushedSpeed != 0;
        mechanicCrawlSteps += (p->stateFlags2 & PLAYER_STATE2_CRAWLING) != 0;
        if (p->stateFlags2 & PLAYER_STATE2_CRAWLING)
            mechanicCrawlFarthestZ = std::max(mechanicCrawlFarthestZ, p->actor.world.pos.z);
        mechanicCrawlCameraSteps += GET_ACTIVE_CAM(gPlayState)->setting == CAM_SET_CRAWLSPACE;
        if ((p->stateFlags1 & PLAYER_STATE1_ON_HORSE) && p->rideActor && p->rideActor->id == ACTOR_EN_HORSE) {
            const auto* horse = reinterpret_cast<const EnHorse*>(p->rideActor);
            ++mechanicMountedTicks;
            mechanicHorseAEdges += (gPlayState->state.input[0].press.button & BTN_A) != 0;
            if (mechanicLastCarrots >= 0 && horse->numBoosts < mechanicLastCarrots)
                mechanicCarrotsUsed += mechanicLastCarrots - horse->numBoosts;
            mechanicLastCarrots = horse->numBoosts;
        }
    }
    if (fixture.contains("mechanic_case") && tick % 5 == 0) {
        auto* p = GET_PLAYER(gPlayState);
        const auto* cam = GET_ACTIVE_CAM(gPlayState);
        mechanicSamples.push_back({{"tick",tick},{"position",Vec(p->actor.world.pos)},
            {"aim_pitch",p->actor.focus.rot.x},{"aim_yaw",p->actor.focus.rot.y},
            {"push_speed",p->pushedSpeed},{"push_yaw",p->pushedYaw},
            {"action",NativeSimTest_PlayerActionName(const_cast<Player*>(p))},{"frame",p->skelAnime.curFrame},
            {"animation",Animation(p->skelAnime)},{"movement_flags",p->skelAnime.movementFlags},
            {"state1",p->stateFlags1},{"state2",p->stateFlags2},{"speed",p->linearVelocity},
            {"camera_setting",cam->setting},{"camera_mode",cam->mode},{"health",gSaveContext.health},
            {"invincibility",p->invincibilityTimer}});
    }
    firstPersonFrames += GET_ACTIVE_CAM(gPlayState)->mode == CAM_MODE_FIRST_PERSON;
    worldCUpEdges += (gPlayState->state.input[0].press.button & BTN_CUP) != 0;
    if (interactionKind == "npc" && interactionTalkQ != UINT64_MAX)
        interactionWorldEdges += (gPlayState->state.input[0].press.button & (BTN_A | BTN_B)) != 0;
    if (gohmaContact.hitStop && (highSteps != previousWorldHighSteps || gPlayState->actorCtx.freezeFlashTimer ||
                                worldOpportunities.count("actors")))
        Fail("heavy sword hit stop advanced gameplay or failed to expire");
    if (gohmaContact.heldEpoch) {
        const auto after = PlayerTemporal_Inspect();
        if (!after.at("attack_active").get<bool>() || after.at("attack_epoch") != gohmaContact.heldEpoch)
            Fail("heavy swing identity lost during impact pause or first resumed tick");
        if (!gohmaContact.hitStop) gohmaContact.heldEpoch = 0;
    }
    if (pauseAim) {
        auto& check = arrowSwitch;
        const bool paused = check.worldUpdates == tick - check.pausedTicks;
        if (paused) {
            if ((!gPlayState->pauseCtx.state && !check.pausedTicks) || check.resumedTick ||
                highSteps != previousWorldHighSteps || check.detachedTick || AMMO(ITEM_BOW) != check.initialAmmo)
                Fail("unexpected interruption or shot while aiming in menu");
            ++check.pausedTicks;
            if (gPlayState->pauseCtx.state == 6) ++check.menuTicks;
            havePreviousStep = false;
        } else if (check.pausedTicks && !check.resumedTick) {
            check.resumedTick = static_cast<unsigned>(tick + 1);
        }
        if (paused || check.resumedTick == tick + 1) {
            const auto* held = GET_PLAYER(gPlayState)->heldActor;
            if (!held || held->id != ACTOR_EN_ARROW || held->parent != &GET_PLAYER(gPlayState)->actor)
                Fail("drawn arrow missing across pause");
        }
        if (!paused && fixture.value("player_hz", 20) == 120 && highSteps != previousWorldHighSteps + 6)
            Fail("aim did not run six Player steps on active world tick");
    }
    if (highSteps != previousWorldHighSteps) ++highWorldTransactions;
    previousWorldHighSteps = highSteps;
    if (fixture.value("require_player_hz",false) ||
        (fixture.value("check_slope_void",false) && motionEffectChecks.voidSurfaces==0)) {
        const auto state = PlayerTemporal_Observe();
        const auto rate = PlayerTemporal_RateStatus();
        const unsigned requested = fixture.at("player_hz").get<unsigned>();
        if (!state.okay || (!gohmaContact.hitStop && (state.high ? rate.requested : 20) != requested))
            Fail(std::string("requested Player cadence was not admitted: ") + rate.rejection);
    }
    if(fixture.value("stalfos_loop_control",false) && tick==20 && stalfosTestActor) {
        // Exercise the real death/breakup/destruction path, not a native fault.
        stalfosTestActor->actor.colChkInfo.health=0;
        func_80862FA8(stalfosTestActor,gPlayState);
    }
    if(fixture.value("stalfos_strafe_control",false) && tick==20 && stalfosTestActor)
        func_80864158(stalfosTestActor,4.0f);
    if(fixture.value("stalfos_arena",0) && stalfosTestActor && stalfosFirstExit==UINT64_MAX) {
        if(stalfosTestActor->actionFunc==EnTest_SlashDown)
            stalfosFrames.push_back(stalfosTestActor->skelAnime.curFrame);
        else stalfosFirstExit=tick;
    }
    if (fixture.value("check_block_release",false)) {
        auto* p=GET_PLAYER(gPlayState);
        if (!std::strcmp(NativeSimTest_PlayerActionName(p),"Player_Action_808435C4")) {
            ++blockReleaseRecoilTicks;
        } else if (blockReleaseRecoilTicks) {
            blockReleaseExited=true;
            if (tick>=15 && p->linearVelocity>0.1f) ++blockReleaseMovingTicks;
        }
    }
    if (fixture.value("observe_roll",false) && rollFrames.size()<40) {
        auto* p=GET_PLAYER(gPlayState);
        rollFrames.push_back({{"tick",tick},{"action",NativeSimTest_PlayerActionName(p)},
            {"frame",p->skelAnime.curFrame},{"end",p->skelAnime.endFrame},
            {"blend",p->unk_864},{"morph",p->skelAnime.morphWeight},
            {"recovery_pose_weight",PlayerTemporal_RollRecoveryWeight()},
            {"speed",p->linearVelocity},{"position",Vec(p->actor.world.pos)}});
    }
    ++tick;
    if (!qaControl.Commit() || qaControl.time.quanta != tick * PlayerTemporal::WorldStepQuanta)
        Fail("canonical QA commit does not match the completed transaction");
    WriteSnapshot();
    if (tick == fixture.at("ticks").get<uint64_t>()) {
        if (fixture.value("check_targeted_strafe", false)) {
            const float duration = 20.0f / fixture.value("player_hz", 20);
            const bool passed = strafe.samples >= 4 && strafe.maxAcceleration >= 1.9f * duration &&
                strafe.maxAcceleration <= 2.0f * duration + 0.001f && strafe.maxBrake >= 2.9f * duration &&
                strafe.maxBrake <= 3.0f * duration + 0.001f && strafe.maxBlendStep >= 0.29f * duration &&
                strafe.maxBlendStep <= 0.3f * duration + 0.001f;
            std::ofstream file(output / "targeted-strafe.json");
            file << json{{"passed", passed}, {"samples", strafe.samples}, {"max_acceleration", strafe.maxAcceleration},
                {"max_brake", strafe.maxBrake}, {"max_blend_step", strafe.maxBlendStep}}.dump() << '\n';
            if (!passed) Fail("targeted strafe acceleration, braking or blend did not match its elapsed duration");
        }
        if (fixture.value("check_block_release",false)) {
            const bool passed=blockReleaseRecoilTicks>0 && blockReleaseRecoilTicks<10 &&
                blockReleaseExited && blockReleaseMovingTicks>=10 && gSaveContext.health==stalfosPlayerHealth;
            std::ofstream f(output/"block-release.json");
            f<<json({{"passed",passed},{"recoil_world_ticks",blockReleaseRecoilTicks},
                {"exited_recoil",blockReleaseExited},{"moving_world_ticks",blockReleaseMovingTicks},
                {"health_start",stalfosPlayerHealth},{"health_end",gSaveContext.health}}).dump()<<'\n';
            if (!passed) Fail("targeted block release did not recover movement without damage");
        }
        if (fixture.value("shield_transition_check",false)) {
            const auto samples=PlayerTemporal_ShieldPresentationSamples();
            std::ofstream f(output/"shield-presentation.json");
            f<<json({{"blended_pose_samples",samples}}).dump()<<'\n';
            if (fixture.value("player_hz",20)!=20 && samples<5)
                Fail("shield transition produced no intermediate presentation poses");
            if (fixture.value("player_hz",20)==20 && samples!=0)
                Fail("shield presentation changed canonical20 path");
        }
        if (fixture.value("observe_roll",false)) {
            std::ofstream f(output/"roll.json"); f<<rollFrames.dump(2)<<'\n';
            if (fixture.value("player_hz",20)!=20 &&
                (rollFrames.size()<14 || rollFrames[11]["recovery_pose_weight"].get<float>()<=0 ||
                 rollFrames[13]["recovery_pose_weight"].get<float>()!=0))
                Fail("roll recovery pose did not retain and finish its legacy handoff interval");
        }
        if (fixture.value("stalfos_restart_control",false)) {
            gSaveContext.health=0;
            if (!StalfosTemporal_ArenaRestart(gPlayState) || gPlayState->state.running ||
                gSaveContext.entranceIndex!=505 || gSaveContext.health!=gSaveContext.healthCapacity ||
                gSaveContext.respawnFlag!=0) Fail("arena death restart handoff failed");
            const auto scene=gPlayState->sceneNum;
            gPlayState->sceneNum=SCENE_LON_LON_RANCH;
            if (!StalfosTemporal_ArenaRestart(gPlayState)) Fail("arena scene escape did not restart");
            gPlayState->sceneNum=scene;
            std::ofstream f(output/"arena-restart.json");
            f<<"{\"death_restart_handoff\":true,\"scene_escape_restart_handoff\":true}\n";
        }
        if (fixture.value("verify_next_frame_response", false)) {
            size_t expected = 0;
            for (const auto& event : fixture.at("input")) expected += event.value("check_response", false);
            if (!expected || expected != nextFrameResponses.size())
                Fail("missing first-due Player render for a marked input");
        }
        FinishPlayerStatusChecks();
        FinishActionWait();
        FinishActionRate();
        FinishSpellWait();
        FinishDynaChecks();
        FinishActionClocks();
        FinishMotionEffects();
        if (fixture.value("stalfos_arena",0)) {
            const auto c=StalfosTemporal_Stats();
            json report={{"worlds",c.worlds},{"steps",c.steps},{"poses",c.poses},{"animations",c.animations},
                {"moving_steps",c.movingSteps},{"horizontal_steps",c.horizontalSteps},{"attack_samples",c.attackSamples},{"contacts",c.contacts},
                {"blocks",c.blocks},{"player_contacts",c.playerContacts},{"decisions",c.decisions},
                {"invalid",c.invalid},{"max_step",c.maxStep},{"render_commands",c.renderCommands},
                {"world_updates",stalfosWorldUpdates},{"first_slash_frames",stalfosFrames},{"first_slash_exit",stalfosFirstExit},
                {"enemy_health_start",stalfosInitialHealth},{"enemy_health_end",stalfosTestActor?stalfosTestActor->actor.colChkInfo.health:-1},
                {"player_health_start",stalfosPlayerHealth},{"player_health_end",gSaveContext.health}};
            report["culled_poses"]=c.culledPoses;
            report["arena_rounds"]=c.arenaRounds;
            report["break_pose_refreshes"]=c.breakPoseRefreshes;
            report["euler_corrections"]=c.eulerCorrections;
            report["death_euler_corrections"]=c.deathEulerCorrections;
            report["arena_destroyed"]=c.arenaDestroyed;
            report["arena_attempts"]=c.arenaAttempts;
            report["arena_no_ground"]=c.arenaNoGround;
            report["arena_spawn_failed"]=c.arenaSpawnFailed;
            report["arena_blocked"]=c.arenaBlocked;
            report["arena_floor"]=c.arenaFloor;
            report["arena_floor_delta"]=c.arenaFloorDelta;
            report["arena_normal"]=c.arenaNormal;
            report["arena_floor_type"]=c.arenaFloorType;
            report["arena_floor_property"]=c.arenaFloorProperty;
            {std::ofstream f(output/"stalfos.json");f<<report.dump(2)<<'\n';}
            if (fixture.value("stalfos_force_culled",false) && c.culledPoses<c.worlds*5)
                Fail("culled Stalfos lost high-rate pose opportunities");
            const auto mode=fixture.value("stalfos_contact_mode",std::string());
            if(fixture.value("stalfos_loop_control",false) && c.arenaRounds<2)
                Fail("outdoor Stalfos did not restart after death");
            if(stalfosFirstExit==UINT64_MAX || stalfosFrames.empty() ||
                stalfosWorldUpdates<(fixture.value("stalfos_loop_control",false) ? 20 :
                    std::min<uint64_t>(100,fixture.at("ticks").get<uint64_t>())))
                Fail("Stalfos scene coverage incomplete");
            if(mode=="block" && (c.blocks==0 || gSaveContext.health!=stalfosPlayerHealth))
                Fail("Stalfos shield block failed");
            if(mode=="counter" && (c.playerContacts==0 || !stalfosTestActor ||
                stalfosTestActor->actor.colChkInfo.health>=stalfosInitialHealth))
                Fail("Stalfos did not consume Player sword damage");
            if(fixture.value("stalfos_hz",0) && (c.invalid || c.steps<c.worlds*5 || c.poses<c.worlds*5 ||
                c.movingSteps<20 || (mode!="counter" && c.attackSamples==0))) Fail("Stalfos high-rate coverage incomplete: "+report.dump());
        }
        FinishPlayerItemTimerChecks();
        FinishDoorLockChecks();
        FinishDungeonProgression(gPlayState);
        FinishPickupSwitch();
        FinishArrowSwitch(gPlayState);
        FinishCombatItem(gPlayState);
        FinishGohmaContact();
        if (fixture.value("check_wall_slash", false)) {
            const auto& w = wallSlash;
            json result = {{"dynamic_world_camera_changes",w.worldCameraChanges},
                           {"starts", w.starts}, {"minimum_speed", w.minimumSpeed},
                           {"retreat", w.retreat}, {"rest_x", w.restX}, {"recovered", w.recovered}, {"moved", w.moved}};
            { std::ofstream file(output / "wall-slash.json"); file << result.dump(); }
            // Compare the settled position before the stick input, independent
            // of which substep sampled the first negative speed.
            if (w.starts != 1 || w.minimumSpeed > -8 || w.retreat < 10 || !w.moved ||
                !std::isfinite(w.restX) || std::abs(w.restX - 145.18f) > 2.0f)
                Fail("wall slash did not recoil once and recover: " + result.dump());
        }
        FinishRangedContact();
        FinishGalleryProgress();
        FinishFishingSession();
        FinishBoomerang(gPlayState);
        FinishFaroreReturn();
        FinishGateLetter(gPlayState);
        FinishAnjuTrade(gPlayState);
        FinishRutoCarry(gPlayState);
        CheckRutoSwitch(gPlayState, true);
        FinishJabuEntry(gPlayState);
        CheckCourtyard(gPlayState, true);
        CheckPedestal(gPlayState, true);
        FinishLens(gPlayState);
        FinishBottleFish(gPlayState);
        FinishMilk(gPlayState);
        FinishShopPurchase(gPlayState);
        FinishLedgeTraversal(gPlayState);
        FinishHardLanding();
        FinishFairyRevival();
        FinishGameOver();
        FinishFlower();
        CheckStairRoute(gPlayState, true);
        CheckPuzzleRoute(gPlayState, true);
        FinishBombRelease();
        FinishBombchu();
        FinishRedeadGrab();
        FinishLikeLikeGrab();
        if (warpPad) FinishSongWarpCheck();
        FinishMinuetLesson(gPlayState);
        ObserveWaterPanel(gPlayState, true);
        ObserveTimeBlock(gPlayState, true);
        ObservePairedBlock(gPlayState, true);
        ObserveBossExit(gPlayState, true);
        ObserveCastleApproach(gPlayState, true);
        ObserveForestGreeting(gPlayState, true);
        if (performanceOnly) {
            const double fps = frameTiming.intervals * 1000.0 / frameTiming.totalMs;
            const double steadyFps = steadyFrameTiming.intervals * 1000.0 / steadyFrameTiming.totalMs;
            const bool requiresCurrentPlayerPose = fixture.value("player_hz", 20) != 20;
            const bool passed = steadyFrameTiming.intervals >= 6000 && steadyFps >= 119.5 &&
                steadyFrameTiming.Percentile(0.99) <= 9.5 &&
                steadyFrameTiming.worstWindowMs <= 1010.0 && steadyFrameTiming.slowFrames == 0 &&
                renderedFrames == renderAttempts &&
                (!requiresCurrentPlayerPose || currentPlayerPoseSubmissions == renderAttempts);
            json report = {{"status",passed ? "pass" : "fail"},{"mode","performance-only"},
                {"semantic_qualification",false},{"audio","ordinary-device-worker"},
                {"fixture",fixture},{"fps",fps},{"intervals",frameTiming.intervals},
                {"steady_state",{{"fps",steadyFps},{"intervals",steadyFrameTiming.intervals},
                    {"p99_ms",steadyFrameTiming.Percentile(.99)},{"max_ms",steadyFrameTiming.maximumMs},
                    {"over_12_5_ms",steadyFrameTiming.slowFrames},
                    {"worst_120_frame_ms",steadyFrameTiming.worstWindowMs},
                    {"excluded_compile_and_recovery_intervals",steadyFrameTiming.excluded}}},
                {"shader_compilation",{{"count",measuredShaderCompilations},{"milliseconds",measuredShaderCompileMs},
                    {"cache_hits",measuredShaderCacheHits},{"excluded_from_steady_state",true}}},
                {"timing_point","present-return-before-queue-wait"},
                {"over_12_5_ms_by_player_offset",frameTiming.slowByOffset},
                {"completion_fps",completionTiming.intervals*1000.0/completionTiming.totalMs},
                {"completion_p99_ms",completionTiming.Percentile(.99)},
                {"input_to_present_ms",{{"average",totalInputToPresentMs/std::max(uint64_t(1),inputToPresentSamples)},
                    {"maximum",maxInputToPresentMs},{"over_8_333_ms",inputToPresentOverBudget},
                    {"samples",inputToPresentSamples},{"physical_scanout_measured",false}}},
                {"elapsed_seconds",frameTiming.totalMs/1000},{"p50_ms",frameTiming.Percentile(.5)},
                {"p95_ms",frameTiming.Percentile(.95)},{"p99_ms",frameTiming.Percentile(.99)},
                {"max_ms",frameTiming.maximumMs},{"over_12_5_ms",frameTiming.slowFrames},
                {"maximum_frame_index",frameTiming.maximumFrame},
                {"worst_120_frame_ms",frameTiming.worstWindowMs},{"windows",frameTiming.windows},
                {"rendered",renderedFrames},{"dropped",renderAttempts-renderedFrames},
                {"current_player_pose_submissions",currentPlayerPoseSubmissions},
                {"requires_current_player_pose",requiresCurrentPlayerPose},
                {"player_steps",highSteps},{"world_ticks",tick},
                {"vsync",CVarGetInteger(CVAR_VSYNC_ENABLED,1)},
                {"thresholds",{{"apply_to","steady_state"},{"min_intervals",6000},{"min_fps",119.5},{"max_p99_ms",9.5},{"max_120_frame_ms",1010},
                    {"max_frames_over_12_5_ms",0},{"max_drops",0}}}};
            if (!passed) { json tail=json::array();frameTiming.tail.Visit([&](double ms){tail.push_back(ms);});
                report["last_64_intervals_ms"] = tail; }
            { std::ofstream file(output/"performance.json");file << report.dump(2) << '\n'; }
            OTRAudio_Exit();
            std::exit(passed ? 0 : 2);
        }
        const double seconds = std::chrono::duration<double>(std::chrono::steady_clock::now() - renderStart).count();
        { std::ofstream file(output / "presentation-receipt.json");
          file << json{{"attempts",renderAttempts},{"rendered",renderedFrames},
              {"dropped",renderAttempts-renderedFrames},{"elapsed_seconds",seconds},
              {"current_player_pose_submissions",currentPlayerPoseSubmissions},
              {"first_person_world_frames",firstPersonFrames},{"world_c_up_edges",worldCUpEdges}}.dump(2) << '\n'; }
        if (fixture.value("require_first_person",false) && (!firstPersonFrames || worldCUpEdges != 1))
            Fail("C-Up edge did not reach exactly one world opportunity and enter first person");
        if (detailedSnapshots) snapshots.flush();
        if (verbose) trace.flush();
        if (observeTemporal) {
            temporalSnapshots.flush();
            std::ofstream diagnostics(output / "temporal-result.json");
            diagnostics << json{{"schema",1},{"status","pass"},{"ticks",tick},
                {"single_step",singleStepControl},{"qa_holds",qaHolds},{"qa_commands",qaSequence},
                {"player_commands",qaPlayerCommands},
                {"canonical_time_q",qaControl.time.quanta},{"canonical_transaction_id",qaControl.transactionId},
                {"final",PlayerTemporal_Inspect()}}.dump(2) << '\n';
            if (!diagnostics) Fail("cannot write temporal completion receipt");
        }
        if (fixture.value("observe_live_indicators",false)) {
            const uint32_t newBits = PLAYER_STATE2_NAVI_ALERT | PLAYER_STATE2_IDLE_FIDGET;
            if (fixture.value("require_live_indicators",false) &&
                ((liveState2Seen & newBits) != newBits || !liveHintSamples || !liveStatusFrames))
                Fail("ordinary hint/fidget coverage absent: " + std::to_string(liveState2Seen));
            // Pure bit-policy checks: no mutation of live Player or gameplay.
            Player probe = *GET_PLAYER(gPlayState);
            const uint32_t allowed = PLAYER_STATE2_CAN_ACCEPT_TALK_OFFER | PLAYER_STATE2_FOOTSTEP |
                PLAYER_STATE2_DISABLE_ROTATION_Z_TARGET | PLAYER_STATE2_LOCK_ON_WITH_SWITCH |
                PLAYER_STATE2_NAVI_ACTIVE | PLAYER_STATE2_SWORD_LUNGE | newBits;
            for (unsigned bit=0;bit<32;++bit) {
                probe.stateFlags2 = 1u << bit;
                if (Player_PoseUnexpectedState2(&probe) != ((1u << bit) & ~allowed))
                    Fail("stateFlags2 blocker mask was broadened");
            }
            char observed[2048], rejected[2048];
            Player_FormatState2(liveState2Seen, liveState2Seen & newBits, observed, sizeof(observed));
            Player_FormatState2(PLAYER_STATE2_CRAWLING, PLAYER_STATE2_CRAWLING, rejected, sizeof(rejected));
            if (!strstr(rejected,"stateFlags2=0x00040000 unexpected=0x00040000 [PLAYER_STATE2_CRAWLING]"))
                Fail("symbolic stateFlags2 diagnostic mismatch");
            json samples=json::array();
            for (const auto& pair:liveState2Samples) samples.push_back({{"stateFlags2",pair.first},{"samples",pair.second}});
            const auto status=PlayerTemporal_RateStatus();
            std::ofstream file(output/"live-indicators.json");
            file << json{{"status","pass"},{"observed_masks",samples},{"formerly_rejected",observed},
                {"hint_samples",liveHintSamples},{"host_frame_status_checks",liveStatusFrames},
                {"bit_policy_checks",32},{"requested",status.requested},{"effective",status.effective},
                {"fallback_latched",status.fallbackLatched},{"rejection",status.rejection},
                {"diagnostic_control",rejected}}.dump(2) << '\n';
        }
        if (verifyPresentationPurity) WritePurity("pass");
        if (AuditCanonicalContacts()) {
            std::ofstream file(output/"player-phase-contact.json");
            file << json{{"format","player-phase-contact-v1"},{"fixture",fixture},
                {"boundaries",phaseContactBoundaries}}.dump() << '\n';
            if (!file) Fail("phase/contact receipt write failed");
        }
        if (fixture.value("validate_contact_bridge",false)) {
            auto bridge = PlayerContact::Inspect();
            const bool invalidation = fixture.value("bridge_invalidate_target",false);
            if (bridge.at("pending") != 0 || bridge.at("reserved") != 1 ||
                bridge.at("committed") != (invalidation ? 0 : 1) ||
                bridge.at("rejected") != (invalidation ? 1 : 0) || bridgeCuts != (invalidation ? 0 : 1))
                Fail("bridge reservation/response lifecycle mismatch: " + bridge.dump());
            if (!invalidation && bridgeTargetUpdates != tick) Fail("sign update cadence differs from world20");
            if (invalidation && (!bridgeInvalidated || PlayerTemporal_Inspect().at("effective_player_hz") != 20))
                Fail("target invalidation did not fail closed to canonical Player");
            if (!invalidation && reinterpret_cast<EnKanban*>(bridgeTarget)->cutType !=
                fixture.at("expected_sign_cut_type").get<int>()) Fail("unexpected producing-animation sign cut");
            if (fixture.value("bridge_z_target",false) && !targetChecks) Fail("bridged target hold coverage missing");
            if (fixture.value("bridge_require_duplicates",false) && bridge.at("duplicates") == 0)
                Fail("sustained contact did not exercise deduplication");
            bridge["target_updates"] = bridgeTargetUpdates; bridge["cuts"] = bridgeCuts;
            if (fixture.value("measure_sign_latency", false)) {
                const auto contactEnd = bridge.at("events").at(0).at("time_q").get<uint64_t>();
                if (bridgeCutWorldQ < contactEnd || bridgeCutWorldQ - contactEnd >= 6)
                    Fail("sign did not respond at the first world boundary following overlap");
                const auto wait = bridgeCutWorldQ - contactEnd;
                bridge["contact_end_q"] = bridgeCutReplayQ - wait;
                bridge["cut_q"] = bridgeCutReplayQ;
                bridge["wait_q"] = wait;
            }
            bridge["cut_type"] = bridgeTarget ? reinterpret_cast<EnKanban*>(bridgeTarget)->cutType : -1;
            bridge["status"] = "pass";
            std::ofstream file(output/"contact-bridge.json"); file << bridge.dump(2) << '\n';
        }
        if (highSteps) {
            if (posePending || poseChecks != highSteps - hiddenWorldSteps) Fail("incomplete high-rate pose coverage");
            if (fixture.contains("expected_attack_edge_q") && (warmChecks<2 || sweepChecks<2)) Fail("sword history coverage missing");
            if (fixture.value("spawn_distant_target",false) && (!targetChecks || !targetWorldUpdates)) Fail("held target coverage missing");
            size_t expectedControls=0;
            const unsigned q=120/NativeSimTest_ConfigInt("player_hz",20);
            for (const auto& event:fixture.at("input")) {
                const uint64_t n=event.at("time_num").get<uint64_t>()*120,d=event.at("time_den").get<uint64_t>();
                if (n%d || event.at("buttons")!=0 || (event.value("stick_x",0)==0 && event.value("stick_y",0)==0)) continue;
                if ((n/d)%6 && (((n/d+q-1)/q)*q)%6) ++expectedControls;
            }
            if (!fixture.contains("expected_fallback_edge_q") && controlChecks.size()!=expectedControls) Fail("missing intermediate control coverage");
            const bool expectsMovement = std::any_of(controlChecks.begin(), controlChecks.end(),
                [](const json& check) { return check.at("movement_expected").get<bool>(); });
            const bool marketWorldCamera = redeadGrab.enemy && gPlayState->sceneNum == SCENE_MARKET_RUINS &&
                GET_ACTIVE_CAM(gPlayState)->setting == CAM_SET_PREREND_PIVOT && PlayerCamera_ProfileRejection(gPlayState);
            if (expectsMovement && (!motionChecks || !movingChecks || !animationChecks ||
                                    (!marketWorldCamera && !fixture.value("new_game_opening", 0) &&
                                     !cameraChanges && !wallSlash.worldCameraChanges &&
                                     dungeonProgression.exitCameraTravel <= 1 && waterPanel.worldCameraTravel <= 1 &&
                                     timeBlock.cameraTravel <= 1 && pairedBlock.cameraTravel <= 1 &&
                                     bossExit.cameraTravel <= 1 && castle.travel <= 1 && courtyard.travel <= 1 &&
                                     rutoSwitch.travel <= 1 && pedestal.travel <= 1 && puzzleRoute.travel <= 1 &&
                                     lensCheck.travel <= 1)))
                Fail("movement/control coverage missing: motion=" + std::to_string(motionChecks) +
                     " moving=" + std::to_string(movingChecks) + " animation=" + std::to_string(animationChecks) +
                     " camera=" + std::to_string(cameraChanges));
        }
        { std::ofstream file(output/"player-validation.json");
          file<<json{{"status","pass"},{"steps",highSteps},{"poses",poseChecks},{"hidden_world_steps",hiddenWorldSteps},
              {"high_observation_gaps",highObservationGaps},
              {"horizontal_map_checks",motionChecks},
              {"moving_intervals",movingChecks},{"animation_phase_checks",animationChecks},
              {"intermediate_camera_changes",cameraChanges},{"controls",controlChecks},{"held_target_checks",targetChecks},
              {"warm_samples",warmChecks},{"valid_sweeps",sweepChecks},{"no_motion_samples",noMotionChecks},
              {"high_world_transactions",highWorldTransactions},
              {"held_target_world_updates",targetWorldUpdates},{"ring_bytes",sizeof(stepRing)}}.dump(2)<<'\n';
          if (!file) Fail("Player validation receipt write failed"); }
        if (!interactionKind.empty()) {
            const auto contacts = PlayerContact::Inspect().at("world_contacts").get<uint64_t>() - interactionContacts;
            const auto cuts = gSaveContext.ship.stats.count[COUNT_BUSHES_CUT] - interactionBushes;
            const bool passed = interactionKind == "npc" ?
                interactionTalkQ == fixture.at("expected_talk_q").get<uint64_t>() &&
                interactionTextboxQ != UINT64_MAX && interactionWorldEdges == fixture.value("expected_message_edges", 3u) && interactionUpdates == tick :
                interactionKind == "body" ? mechanicBodySteps > 0 && mechanicBodyMaxStep < 1.5f &&
                    PlayerContact::Inspect().at("body_constraints").get<uint64_t>() > 0 :
                    contacts > 0 && cuts == 1 && interactionDestroyed;
            const json report = {{"kind",interactionKind},{"passed",passed},{"target_updates",interactionUpdates},
                {"world_ticks",tick},{"talk_response_q",interactionTalkQ},{"textbox_open_q",interactionTextboxQ},
                {"message_world_edges",interactionWorldEdges},{"closing_substep_checks",dialogueClosingChecks},
                {"body_contacts",interactionOverlaps},{"sword_contacts",contacts},{"grass_cuts",cuts},
                {"constrained_body_steps",mechanicBodySteps},{"max_blocked_step",mechanicBodyMaxStep},
                {"max_step_observation",mechanicBodyPeak},
                {"target_destroyed",interactionDestroyed}};
            { std::ofstream file(output / "world-interaction.json"); file << report.dump(2) << '\n'; }
            if (!passed) Fail("world interaction coverage failed: " + report.dump());
        }
        if (fixture.value("test_talk_closing", false) &&
            (!dialogueCloseInjected || !dialogueClosingChecks ||
             gPlayState->msgCtx.msgMode != MSGMODE_NONE || (GET_PLAYER(gPlayState)->actor.flags & ACTOR_FLAG_TALK)))
            Fail("closing fixture did not finish without reopening dialogue");
        if (fixture.value("observe_aim_presentation", false)) {
            const auto stats = FrameInterpolation_GetFirstPersonStats();
            std::ofstream file(output / "aim-presentation.json");
            file << json{{"frames",stats.frames},{"blended_frames",stats.blendedFrames},
                {"matrix_checks",stats.matrices},{"attachment_matrix_checks",stats.attachmentMatrices},
                {"last_attachment_matrices",stats.lastAttachmentMatrices},{"max_view_space_error",stats.maxViewError}}.dump(2) << '\n';
            if (stats.blendedFrames < 60 || stats.matrices < 100 || stats.maxViewError > 0.01f)
                Fail("first-person presentation did not preserve its camera-space pose");
            if (fixture.value("aim_release", false) && (!stats.attachmentMatrices || stats.lastAttachmentMatrices))
                Fail("held arrow presentation was not captured then released");
        }
        const auto assertionResult=onlineAssertions->Result();
        if (fixture.contains("mechanic_case")) {
            std::ofstream file(output / "mechanic-check.json");
            const auto skinStats = FrameInterpolation_GetSkinStats();
            file << json{{"case",fixture.at("mechanic_case")},{"initial_health",mechanicHealth},
                {"skin_recorded_limbs",skinStats.recordedLimbs},
                {"skin_intermediate_limbs",skinStats.intermediateLimbs},
                {"skin_intermediate_vertices",skinStats.changedVertices},
                {"mounted_ticks",mechanicMountedTicks},{"horse_a_edges",mechanicHorseAEdges},
                {"carrots_used",mechanicCarrotsUsed},
                {"water_ticks",mechanicWaterTicks},{"current_ticks",mechanicCurrentTicks},
                {"aim_response_checks",aimResponseChecks},
                {"held_bomb_ticks",mechanicHeldBombSteps},{"held_explosion_ticks",mechanicHeldExplosionSteps},
                {"damage_ticks",mechanicDamageSteps},{"crawl_ticks",mechanicCrawlSteps},
                {"crawl_camera_ticks",mechanicCrawlCameraSteps},{"crawl_farthest_z",mechanicCrawlFarthestZ},
                {"final_health",gSaveContext.health},{"samples",mechanicSamples},{"spin_events",spinEvents}}.dump(2) << '\n';
            file.close();
            const auto kind = fixture.at("mechanic_case").get<std::string>();
            if (kind == "spin") {
                bool released = false;
                for (const auto& event : spinEvents) if (event.at("spin").get<bool>()) {
                    if (!released && fixture.contains("spin_release_q") &&
                        event.at("q") != fixture.at("spin_release_q"))
                        Fail("spin release did not execute on the expected Player opportunity");
                    released = true;
                    if (fixture.contains("spin_charge_max") && event.at("charge").get<float>() > fixture.at("spin_charge_max").get<float>())
                        Fail("early spin crossed the magical charge threshold");
                }
                if (released != fixture.value("expect_spin",true))
                    Fail(released ? "spin fixture accepted a too-early release" : "spin fixture did not execute a released spin");
            }
            if (fixture.contains("aim_response_q") && aimResponseChecks != 1)
                Fail("missing first-step aiming response coverage");
            if (kind == "swim" && mechanicWaterTicks < 20) Fail("swim fixture did not stay in water");
            if (kind == "mount" && mechanicMountedTicks == 0) Fail("A press did not mount the offered horse");
            if (kind == "horse" && (mechanicMountedTicks == 0 || mechanicHorseAEdges != 1 || mechanicCarrotsUsed != 1))
                Fail("mounted horse did not receive exactly one A edge and consume one carrot");
            if (kind == "horse" && fixture.value("presentation_fps", 20) > 20 &&
                skinStats.changedVertices == 0)
                Fail("horse presentation did not produce intermediate skin vertices");
            if (kind == "held-bomb" && (mechanicHeldBombSteps < 50 || mechanicHeldExplosionSteps == 0 ||
                mechanicHealth-gSaveContext.health != 8 || mechanicDamageSteps == 0))
                Fail("held bomb must explode overhead and deliver one health loss with damage reaction");
            if (kind == "crawl") {
                const auto* p = GET_PLAYER(gPlayState);
                const bool reverse = fixture.value("crawl_return_to_entrance", false);
                const bool destination = reverse ? mechanicCrawlFarthestZ > 1130.0f && p->actor.world.pos.z < 1060.0f
                                                 : p->actor.world.pos.z >= 1400.0f;
                if (mechanicCrawlSteps == 0 || mechanicCrawlCameraSteps == 0 || !destination ||
                    (p->stateFlags2 & PLAYER_STATE2_CRAWLING))
                    Fail("crawl must enter its camera mode, move inside the tunnel, and exit at the requested end");
            }
        }
        { std::ofstream file(output/"assertions.json");file<<assertionResult.dump(2)<<'\n';
          if (!file) Fail("assertion receipt write failed"); }
        if (assertionResult.at("status")!="pass") Fail("fixture behavior assertion failed");
        { std::ofstream file(output/"checkpoints.json");
          file<<json{{"format","semantic-sha256-v1"},{"fixture",fixture},{"snapshots",checkpoints},
              {"reference_compared",!expectedCheckpoints.is_null()},{"boundary_ring_capacity",4},
              {"substep_ring_capacity",32}}.dump()<<'\n';
          if (!file) Fail("checkpoint receipt write failed"); }
        json result = {{"schema", 1}, {"status", "pass"}, {"fixture_id", fixture.at("id")},
            {"ticks_completed", tick}, {"rate_hz", 20}, {"time_q", tick * 6},
            {"engine_frames", engineFrames}, {"setup_ticks", setupFrames},
            {"fixture", fixture},
            {"diagnostics",{{"mode",detailedSnapshots?"explicit-full":"compact"},
                {"semantic_hash_format","semantic-sha256-v1"},{"online_assertions",true}}},
            {"configuration", {{"interpolation_fps", CVarGetInteger(CVAR_SETTING("InterpolationFPS"), 20)},
                {"match_refresh_rate", CVarGetInteger(CVAR_SETTING("MatchRefreshRate"), 0)},
                {"mouse", CVarGetInteger(CVAR_SETTING("EnableMouse"), 0)},
                {"time_sync", CVarGetInteger(CVAR_CHEAT("TimeSync"), 0)}}},
            {"snapshot_phase", "after_graphics_audio_and_savestate_requests"},
            {"audio_policy", "synchronous_528_sample_blocks_legacy_grouping"},
            {"coverage", "semantic_v1_player_camera_base_actors_rng_audio_no_generic_actor_actions"}};
        if (fixture.value("check_progress_save", false)) VerifyProgressSave();
        auto temp = output / "result.pending.json";
        { std::ofstream file(temp); file << result.dump(2) << '\n'; if (!file) Fail("manifest write failed"); }
        std::filesystem::rename(temp, output / "result.json");
        std::exit(0);
    }
}
