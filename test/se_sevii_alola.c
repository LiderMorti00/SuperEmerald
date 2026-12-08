#include "global.h"
#include "test/test.h"
#include "fieldmap.h"
#include "pokemon.h"
#include "regions.h"
#include "wild_encounter.h"
#include "constants/maps.h"
#include "constants/items.h"
#include "constants/region_map_sections.h"

// Super Emerald: Pikachu, Exeggcute and Cubone take their Alolan branch in the Sevii Islands.

static enum Species ItemEvo(enum Species species, enum Item item)
{
    struct Pokemon mon;
    CreateMon(&mon, species, 30, 0, OTID_STRUCT_PRESET(0));
    return GetEvolutionTargetSpecies(&mon, EVO_MODE_ITEM_USE, item, NULL, NULL, CHECK_EVO);
}

TEST("SE Sevii: Thunder Stone gives Alolan Raichu in the Sevii Islands, Raichu elsewhere")
{
    gMapHeader.regionMapSectionId = MAPSEC_ONE_ISLAND;
    EXPECT(IsInSevii());
    EXPECT_EQ(ItemEvo(SPECIES_PIKACHU, ITEM_THUNDER_STONE), SPECIES_RAICHU_ALOLA);
    gMapHeader.regionMapSectionId = MAPSEC_SEVAULT_CANYON;
    EXPECT_EQ(ItemEvo(SPECIES_PIKACHU, ITEM_THUNDER_STONE), SPECIES_RAICHU_ALOLA);
    gMapHeader.regionMapSectionId = MAPSEC_VERMILION_CITY; // Kanto, the Seagallop's other end
    EXPECT(!IsInSevii());
    EXPECT_EQ(ItemEvo(SPECIES_PIKACHU, ITEM_THUNDER_STONE), SPECIES_RAICHU);
    gMapHeader.regionMapSectionId = MAPSEC_SLATEPORT_CITY;
    EXPECT_EQ(ItemEvo(SPECIES_PIKACHU, ITEM_THUNDER_STONE), SPECIES_RAICHU);
}

TEST("SE Sevii: Leaf Stone gives Alolan Exeggutor only in the Sevii Islands")
{
    gMapHeader.regionMapSectionId = MAPSEC_BERRY_FOREST;
    EXPECT_EQ(ItemEvo(SPECIES_EXEGGCUTE, ITEM_LEAF_STONE), SPECIES_EXEGGUTOR_ALOLA);
    gMapHeader.regionMapSectionId = MAPSEC_SLATEPORT_CITY;
    EXPECT_EQ(ItemEvo(SPECIES_EXEGGCUTE, ITEM_LEAF_STONE), SPECIES_EXEGGUTOR);
}

TEST("SE Sevii: Alolan forms keep their own evolutions anywhere")
{
    gMapHeader.regionMapSectionId = MAPSEC_SLATEPORT_CITY;
    EXPECT_EQ(ItemEvo(SPECIES_VULPIX_ALOLA, ITEM_ICE_STONE), SPECIES_NINETALES_ALOLA);
    EXPECT_EQ(ItemEvo(SPECIES_SANDSHREW_ALOLA, ITEM_ICE_STONE), SPECIES_SANDSLASH_ALOLA);
    gMapHeader.regionMapSectionId = MAPSEC_ONE_ISLAND;
    EXPECT_EQ(ItemEvo(SPECIES_VULPIX, ITEM_FIRE_STONE), SPECIES_NINETALES);
}

TEST("SE Sevii: Cubone becomes Marowak by level outside the Sevii Islands")
{
    struct Pokemon mon;
    gMapHeader.regionMapSectionId = MAPSEC_VERMILION_CITY;
    CreateMon(&mon, SPECIES_CUBONE, 28, 0, OTID_STRUCT_PRESET(0));
    EXPECT_EQ(GetEvolutionTargetSpecies(&mon, EVO_MODE_NORMAL, ITEM_NONE, NULL, NULL, CHECK_EVO), SPECIES_MAROWAK);
    gMapHeader.regionMapSectionId = MAPSEC_RUIN_VALLEY; // in Sevii only the Alolan branch, at night
    EXPECT_NE(GetEvolutionTargetSpecies(&mon, EVO_MODE_NORMAL, ITEM_NONE, NULL, NULL, CHECK_EVO), SPECIES_MAROWAK);
}

// The wild tables of the Sevii Islands: Alolan fauna only (the fixed lists in
// tools/sfr/se/sevii_alola_wild.py); a few of the generated headers are checked here.

TEST("SE Sevii: grass, cave, Surf and every rod give Alolan fauna")
{
    u32 i, j, checked = 0;
    for (i = 0; gWildMonHeaders[i].mapGroup != MAP_GROUP(MAP_UNDEFINED); i++)
    {
        const struct WildPokemonHeader *h = &gWildMonHeaders[i];
        const struct WildPokemonInfo *land, *water, *fish;
        if (h->mapGroup != MAP_GROUP(MAP_ONE_ISLAND_KINDLE_ROAD) || h->mapNum != MAP_NUM(MAP_ONE_ISLAND_KINDLE_ROAD))
            continue;
        land = h->encounterTypes[0].landMonsInfo;
        water = h->encounterTypes[0].waterMonsInfo;
        fish = h->encounterTypes[0].fishingMonsInfo;
        EXPECT(land != NULL && water != NULL && fish != NULL);
        for (j = 0; j < 12; j++)
            EXPECT(land->wildPokemon[j].species != SPECIES_PONYTA && land->wildPokemon[j].species != SPECIES_SPEAROW);
        EXPECT_EQ(water->wildPokemon[0].species, SPECIES_TENTACOOL);
        EXPECT_EQ(fish->wildPokemon[1].species, SPECIES_WISHIWASHI);   // Old Rod
        EXPECT_EQ(fish->wildPokemon[3].species, SPECIES_CHINCHOU);     // Good Rod
        EXPECT_EQ(fish->wildPokemon[9].species, SPECIES_DHELMISE);     // Super Rod, rarest
        checked++;
    }
    EXPECT_GT(checked, 0);
}
