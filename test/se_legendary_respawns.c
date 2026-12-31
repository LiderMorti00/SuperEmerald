#include "global.h"
#include "test/test.h"
#include "event_data.h"
#include "overworld.h"
#include "constants/maps.h"
#include "constants/vars.h"
#include "pokedex.h"
#include "pokemon.h"
#include "constants/flags.h"
#include "constants/species.h"

void SeRespawnDefeatedLegendaries(void);
void SE_LetLastTalkedLegendReturn(void);

static const struct
{
    u16 species;
    u16 done;
    u16 hide;
} sSinnohEncounters[] = {
    { SPECIES_DIALGA,    FLAG_SN_DONE_DIALGA,    FLAG_SN_HIDE_DIALGA },
    { SPECIES_PALKIA,    FLAG_SN_DONE_PALKIA,    FLAG_SN_HIDE_PALKIA },
    { SPECIES_ROTOM,     FLAG_SN_DONE_ROTOM,     0 },
    { SPECIES_SPIRITOMB, FLAG_SN_DONE_SPIRITOMB, 0 },
};

TEST("SE hall of fame: restore uncaught Sinnoh encounters from an old save")
{
    for (u32 i = 0; i < ARRAY_COUNT(sSinnohEncounters); i++)
    {
        // The DONE flag is set both on capture and on knockout. Simulate an
        // earlier save with a defeated encounter and no registered capture.
        FlagSet(sSinnohEncounters[i].done);
        if (sSinnohEncounters[i].hide != 0)
            FlagSet(sSinnohEncounters[i].hide);
        EXPECT(!GetSetPokedexFlag(SpeciesToNationalPokedexNum(sSinnohEncounters[i].species), FLAG_GET_CAUGHT));
    }

    SeRespawnDefeatedLegendaries();
    SeRespawnDefeatedLegendaries(); // repeat league clears are harmless

    for (u32 i = 0; i < ARRAY_COUNT(sSinnohEncounters); i++)
    {
        EXPECT(!FlagGet(sSinnohEncounters[i].done));
        if (sSinnohEncounters[i].hide != 0)
            EXPECT(!FlagGet(sSinnohEncounters[i].hide));
    }
}

TEST("SE hall of fame: do not respawn captures even if no longer in the party")
{
    ZeroPlayerPartyMons();
    for (u32 i = 0; i < ARRAY_COUNT(sSinnohEncounters); i++)
    {
        // The Pokédex retains a catch after the Pokémon has been traded or
        // released. The encounter must stay completed even on such saves.
        GetSetPokedexFlag(SpeciesToNationalPokedexNum(sSinnohEncounters[i].species), FLAG_SET_CAUGHT);
        FlagSet(sSinnohEncounters[i].done);
        if (sSinnohEncounters[i].hide != 0)
            FlagSet(sSinnohEncounters[i].hide);
    }

    SeRespawnDefeatedLegendaries();
    for (u32 i = 0; i < ARRAY_COUNT(sSinnohEncounters); i++)
    {
        EXPECT(FlagGet(sSinnohEncounters[i].done));
        if (sSinnohEncounters[i].hide != 0)
            EXPECT(FlagGet(sSinnohEncounters[i].hide));
        EXPECT(GetSetPokedexFlag(SpeciesToNationalPokedexNum(sSinnohEncounters[i].species), FLAG_GET_CAUGHT));
    }
}

static void LoadLegendMap(u16 map)
{
    gSaveBlock1Ptr->location.mapGroup = MAP_GROUP(map);
    gSaveBlock1Ptr->location.mapNum = MAP_NUM(map);
    gMapHeader = *Overworld_GetMapHeaderByGroupAndId(MAP_GROUP(map), MAP_NUM(map));
    LoadObjEventTemplatesFromHeader();
}

