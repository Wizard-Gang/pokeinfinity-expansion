#include "global.h"
#include "data.h"
#include "gpu_regs.h"
#include "load_save.h"
#include "main.h"
#include "host_platform.h"
#include "main_menu.h"
#include "malloc.h"
#include "menu.h"
#include "overworld.h"
#include "palette.h"
#include "pokemon.h"
#include "save.h"
#include "sprite.h"
#include "string_util.h"
#include "strings.h"
#include "task.h"
#include "text.h"
#include "test/test.h"
#include "test_runner.h"
#include "constants/characters.h"
#include "constants/trainers.h"

// Run with BUILD=platinum. Professor Oak or Professor Birch opens a new game in the other games.
#if IS_DPPT

static const u8 *const sSpeech[] =
{
    gText_Wren_Welcome,
    gText_ThisIsAPokemon,
    gText_Wren_MainSpeech,
    gText_Wren_AndYouAre,
    gText_Wren_BoyOrGirl,
    gText_Wren_WhatsYourName,
    gText_Wren_SoItsPlayer,
    gText_Wren_YourePlayer,
    gText_Wren_AreYouReady,
};

static const u8 sHoennWords[][11] = { _("BIRCH"), _("LITTLEROOT"), _("HOENN") };

static EWRAM_DATA struct
{
    u32 frames, lastFrames, keyboardFrames;
    MainCallback speech; // What runs the speech, outside the keyboard.
    u32 line;            // The next line of the speech.
    bool8 wren, chingling, lotad, hoenn, done;
    u16 saveStatus;
    u8 last[0x200];      // The text that the scene showed last.
    u8 expected[0x200];
} sIntro = {0};

static bool32 NamesHoenn(const u8 *text)
{
    for (; *text != EOS; text++)
    {
        for (u32 i = 0; i < ARRAY_COUNT(sHoennWords); i++)
        {
            if (StringCompareN(text, sHoennWords[i], StringLength(sHoennWords[i])) == 0)
                return TRUE;
        }
    }
    return FALSE;
}

// Whether a visible sprite uses these colors. Color 0 is transparent.
static bool32 IsShown(const u16 *palette)
{
    for (u32 i = 0; i < MAX_SPRITES; i++)
    {
        if (gSprites[i].inUse && !gSprites[i].invisible
         && memcmp(&gPlttBufferUnfaded[OBJ_PLTT_ID(gSprites[i].oam.paletteNum) + 1], palette + 1, PLTT_SIZEOF(15)) == 0)
            return TRUE;
    }
    return FALSE;
}

static void CB2_IntroEnd(void)
{
    gTestRunnerFrameHook = NULL;
    gTestRunnerKeys = 0;
    SetVBlankCallback(NULL);
    SetHBlankCallback(NULL);
    ResetTasks();
    ResetSpriteData();
    ResetPaletteFade();
    InitHeap(gHeap, HEAP_SIZE);
    gSaveFileStatus = sIntro.saveStatus;
    SetMainCallback2(CB2_TestRunner);
}

// Runs once per frame: reads what the scene shows and presses the next key.
static void IntroHook(void)
{
    static const u16 keys[] = { START_BUTTON, 0, 0, 0, A_BUTTON, 0, 0, 0 };

    if (sIntro.done)
        return;

    gTestRunnerKeys = TEST_RUNNER_KEYS_ON | keys[sIntro.frames++ % ARRAY_COUNT(keys)];
    // On the keyboard, START moves to OK. A waits for that, because it would type a letter before.
    if (sIntro.line == 6 && gMain.callback2 != sIntro.speech && ++sIntro.keyboardFrames < 120)
        gTestRunnerKeys &= ~A_BUTTON;

    if (gMain.callback2 == CB2_NewGame)
    {
        sIntro.done = TRUE;
        SetMainCallback2(CB2_IntroEnd);
        EXPECT_EQ(sIntro.line, ARRAY_COUNT(sSpeech));
        EXPECT(sIntro.wren);
        EXPECT(sIntro.chingling);
        EXPECT(!sIntro.lotad);
        EXPECT(!sIntro.hoenn);
        return;
    }

    sIntro.wren |= IsShown(GetTrainerFrontPicPalette(TRAINER_PIC_EXPERT_F));
    sIntro.chingling |= IsShown(GetMonSpritePalFromSpecies(SPECIES_CHINGLING, FALSE, FALSE));
    sIntro.lotad |= IsShown(GetMonSpritePalFromSpecies(SPECIES_LOTAD, FALSE, FALSE));

    if (StringCompare(sIntro.last, gStringVar4) != 0)
    {
        memcpy(sIntro.last, gStringVar4, sizeof(sIntro.last) - 1);
        sIntro.hoenn |= NamesHoenn(sIntro.last);
        if (sIntro.line < ARRAY_COUNT(sSpeech))
        {
            StringExpandPlaceholders(sIntro.expected, sSpeech[sIntro.line]);
            if (StringCompare(sIntro.expected, sIntro.last) == 0)
            {
                sIntro.line++;
                sIntro.speech = gMain.callback2;
            }
        }
    }

    if (sIntro.frames > 12000)
        Test_ExitWithResult(TEST_RESULT_FAIL, SourceLine(0), ":LThe speech stopped before line %d", sIntro.line);
}

