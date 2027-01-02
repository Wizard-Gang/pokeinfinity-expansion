#include "global.h"
#include "battle.h"
#include "data.h"
#include "event_data.h"
#include "fieldmap.h"
#include "heal_location.h"
#include "item.h"
#include "load_save.h"
#include "malloc.h"
#include "new_game.h"
#include "overworld.h"
#include "pokemon.h"
#include "regions.h"
#include "save.h"
#include "script_pokemon_util.h"
#include "constants/battle_ai.h"
#include "constants/event_objects.h"
#include "constants/heal_locations.h"
#include "constants/map_groups.h"
#include "constants/opponents.h"
#include "test/test.h"

// Run with BUILD=platinum. The other games have none of these maps.
#if IS_DPPT

static const u16 sMaps[] =
{
    MAP_BRIAR_LANE,
    MAP_COPPERWICK,
    MAP_COPPERWICK_POKEMON_CENTER_1F,
    MAP_COPPERWICK_MART,
    MAP_COPPERWICK_FOUNDRY,
    MAP_COPPERWICK_HOUSE,
};

static const struct MapHeader *Map(u32 map)
{
    return Overworld_GetMapHeaderByGroupAndId(MAP_GROUP(map), MAP_NUM(map));
}

static const struct MapConnection *Way(u32 map, u32 direction)
{
    const struct MapHeader *header = Map(map);

    for (u32 i = 0; header->connections != NULL && i < header->connections->count; i++)
    {
        if (header->connections->connections[i].direction == direction)
            return &header->connections->connections[i];
    }
    return NULL;
}

static bool32 IsOpen(const struct MapHeader *map, s32 x, s32 y)
{
    const struct MapLayout *layout = map->mapLayout;

    if (x < 0 || y < 0 || x >= layout->width || y >= layout->height)
        return FALSE;
    return UNPACK_COLLISION(layout->map[y * layout->width + x]) == 0;
}

// The margin holds 7 full rows, then 7 blocks to the left and 8 to the right of each row, then 7 full rows.
static bool32 IsMarginOpen(const struct MapHeader *map, s32 x, bool32 south)
{
    const struct MapLayout *layout = map->mapLayout;
    const u16 *margin = layout->map + layout->width * layout->height;
    s32 width = layout->width + MAP_OFFSET_W;

    if (south)
        margin += width * MAP_OFFSET + MAP_OFFSET_W * layout->height;
    else
        margin += width * (MAP_OFFSET - 1);
    return UNPACK_COLLISION(margin[MAP_OFFSET + x]) == 0;
}

static void ExpectJoined(u32 south, u32 north)
{
    const struct MapHeader *southMap = Map(south), *northMap = Map(north);
    const struct MapConnection *up = Way(south, CONNECTION_NORTH), *down = Way(north, CONNECTION_SOUTH);
    u32 open = 0;

    EXPECT(up != NULL && down != NULL);
    EXPECT_EQ(Overworld_GetMapHeaderByGroupAndId(up->mapGroup, up->mapNum), northMap);
    EXPECT_EQ(Overworld_GetMapHeaderByGroupAndId(down->mapGroup, down->mapNum), southMap);
    EXPECT_EQ(up->offset, 0);
    EXPECT_EQ(down->offset, 0);
    for (s32 x = 0; x < southMap->mapLayout->width; x++)
    {
        bool32 southOpen = IsOpen(southMap, x, 0), northOpen = IsOpen(northMap, x, northMap->mapLayout->height - 1);

        EXPECT_EQ(southOpen, northOpen);
        if (southMap->mapLayout->hasMargin)
            EXPECT_EQ(IsMarginOpen(southMap, x, FALSE), northOpen);
        if (northMap->mapLayout->hasMargin)
            EXPECT_EQ(IsMarginOpen(northMap, x, TRUE), southOpen);
        open += southOpen;
    }
    EXPECT_GT(open, 0);
}

TEST("Sandgem Town, Briar Lane and Copperwick join on every open tile")
{
    ExpectJoined(MAP_SANDGEM_TOWN, MAP_BRIAR_LANE);
    ExpectJoined(MAP_BRIAR_LANE, MAP_COPPERWICK);
    EXPECT_EQ(Way(MAP_COPPERWICK, CONNECTION_NORTH), NULL);
}

TEST("Every door in Copperwick leads back and has room in front of it")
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
            EXPECT_EQ(dest->events->warps[warp->warpId].warpId, j);
            EXPECT(IsOpen(map, warp->x, warp->y + 1) || IsOpen(map, warp->x, warp->y - 1));
        }
    }
}

