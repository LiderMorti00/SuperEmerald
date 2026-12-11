#include "global.h"
#include "test/test.h"
#include "event_data.h"
#include "fieldmap.h"
#include "metatile_behavior.h"
#include "overworld.h"
#include "random.h"
#include "sinnoh_specials.h"
#include "wild_encounter.h"
#include "constants/flags.h"
#include "constants/maps.h"
#include "constants/species.h"
#include "constants/vars.h"

static void SetMap(u16 map)
{
    gSaveBlock1Ptr->location.mapGroup = MAP_GROUP(map);
    gSaveBlock1Ptr->location.mapNum = MAP_NUM(map);
    gMapHeader = *Overworld_GetMapHeaderByGroupAndId(MAP_GROUP(map), MAP_NUM(map));
}

TEST("SE Great Marsh: the binoculars show a species in the active land encounter table")
{
    SetMap(MAP_GREAT_MARSH_SINNOH);
    u16 header = GetCurrentMapWildMonHeaderId();
    enum TimeOfDay time = GetTimeOfDayForEncounters(header, WILD_AREA_LAND);
    const struct WildPokemonInfo *land = gWildMonHeaders[header].encounterTypes[time].landMonsInfo;

    SetMap(MAP_PASTORIA_CITY_GREAT_MARSH_GATE_SINNOH);
    for (u32 day = 0; day < NUM_LAND_MONS_ENCOUNTER_SLOTS; day++)
    {
        VarSet(VAR_DAYS, day);
        u16 shown = SinnohMarshBinoculars();
        u32 slot;
        EXPECT_NE(shown, SPECIES_NONE);
        for (slot = 0; slot < NUM_LAND_MONS_ENCOUNTER_SLOTS; slot++)
        {
            if (land->wildPokemon[slot].species == shown)
                break;
        }
        EXPECT_LT(slot, NUM_LAND_MONS_ENCOUNTER_SLOTS);
    }
}

TEST("SE Trophy Garden: yesterday's announced species stops overriding the wild table")
{
    SetMap(MAP_TROPHY_GARDEN_SINNOH);
    VarSet(VAR_SN_TROPHY_SPECIES, SPECIES_EEVEE);
    FlagSet(FLAG_DAILY_SN_TROPHY);
    SeedRng(12);
    bool32 seen = FALSE;
    for (u32 i = 0; i < 32; i++)
        seen |= SinnohTrophyGardenOverride() == SPECIES_EEVEE;
    EXPECT(seen);

    FlagClear(FLAG_DAILY_SN_TROPHY);
    SeedRng(12);
    for (u32 i = 0; i < 32; i++)
        EXPECT_EQ(SinnohTrophyGardenOverride(), SPECIES_NONE);
}

TEST("SE fishing: a map without an encounter header is rejected before resolving its time slot")
{
    SetMap(MAP_LITTLEROOT_TOWN_BRENDANS_HOUSE_1F);
    EXPECT_EQ(GetCurrentMapWildMonHeaderId(), HEADER_NONE);
    EXPECT(!DoesCurrentMapHaveFishingMons());
    EXPECT_EQ(GetTimeOfDayForEncounters(HEADER_NONE, WILD_AREA_FISHING), TIME_OF_DAY_DEFAULT);
}

TEST("SE Sweet Scent: empty tall-grass encounters do not start a battle in Violet City")
{
    const u32 x = 26, y = 10;
    SetMap(MAP_VIOLET_CITY_HNS);
    gBackupMapLayout = (struct BackupMapLayout) {
        .width = gMapHeader.mapLayout->width + MAP_OFFSET_W,
        .height = gMapHeader.mapLayout->height + MAP_OFFSET_H,
        .map = sBackupMapData,
    };
    MapGridSetMetatileEntryAt(x + MAP_OFFSET, y + MAP_OFFSET, gMapHeader.mapLayout->map[x + y * gMapHeader.mapLayout->width]);
    gPlayerAvatar.objectEventId = 0;
    gObjectEvents[0].currentCoords.x = x + MAP_OFFSET;
    gObjectEvents[0].currentCoords.y = y + MAP_OFFSET;
    EXPECT(MetatileBehavior_IsLandWildEncounter(MapGridGetMetatileBehaviorAt(x + MAP_OFFSET, y + MAP_OFFSET)));
    EXPECT(!SweetScentWildEncounter());
}

TEST("SE wild encounters: a missing habitat table cannot generate an opponent")
{
    EXPECT(!TryGenerateWildMon(NULL, WILD_AREA_LAND, 0));
}
