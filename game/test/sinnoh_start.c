#include "global.h"
#include "battle.h"
#include "battle_setup.h"
#include "data.h"
#include "event_data.h"
#include "fieldmap.h"
#include "heal_location.h"
#include "load_save.h"
#include "main.h"
#include "malloc.h"
#include "new_game.h"
#include "overworld.h"
#include "pokemon.h"
#include "regions.h"
#include "save.h"
#include "script_pokemon_util.h"
#include "starter_choose.h"
#include "string_util.h"
#include "task.h"
#include "constants/battle.h"
#include "constants/battle_ai.h"
#include "constants/heal_locations.h"
#include "constants/map_groups.h"
#include "constants/opponents.h"
#include "test/test.h"

// Run with BUILD=platinum. The other games have none of these maps.
#if IS_DPPT

static const u16 sMaps[] =
{
    MAP_TWINLEAF_TOWN,
    MAP_TWINLEAF_TOWN_PLAYERS_HOUSE_1F,
    MAP_TWINLEAF_TOWN_PLAYERS_HOUSE_2F,
    MAP_TWINLEAF_TOWN_RIVALS_HOUSE_1F,
    MAP_TWINLEAF_TOWN_RIVALS_HOUSE_2F,
    MAP_TWINLEAF_TOWN_HOUSE1,
    MAP_TWINLEAF_TOWN_HOUSE2,
    MAP_ROUTE201,
    MAP_VERITY_LAKEFRONT,
    MAP_LAKE_VERITY,
    MAP_SANDGEM_TOWN,
    MAP_SANDGEM_TOWN_LAB,
    MAP_SANDGEM_TOWN_MART,
    MAP_SANDGEM_TOWN_POKEMON_CENTER_1F,
    MAP_SANDGEM_TOWN_ASSISTANTS_HOUSE_1F,
    MAP_SANDGEM_TOWN_ASSISTANTS_HOUSE_2F,
    MAP_SANDGEM_TOWN_HOUSE,
};

static const struct MapHeader *Map(u32 map)
{
    return Overworld_GetMapHeaderByGroupAndId(MAP_GROUP(map), MAP_NUM(map));
}

static const struct MapHeader *MapIn(u32 map, u32 direction)
{
    const struct MapHeader *header = Map(map);

    for (u32 i = 0; header->connections != NULL && i < header->connections->count; i++)
    {
        const struct MapConnection *connection = &header->connections->connections[i];

        if (connection->direction == direction)
            return Overworld_GetMapHeaderByGroupAndId(connection->mapGroup, connection->mapNum);
    }
    return NULL;
}

static bool32 IsWall(const struct MapHeader *map, s32 x, s32 y)
{
    const struct MapLayout *layout = map->mapLayout;

    if (x < 0 || y < 0 || x >= layout->width || y >= layout->height)
        return TRUE;
    return UNPACK_COLLISION(layout->map[y * layout->width + x]) != 0;
}

static bool32 IsLocation(struct WarpData *warp, u32 map, s32 x, s32 y)
{
    return warp->mapGroup == MAP_GROUP(map) && warp->mapNum == MAP_NUM(map) && warp->x == x && warp->y == y;
}

static bool32 HasTrigger(const struct MapHeader *map, u32 x, u32 y, u32 var, u32 value)
{
    for (u32 i = 0; i < map->events->coordEventCount; i++)
    {
        const struct CoordEvent *event = &map->events->coordEvents[i];

        if (event->x == x && event->y == y && event->trigger == var && event->index == value)
            return TRUE;
    }
    return FALSE;
}

TEST("A new Sinnoh game starts in the bedroom in Twinleaf Town with no story behind it")
{
    NewGameInitData();

    EXPECT(IsLocation(&gSaveBlock1Ptr->location, MAP_TWINLEAF_TOWN_PLAYERS_HOUSE_2F, 3, 6));
    EXPECT_EQ(GetHealLocationIndexByWarpData(&gSaveBlock1Ptr->lastHealLocation), HEAL_LOCATION_TWINLEAF_TOWN);
    EXPECT(IsLastHealLocationPlayerHouse());
    EXPECT_EQ(VarGet(VAR_TWINLEAF_BEDROOM_STATE), 0);
    EXPECT_EQ(VarGet(VAR_ROUTE201_STATE), 0);
    EXPECT_EQ(VarGet(VAR_SANDGEM_TOWN_STATE), 0);
    EXPECT(!FlagGet(FLAG_SYS_POKEMON_GET));
    EXPECT(!FlagGet(FLAG_SYS_POKEDEX_GET));
    EXPECT_EQ(CalculatePlayerPartyCount(), 0);
}

