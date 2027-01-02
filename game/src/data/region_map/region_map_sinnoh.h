// The original map of the Sinnoh build. region_map_johto.h includes it in that build only.
// Both screens use the same tiles and colors. Each has its own form of the tilemap.
static const u16 ALIGNED(4) sRegionMapSinnoh_Pal[] = INCGFX_U16("graphics/pokenav/region_map/map_sinnoh.pal", ".gbapal");
static const u32 sRegionMapSinnoh_Gfx[] = INCGFX_U32("graphics/pokenav/region_map/map_sinnoh.png", ".8bpp.smol");
static const u32 sRegionMapSinnoh_Tilemap[] = INCGFX_U32("graphics/pokenav/region_map/map_sinnoh.bin", ".smolTM");
static const u32 sPokedexAreaMapSinnoh_Tilemap[] = INCGFX_U32("graphics/pokedex/region_map_sinnoh.bin", ".smolTM");

// Every place is a rectangle, so region_map_sections.json holds all squares and there is no second table.
static mapsec_u16_t GetSinnohMapSecIdAt(u32 x, u32 y)
{
    for (u32 section = MAPSEC_TWINLEAF_TOWN; section < MAPSEC_NONE; section++)
    {
        const struct RegionMapLocation *place = &gRegionMapEntries[section];

        if (x >= place->x && x < place->x + place->width && y >= place->y && y < place->y + place->height)
            return section;
    }
    return MAPSEC_NONE;
}

#define REGION_MAP_HOME REGION_MAP_SINNOH
#define HOME_REGION_MAP_SECTION(x, y) GetSinnohMapSecIdAt(x, y)
#define HOME_REGION_MAP_INFO                                    \
    [REGION_MAP_SINNOH] =                                       \
    {                                                           \
        .dexMapPalette = sRegionMapSinnoh_Pal,                  \
        .dexMapGfx = sRegionMapSinnoh_Gfx,                      \
        .dexMapTilemap = sPokedexAreaMapSinnoh_Tilemap,         \
        .dexMapPaletteSize = sizeof(sRegionMapSinnoh_Pal),      \
        .regionMapPalette = sRegionMapSinnoh_Pal,               \
        .regionMapGfx = sRegionMapSinnoh_Gfx,                   \
        .regionMapTilemap = sRegionMapSinnoh_Tilemap,           \
    },
