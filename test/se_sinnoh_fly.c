#include "global.h"
#include "test/test.h"
#include "event_data.h"
#include "overworld.h"
#include "region_map.h"
#include "constants/flags.h"
#include "constants/heal_locations.h"
#include "constants/maps.h"
#include "constants/region_map_sections.h"
#include "constants/vars.h"

static void VisitMap(u16 map, s16 x, s16 y)
{
    gSaveBlock1Ptr->location.mapGroup = MAP_GROUP(map);
    gSaveBlock1Ptr->location.mapNum = MAP_NUM(map);
    gSaveBlock1Ptr->pos.x = x;
    gSaveBlock1Ptr->pos.y = y;
    gMapHeader = *Overworld_GetMapHeaderByGroupAndId(MAP_GROUP(map), MAP_NUM(map));
    SE_SetSinnohVisitedFlag();
}

static u32 LeagueFlyDestination(void)
{
    struct RegionMap regionMap = { .mapSecId = MAPSEC_POKEMON_LEAGUE_SINNOH };
    return FilterFlyDestination(&regionMap);
}

TEST("SE Sinnoh Fly: visiting the south League entrance cannot skip Victory Road")
{
    VisitMap(MAP_POKMON_LEAGUE_SINNOH, 11, 59);
    EXPECT(FlagGet(FLAG_SE_VISITED_POKEMON_LEAGUE_SINNOH));
    EXPECT(!FlagGet(FLAG_SE_VISITED_SINNOH_LEAGUE_NORTH));
    EXPECT_EQ(LeagueFlyDestination(), HEAL_LOCATION_POKEMON_LEAGUE_SOUTH_POKEMON_CENTER_1F_SINNOH);
    VisitMap(MAP_POKEMON_LEAGUE_SOUTH_POKEMON_CENTER_1F_SINNOH, 7, 7);
    EXPECT_EQ(LeagueFlyDestination(), HEAL_LOCATION_POKEMON_LEAGUE_SOUTH_POKEMON_CENTER_1F_SINNOH);
    // The north exit of Victory Road opens onto the same exterior map.
    VisitMap(MAP_POKMON_LEAGUE_SINNOH, 23, 41);
    EXPECT(FlagGet(FLAG_SE_VISITED_SINNOH_LEAGUE_NORTH));
    VisitMap(MAP_SUNYSHORE_CITY_SINNOH, 32, 43);
    EXPECT_EQ(LeagueFlyDestination(), HEAL_LOCATION_POKEMON_LEAGUE_NORTH_SINNOH);
}

TEST("SE Sinnoh Fly: the old south healing point is not evidence of reaching the north")
{
    FlagSet(FLAG_SE_VISITED_POKEMON_LEAGUE_SINNOH);
    SetLastHealLocationWarp(HEAL_LOCATION_POKEMON_LEAGUE_SOUTH_POKEMON_CENTER_1F_SINNOH);
    VisitMap(MAP_SUNYSHORE_CITY_SINNOH, 32, 43);
    EXPECT(!FlagGet(FLAG_SE_VISITED_SINNOH_LEAGUE_NORTH));
    EXPECT_EQ(LeagueFlyDestination(), HEAL_LOCATION_POKEMON_LEAGUE_SOUTH_POKEMON_CENTER_1F_SINNOH);
}

TEST("SE Sinnoh Fly: restore north destination for an old save that reached the League")
{
    SetLastHealLocationWarp(HEAL_LOCATION_POKEMON_LEAGUE_NORTH_SINNOH);
    VarSet(VAR_SE_HEAL_SINNOH, HEAL_LOCATION_NONE); // legacy save relying on the warp
    VisitMap(MAP_SUNYSHORE_CITY_SINNOH, 32, 43);
    EXPECT(FlagGet(FLAG_SE_VISITED_SINNOH_LEAGUE_NORTH));
    SetLastHealLocationWarp(HEAL_LOCATION_SUNYSHORE_CITY_SINNOH);
    EXPECT_EQ(LeagueFlyDestination(), HEAL_LOCATION_POKEMON_LEAGUE_NORTH_SINNOH);
}