TEST("Every door from Twinleaf Town to Sandgem Town leads back and can be walked through")
{
    for (u32 i = 0; i < ARRAY_COUNT(sMaps); i++)
    {
        const struct MapHeader *map = Map(sMaps[i]);

        EXPECT_EQ(GetRegionForSectionId(map->regionMapSectionId), REGION_SINNOH);
        for (u32 j = 0; j < map->events->warpCount; j++)
        {
            const struct WarpEvent *warp = &map->events->warps[j];
            const struct MapHeader *dest = Overworld_GetMapHeaderByGroupAndId(warp->mapGroup, warp->mapNum);

            EXPECT_LT(warp->warpId, dest->events->warpCount);
            EXPECT_EQ(Overworld_GetMapHeaderByGroupAndId(dest->events->warps[warp->warpId].mapGroup, dest->events->warps[warp->warpId].mapNum), map);
            EXPECT(!IsWall(map, warp->x, warp->y));
            EXPECT(!IsWall(map, warp->x, warp->y + 1) || !IsWall(map, warp->x, warp->y - 1)
                || !IsWall(map, warp->x + 1, warp->y) || !IsWall(map, warp->x - 1, warp->y));
        }
    }
}

TEST("The ways from Twinleaf Town to Sandgem Town join in both directions")
{
    EXPECT_EQ(MapIn(MAP_TWINLEAF_TOWN, CONNECTION_NORTH), Map(MAP_ROUTE201));
    EXPECT_EQ(MapIn(MAP_ROUTE201, CONNECTION_SOUTH), Map(MAP_TWINLEAF_TOWN));
    EXPECT_EQ(MapIn(MAP_ROUTE201, CONNECTION_WEST), Map(MAP_VERITY_LAKEFRONT));
    EXPECT_EQ(MapIn(MAP_VERITY_LAKEFRONT, CONNECTION_EAST), Map(MAP_ROUTE201));
    EXPECT_EQ(MapIn(MAP_ROUTE201, CONNECTION_EAST), Map(MAP_SANDGEM_TOWN));
    EXPECT_EQ(MapIn(MAP_SANDGEM_TOWN, CONNECTION_WEST), Map(MAP_ROUTE201));
}

TEST("Sandgem Town leads north to Briar Lane, and the way to Route 219 stays closed")
{
    EXPECT_EQ(MapIn(MAP_SANDGEM_TOWN, CONNECTION_NORTH), Map(MAP_BRIAR_LANE));
    EXPECT_EQ(MapIn(MAP_SANDGEM_TOWN, CONNECTION_SOUTH), NULL);
    EXPECT_EQ(MapIn(MAP_SANDGEM_TOWN, CONNECTION_EAST), NULL);
}

TEST("Nobody leaves Twinleaf Town or passes the lake before the story allows it")
{
    const struct MapHeader *town = Map(MAP_TWINLEAF_TOWN), *route = Map(MAP_ROUTE201);
    s32 width = route->mapLayout->width, height = route->mapLayout->height;
    u32 open = 0;
    bool8 *reached;
    bool32 changed;

    NewGameInitData();
    EXPECT_EQ(VarGet(VAR_TWINLEAF_TOWN_EXIT_STATE), 1);

    for (s32 x = 0; x < town->mapLayout->width; x++)
    {
        if (IsWall(town, x, 3))
            continue;
        open++;
        EXPECT(HasTrigger(town, x, 3, VAR_TWINLEAF_TOWN_EXIT_STATE, 1));
    }
    EXPECT_GT(open, 0);

    // Walk from the grass where the professor was to every place that no scene turns away from.
    reached = AllocZeroed(width * height);
    reached[24 * width + 14] = TRUE;
    do
    {
        changed = FALSE;
        for (s32 i = 0; i < width * height; i++)
        {
            s32 x = i % width, y = i / width;

            if (reached[i] || IsWall(route, x, y) || HasTrigger(route, x, y, VAR_ROUTE201_STATE, 3))
                continue;
            if ((x > 0 && reached[i - 1]) || (x < width - 1 && reached[i + 1])
                || (y > 0 && reached[i - width]) || (y < height - 1 && reached[i + width]))
                reached[i] = changed = TRUE;
        }
    } while (changed);
    EXPECT(reached[20 * width]); // The way to the lake
    for (s32 y = 0; y < height; y++)
        EXPECT(!reached[y * width + width - 1]); // The way to Sandgem Town
    Free(reached);
}

