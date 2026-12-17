#include "global.h"
#include "soh/NativeSimulationTest.h"
#include "soh/Enhancements/game-interactor/GameInteractor_Hooks.h"

void Sram_InitDebugSave(void);
void Sram_InitNewSave(void);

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
    const int opening = NativeSimTest_ConfigInt("new_game_opening", 0);
    if (opening) {
        Sram_InitNewSave();
    } else if (!continuing) {
        Sram_InitDebugSave();
        if (NativeSimTest_ConfigInt("check_pedestal", 0)) {
            Flags_SetEventChkInf(EVENTCHKINF_ENTERED_TEMPLE_OF_TIME);
            Flags_SetEventChkInf(EVENTCHKINF_ENTERED_MASTER_SWORD_CHAMBER);
            Flags_SetEventChkInf(EVENTCHKINF_OPENED_THE_DOOR_OF_TIME);
            Flags_SetEventChkInf(EVENTCHKINF_PULLED_MASTER_SWORD_FROM_PEDESTAL);
            Flags_SetEventChkInf(EVENTCHKINF_LEARNED_PRELUDE_OF_LIGHT);
            Flags_SetEventChkInf(EVENTCHKINF_SHEIK_SPAWNED_AT_MASTER_SWORD_PEDESTAL);
            Flags_SetEventChkInf(EVENTCHKINF_RETURNED_TO_TEMPLE_OF_TIME_WITH_ALL_MEDALLIONS);
            // The debug slot has no prior age's equipment to restore.
            if (LINK_IS_ADULT) {
                gSaveContext.childEquips.equipment = 0x1111;
                gSaveContext.childEquips.buttonItems[0] = ITEM_SWORD_KOKIRI;
                gSaveContext.childEquips.buttonItems[1] = ITEM_SLINGSHOT;
                gSaveContext.childEquips.cButtonSlots[0] = SLOT_SLINGSHOT;
            } else {
                gSaveContext.adultEquips.equipment = 0x1122;
                gSaveContext.adultEquips.buttonItems[0] = ITEM_SWORD_MASTER;
                gSaveContext.adultEquips.buttonItems[1] = ITEM_BOW;
                gSaveContext.adultEquips.cButtonSlots[0] = SLOT_BOW;
            }
        }
        if (NativeSimTest_ConfigInt("entrance", -1) == ENTR_CASTLE_COURTYARD_GUARDS_DAY_0 &&
            NativeSimTest_ConfigInt("check_courtyard", 0)) {
            // The debug slot starts after Zelda fled, which removes the patrols.
            Flags_UnsetEventChkInf(EVENTCHKINF_ZELDA_FLED_HYRULE_CASTLE);
            Flags_UnsetEventChkInf(EVENTCHKINF_CAUGHT_BY_CASTLE_GUARDS);
        }
        if (NativeSimTest_ConfigInt("boss_exit", 0)) {
            const int entrance = NativeSimTest_ConfigInt("entrance", -1);
            if (entrance == ENTR_DEKU_TREE_BOSS_ENTRANCE) {
                gSaveContext.sceneFlags[SCENE_DEKU_TREE_BOSS].clear |= 1u << 1;
                Flags_UnsetEventChkInf(EVENTCHKINF_OBTAINED_KOKIRI_EMERALD_DEKU_TREE_DEAD);
                Flags_UnsetEventChkInf(EVENTCHKINF_USED_DEKU_TREE_BLUE_WARP);
                gSaveContext.inventory.questItems &= ~(1u << QUEST_KOKIRI_EMERALD);
            } else if (entrance == ENTR_DODONGOS_CAVERN_BOSS_ENTRANCE) {
                gSaveContext.sceneFlags[SCENE_DODONGOS_CAVERN_BOSS].clear |= 1u << 1;
                Flags_UnsetEventChkInf(EVENTCHKINF_USED_DODONGOS_CAVERN_BLUE_WARP);
                gSaveContext.inventory.questItems &= ~(1u << QUEST_GORON_RUBY);
            } else if (entrance == ENTR_JABU_JABU_BOSS_ENTRANCE) {
                gSaveContext.sceneFlags[SCENE_JABU_JABU_BOSS].clear |= 1u << 1;
                Flags_UnsetEventChkInf(EVENTCHKINF_USED_JABU_JABUS_BELLY_BLUE_WARP);
                gSaveContext.inventory.questItems &= ~(1u << QUEST_ZORA_SAPPHIRE);
            } else if (entrance == ENTR_FOREST_TEMPLE_BOSS_ENTRANCE) {
                gSaveContext.sceneFlags[SCENE_FOREST_TEMPLE_BOSS].clear |= 1u << 1;
                Flags_UnsetEventChkInf(EVENTCHKINF_USED_FOREST_TEMPLE_BLUE_WARP);
                gSaveContext.inventory.questItems &= ~(1u << QUEST_MEDALLION_FOREST);
            } else if (entrance == ENTR_SPIRIT_TEMPLE_BOSS_ENTRANCE) {
                // Entrance loads the Nabooru encounter before the final arena.
                Flags_SetEventChkInf(EVENTCHKINF_NABOORU_ORDERED_TO_FIGHT_BY_TWINROVA);
                Flags_SetEventChkInf(EVENTCHKINF_BEGAN_NABOORU_BATTLE);
                Flags_SetEventChkInf(EVENTCHKINF_FINISHED_NABOORU_BATTLE);
                Flags_SetEventChkInf(EVENTCHKINF_BEGAN_TWINROVA_BATTLE);
                gSaveContext.sceneFlags[SCENE_SPIRIT_TEMPLE_BOSS].clear |= 1u << 3;
                Flags_UnsetRandomizerInf(RAND_INF_DUNGEONS_DONE_SPIRIT_TEMPLE);
                gSaveContext.inventory.questItems &= ~(1u << QUEST_MEDALLION_SPIRIT);
            } else if (entrance == ENTR_SHADOW_TEMPLE_BOSS_ENTRANCE) {
                gSaveContext.sceneFlags[SCENE_SHADOW_TEMPLE_BOSS].clear |= 1u << 1;
                Flags_UnsetRandomizerInf(RAND_INF_DUNGEONS_DONE_SHADOW_TEMPLE);
                gSaveContext.inventory.questItems &= ~(1u << QUEST_MEDALLION_SHADOW);
            } else if (entrance == ENTR_WATER_TEMPLE_BOSS_ENTRANCE) {
                gSaveContext.sceneFlags[SCENE_WATER_TEMPLE_BOSS].clear |= 1u << 1;
                Flags_UnsetEventChkInf(EVENTCHKINF_USED_WATER_TEMPLE_BLUE_WARP);
                gSaveContext.inventory.questItems &= ~(1u << QUEST_MEDALLION_WATER);
            } else if (entrance == ENTR_FIRE_TEMPLE_BOSS_ENTRANCE) {
                gSaveContext.sceneFlags[SCENE_FIRE_TEMPLE_BOSS].clear |= 1u << 1;
                Flags_UnsetEventChkInf(EVENTCHKINF_USED_FIRE_TEMPLE_BLUE_WARP);
                gSaveContext.inventory.questItems &= ~(1u << QUEST_MEDALLION_FIRE);
            }
        }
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
    if (opening) {
        gSaveContext.linkAge = LINK_AGE_CHILD;
        gSaveContext.entranceIndex = ENTR_LINKS_HOUSE_CHILD_SPAWN;
        gSaveContext.skyboxTime = gSaveContext.dayTime = 0x6AAB;
        gSaveContext.cutsceneIndex = 0xFFF1;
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
