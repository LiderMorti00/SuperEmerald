#include "global.h"
#include "test/test.h"
#include "event_data.h"
#include "pokemon.h"
#include "constants/battle.h"
#include "constants/items.h"
#include "constants/moves.h"

// Super Emerald: the Goldenrod Psychic changes nature and gender and keeps everything else.

void SE_TraitCheckMon(void);
void SE_TraitSetNature(void);
void SE_TraitSwapGender(void);

static void MakeMon(struct Pokemon *mon, enum Species species, u32 personality, bool32 shiny)
{
    u32 iv = 17, item = ITEM_LEFTOVERS, ability = 1;
    enum Move move = MOVE_EARTHQUAKE;
    CreateMon(mon, species, 50, personality, OTID_STRUCT_PRESET(12345));
    SetMonData(mon, MON_DATA_IS_SHINY, &shiny);
    SetMonData(mon, MON_DATA_SPATK_IV, &iv);
    SetMonData(mon, MON_DATA_HELD_ITEM, &item);
    SetMonData(mon, MON_DATA_ABILITY_NUM, &ability);
    SetMonData(mon, MON_DATA_MOVE3, &move);
    CalculateMonStats(mon);
}

TEST("SE Trait: swapping gender keeps species, moves, IVs, item, ability, shininess and nature")
{
    u32 shiny = 0;
    PARAMETRIZE { shiny = FALSE; }
    PARAMETRIZE { shiny = TRUE; }
    struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][0];
    MakeMon(mon, SPECIES_GARCHOMP, 0x12345600, shiny);
    u32 gender = GetMonGender(mon), nature = GetMonData(mon, MON_DATA_HIDDEN_NATURE);
    u32 originalNature = GetNature(mon);
    u32 exp = GetMonData(mon, MON_DATA_EXP), otId = GetMonData(mon, MON_DATA_OT_ID);
    gSpecialVar_0x8004 = 0;
    SE_TraitSwapGender();
    EXPECT_EQ(gSpecialVar_Result, TRUE);
    EXPECT_NE(GetMonGender(mon), gender);
    EXPECT_EQ(GetMonData(mon, MON_DATA_SPECIES), SPECIES_GARCHOMP);
    EXPECT_EQ(GetMonData(mon, MON_DATA_MOVE3), MOVE_EARTHQUAKE);
    EXPECT_EQ(GetMonData(mon, MON_DATA_SPATK_IV), 17);
    EXPECT_EQ(GetMonData(mon, MON_DATA_HELD_ITEM), ITEM_LEFTOVERS);
    EXPECT_EQ(GetMonData(mon, MON_DATA_ABILITY_NUM), 1);
    EXPECT_EQ(GetMonData(mon, MON_DATA_IS_SHINY), shiny);
    EXPECT_EQ(GetMonData(mon, MON_DATA_HIDDEN_NATURE), nature);
    EXPECT_EQ(GetNature(mon), originalNature);
    EXPECT_EQ(GetMonData(mon, MON_DATA_EXP), exp);
    EXPECT_EQ(GetMonData(mon, MON_DATA_OT_ID), otId);
    EXPECT_EQ(GetMonData(mon, MON_DATA_SANITY_IS_BAD_EGG), FALSE);
    SE_TraitSwapGender();
    EXPECT_EQ(GetMonGender(mon), gender);
    EXPECT_EQ(GetNature(mon), originalNature);
    EXPECT_EQ(GetMonData(mon, MON_DATA_SANITY_IS_BAD_EGG), FALSE);
}