TEST("Rowan's briefcase holds Turtwig, Chimchar and Piplup")
{
    EXPECT_EQ(GetStarterPokemon(0), SPECIES_TURTWIG);
    EXPECT_EQ(GetStarterPokemon(1), SPECIES_CHIMCHAR);
    EXPECT_EQ(GetStarterPokemon(2), SPECIES_PIPLUP);
}

// Test builds replace gTrainers, so read the generated teams here.
static const struct Trainer sSinnohTrainers[DIFFICULTY_COUNT][TRAINERS_COUNT] =
{
#include "../src/data/trainers_sinnoh.h"
};

TEST("Barry has the starter that his battle is named after")
{
    u32 trainer, species;

    PARAMETRIZE { trainer = TRAINER_SINNOH_RIVAL_TURTWIG; species = SPECIES_TURTWIG; }
    PARAMETRIZE { trainer = TRAINER_SINNOH_RIVAL_CHIMCHAR; species = SPECIES_CHIMCHAR; }
    PARAMETRIZE { trainer = TRAINER_SINNOH_RIVAL_PIPLUP; species = SPECIES_PIPLUP; }

    EXPECT_EQ((u32)sSinnohTrainers[DIFFICULTY_NORMAL][trainer].partySize, 1);
    EXPECT_EQ((u32)sSinnohTrainers[DIFFICULTY_NORMAL][trainer].party[0].species, species);
    EXPECT_EQ((u32)sSinnohTrainers[DIFFICULTY_NORMAL][trainer].party[0].lvl, 5);
}

TEST("A lost battle against Barry heals the party and goes on with the scene")
{
    struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][0];
    u32 outcome, hp = 0;
    TrainerBattleParameter backup = gTrainerBattleParameter;
    u32 battleTypeFlags = gBattleTypeFlags;
    MainCallback savedCallback = gMain.savedCallback, callback2 = gMain.callback2;

    PARAMETRIZE { outcome = B_OUTCOME_LOST; }
    PARAMETRIZE { outcome = B_OUTCOME_WON; }

    ZeroPlayerPartyMons();
    ScriptGiveMon(SPECIES_TURTWIG, 5, ITEM_NONE);
    memset(&gTrainerBattleParameter, 0, sizeof(gTrainerBattleParameter));
    TRAINER_BATTLE_PARAM.opponentA = TRAINER_SINNOH_RIVAL_CHIMCHAR;
    TRAINER_BATTLE_PARAM.earlyRival = TRUE;
    TRAINER_BATTLE_PARAM.rivalBattleFlags = RIVAL_BATTLE_HEAL_AFTER;

    BattleSetup_StartTrainerBattle();
    ResetTasks();
    EXPECT(!(gBattleTypeFlags & BATTLE_TYPE_FIRST_BATTLE)); // Nobody interrupts with a lesson.

    if (outcome == B_OUTCOME_LOST)
        SetMonData(mon, MON_DATA_HP, &hp);
    gBattleOutcome = outcome;
    gMain.savedCallback();
    EXPECT_EQ(gMain.callback2, CB2_ReturnToFieldContinueScriptPlayMapMusic);
    EXPECT_EQ(gSpecialVar_Result, outcome == B_OUTCOME_LOST);
    EXPECT_EQ(GetMonData(mon, MON_DATA_HP), GetMonData(mon, MON_DATA_MAX_HP));

    ClearTrainerFlag(TRAINER_SINNOH_RIVAL_CHIMCHAR);
    ZeroPlayerPartyMons();
    gTrainerBattleParameter = backup;
    gBattleTypeFlags = battleTypeFlags;
    gBattleOutcome = 0;
    gMain.savedCallback = savedCallback;
    SetMainCallback2(callback2);
}