static void Intro_Run(void *data)
{
    memset(&sIntro, 0, sizeof(sIntro));
    sIntro.last[0] = EOS;
    sIntro.saveStatus = gSaveFileStatus;
    gSaveFileStatus = SAVE_STATUS_EMPTY;
    gStringVar4[0] = EOS;
    gSaveBlock2Ptr->optionsTextSpeed = OPTIONS_TEXT_SPEED_FAST;
    MainMenu_TestReset();
    ResetPaletteFade();
    EnableInterrupts(INTR_FLAG_VBLANK);
    SetMainCallback2(CB2_InitMainMenu);
    gTestRunnerFrameHook = IntroHook;
}

static void Intro_TearDown(void *data)
{
    gTestRunnerFrameHook = NULL;
    gTestRunnerKeys = 0;
    SetVBlankCallback(NULL);
}

static bool32 Intro_CheckProgress(void *data)
{
    bool32 progress = sIntro.frames != sIntro.lastFrames;

    sIntro.lastFrames = sIntro.frames;
    return progress;
}

static const struct TestRunner sIntroRunner =
{
    .run = Intro_Run,
    .tearDown = Intro_TearDown,
    .checkProgress = Intro_CheckProgress,
};

__attribute__((section(".tests"), used)) static const struct Test sIntroTest =
{
    .name = "Wren opens a new Sinnoh game with a Chingling and never speaks of Hoenn",
    .filename = __FILE__,
    .runner = &sIntroRunner,
    .sourceLine = __LINE__,
};

// The widest line of a text, in the font of the speech.
static u32 WidestLine(const u8 *text)
{
    u8 line[0x80];
    u32 length = 0, widest = 0;

    for (;; text++)
    {
        if (*text != EOS && *text != CHAR_NEWLINE && *text != CHAR_PROMPT_SCROLL && *text != CHAR_PROMPT_CLEAR)
        {
            line[length++] = *text;
            continue;
        }
        line[length] = EOS;
        widest = max(widest, GetStringWidth(FONT_NORMAL, line, 0));
        length = 0;
        if (*text == EOS)
            return widest;
    }
}

TEST("The check of the Sinnoh introduction finds a word from Hoenn")
{
    EXPECT(NamesHoenn(COMPOUND_STRING("My name is BIRCH.")));
    EXPECT(!NamesHoenn(COMPOUND_STRING("I am WREN.")));
}

TEST("Every line of Wren's speech fits in its box with the widest name")
{
    static const u8 tooWide[] = _("Hi!\nWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWW\pHi!");
    const u32 boxWidth = 27 * 8;

    for (u32 i = 0; i < PLAYER_NAME_LENGTH; i++)
        gSaveBlock2Ptr->playerName[i] = CHAR_W;
    gSaveBlock2Ptr->playerName[PLAYER_NAME_LENGTH] = EOS;

    EXPECT_GT(WidestLine(tooWide), boxWidth);
    for (u32 i = 0; i < ARRAY_COUNT(sSpeech); i++)
    {
        StringExpandPlaceholders(gStringVar4, sSpeech[i]);
        EXPECT_GT(WidestLine(gStringVar4), 0);
        EXPECT_LE(WidestLine(gStringVar4), boxWidth);
    }
}

#endif // IS_DPPT
