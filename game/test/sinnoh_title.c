#include "global.h"
#include "gpu_regs.h"
#include "m4a.h"
#include "host_platform.h"
#include "main.h"
#include "main_menu.h"
#include "malloc.h"
#include "palette.h"
#include "save.h"
#include "sound.h"
#include "sprite.h"
#include "task.h"
#include "title_screen.h"
#include "test/test.h"
#include "test_runner.h"

// Run with BUILD=platinum. The other games have another title screen.
#if IS_DPPT

#define STILL_FRAMES 600 // Ten seconds. The marks of Rayquaza change color every fourth frame.
#define FRAME_LIMIT  3000

static const u16 sScenePal[] = INCGFX_U16("graphics/title_screen/sinnoh/scene.pal", ".gbapal");
static const u32 sSceneGfx[] = INCGFX_U32("graphics/title_screen/sinnoh/scene.png", ".4bpp");
static const u16 sVersionPal[] = INCGFX_U16("graphics/title_screen/sinnoh/version.png", ".gbapal");
static const u32 sVersionGfx[] = INCGFX_U32("graphics/title_screen/sinnoh/version.png", ".8bpp", "-mwidth 8 -mheight 4");
static const u16 sSceneTilemap[] = INCBIN_U16("graphics/title_screen/sinnoh/scene.bin");

static EWRAM_DATA struct
{
    u32 frames, lastFrames;
    u32 still;        // How long the whole scene has been on screen.
    bool8 skip;       // Whether the player presses Start from the first frame on.
    bool8 done;
    u16 saveStatus;
} sTitle = {0};

static void CB2_TitleEnd(void)
{
    gTestRunnerFrameHook = NULL;
    gTestRunnerKeys = 0;
    SetVBlankCallback(NULL);
    SetHBlankCallback(NULL);
    ResetTasks();
    ResetSpriteData();
    ResetPaletteFade();
    InitHeap(gHeap, HEAP_SIZE);
    gSaveFileStatus = sTitle.saveStatus;
    SetMainCallback2(CB2_TestRunner);
}

// The colors on the screen, not the ones in the buffer.
static bool32 SceneHasItsColors(void)
{
    return memcmp((const u16 *)BG_PLTT + BG_PLTT_ID(14), sScenePal, 2 * PLTT_SIZE_4BPP) == 0;
}

// The sprites of the version banner are the only ones with 256 colors.
static bool32 BannerIsShown(void)
{
    u32 shown = 0;

    for (u32 i = 0; i < MAX_SPRITES; i++)
    {
        if (gSprites[i].inUse && !gSprites[i].invisible && gSprites[i].oam.bpp == ST_OAM_8BPP)
        {
            EXPECT_EQ(memcmp((const u8 *)OBJ_VRAM0 + gSprites[i].sheetTileStart * TILE_SIZE_4BPP, sVersionGfx, sizeof(sVersionGfx)), 0);
            shown++;
        }
    }
    EXPECT_EQ(memcmp((const u16 *)OBJ_PLTT, sVersionPal, PLTT_SIZE_4BPP), 0);
    return shown == 2;
}

static void CheckScene(void)
{
    EXPECT(BannerIsShown());
    EXPECT_EQ(memcmp((const void *)BG_CHAR_ADDR(2), sSceneGfx, sizeof(sSceneGfx)), 0);
    EXPECT_EQ(memcmp((const void *)BG_SCREEN_ADDR(26), sSceneTilemap, sizeof(sSceneTilemap)), 0);
    EXPECT(SceneHasItsColors());
}

// Runs once per frame.
static void TitleHook(void)
{
    u32 cursor, shown = GetGpuReg(REG_OFFSET_DISPCNT);
    bool32 press;

    if (sTitle.done)
        return;

    gMPlayInfo_BGM.status = 1; // The title leaves for the intro when its music ends.
    sTitle.frames++;

    if (MainMenu_TestRows(&cursor) != 0)
    {
        sTitle.done = TRUE;
        SetMainCallback2(CB2_TitleEnd);
        if (!sTitle.skip)
            EXPECT_EQ(sTitle.still, STILL_FRAMES);
        return;
    }

    if (!sTitle.skip && sTitle.still < STILL_FRAMES)
    {
        EXPECT_EQ(shown & DISPCNT_BG1_ON, 0); // The clouds.
        if (shown & DISPCNT_BG0_ON)
        {
            if (sTitle.still++ == 0)
                CheckScene();
            EXPECT(SceneHasItsColors());
        }
    }

    press = (sTitle.skip || sTitle.still == STILL_FRAMES) && (sTitle.frames & 8);
    gTestRunnerKeys = TEST_RUNNER_KEYS_ON | (press ? START_BUTTON : 0);

    if (sTitle.frames > FRAME_LIMIT)
        Test_ExitWithResult(TEST_RESULT_FAIL, SourceLine(0), ":LNo main menu, and the scene stood for %d frames", sTitle.still);
}

static void Title_Run(void *data)
{
    memset(&sTitle, 0, sizeof(sTitle));
    sTitle.skip = data != NULL;
    sTitle.saveStatus = gSaveFileStatus;
    gSaveFileStatus = SAVE_STATUS_EMPTY;
    MainMenu_TestReset();
    SetGpuReg(REG_OFFSET_DISPCNT, 0);
    ResetPaletteFade();
    EnableInterrupts(INTR_FLAG_VBLANK);
    SetMainCallback2(CB2_InitTitleScreen);
    gTestRunnerFrameHook = TitleHook;
}

static void Title_TearDown(void *data)
{
    gTestRunnerFrameHook = NULL;
    gTestRunnerKeys = 0;
    SetVBlankCallback(NULL);
}

static bool32 Title_CheckProgress(void *data)
{
    bool32 progress = sTitle.frames != sTitle.lastFrames;

    sTitle.lastFrames = sTitle.frames;
    return progress;
}

static const struct TestRunner sTitleRunner =
{
    .run = Title_Run,
    .tearDown = Title_TearDown,
    .checkProgress = Title_CheckProgress,
};

__attribute__((section(".tests"), used)) static const struct Test sTitleTest =
{
    .name = "The Sinnoh title shows its name and its scene without clouds or changing colors, and Press Start opens the main menu",
    .filename = __FILE__,
    .runner = &sTitleRunner,
    .sourceLine = __LINE__,
};

__attribute__((section(".tests"), used)) static const struct Test sTitleSkipTest =
{
    .name = "Start skips the first phases of the Sinnoh title and opens the main menu",
    .filename = __FILE__,
    .runner = &sTitleRunner,
    .data = (void *)TRUE,
    .sourceLine = __LINE__,
};

#endif // IS_DPPT
