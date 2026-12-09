#include "global.h"
#include "test/test.h"
#include "fieldmap.h"
#include "pokemon.h"
#include "regions.h"
#include "wild_encounter.h"
#include "constants/items.h"
#include "constants/region_map_sections.h"

// Super Emerald: in Sinnoh, Pokémon with a Hisuian branch take it (Sinnoh stands for Hisui).

static enum Species ItemEvo(enum Species species, enum Item item)
{
    struct Pokemon mon;
    CreateMon(&mon, species, 40, 0, OTID_STRUCT_PRESET(0));
    return GetEvolutionTargetSpecies(&mon, EVO_MODE_ITEM_USE, item, NULL, NULL, CHECK_EVO);
}

static enum Species LevelEvo(enum Species species, u32 level)
{
    struct Pokemon mon;
    CreateMon(&mon, species, level, 0, OTID_STRUCT_PRESET(0));
    return GetEvolutionTargetSpecies(&mon, EVO_MODE_NORMAL, ITEM_NONE, NULL, NULL, CHECK_EVO);
}

TEST("SE Hisui: Sinnoh counts as Hisui for evolutions")
{
    gMapHeader.regionMapSectionId = MAPSEC_JUBILIFE_CITY;
    EXPECT(IsInSinnoh());
    EXPECT_EQ(GetEvolutionRegion(), REGION_HISUI);
    gMapHeader.regionMapSectionId = MAPSEC_SLATEPORT_CITY;
    EXPECT_EQ(GetEvolutionRegion(), REGION_HOENN);
}

TEST("SE Hisui: Sun Stone gives Hisuian Lilligant in Sinnoh, Lilligant elsewhere")
{
    gMapHeader.regionMapSectionId = MAPSEC_ETERNA_CITY;
    EXPECT_EQ(ItemEvo(SPECIES_PETILIL, ITEM_SUN_STONE), SPECIES_LILLIGANT_HISUI);
    gMapHeader.regionMapSectionId = MAPSEC_SLATEPORT_CITY;
    EXPECT_EQ(ItemEvo(SPECIES_PETILIL, ITEM_SUN_STONE), SPECIES_LILLIGANT);
}

TEST("SE Hisui: level evolutions take the Hisuian branch only in Sinnoh")
{
    gMapHeader.regionMapSectionId = MAPSEC_SNOWPOINT_CITY;
    EXPECT_EQ(LevelEvo(SPECIES_QUILAVA, 36), SPECIES_TYPHLOSION_HISUI);
    EXPECT_EQ(LevelEvo(SPECIES_DEWOTT, 36), SPECIES_SAMUROTT_HISUI);
    EXPECT_EQ(LevelEvo(SPECIES_RUFFLET, 54), SPECIES_BRAVIARY_HISUI);
    EXPECT_EQ(LevelEvo(SPECIES_BERGMITE, 37), SPECIES_AVALUGG_HISUI);
    EXPECT_EQ(LevelEvo(SPECIES_GOOMY, 40), SPECIES_SLIGGOO_HISUI);
    gMapHeader.regionMapSectionId = MAPSEC_SLATEPORT_CITY;
    EXPECT_EQ(LevelEvo(SPECIES_QUILAVA, 36), SPECIES_TYPHLOSION);
    EXPECT_EQ(LevelEvo(SPECIES_GOOMY, 40), SPECIES_SLIGGOO);
}

TEST("SE Hisui: Hisuian forms keep their own evolutions anywhere")
{
    gMapHeader.regionMapSectionId = MAPSEC_SLATEPORT_CITY;
    EXPECT_EQ(ItemEvo(SPECIES_GROWLITHE_HISUI, ITEM_FIRE_STONE), SPECIES_ARCANINE_HISUI);
    EXPECT_EQ(ItemEvo(SPECIES_VOLTORB_HISUI, ITEM_LEAF_STONE), SPECIES_ELECTRODE_HISUI);
    gMapHeader.regionMapSectionId = MAPSEC_JUBILIFE_CITY;
    EXPECT_EQ(ItemEvo(SPECIES_GROWLITHE, ITEM_FIRE_STONE), SPECIES_ARCANINE);
}

TEST("SE Hisui: Stantler learns Psyshield Bash, needed for Wyrdeer")
{
    bool32 found = FALSE;
    const struct LevelUpMove *moves = GetSpeciesLevelUpLearnset(SPECIES_STANTLER);
    for (u32 i = 0; moves[i].move != LEVEL_UP_MOVE_END; i++)
    {
        if (moves[i].move == MOVE_PSYSHIELD_BASH)
            found = TRUE;
    }
    EXPECT(found);
}
