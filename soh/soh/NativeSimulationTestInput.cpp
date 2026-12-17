#include "NativeSimulationTest.hpp"
#include "PlayerTemporal.h"

#include <algorithm>
#include <array>
#include <cstdint>
#include <cmath>
#include <stdexcept>
#include <string>
#include <vector>

extern "C" {
#include "global.h"
#include "player_input.h"
#include "overlays/actors/ovl_En_Bom/z_en_bom.h"
#include "overlays/actors/ovl_En_Ossan/z_en_ossan.h"
}

void SteerCastleApproach(OSContPad& pad);

namespace {
struct PadEvent {
    uint64_t numerator;
    uint64_t denominator;
    uint32_t sequence;
    uint32_t port;
    OSContPad pad;
};

std::vector<PadEvent> sEvents;
std::array<OSContPad, 4> sPads;
size_t sNextEvent = 0;
bool sWalkToward = false;
int sWalkRoom = -1;
std::vector<Vec3f> sForestPath;
size_t sForestPoint = 0;
bool sCrawlPressed = false;
bool sSwordChest = false;
bool sRutoCross = false, sDoorPressed = false;
bool sRutoSwitch = false;
bool sFollowThrownBomb = false;
float sWalkX = 0, sWalkZ = 0;
bool sAdvanceMinuetLesson = false;
bool sContinueGameOver = false;
bool sMenuA = false;
bool sFishingSession = false;
bool sBottleFish = false, sFishA = false;
bool sFishingDialogueA = false;
bool sShopFanfare = false;
bool sTradeDialogue = false, sDeclineTrade = false, sTradeA = false;
uint16_t sLessonButtons = 0;
unsigned sLessonPlaybackTicks = 0;

int64_t ReadInteger(const nlohmann::json& object, const char* key, int64_t minimum, int64_t maximum,
                    int64_t fallback, bool required = false) {
    auto value = object.find(key);
    if (value == object.end()) {
        if (required) {
            throw std::runtime_error(std::string("input event missing ") + key);
        }
        return fallback;
    }
    if (!value->is_number_integer() ||
        (value->is_number_unsigned() && value->get<uint64_t>() > static_cast<uint64_t>(INT64_MAX))) {
        throw std::runtime_error(std::string("input event ") + key + " must be an integer");
    }
    int64_t result = value->get<int64_t>();
    if (result < minimum || result > maximum) {
        throw std::runtime_error(std::string("input event ") + key + " is outside its supported range");
    }
    return result;
}

bool IsDue(const PadEvent& event, uint64_t timeQ) {
    // Compare rationals without quantizing input onto the 120-unit clock. Splitting
    // whole seconds bounds both products even for long fixture timelines.
    uint64_t eventSeconds = event.numerator / event.denominator;
    uint64_t sampleSeconds = timeQ / 120;
    if (eventSeconds != sampleSeconds) {
        return eventSeconds < sampleSeconds;
    }
    return (event.numerator % event.denominator) * 120 <= (timeQ % 120) * event.denominator;
}

void SamplePad(PadMgr* padMgr, bool worldOpportunity) {
    std::copy(sPads.begin(), sPads.end(), padMgr->pads);
    if (NativeSimTest_IsMeasuring()) SteerCastleApproach(padMgr->pads[0]);
    if (worldOpportunity) padMgr->pads[0].button |= sLessonButtons;
    if (worldOpportunity && !NativeSimTest_IsMeasuring() && gPlayState &&
        NativeSimTest_ConfigInt("new_game_opening", 0) && NativeSimTest_SetupFrame() % 6 == 0) {
        const auto state = Message_GetState(&gPlayState->msgCtx);
        if (state == TEXT_STATE_AWAITING_NEXT || state == TEXT_STATE_DONE_HAS_NEXT ||
            state == TEXT_STATE_DONE || state == TEXT_STATE_EVENT)
            padMgr->pads[0].button |= BTN_A;
    }
    if (worldOpportunity && sContinueGameOver && gPlayState && NativeSimTest_IsMeasuring()) {
        const auto& pause = gPlayState->pauseCtx;
        // Decline the optional save prompt, then confirm Continue with a fresh A edge.
        if (pause.state == 0xE && pause.promptChoice == 0) padMgr->pads[0].stick_x = 70;
        if (sMenuA) padMgr->pads[0].button |= BTN_A;
    }
    if (worldOpportunity && sFishingSession && gPlayState && NativeSimTest_IsMeasuring()) {
        const auto& msg = gPlayState->msgCtx;
        const auto state = Message_GetState(&gPlayState->msgCtx);
        const bool instructions = msg.textId == 0x407B || msg.textId == 0x407C || msg.textId == 0x407D ||
            msg.textId == 0x407F || msg.textId == 0x4080 || msg.textId == 0x4093;
        // Advance the authored pages and accept the default choices. This
        // controller uses ordinary world-sampled A edges and never edits the textbox.
        sFishingDialogueA = instructions && !sFishingDialogueA &&
            (state == TEXT_STATE_EVENT || state == TEXT_STATE_CHOICE || state == TEXT_STATE_AWAITING_NEXT);
        if (sFishingDialogueA) padMgr->pads[0].button |= BTN_A;
    }
    if (worldOpportunity && sBottleFish && gPlayState && NativeSimTest_IsMeasuring()) {
        const auto state = Message_GetState(&gPlayState->msgCtx);
        sFishA = !sFishA && gPlayState->msgCtx.textId == 0x47 &&
                 (state == TEXT_STATE_AWAITING_NEXT || state == TEXT_STATE_DONE);
        if (sFishA) padMgr->pads[0].button |= BTN_A;
    }
    if (worldOpportunity && sTradeDialogue && gPlayState && NativeSimTest_IsMeasuring()) {
        auto& msg = gPlayState->msgCtx;
        const auto state = Message_GetState(&msg);
        // The introduction chains to the actual choice in a separate textbox.
        const bool choice = state == TEXT_STATE_CHOICE;
        const bool moveCursor = choice && sDeclineTrade && msg.choiceIndex == 0;
        if (moveCursor) padMgr->pads[0].stick_y = -70;
        sTradeA = !sTradeA && !moveCursor && (choice || state == TEXT_STATE_DONE_HAS_NEXT ||
            state == TEXT_STATE_AWAITING_NEXT || msg.msgMode == MSGMODE_TEXT_AWAIT_INPUT ||
            state == TEXT_STATE_DONE || ((msg.textId == 0x5045 || msg.textId == 0x2010 || msg.textId == 0x2015 ||
             msg.textId == 0x404C || msg.textId == 0x404D) && state == TEXT_STATE_EVENT));
        if (sTradeA) padMgr->pads[0].button |= BTN_A;
    }
    if (worldOpportunity && sShopFanfare && gPlayState && NativeSimTest_IsMeasuring()) {
        const auto state = Message_GetState(&gPlayState->msgCtx);
        for (auto* actor = gPlayState->actorCtx.actorLists[ACTORCAT_NPC].head; actor; actor = actor->next) {
            if (actor->id != ACTOR_EN_OSSAN || !actor->update) continue;
            const auto* shop = reinterpret_cast<const EnOssan*>(actor);
            if (shop->stateFlag == OSSAN_STATE_ITEM_PURCHASED &&
                (state == TEXT_STATE_AWAITING_NEXT || state == TEXT_STATE_DONE)) {
                padMgr->pads[0].button |= BTN_A;
            } else if (shop->stateFlag == OSSAN_STATE_CONTINUE_SHOPPING_PROMPT && state == TEXT_STATE_CHOICE) {
                if (gPlayState->msgCtx.choiceIndex == 0) padMgr->pads[0].stick_y = -70;
                else padMgr->pads[0].button |= BTN_A;
            }
            break;
        }
    }
    // Optional fixture controller: steer with ordinary pad input toward a scene
    // coordinate, compensating for the real camera. Never assign Player/camera
    // state. Crawl/climb controls are already body-relative and remain literal.
    if ((sWalkToward || sFollowThrownBomb) && NativeSimTest_IsMeasuring() && gPlayState &&
        (padMgr->pads[0].stick_x || padMgr->pads[0].stick_y)) {
        const auto* p = GET_PLAYER(gPlayState);
        // Only the second walk in this replay starts with Ruto overhead.
        const bool carrying = sRutoCross && p->heldActor && p->heldActor->id == ACTOR_EN_RU1;
        const bool toPlate = sRutoSwitch && p->heldActor && p->heldActor->id == ACTOR_EN_RU1;
        const Vec3f fixedTarget = toPlate ? Vec3f{-731, 0, -4683} :
                                  carrying ? Vec3f{460, 0, -3223} : Vec3f{sWalkX, 0.0f, sWalkZ};
        const bool inRoom = sWalkRoom < 0 || gPlayState->roomCtx.curRoom.num == sWalkRoom;
        const Vec3f* target = sWalkToward && inRoom ? &fixedTarget : nullptr;
        const bool forest = !sForestPath.empty() && gPlayState->sceneNum == SCENE_KOKIRI_FOREST;
        if (forest) {
            const auto& pos = p->actor.world.pos;
            const auto& point = sForestPath[sForestPoint];
            if (sForestPoint + 1 < sForestPath.size() &&
                std::hypot(point.x - pos.x, point.z - pos.z) < 22.0f)
                ++sForestPoint;
            target = &sForestPath[sForestPoint];
            if (sSwordChest && worldOpportunity && p->getItemId == -GI_SWORD_KOKIRI &&
                p->interactRangeActor && p->interactRangeActor->id == ACTOR_EN_BOX) {
                padMgr->pads[0].button |= BTN_A;
                sSwordChest = false;
            }
            if (worldOpportunity && !sCrawlPressed && pos.z > 1035 && pos.z < 1060 &&
                std::abs(pos.x + 785) < 12 && (p->actor.bgCheckFlags & BGCHECKFLAG_WALL)) {
                padMgr->pads[0].button |= BTN_A;
                sCrawlPressed = true;
            }
        }
        if (sFollowThrownBomb) {
            for (auto* actor = gPlayState->actorCtx.actorLists[ACTORCAT_EXPLOSIVE].head; actor; actor = actor->next) {
                if (actor->id == ACTOR_EN_BOM && actor->update && actor->params == BOMB_BODY && !actor->parent) {
                    target = &actor->world.pos;
                    break;
                }
            }
        }
        if (target && !(p->stateFlags2 & PLAYER_STATE2_CRAWLING) && !(p->stateFlags1 & PLAYER_STATE1_CLIMBING_LADDER)) {
            const float dx = target->x-p->actor.world.pos.x, dz = target->z-p->actor.world.pos.z;
            const s16 angle = Math_Atan2S(dz,dx)-Camera_GetInputDirYaw(GET_ACTIVE_CAM(gPlayState));
            const auto raw = [](float v) -> int8_t {
                return v == 0 ? 0 : static_cast<int8_t>(std::lround(v*60) + (v > 0 ? 7 : -7));
            };
            const float stopDistanceSquared = sFollowThrownBomb ? 35.0f * 35.0f : toPlate ? 23.0f * 23.0f : 1.0f;
            padMgr->pads[0].stick_x = dx*dx+dz*dz < stopDistanceSquared ? 0 : raw(-Math_SinS(angle));
            padMgr->pads[0].stick_y = dx*dx+dz*dz < stopDistanceSquared ? 0 : raw(Math_CosS(angle));
        }
        if ((carrying || (sRutoSwitch && !p->heldActor)) && !sDoorPressed && worldOpportunity &&
            p->doorType == PLAYER_DOORTYPE_SLIDING &&
            p->doorActor && p->doorActor->id == ACTOR_DOOR_SHUTTER) {
            padMgr->pads[0].button |= BTN_A;
            sDoorPressed = true;
        }
        if (sDoorPressed && (!sRutoSwitch || inRoom)) padMgr->pads[0].stick_x = padMgr->pads[0].stick_y = 0;
    }
    if (worldOpportunity) PadMgr_ProcessInputs(padMgr);
    else PadMgr_ProcessPlayerInputs(padMgr);
    NativeSimTest_RecordInputPoll();
}
} // namespace

