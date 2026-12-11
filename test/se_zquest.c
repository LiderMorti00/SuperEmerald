#include "global.h"
#include "test/test.h"
#include "event_data.h"
#include "battle.h"
#include "item.h"
#include "pokemon.h"
#include "constants/flags.h"
#include "constants/items.h"
#include "constants/vars.h"

// Super Emerald: Kukui's expedition in Sevii (AUDIT pass 27)
void SE_ZQ_PickPrimaCrystal(void);
void SE_ZQ_MarkPrimaCrystal(void);
void SE_ZQ_CountTrials(void);
void SE_ZQ_SensorsChecked(void);
void SE_ZQ_CheckPractice(void);
bool32 SE_ZQ_IsObjectHidden(u16 flagId);
bool32 SE_ShouldHideLegend(u16 flagId);

static void ClearPrima(void)
{
    FlagClear(FLAG_SE_ZC_PRIMA_NORMALIUM);
    FlagClear(FLAG_SE_ZC_PRIMA_FIRIUM);
    FlagClear(FLAG_SE_ZC_PRIMA_ROCKIUM);
}

static u16 Take(u16 preferred)
{
    gSpecialVar_0x8004 = preferred;
    SE_ZQ_PickPrimaCrystal();
    gSpecialVar_0x8004 = gSpecialVar_Result;
    SE_ZQ_MarkPrimaCrystal();
    return gSpecialVar_Result;
}

TEST("SE Z-quest: the three One Island sources always give the three One Island crystals")
{
    static const u16 orders[][3] = {
        {ITEM_FIRIUM_Z, ITEM_FIRIUM_Z, ITEM_ROCKIUM_Z},
        {ITEM_ROCKIUM_Z, ITEM_FIRIUM_Z, ITEM_ROCKIUM_Z},
        {ITEM_NORMALIUM_Z, ITEM_ROCKIUM_Z, ITEM_FIRIUM_Z},
        {ITEM_ROCKIUM_Z, ITEM_ROCKIUM_Z, ITEM_ROCKIUM_Z},
    };
    u32 i;
    for (i = 0; i < ARRAY_COUNT(orders); i++)
    {
        u16 a, b, c;
        ClearPrima();
        a = Take(orders[i][0]);
        b = Take(orders[i][1]);
        c = Take(orders[i][2]);
        EXPECT(a != b && b != c && a != c);
        EXPECT(a == ITEM_NORMALIUM_Z || a == ITEM_FIRIUM_Z || a == ITEM_ROCKIUM_Z);
        EXPECT(b == ITEM_NORMALIUM_Z || b == ITEM_FIRIUM_Z || b == ITEM_ROCKIUM_Z);
        EXPECT(c == ITEM_NORMALIUM_Z || c == ITEM_FIRIUM_Z || c == ITEM_ROCKIUM_Z);
        EXPECT_EQ(Take(ITEM_FIRIUM_Z), ITEM_NONE);
    }
}

