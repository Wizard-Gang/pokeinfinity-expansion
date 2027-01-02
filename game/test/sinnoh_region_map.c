#include "global.h"
#include "fieldmap.h"
#include "malloc.h"
#include "overworld.h"
#include "pokedex_area_screen.h"
#include "region_map.h"
#include "constants/map_groups.h"
#include "constants/region_map_sections.h"
#include "test/test.h"

// Run with BUILD=platinum. The other games have no Sinnoh map.
#if IS_DPPT

// The squares of the region map, without the frame around them.
#define FIRST_X 1
#define FIRST_Y 2
#define WIDTH   28
#define HEIGHT  15

static void StandIn(u32 map, s32 x, s32 y)
{
    gSaveBlock1Ptr->location.mapGroup = MAP_GROUP(map);
    gSaveBlock1Ptr->location.mapNum = MAP_NUM(map);
    gSaveBlock1Ptr->pos.x = x;
    gSaveBlock1Ptr->pos.y = y;
    gMapHeader = *Overworld_GetMapHeaderByGroupAndId(MAP_GROUP(map), MAP_NUM(map));
}

TEST("Every place of Sinnoh uses the Sinnoh map")
{
    u32 map;

    PARAMETRIZE { map = MAP_TWINLEAF_TOWN; }
    PARAMETRIZE { map = MAP_ROUTE201; }
    PARAMETRIZE { map = MAP_LAKE_VERITY; }
    PARAMETRIZE { map = MAP_SANDGEM_TOWN_LAB; }

    EXPECT_EQ((u32)GetRegionMapType(Overworld_GetMapHeaderByGroupAndId(MAP_GROUP(map), MAP_NUM(map))->regionMapSectionId), REGION_MAP_SINNOH);
    EXPECT(gRegionMapInfos[REGION_MAP_SINNOH].regionMapGfx != NULL);
    EXPECT(gRegionMapInfos[REGION_MAP_SINNOH].dexMapGfx != NULL);
}

TEST("Every named place of Sinnoh covers exactly its squares of the map")
{
    struct MapHeader backup = gMapHeader;

    gMapHeader.regionMapSectionId = MAPSEC_TWINLEAF_TOWN;
    for (u32 section = MAPSEC_TWINLEAF_TOWN; section < MAPSEC_NONE; section++)
    {
        const struct RegionMapLocation *place = &gRegionMapEntries[section];
        u32 left = WIDTH, top = HEIGHT, right = 0, bottom = 0, squares = 0;

        for (u32 y = 0; y < HEIGHT; y++)
        {
            for (u32 x = 0; x < WIDTH; x++)
            {
                if (GetRegionMapSecIdAt(FIRST_X + x, FIRST_Y + y) != section)
                    continue;
                squares++;
                left = min(left, x);
                top = min(top, y);
                right = max(right, x);
                bottom = max(bottom, y);
            }
        }
        EXPECT_NE(squares, 0);
        EXPECT_EQ((u32)place->x, left);
        EXPECT_EQ((u32)place->y, top);
        EXPECT_EQ((u32)place->width, right - left + 1);
        EXPECT_EQ((u32)place->height, bottom - top + 1);
        EXPECT_EQ(place->width * place->height, squares);
    }
    gMapHeader = backup;
}

TEST("The icon stands on the player's square of the Sinnoh map")
{
    struct MapHeader backup = gMapHeader;
    struct SaveBlock1 *save = Alloc(sizeof(*save));
    struct RegionMap *regionMap = AllocZeroed(sizeof(*regionMap));
    u32 map, outside, x, y, squareX, squareY, section;

    *save = *gSaveBlock1Ptr;
    outside = MAP_UNDEFINED;
    PARAMETRIZE { map = MAP_TWINLEAF_TOWN; x = 5; y = 5; squareX = 5; squareY = 13; section = MAPSEC_TWINLEAF_TOWN; }
    PARAMETRIZE { map = MAP_ROUTE201; x = 0; y = 5; squareX = 5; squareY = 12; section = MAPSEC_ROUTE_201; }
    PARAMETRIZE { map = MAP_ROUTE201; x = 999; y = 5; squareX = 7; squareY = 12; section = MAPSEC_ROUTE_201; }
    PARAMETRIZE { map = MAP_VERITY_LAKEFRONT; x = 5; y = 5; squareX = 4; squareY = 12; section = MAPSEC_VERITY_LAKEFRONT; }
    PARAMETRIZE { map = MAP_LAKE_VERITY; x = 5; y = 5; squareX = 3; squareY = 12; section = MAPSEC_LAKE_VERITY; }
    PARAMETRIZE { map = MAP_SANDGEM_TOWN_MART; outside = MAP_SANDGEM_TOWN; x = 5; y = 5; squareX = 8; squareY = 12; section = MAPSEC_SANDGEM_TOWN; }

    StandIn(map, x, y);
    if (x == 999)
        gSaveBlock1Ptr->pos.x = gMapHeader.mapLayout->width - 1;
    if (y == 999)
        gSaveBlock1Ptr->pos.y = gMapHeader.mapLayout->height - 1;
    if (outside != MAP_UNDEFINED)
    {
        gSaveBlock1Ptr->escapeWarp.mapGroup = MAP_GROUP(outside);
        gSaveBlock1Ptr->escapeWarp.mapNum = MAP_NUM(outside);
        gSaveBlock1Ptr->escapeWarp.x = 30;
        gSaveBlock1Ptr->escapeWarp.y = 10;
    }
    ShowRegionMapForPokedexAreaScreen(regionMap);

    EXPECT_EQ(regionMap->playerIconSpritePosX, FIRST_X + squareX);
    EXPECT_EQ(regionMap->playerIconSpritePosY, FIRST_Y + squareY);
    EXPECT_EQ((u32)GetRegionMapSecIdAt(regionMap->playerIconSpritePosX, regionMap->playerIconSpritePosY), section);

    *gSaveBlock1Ptr = *save;
    gMapHeader = backup;
    Free(regionMap);
    Free(save);
}

TEST("The Pokédex shows where Sinnoh's Pokémon live")
{
    struct MapHeader backup = gMapHeader;
    struct TestPokedexAreas areas;
    u32 species, routes, markers, route, marker;

    route = marker = MAPSEC_NONE;
    PARAMETRIZE { species = SPECIES_KRICKETOT; routes = 1; markers = 0; route = MAPSEC_ROUTE_201; }
    PARAMETRIZE { species = SPECIES_STARLY; routes = 1; markers = 1; route = MAPSEC_ROUTE_201; marker = MAPSEC_LAKE_VERITY; }
    PARAMETRIZE { species = SPECIES_TREECKO; routes = 0; markers = 0; }

    gMapHeader.regionMapSectionId = MAPSEC_TWINLEAF_TOWN;
    TestFindMapsWithMon(species, &areas);
    EXPECT_EQ(areas.numRoutes, routes);
    EXPECT_EQ(areas.numMarkers, markers);
    EXPECT_EQ((u32)areas.route, route);
    EXPECT_EQ((u32)areas.marker, marker);

    gMapHeader = backup;
}

#endif // IS_DPPT