TEST("A save in Sandgem Town loads with the same place, Piplup and progress")
{
    struct SaveBlock1 *backup;
    struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][0];
    u32 personality;

    ASSUME(gFlashMemoryPresent);
    backup = Alloc(sizeof(*backup));
    *backup = *gSaveBlock1Ptr;
    Save_ResetSaveCounters();
    NewGameInitData();

    ScriptGiveMon(SPECIES_PIPLUP, 5, ITEM_NONE);
    personality = GetMonData(mon, MON_DATA_PERSONALITY);
    FlagSet(FLAG_SYS_POKEMON_GET);
    FlagSet(FLAG_SYS_POKEDEX_GET);
    FlagSet(FLAG_RECEIVED_RUNNING_SHOES);
    FlagSet(FLAG_RECEIVED_RIVALS_PARCEL);
    VarSet(VAR_TWINLEAF_BEDROOM_STATE, 1);
    VarSet(VAR_TWINLEAF_HOME_STATE, 6);
    VarSet(VAR_TWINLEAF_TOWN_EXIT_STATE, 2);
    VarSet(VAR_ROUTE201_STATE, 4);
    VarSet(VAR_VERITY_LAKEFRONT_STATE, 1);
    VarSet(VAR_SANDGEM_TOWN_STATE, 2);
    SetWarpDestination(MAP_GROUP(MAP_SANDGEM_TOWN), MAP_NUM(MAP_SANDGEM_TOWN), WARP_ID_NONE, 17, 11);
    WarpIntoMap();
    SetLastHealLocationWarp(HEAL_LOCATION_SANDGEM_TOWN);

    for (u32 i = 0; i < 2; i++)
    {
        SavePlayerParty();
        HandleSavingData(SAVE_NORMAL);
        memset(gSaveBlock1Ptr, 0, sizeof(*gSaveBlock1Ptr));
        ZeroPlayerPartyMons();
        EXPECT_EQ(LoadGameSave(SAVE_NORMAL), SAVE_STATUS_OK);
        LoadPlayerParty();

        EXPECT(IsLocation(&gSaveBlock1Ptr->location, MAP_SANDGEM_TOWN, 17, 11));
        EXPECT_EQ(GetHealLocationIndexByWarpData(&gSaveBlock1Ptr->lastHealLocation), HEAL_LOCATION_SANDGEM_TOWN);
        EXPECT_EQ(CalculatePlayerPartyCount(), 1);
        EXPECT_EQ(GetMonData(mon, MON_DATA_SPECIES), SPECIES_PIPLUP);
        EXPECT_EQ(GetMonData(mon, MON_DATA_LEVEL), 5);
        EXPECT_EQ(GetMonData(mon, MON_DATA_PERSONALITY), personality);
        EXPECT(FlagGet(FLAG_SYS_POKEMON_GET));
        EXPECT(FlagGet(FLAG_SYS_POKEDEX_GET));
        EXPECT(FlagGet(FLAG_RECEIVED_RUNNING_SHOES));
        EXPECT(FlagGet(FLAG_RECEIVED_RIVALS_PARCEL));
        EXPECT_EQ(VarGet(VAR_TWINLEAF_BEDROOM_STATE), 1);
        EXPECT_EQ(VarGet(VAR_TWINLEAF_HOME_STATE), 6);
        EXPECT_EQ(VarGet(VAR_TWINLEAF_TOWN_EXIT_STATE), 2);
        EXPECT_EQ(VarGet(VAR_ROUTE201_STATE), 4);
        EXPECT_EQ(VarGet(VAR_VERITY_LAKEFRONT_STATE), 1);
        EXPECT_EQ(VarGet(VAR_SANDGEM_TOWN_STATE), 2);
    }

    ZeroPlayerPartyMons();
    *gSaveBlock1Ptr = *backup;
    Free(backup);
}

#endif // IS_DPPT
