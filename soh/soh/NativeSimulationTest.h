#ifndef NATIVE_SIMULATION_TEST_H
#define NATIVE_SIMULATION_TEST_H
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif
struct PlayState;
struct Actor;
struct Player;
struct PadMgr;
void NativeSimTest_Init(int argc, char** argv);
void NativeSimTest_Configure(void);
int NativeSimTest_IsEnabled(void);
int NativeSimTest_ObserveDrawState(void);
int NativeSimTest_ObservePlayerState(void);
void NativeSimTest_PlayerSample(const char* site, struct PlayState* play);
void NativeSimTest_PlayerActorSample(const char* site, struct PlayState* play, struct Actor* actor);
void NativeSimTest_FishingSample(struct PlayState* play, int playing, int castState, float lineSpooled);
void NativeSimTest_PlayerRegistration(struct PlayState* play, const char* category, const void* collider, int index);
void NativeSimTest_PlayerContact(struct PlayState* play, const void* attack, const void* defense,
                                uint32_t damageFlags, float x, float y, float z);
void NativeSimTest_PlayerPoseAdmission(struct PlayState* play, const char* rejection);
void NativeSimTest_PlayerStepCommitted(struct PlayState* play);
void NativeSimTest_WaitPlayer(unsigned offset);
void NativeSimTest_WorldOpportunity(const char* owner);
int NativeSimTest_IsMeasuring(void);
int NativeSimTest_ConfigInt(const char* key, int fallback);
uint64_t NativeSimTest_TimeQ(void);
uint64_t NativeSimTest_SetupFrame(void);
uint32_t NativeSimTest_Seed(void);
uint32_t NativeSimTest_AudioClock(void);
void NativeSimTest_AudioBlock(int samples);
void NativeSimTest_Rng(const char* stream, const char* site, uint32_t state);
void NativeSimTest_Event(const char* kind, const char* site, uint32_t value);
void NativeSimTest_BootSave(void);
int NativeSimTest_OpenProgressSave(void);
int NativeSimTest_ReplayPad(struct PadMgr* padMgr);
int NativeSimTest_ReplayPlayerPad(struct PadMgr* padMgr, uint64_t timeQ);
void NativeSimTest_BeginFrame(void);
void NativeSimTest_WaitFrame(void);
void NativeSimTest_EndFrame(void);
void NativeSimTest_Presented(int rendered);
void NativeSimTest_RiderPresentation(const struct Actor* support, float correction);
void NativeSimTest_Phase(const char* phase, struct PlayState* play);
void NativeSimTest_ActorSpawn(struct Actor* actor);
void NativeSimTest_ActorDestroy(struct Actor* actor);
void NativeSimTest_ActorFree(struct Actor* actor);
void NativeSimTest_SceneInit(void);
void NativeSimTest_ActorScope(struct Actor* actor);
const char* NativeSimTest_PlayerActionName(struct Player* player);
#ifdef __cplusplus
}
#endif
#endif