TEST("Nobody stands in a wall on Briar Lane or in Copperwick")
{
    for (u32 i = 0; i < ARRAY_COUNT(sMaps); i++)
    {
        const struct MapHeader *map = Map(sMaps[i]);

        for (u32 j = 0; j < map->events->objectEventCount; j++)
        {
            const struct ObjectEventTemplate *person = &map->events->objectEvents[j];

            // A nurse and a clerk stand behind their counters.
            if (person->graphicsId != OBJ_EVENT_GFX_NURSE && person->graphicsId != OBJ_EVENT_GFX_MART_EMPLOYEE)
                EXPECT(IsOpen(map, person->x, person->y));
        }
    }
}

// Test builds replace gTrainers, so read the generated teams here.
static const struct Trainer sSinnohTrainers[DIFFICULTY_COUNT][TRAINERS_COUNT] =
{
#include "../src/data/trainers_sinnoh.h"
};

TEST("The trainers on Briar Lane have teams for the first route after the lab")
{
    u32 trainer, size;

    PARAMETRIZE { trainer = TRAINER_SINNOH_YOUNGSTER_TOBIN; size = 2; }
    PARAMETRIZE { trainer = TRAINER_SINNOH_LASS_ODETTE; size = 1; }
    PARAMETRIZE { trainer = TRAINER_SINNOH_HIKER_CORWIN; size = 2; }

    EXPECT_EQ((u32)sSinnohTrainers[DIFFICULTY_NORMAL][trainer].partySize, size);
    for (u32 i = 0; i < size; i++)
    {
        EXPECT_NE((u32)sSinnohTrainers[DIFFICULTY_NORMAL][trainer].party[i].species, SPECIES_NONE);
        EXPECT_LE((u32)sSinnohTrainers[DIFFICULTY_NORMAL][trainer].party[i].lvl, 7);
    }
}

TEST("A save in Copperwick in the middle of the errand loads with the same place and progress")
{
    struct SaveBlock1 *backup;
    struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][0];
    u32 personality;

    ASSUME(gFlashMemoryPresent);
    backup = Alloc(sizeof(*backup));
    *backup = *gSaveBlock1Ptr;
    Save_ResetSaveCounters();
    NewGameInitData();
    EXPECT_EQ(VarGet(VAR_COPPERWICK_BELL_STATE), 0);
    EXPECT(!FlagGet(FLAG_HIDE_BRIAR_LANE_CLAPPER));

    ScriptGiveMon(SPECIES_TURTWIG, 8, ITEM_NONE);
    personality = GetMonData(mon, MON_DATA_PERSONALITY);
    VarSet(VAR_COPPERWICK_BELL_STATE, 1);
    FlagSet(FLAG_HIDE_BRIAR_LANE_CLAPPER);
    FlagSet(FLAG_ITEM_BRIAR_LANE_POTION);
    SetWarpDestination(MAP_GROUP(MAP_COPPERWICK), MAP_NUM(MAP_COPPERWICK), WARP_ID_NONE, 7, 10);
    WarpIntoMap();
    SetLastHealLocationWarp(HEAL_LOCATION_COPPERWICK);

    for (u32 i = 0; i < 2; i++)
    {
        SavePlayerParty();
        HandleSavingData(SAVE_NORMAL);
        memset(gSaveBlock1Ptr, 0, sizeof(*gSaveBlock1Ptr));
        ZeroPlayerPartyMons();
        EXPECT_EQ(LoadGameSave(SAVE_NORMAL), SAVE_STATUS_OK);
        LoadPlayerParty();

        EXPECT_EQ(gSaveBlock1Ptr->location.mapGroup, MAP_GROUP(MAP_COPPERWICK));
        EXPECT_EQ(gSaveBlock1Ptr->location.mapNum, MAP_NUM(MAP_COPPERWICK));
        EXPECT_EQ(gSaveBlock1Ptr->location.x, 7);
        EXPECT_EQ(gSaveBlock1Ptr->location.y, 10);
        EXPECT_EQ(GetHealLocationIndexByWarpData(&gSaveBlock1Ptr->lastHealLocation), HEAL_LOCATION_COPPERWICK);
        EXPECT_EQ(GetMonData(mon, MON_DATA_SPECIES), SPECIES_TURTWIG);
        EXPECT_EQ(GetMonData(mon, MON_DATA_PERSONALITY), personality);
        EXPECT_EQ(VarGet(VAR_COPPERWICK_BELL_STATE), 1);
        EXPECT(FlagGet(FLAG_HIDE_BRIAR_LANE_CLAPPER));
        EXPECT(FlagGet(FLAG_ITEM_BRIAR_LANE_POTION));
        EXPECT(!FlagGet(FLAG_ITEM_BRIAR_LANE_POKE_BALL));
    }

    ZeroPlayerPartyMons();
    *gSaveBlock1Ptr = *backup;
    Free(backup);
}

#endif // IS_DPPT