void NativeSimTest_ValidateInput() {
    const auto& fixture = NativeSimTest_GetFixture();
    sAdvanceMinuetLesson = fixture.value("check_minuet_lesson", false);
    sContinueGameOver = fixture.value("check_game_over", false);
    sMenuA = false;
    sFishingSession = fixture.value("check_fishing_session", false);
    sFishingDialogueA = false;
    sShopFanfare = fixture.value("check_shop_fanfare", false);
    sBottleFish = fixture.value("check_bottle_fish", false);
    sFishA = false;
    sTradeDialogue = fixture.contains("anju_trade") || fixture.value("check_gate_letter", false) ||
                     fixture.value("check_ruto_carry", false);
    sDeclineTrade = fixture.value("anju_trade", std::string()) == "decline";
    sTradeA = false;
    sLessonButtons = 0;
    sLessonPlaybackTicks = 0;
    sRutoCross = fixture.value("ruto_cross", false);
    sRutoSwitch = fixture.value("check_ruto_switch", false);
    sDoorPressed = false;
    sWalkToward = fixture.contains("walk_toward_xz");
    sForestPath.clear();
    sForestPoint = 0;
    sCrawlPressed = false;
    sSwordChest = fixture.value("check_kokiri_sword", false);
    if (fixture.contains("forest_path")) {
        const auto& path = fixture.at("forest_path");
        if (!sWalkToward || !path.is_array() || path.empty() || path.size() > 64)
            throw std::runtime_error("forest_path requires a house exit and 1-64 forest targets");
        for (const auto& point : path) {
            if (!point.is_array() || point.size() != 2 || !point[0].is_number() || !point[1].is_number())
                throw std::runtime_error("expected an XZ forest target");
            sForestPath.push_back({point[0].get<float>(), 0, point[1].get<float>()});
        }
    }
    sWalkRoom = fixture.value("walk_toward_room", -1);
    if (fixture.contains("walk_toward_room") && (!sWalkToward || sWalkRoom < 0 || sWalkRoom > 127))
        throw std::runtime_error("walk_toward_room requires a target and a valid room index");
    sFollowThrownBomb = fixture.value("check_bomb_throw", false);
    if (sWalkToward) {
        const auto& point = fixture.at("walk_toward_xz");
        if (!point.is_array() || point.size()!=2 || !point[0].is_number() || !point[1].is_number())
            throw std::runtime_error("walk_toward_xz must have two finite scene coordinates");
        sWalkX=point[0].get<float>(); sWalkZ=point[1].get<float>();
        if (!std::isfinite(sWalkX) || !std::isfinite(sWalkZ) || std::abs(sWalkX)>32767 || std::abs(sWalkZ)>32767)
            throw std::runtime_error("walk_toward_xz is outside the scene range");
    }
    if (fixture.contains("setup_draw_sword") &&
        (!fixture["setup_draw_sword"].is_boolean() ||
         (fixture["setup_draw_sword"].get<bool>() && fixture.value("setup_ticks",60) < 100)))
        throw std::runtime_error("setup_draw_sword requires a boolean and at least 100 setup ticks");
    sEvents.clear();
    sNextEvent = 0;
    sPads = {};
    for (size_t port = 1; port < sPads.size(); ++port) {
        sPads[port].err_no = 8;
    }
    const auto input = fixture.find("input");
    if (input == fixture.end() || !input->is_array()) {
        throw std::runtime_error("fixture input must be an array of full pad states");
    }
    for (const auto& entry : *input) {
        if (!entry.is_object()) {
            throw std::runtime_error("input event must be an object");
        }
        PadEvent event{};
        // These bounds keep all timestamp comparison products inside uint64_t.
        event.numerator = ReadInteger(entry, "time_num", 0, 1000000000, 0, true);
        event.denominator = ReadInteger(entry, "time_den", 1, 1000000000, 1, true);
        event.sequence = static_cast<uint32_t>(ReadInteger(entry, "sequence", 0, UINT32_MAX, 0, true));
        event.port = static_cast<uint32_t>(ReadInteger(entry, "port", 0, 3, 0));
        event.pad.button = static_cast<uint32_t>(ReadInteger(entry, "buttons", 0, UINT32_MAX, 0, true));
        event.pad.stick_x = static_cast<int8_t>(ReadInteger(entry, "stick_x", -128, 127, 0, true));
        event.pad.stick_y = static_cast<int8_t>(ReadInteger(entry, "stick_y", -128, 127, 0, true));
        event.pad.right_stick_x = static_cast<int8_t>(ReadInteger(entry, "right_stick_x", -128, 127, 0));
        event.pad.right_stick_y = static_cast<int8_t>(ReadInteger(entry, "right_stick_y", -128, 127, 0));
        if (entry.contains("connected") && !entry["connected"].is_boolean()) {
            throw std::runtime_error("input connected must be a boolean");
        }
        event.pad.err_no = entry.value("connected", true) ? 0 : 8;
        if (event.pad.err_no && (event.pad.button != 0 || event.pad.stick_x != 0 || event.pad.stick_y != 0 ||
                                event.pad.right_stick_x != 0 || event.pad.right_stick_y != 0)) {
            throw std::runtime_error("disconnected input must supply neutral buttons and axes");
        }
        // Gyro remains zero in schema 1; fail explicitly instead of silently
        // accepting a replay field that this normalized-pad provider ignores.
        if (entry.contains("gyro_x") || entry.contains("gyro_y") || entry.contains("gyro_x_bits") ||
            entry.contains("gyro_y_bits")) {
            throw std::runtime_error("gyro input is not supported by fixture schema 1");
        }
        if (!sEvents.empty()) {
            const PadEvent& previous = sEvents.back();
            if (event.numerator * previous.denominator < previous.numerator * event.denominator ||
                event.sequence <= previous.sequence) {
                throw std::runtime_error("input events require nondecreasing timestamps and strictly increasing sequence");
            }
        }
        sEvents.push_back(event);
    }
}

