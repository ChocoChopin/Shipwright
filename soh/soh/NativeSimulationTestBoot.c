#include "global.h"
#include "soh/NativeSimulationTest.h"
#include "soh/Enhancements/game-interactor/GameInteractor_Hooks.h"

void Sram_InitDebugSave(void);

/* Test fixture construction only. These are the existing TitleSetup, SRAM and
 * scene-select/debug-save entry semantics, without running a title demo first.
 * The ordinary boot path never calls this function. Only an explicit
 * continuation may load a disposable corpus slot.
 */
void NativeSimTest_BootSave(void) {
    s32 i;

    if (!NativeSimTest_IsEnabled()) {
        return;
    }

    SaveContext_Init();
    Sram_InitSram(NULL);
    gSaveContext.fileNum = 0xFF;
    gSaveContext.gameMode = GAMEMODE_NORMAL;
    /* InitDebugSave chooses age-appropriate equipment during initialization. */
    gSaveContext.linkAge = NativeSimTest_ConfigInt("age", 1);
    gSaveContext.language = LANGUAGE_ENG;
    gSaveContext.audioSetting = 0;
    gSaveContext.zTargetSetting = 0;
    const int continuing = NativeSimTest_OpenProgressSave();
    if (!continuing) {
        Sram_InitDebugSave();
        const int target = NativeSimTest_ConfigInt("water_panel", 0);
        if (target >= 1 && target <= 3) {
            // Stage the preceding level and Ruto's completed introduction.
            u32* switches = &gSaveContext.sceneFlags[SCENE_WATER_TEMPLE].swch;
            *switches = (*switches & ~(7u << 28)) | (1u << 16) | (1u << (target == 1 ? 30 : target + 26));
        }
    }
    if (NativeSimTest_ConfigInt("unmounted_horse", 0)) {
        Flags_SetEventChkInf(EVENTCHKINF_EPONA_OBTAINED);
    }
    if (NativeSimTest_ConfigInt("visited_death_mountain", 0)) {
        Flags_SetEventChkInf(EVENTCHKINF_ENTERED_DEATH_MOUNTAIN_TRAIL);
    }
    gSaveContext.magicFillTarget = gSaveContext.magic;
    gSaveContext.magic = 0;
    gSaveContext.magicCapacity = 0;
    gSaveContext.magicLevel = 0;
    gSaveContext.sceneLayer = 0;
    gSaveContext.cutsceneIndex = 0;
    gSaveContext.nightFlag = 0;
    gSaveContext.skyboxTime = gSaveContext.dayTime = 0x8000;
    if (!continuing) {
        gSaveContext.entranceIndex = NativeSimTest_ConfigInt("entrance", ENTR_LINKS_HOUSE_CHILD_SPAWN);
    }
    if (NativeSimTest_ConfigInt("deku_tree_epilogue", 0)) {
        gSaveContext.entranceIndex = ENTR_KOKIRI_FOREST_0;
        gSaveContext.cutsceneIndex = 0xFFF1;
        Flags_SetEventChkInf(EVENTCHKINF_OBTAINED_KOKIRI_EMERALD_DEKU_TREE_DEAD);
        Flags_SetEventChkInf(EVENTCHKINF_USED_DEKU_TREE_BLUE_WARP);
    }
    gSaveContext.respawnFlag = 0;
    gSaveContext.respawn[RESPAWN_MODE_DOWN].entranceIndex = ENTR_LOAD_OPENING;
    if (NativeSimTest_ConfigInt("stalfos_arena", 0)==1) {
        /* Authored upper bow-room duel: clear the lower encounter, retain the
         * real ceiling/platform controller and its single type1 Stalfos. */
        gSaveContext.sceneFlags[SCENE_FOREST_TEMPLE].clear |= 1 << 6;
        gSaveContext.respawnFlag = 1;
        gSaveContext.respawn[RESPAWN_MODE_DOWN].entranceIndex = ENTR_FOREST_TEMPLE_ENTRANCE;
        gSaveContext.respawn[RESPAWN_MODE_DOWN].roomIndex = 6;
        gSaveContext.respawn[RESPAWN_MODE_DOWN].pos = (Vec3f){119.0f,827.0f,-3070.0f};
        gSaveContext.respawn[RESPAWN_MODE_DOWN].yaw = -0x8000;
        gSaveContext.respawn[RESPAWN_MODE_DOWN].playerParams = 0xDFF;
    }
    for (i = 0; i < ARRAY_COUNT(gSaveContext.buttonStatus); ++i) {
        gSaveContext.buttonStatus[i] = BTN_ENABLED;
    }
    gSaveContext.forceRisingButtonAlphas = 0;
    gSaveContext.nextHudVisibilityMode = 0;
    gSaveContext.hudVisibilityMode = 0;
    gSaveContext.hudVisibilityModeTimer = 0;
    Audio_SetSoundOutputMode(gSaveContext.audioSetting);
    Audio_QueueSeqCmd(SEQ_PLAYER_BGM_MAIN << 24 | NA_BGM_STOP);
    gSaveContext.seqId = (u8)NA_BGM_DISABLED;
    gSaveContext.natureAmbienceId = 0xFF;
    gSaveContext.showTitleCard = true;
    if (NativeSimTest_ConfigInt("title_demo", 0)) {
        gSaveContext.gameMode = GAMEMODE_TITLE_SCREEN;
        gSaveContext.cutsceneIndex = 0xFFF3;
        gSaveContext.sceneLayer = 7;
    }
    gWeatherMode = 0;
    GameInteractor_ExecuteOnLoadGame(gSaveContext.fileNum);
    NativeSimTest_Event("fixture_boot", "NativeSimTest_BootSave", gSaveContext.entranceIndex);
}