TEST("SE Z-quest: trials counted, Tapus and Ultra Beasts wait for Burnet's report")
{
    FlagClear(FLAG_SE_ZQ_TRIAL_MALLOW);
    FlagClear(FLAG_SE_ZQ_TRIAL_LANA);
    FlagSet(FLAG_SE_ZQ_TRIAL_OLIVIA);
    FlagSet(FLAG_SE_ZQ_TRIAL_MINA);
    SE_ZQ_CountTrials();
    EXPECT_EQ(gSpecialVar_Result, 2);

    FlagClear(FLAG_SE_ZQ_REPORTED);
    FlagClear(FLAG_SE_SINNOH_LEAGUE_CLEARED);
    FlagClear(FLAG_SE_LEG_TAPU_KOKO);
    FlagClear(FLAG_SE_LEG_NIHILEGO);
    FlagClear(FLAG_SE_LEG_NAGANADEL);
    FlagClear(FLAG_SE_LEG_COSMOG);
    EXPECT(SE_ShouldHideLegend(FLAG_SE_LEG_TAPU_KOKO));
    EXPECT(SE_ShouldHideLegend(FLAG_SE_LEG_NIHILEGO));
    EXPECT(SE_ShouldHideLegend(FLAG_SE_LEG_NAGANADEL));
    EXPECT(SE_ShouldHideLegend(FLAG_SE_LEG_COSMOG));
    FlagSet(FLAG_SE_SINNOH_LEAGUE_CLEARED);
    EXPECT(SE_ShouldHideLegend(FLAG_SE_LEG_TAPU_KOKO));
    EXPECT(SE_ShouldHideLegend(FLAG_SE_LEG_NIHILEGO));
    FlagClear(FLAG_SE_SINNOH_LEAGUE_CLEARED);
    EXPECT(!SE_ZQ_IsObjectHidden(FLAG_SE_ZOBJ_LUSAMINE_TOWN));
    EXPECT(SE_ZQ_IsObjectHidden(FLAG_SE_ZOBJ_LUSAMINE_CAPE));
    FlagSet(FLAG_SE_ZQ_REPORTED);
    EXPECT(!SE_ShouldHideLegend(FLAG_SE_LEG_TAPU_KOKO));
    EXPECT(!SE_ShouldHideLegend(FLAG_SE_LEG_NIHILEGO));
    EXPECT(!SE_ShouldHideLegend(FLAG_SE_LEG_NAGANADEL));
    EXPECT(SE_ShouldHideLegend(FLAG_SE_LEG_COSMOG));
    FlagSet(FLAG_SE_LEG_TAPU_KOKO);
    EXPECT(SE_ShouldHideLegend(FLAG_SE_LEG_TAPU_KOKO));
    FlagSet(FLAG_SE_SINNOH_LEAGUE_CLEARED);
    EXPECT(!SE_ShouldHideLegend(FLAG_SE_LEG_COSMOG));
    FlagClear(FLAG_SE_LEG_TAPU_KOKO);
    FlagClear(FLAG_SE_SINNOH_LEAGUE_CLEARED);
    EXPECT(SE_ZQ_IsObjectHidden(FLAG_SE_ZOBJ_LUSAMINE_TOWN));
    EXPECT(!SE_ZQ_IsObjectHidden(FLAG_SE_ZOBJ_LUSAMINE_CAPE));
}

TEST("SE Z-quest: Hau and Gladion follow the quest state, the captains are always there")
{
    VarSet(VAR_SE_ZQ_STATE, 0);
    EXPECT(!SE_ZQ_IsObjectHidden(FLAG_SE_ZOBJ_HAU_ARRIVAL));
    EXPECT(!SE_ZQ_IsObjectHidden(FLAG_SE_ZOBJ_HAU_HOUSE));
    EXPECT(SE_ZQ_IsObjectHidden(FLAG_SE_ZOBJ_HAU_OUTSIDE));
    EXPECT(!SE_ZQ_IsObjectHidden(FLAG_SE_ZOBJ_TRIAL_CAPTAIN)); // they send the player to Kukui
    VarSet(VAR_SE_ZQ_STATE, 1);
    EXPECT(SE_ZQ_IsObjectHidden(FLAG_SE_ZOBJ_HAU_ARRIVAL));
    EXPECT(!SE_ZQ_IsObjectHidden(FLAG_SE_ZOBJ_HAU_HOUSE));
    VarSet(VAR_SE_ZQ_STATE, 2);
    EXPECT(SE_ZQ_IsObjectHidden(FLAG_SE_ZOBJ_HAU_HOUSE));
    EXPECT(!SE_ZQ_IsObjectHidden(FLAG_SE_ZOBJ_HAU_OUTSIDE));
    EXPECT(!SE_ZQ_IsObjectHidden(FLAG_SE_ZOBJ_TRIAL_CAPTAIN));
    VarSet(VAR_SE_ROCKET_QUEST, 6);
    EXPECT(SE_ZQ_IsObjectHidden(FLAG_SE_ZOBJ_GLADION));
    VarSet(VAR_SE_ROCKET_QUEST, 7);
    EXPECT(!SE_ZQ_IsObjectHidden(FLAG_SE_ZOBJ_GLADION));
}