TEST("SE Southern Island: recover the other encounter after catching the Hoenn roamer")
{
    u16 choice = 0;
    PARAMETRIZE { choice = 0; }
    PARAMETRIZE { choice = 1; }
    // Southern Island's script uses the opposite species to InitRoamer.
    u16 roamer = choice == 0 ? SPECIES_LATIAS : SPECIES_LATIOS;
    u16 island = choice == 0 ? SPECIES_LATIOS : SPECIES_LATIAS;
    // FunctionTest_Run reuses the save blocks between PARAMETRIZE cases.
    // Start each case with neither Eon Pokémon caught.
    ResetPokedex();
    FlagClear(FLAG_CAUGHT_LATIAS_OR_LATIOS);
    FlagClear(FLAG_DEFEATED_LATIAS_OR_LATIOS);
    VarSet(VAR_ROAMER_POKEMON, choice);
    EXPECT_EQ(VarGet(VAR_ROAMER_POKEMON), choice);
    EXPECT(!GetSetPokedexFlag(SpeciesToNationalPokedexNum(island), FLAG_GET_CAUGHT));
    GetSetPokedexFlag(SpeciesToNationalPokedexNum(roamer), FLAG_SET_CAUGHT);
    FlagSet(FLAG_DEFEATED_LATIAS_OR_LATIOS);
    LoadLegendMap(MAP_SOUTHERN_ISLAND_INTERIOR);
    EXPECT(!FlagGet(FLAG_DEFEATED_LATIAS_OR_LATIOS));
    EXPECT(!FlagGet(FLAG_CAUGHT_LATIAS_OR_LATIOS));
    EXPECT(!GetSetPokedexFlag(SpeciesToNationalPokedexNum(island), FLAG_GET_CAUGHT));

    // A real island catch remains gone even with stale defeated flag bits.
    GetSetPokedexFlag(SpeciesToNationalPokedexNum(island), FLAG_SET_CAUGHT);
    FlagSet(FLAG_CAUGHT_LATIAS_OR_LATIOS);
    FlagSet(FLAG_DEFEATED_LATIAS_OR_LATIOS);
    LoadLegendMap(MAP_SOUTHERN_ISLAND_INTERIOR);
    EXPECT(FlagGet(FLAG_CAUGHT_LATIAS_OR_LATIOS));
    EXPECT(FlagGet(FLAG_DEFEATED_LATIAS_OR_LATIOS));
}

TEST("SE Naganadel: old uncleared KO and flee flags recover, registered catches do not")
{
    FlagSet(FLAG_SE_LEG_NAGANADEL);
    LoadLegendMap(MAP_SEVEN_ISLAND_SEVAULT_CANYON_ENTRANCE);
    EXPECT(!FlagGet(FLAG_SE_LEG_NAGANADEL));

    // The common flee/KO script removes the object, setting its flag, then
    // invokes this special. Naganadel is outside the contiguous legend range.
    gSpecialVar_LastTalked = 0;
    for (u32 i = 0; i < gMapHeader.events->objectEventCount; i++)
    {
        if (gMapHeader.events->objectEvents[i].flagId == FLAG_SE_LEG_NAGANADEL)
        {
            gSpecialVar_LastTalked = gMapHeader.events->objectEvents[i].localId;
            break;
        }
    }
    EXPECT_NE(gSpecialVar_LastTalked, 0);
    FlagSet(FLAG_SE_LEG_NAGANADEL);
    SE_LetLastTalkedLegendReturn();
    EXPECT(!FlagGet(FLAG_SE_LEG_NAGANADEL));

    GetSetPokedexFlag(SpeciesToNationalPokedexNum(SPECIES_NAGANADEL), FLAG_SET_CAUGHT);
    FlagSet(FLAG_SE_LEG_NAGANADEL);
    LoadLegendMap(MAP_SEVEN_ISLAND_SEVAULT_CANYON_ENTRANCE);
    EXPECT(FlagGet(FLAG_SE_LEG_NAGANADEL));
}