TEST("SE Trait: gender change keeps the original nature and legacy personality-derived Tera Type")
{
    enum Species species;
    u32 personality;
    PARAMETRIZE { species = SPECIES_GARCHOMP; personality = 0x1234567E; }
    PARAMETRIZE { species = SPECIES_GARCHOMP; personality = 0x123456FF; }
    PARAMETRIZE { species = SPECIES_LITLEO; personality = 0x123456DE; }
    PARAMETRIZE { species = SPECIES_EEVEE; personality = 0x1234561E; }
    PARAMETRIZE { species = SPECIES_TOXEL; personality = 0x1234567E; }
    struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][0];
    MakeMon(mon, species, personality, TRUE);

    enum Type unsetTera = TYPE_NONE;
    SetMonData(mon, MON_DATA_TERA_TYPE, &unsetTera);
    u32 oldTera = GetMonData(mon, MON_DATA_TERA_TYPE);
    u32 nature = GetNature(mon);
    u32 gender = GetMonGender(mon);
    gSpecialVar_0x8004 = 0;

    SE_TraitSwapGender();
    EXPECT_EQ(gSpecialVar_Result, TRUE);
    EXPECT_NE(GetMonGender(mon), gender);
    EXPECT_EQ(GetNature(mon), nature);
    EXPECT_EQ(GetMonData(mon, MON_DATA_TERA_TYPE), oldTera);
    EXPECT_EQ(GetMonData(mon, MON_DATA_IS_SHINY), TRUE);
    EXPECT_EQ(GetMonData(mon, MON_DATA_SANITY_IS_BAD_EGG), FALSE);

    SE_TraitSwapGender();
    EXPECT_EQ(gSpecialVar_Result, TRUE);
    EXPECT_EQ(GetMonGender(mon), gender);
    EXPECT_EQ(GetNature(mon), nature);
    EXPECT_EQ(GetMonData(mon, MON_DATA_TERA_TYPE), oldTera);
    EXPECT_EQ(GetMonData(mon, MON_DATA_SANITY_IS_BAD_EGG), FALSE);
}

TEST("SE Trait: changing Dunsparce gender never changes its rare evolution")
{
    u32 personality;
    PARAMETRIZE { personality = 100; }
    PARAMETRIZE { personality = 200; }
    PARAMETRIZE { personality = 0x113; }
    PARAMETRIZE { personality = 0x190; }
    struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][0];
    MakeMon(mon, SPECIES_DUNSPARCE, personality, TRUE);
    u32 nature = GetNature(mon);
    u32 gender = GetMonGender(mon);
    gSpecialVar_0x8004 = 0;
    SE_TraitSwapGender();
    EXPECT_EQ(gSpecialVar_Result, TRUE);
    EXPECT_NE(GetMonGender(mon), gender);
    EXPECT_EQ(GetMonData(mon, MON_DATA_PERSONALITY) % 100, personality % 100);
    EXPECT_EQ(GetNature(mon), nature);
    EXPECT_EQ(GetMonData(mon, MON_DATA_IS_SHINY), TRUE);
    EXPECT_EQ(GetMonData(mon, MON_DATA_SANITY_IS_BAD_EGG), FALSE);
}

TEST("SE Trait: single-gender and genderless species are refused")
{
    enum Species species = SPECIES_NONE;
    PARAMETRIZE { species = SPECIES_TAUROS; }
    PARAMETRIZE { species = SPECIES_MILTANK; }
    PARAMETRIZE { species = SPECIES_MAGNEMITE; }
    struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][0];
    MakeMon(mon, species, 0x12345600, FALSE);
    u32 personality = GetMonData(mon, MON_DATA_PERSONALITY);
    gSpecialVar_0x8004 = 0;
    SE_TraitSwapGender();
    EXPECT_EQ(gSpecialVar_Result, FALSE);
    EXPECT_EQ(GetMonData(mon, MON_DATA_PERSONALITY), personality);
}

TEST("SE Trait: setting a nature changes the hidden nature and the stats")
{
    struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][0];
    MakeMon(mon, SPECIES_GARCHOMP, 0, FALSE); // personality 0: Hardy
    u32 atk = GetMonData(mon, MON_DATA_ATK), personality = GetMonData(mon, MON_DATA_PERSONALITY);
    gSpecialVar_0x8004 = 0;
    gSpecialVar_0x8005 = NATURE_ADAMANT;
    SE_TraitSetNature();
    EXPECT_EQ(gSpecialVar_Result, TRUE);
    EXPECT_EQ(GetMonData(mon, MON_DATA_HIDDEN_NATURE), NATURE_ADAMANT);
    EXPECT_GT(GetMonData(mon, MON_DATA_ATK), atk);
    EXPECT_EQ(GetMonData(mon, MON_DATA_PERSONALITY), personality);
    SE_TraitSetNature();
    EXPECT_EQ(gSpecialVar_Result, FALSE);
}

TEST("SE Trait: Eggs are refused")
{
    struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][0];
    u32 egg = TRUE;
    MakeMon(mon, SPECIES_GIBLE, 0, FALSE);
    SetMonData(mon, MON_DATA_IS_EGG, &egg);
    gSpecialVar_0x8004 = 0;
    SE_TraitCheckMon();
    EXPECT_EQ(gSpecialVar_Result, 1);
}