TEST("SE Z-quest: Hau checks the ring and a healthy crystal holder with PP")
{
    struct Pokemon *party = gParties[B_TRAINER_PLAYER];
    struct Pokemon saved[PARTY_SIZE];
    const u16 moves[MAX_MON_MOVES] = {MOVE_THUNDERBOLT, MOVE_NONE, MOVE_NONE, MOVE_NONE};
    const u16 crystal = ITEM_ELECTRIUM_Z, zeroHp = 0;
    const u8 noPp = 0, usablePp = 1;
    bool32 ringWasInBag = CheckBagHasItem(ITEM_Z_POWER_RING, 1);
    u32 i;

    memcpy(saved, party, sizeof(saved));
    memset(party, 0, sizeof(saved));
    if (ringWasInBag)
        EXPECT(RemoveBagItem(ITEM_Z_POWER_RING, 1));

    CreateMonWithIVs(&party[0], SPECIES_PIKACHU, 30, 0, OTID_STRUCT_PRESET(0), 0);
    for (i = 0; i < MAX_MON_MOVES; i++)
        SetMonData(&party[0], MON_DATA_MOVE1 + i, &moves[i]);
    SetMonData(&party[0], MON_DATA_PP1, &usablePp);
    SetMonData(&party[0], MON_DATA_HELD_ITEM, &crystal);
    party[1] = party[0];

    SE_ZQ_CheckPractice();
    EXPECT_EQ(gSpecialVar_Result, 3);

    EXPECT(AddBagItem(ITEM_Z_POWER_RING, 1));
    SetMonData(&party[0], MON_DATA_HP, &zeroHp);
    SetMonData(&party[1], MON_DATA_PP1, &noPp);
    SE_ZQ_CheckPractice();
    EXPECT_EQ(gSpecialVar_Result, 4);

    SetMonData(&party[1], MON_DATA_PP1, &usablePp);
    SE_ZQ_CheckPractice();
    EXPECT_EQ(gSpecialVar_Result, 1);

    if (!ringWasInBag)
        EXPECT(RemoveBagItem(ITEM_Z_POWER_RING, 1));
    memcpy(party, saved, sizeof(saved));
}

// AUDIT pass 39: seven trials (Ilima, Kiawe and Sophocles joined later)
static void ClearTrials(void)
{
    FlagClear(FLAG_SE_ZQ_TRIAL_MALLOW);
    FlagClear(FLAG_SE_ZQ_TRIAL_LANA);
    FlagClear(FLAG_SE_ZQ_TRIAL_OLIVIA);
    FlagClear(FLAG_SE_ZQ_TRIAL_MINA);
    FlagClear(FLAG_SE_ZQ_TRIAL_ILIMA);
    FlagClear(FLAG_SE_ZQ_TRIAL_KIAWE);
    FlagClear(FLAG_SE_ZQ_TRIAL_SOPHOCLES);
}

TEST("SE Z-quest: the seven trials are counted, in any order")
{
    ClearTrials();
    FlagSet(FLAG_SE_ZQ_TRIAL_SOPHOCLES);
    FlagSet(FLAG_SE_ZQ_TRIAL_KIAWE);
    SE_ZQ_CountTrials();
    EXPECT_EQ(gSpecialVar_Result, 2);
    FlagSet(FLAG_SE_ZQ_TRIAL_MALLOW);
    FlagSet(FLAG_SE_ZQ_TRIAL_LANA);
    FlagSet(FLAG_SE_ZQ_TRIAL_OLIVIA);
    FlagSet(FLAG_SE_ZQ_TRIAL_MINA);
    SE_ZQ_CountTrials();
    EXPECT_EQ(gSpecialVar_Result, 6);
    FlagSet(FLAG_SE_ZQ_TRIAL_ILIMA);
    SE_ZQ_CountTrials();
    EXPECT_EQ(gSpecialVar_Result, 7);
    ClearTrials();
}

TEST("SE Z-quest: Sophocles' sensors, Kahili after the introduction, the new captains always there")
{
    FlagClear(FLAG_SE_ZQ_SOPH_SENSOR_1);
    FlagClear(FLAG_SE_ZQ_SOPH_SENSOR_2);
    FlagClear(FLAG_SE_ZQ_SOPH_SENSOR_3);
    SE_ZQ_SensorsChecked();
    EXPECT_EQ(gSpecialVar_Result, FALSE);
    FlagSet(FLAG_SE_ZQ_SOPH_SENSOR_3);
    FlagSet(FLAG_SE_ZQ_SOPH_SENSOR_1);
    SE_ZQ_SensorsChecked();
    EXPECT_EQ(gSpecialVar_Result, FALSE);
    FlagSet(FLAG_SE_ZQ_SOPH_SENSOR_2);
    SE_ZQ_SensorsChecked();
    EXPECT_EQ(gSpecialVar_Result, TRUE);

    VarSet(VAR_SE_ZQ_STATE, 1);
    EXPECT(SE_ZQ_IsObjectHidden(FLAG_SE_ZOBJ_KAHILI));
    EXPECT(!SE_ZQ_IsObjectHidden(FLAG_SE_ZOBJ_TRIAL_CAPTAIN));
    VarSet(VAR_SE_ZQ_STATE, 2);
    EXPECT(!SE_ZQ_IsObjectHidden(FLAG_SE_ZOBJ_KAHILI));
    VarSet(VAR_SE_ZQ_STATE, 3);
    EXPECT(!SE_ZQ_IsObjectHidden(FLAG_SE_ZOBJ_KAHILI));
    VarSet(VAR_SE_ZQ_STATE, 0);
}