static int ReplayPadAt(PadMgr* padMgr, uint64_t timeQ, const char* site, bool worldOpportunity) {
    if (!NativeSimTest_IsEnabled()) {
        return 0;
    }
    NativeSimTest_Event("input_poll", site, 0);
    if (worldOpportunity && padMgr->retraceCallback) {
        padMgr->retraceCallback(padMgr, padMgr->retraceCallbackValue);
    }
    if (worldOpportunity && sContinueGameOver && gPlayState && NativeSimTest_IsMeasuring()) {
        const auto& pause = gPlayState->pauseCtx;
        sMenuA = !sMenuA && ((pause.state == 0xE && pause.promptChoice != 0) ||
                            (pause.state == 0x10 && pause.promptChoice == 0));
    }
    // Cinematic text and the repeat-back prompt consume ordinary pad samples.
    // Hold each note for three world ticks and separate notes with a release.
    if (worldOpportunity && sAdvanceMinuetLesson) {
        const bool released = sLessonButtons == 0;
        sLessonButtons = 0;
        if (NativeSimTest_IsMeasuring() && gPlayState && gPlayState->csCtx.state != CS_STATE_IDLE) {
            auto& message = gPlayState->msgCtx;
            if (message.ocarinaAction == OCARINA_ACTION_PLAYBACK_MINUET && message.msgMode == MSGMODE_SONG_PLAYBACK) {
                constexpr std::array<uint16_t, 6> notes = {BTN_A, BTN_CUP, BTN_CLEFT, BTN_CRIGHT, BTN_CLEFT, BTN_CRIGHT};
                const unsigned note = sLessonPlaybackTicks / 6;
                if (note < notes.size() && sLessonPlaybackTicks % 6 < 3) sLessonButtons = notes[note];
                ++sLessonPlaybackTicks;
            } else if (released) {
                const auto state = Message_GetState(&message);
                if (state == TEXT_STATE_AWAITING_NEXT || state == TEXT_STATE_DONE_HAS_NEXT ||
                    state == TEXT_STATE_DONE || state == TEXT_STATE_EVENT || message.msgMode == MSGMODE_OCARINA_AWAIT_INPUT)
                    sLessonButtons = BTN_A;
            }
        }
    }
    bool sampled = false;
    if (NativeSimTest_IsMeasuring()) {
        while (sNextEvent < sEvents.size() && IsDue(sEvents[sNextEvent], timeQ)) {
            const PadEvent& event = sEvents[sNextEvent++];
            const uint32_t previous = sPads[event.port].button;
            PlayerTemporal_InputSample(event.sequence, event.numerator, event.denominator, event.port,
                event.pad.button, static_cast<uint16_t>((previous ^ event.pad.button) & event.pad.button),
                static_cast<uint16_t>((previous ^ event.pad.button) & previous));
            sPads[event.port] = event.pad;
            // Each transition passes through the real edge accumulator. A press
            // and release between steps therefore retains both masks, with the
            // final held state up. No extra game update is synthesized.
            SamplePad(padMgr, worldOpportunity);
            sampled = true;
            NativeSimTest_TraceJson({ { "kind", "input_event" },
                                      { "site", site },
                                      { "input_sequence", event.sequence },
                                      { "input_time_num", event.numerator },
                                      { "input_time_den", event.denominator },
                                      { "applied_time_q", timeQ },
                                      { "port", event.port },
                                      { "buttons", event.pad.button },
                                      { "stick_x", event.pad.stick_x },
                                      { "stick_y", event.pad.stick_y },
                                      { "right_stick_x", event.pad.right_stick_x },
                                      { "right_stick_y", event.pad.right_stick_y },
                                      { "connected", event.pad.err_no == 0 } });
        }
    }
    if (!NativeSimTest_IsMeasuring() && NativeSimTest_GetFixture().value("setup_draw_sword",false)) {
        // Prepare an unsheathed idle sword through the ordinary pad/action path.
        // No direct action, animation, equipment or weapon-history assignment.
        const auto frame = NativeSimTest_SetupFrame();
        sPads[0].button = frame >= 30 && frame < 35 ? BTN_B : 0;
    }
    if (!sampled) {
        SamplePad(padMgr, worldOpportunity);
    }
    padMgr->validCtrlrsMask = 0;
    for (size_t port = 0; port < sPads.size(); ++port) {
        padMgr->padStatus[port].type = CONT_TYPE_NORMAL;
        padMgr->padStatus[port].status = 0;
        padMgr->padStatus[port].err_no = sPads[port].err_no;
        if (sPads[port].err_no == 0) {
            padMgr->validCtrlrsMask |= 1U << port;
        }
    }
    // Physical rumble and host controller queries are intentionally absent from
    // the deterministic provider; the retrace callback belongs only to world20.
    return 1;
}

extern "C" int NativeSimTest_ReplayPad(PadMgr* padMgr) {
    return ReplayPadAt(padMgr, NativeSimTest_TimeQ(), "PadMgr_HandleRetraceMsg", true);
}

extern "C" int NativeSimTest_ReplayPlayerPad(PadMgr* padMgr, uint64_t timeQ) {
    return ReplayPadAt(padMgr, timeQ, "PadMgr_PollPlayer", false);
}
