#include "global.h"
#include "test/test.h"
#include "daycare.h"
#include "event_data.h"
#include "pokemon.h"
#include "pokemon_storage_system.h"
#include "constants/flags.h"
#include "constants/se_wonder_trade.h"

// Super Emerald: Wonder Trade tables, unlocks and the battle count used without a clock.

u16 SE_WonderTradeState(void);
u16 SE_WonderTradeUsesBattles(void);
void SE_WonderTradeToggleClockMode(void);
u16 SE_WonderTradeCheckMon(void);
u16 SE_WonderTradeCreate(void);
void SE_WonderTradeDone(void);
void SE_CountCompletedBattle(void);
const u16 *SE_WonderTradeGetTable(u32 fan, u32 phase, u32 *count, u32 *minLevel, u32 *maxLevel);
s32 SE_WonderTradeGetPhase(u32 fan);

static const u8 sPhaseCount[SE_WT_COUNT] = {3, 2, 2, 2, 2};

TEST("SE Wonder Trade: every table holds tradeable species and sane levels")
{
    u32 fan, phase, i, count, lo, hi, lastHi = 0;
    for (fan = 0; fan < SE_WT_COUNT; fan++)
    {
        lastHi = 0;
        for (phase = 0; phase < sPhaseCount[fan]; phase++)
        {
            const u16 *list = SE_WonderTradeGetTable(fan, phase, &count, &lo, &hi);
            EXPECT_GT(count, 5);
            EXPECT_LE(lo, hi);
            EXPECT_GT(lo, lastHi); // a later phase never overlaps an earlier one
            lastHi = hi;
            for (i = 0; i < count; i++)
            {
                u16 sp = list[i];
                EXPECT(IsSpeciesEnabled(sp));
                EXPECT(!gSpeciesInfo[sp].isRestrictedLegendary && !gSpeciesInfo[sp].isSubLegendary);
                EXPECT(!gSpeciesInfo[sp].isMythical && !gSpeciesInfo[sp].isUltraBeast && !gSpeciesInfo[sp].isParadox);
            }
        }
    }
}

TEST("SE Wonder Trade: Slateport opens after the museum, grows with any 4 badges and the League")
{
    EXPECT_EQ(SE_WonderTradeGetPhase(SE_WT_SLATEPORT), -1);
    FlagSet(FLAG_DELIVERED_DEVON_GOODS);
    EXPECT_EQ(SE_WonderTradeGetPhase(SE_WT_SLATEPORT), 0);
    FlagSet(FLAG_BADGE02_GET);
    FlagSet(FLAG_BADGE05_GET);
    FlagSet(FLAG_BADGE07_GET);
    EXPECT_EQ(SE_WonderTradeGetPhase(SE_WT_SLATEPORT), 0);
    FlagSet(FLAG_BADGE08_GET); // four badges, not the first four
    EXPECT_EQ(SE_WonderTradeGetPhase(SE_WT_SLATEPORT), 1);
    FlagSet(FLAG_SYS_GAME_CLEAR);
    EXPECT_EQ(SE_WonderTradeGetPhase(SE_WT_SLATEPORT), 2);
}

TEST("SE Wonder Trade: the other Pokefans open on arrival and grow at their milestone")
{
    EXPECT_EQ(SE_WonderTradeGetPhase(SE_WT_GOLDENROD), -1);
    FlagSet(FLAG_SE_VISITED_GOLDENROD_CITY);
    EXPECT_EQ(SE_WonderTradeGetPhase(SE_WT_GOLDENROD), 0);
    FlagSet(FLAG_WORLD_MAP_ONE_ISLAND);
    EXPECT_EQ(SE_WonderTradeGetPhase(SE_WT_ONE_ISLAND), 0);
    FlagSet(FLAG_WORLD_MAP_SEVEN_ISLAND);
    EXPECT_EQ(SE_WonderTradeGetPhase(SE_WT_ONE_ISLAND), 1);
    FlagSet(FLAG_SE_VISITED_JUBILIFE_CITY_SINNOH);
    for (u32 b = 0; b < 4; b++)
        FlagSet(FLAG_SINNOH_BADGE1_GET + b);
    EXPECT_EQ(SE_WonderTradeGetPhase(SE_WT_JUBILIFE), 1);
    EXPECT_EQ(SE_WonderTradeGetPhase(SE_WT_VERMILION), -1);
}

TEST("SE Wonder Trade: without a clock a Pokefan waits 10 battles, the others do not")
{
    FlagSet(FLAG_DELIVERED_DEVON_GOODS);
    FlagSet(FLAG_SE_VISITED_GOLDENROD_CITY);
    if (!SE_WonderTradeUsesBattles())
        SE_WonderTradeToggleClockMode(); // "my clock is stuck"
    CreateMon(&gParties[B_TRAINER_PLAYER][0], SPECIES_PIKACHU, 30, 0, OTID_STRUCT_PRESET(0));
    CreateMon(&gParties[B_TRAINER_PLAYER][1], SPECIES_ZIGZAGOON, 30, 0, OTID_STRUCT_PRESET(0));
    CalculateMonStats(&gParties[B_TRAINER_PLAYER][0]);
    CalculateMonStats(&gParties[B_TRAINER_PLAYER][1]); // full HP: able to battle
    gSpecialVar_0x8000 = SE_WT_SLATEPORT;
    gSpecialVar_0x8004 = 0;
    EXPECT_EQ(SE_WonderTradeState(), SE_WT_STATE_READY);
    EXPECT_EQ(SE_WonderTradeCheckMon(), SE_WT_MON_OK);
    EXPECT(SE_WonderTradeCreate());
    SE_WonderTradeDone();
    EXPECT_EQ(SE_WonderTradeState(), SE_WT_STATE_WAIT_BATTLES);
    for (u32 i = 0; i < SE_WT_BATTLES_TO_RENEW - 1; i++)
        SE_CountCompletedBattle();
    EXPECT_EQ(SE_WonderTradeState(), SE_WT_STATE_WAIT_BATTLES); // nine battles
    gSpecialVar_0x8000 = SE_WT_GOLDENROD;
    EXPECT_EQ(SE_WonderTradeState(), SE_WT_STATE_READY);       // another Pokefan is free
    gSpecialVar_0x8000 = SE_WT_SLATEPORT;
    SE_WonderTradeToggleClockMode(); // back to the clock: the record still needs battles
    EXPECT_EQ(SE_WonderTradeState(), SE_WT_STATE_WAIT_BATTLES);
    SE_CountCompletedBattle();
    EXPECT_EQ(SE_WonderTradeState(), SE_WT_STATE_READY);       // the tenth
}

TEST("SE Wonder Trade: no eggs, never the last Pokemon able to battle, cancel keeps the turn")
{
    FlagSet(FLAG_DELIVERED_DEVON_GOODS);
    ZeroPlayerPartyMons();
    CreateMon(&gParties[B_TRAINER_PLAYER][0], SPECIES_PIKACHU, 30, 0, OTID_STRUCT_PRESET(0));
    CalculateMonStats(&gParties[B_TRAINER_PLAYER][0]);
    gSpecialVar_0x8000 = SE_WT_SLATEPORT;
    gSpecialVar_0x8004 = 0;
    EXPECT_EQ(SE_WonderTradeCheckMon(), SE_WT_MON_LAST);
    CreateEgg(&gParties[B_TRAINER_PLAYER][1], SPECIES_TORCHIC, TRUE);
    gSpecialVar_0x8004 = 1;
    EXPECT_EQ(SE_WonderTradeCheckMon(), SE_WT_MON_EGG);
    SE_WonderTradeDone(); // nothing was created: the turn is not used
    EXPECT_EQ(SE_WonderTradeState(), SE_WT_STATE_READY);
}


TEST("SE Wonder Trade: refuse fused Pokemon and keep their stored partners and turn")
{
    enum Species fusedSpecies = SPECIES_NONE;
    PARAMETRIZE { fusedSpecies = SPECIES_KYUREM_WHITE; }
    PARAMETRIZE { fusedSpecies = SPECIES_KYUREM_BLACK; }
    PARAMETRIZE { fusedSpecies = SPECIES_NECROZMA_DUSK_MANE; }
    PARAMETRIZE { fusedSpecies = SPECIES_NECROZMA_DAWN_WINGS; }
    PARAMETRIZE { fusedSpecies = SPECIES_CALYREX_ICE; }
    PARAMETRIZE { fusedSpecies = SPECIES_CALYREX_SHADOW; }
    FlagSet(FLAG_DELIVERED_DEVON_GOODS);
    ZeroPlayerPartyMons();
    CreateMon(&gParties[B_TRAINER_PLAYER][0], fusedSpecies, 70, 0, OTID_STRUCT_PLAYER_ID);
    CreateMon(&gParties[B_TRAINER_PLAYER][1], SPECIES_PIKACHU, 30, 0, OTID_STRUCT_PLAYER_ID);
    // CreateMon leaves HP/stats unset; both party members must be able to battle.
    CalculateMonStats(&gParties[B_TRAINER_PLAYER][0]);
    CalculateMonStats(&gParties[B_TRAINER_PLAYER][1]);
    const struct Fusion *fusion = gFusionTablePointers[fusedSpecies];
    EXPECT(fusion != NULL);
    while (fusion->fusionStorageIndex != FUSION_TERMINATOR && fusion->fusingIntoMon != fusedSpecies)
        fusion++;
    EXPECT_NE(fusion->fusionStorageIndex, FUSION_TERMINATOR);
    struct Pokemon *stored = &gPokemonStoragePtr->fusions[fusion->fusionStorageIndex];
    CreateMon(stored, fusion->targetSpecies2, 70, 0, OTID_STRUCT_PLAYER_ID);
    struct Pokemon original = *stored;
    gSpecialVar_0x8000 = SE_WT_SLATEPORT;
    gSpecialVar_0x8004 = 0;
    EXPECT_EQ(SE_WonderTradeCheckMon(), SE_WT_MON_FUSED);
    EXPECT(!SE_WonderTradeCreate());
    SE_WonderTradeDone();
    EXPECT_EQ(SE_WonderTradeState(), SE_WT_STATE_READY);
    EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_SPECIES), fusedSpecies);
    EXPECT_EQ(memcmp(stored, &original, sizeof(original)), 0);
    gSpecialVar_0x8004 = 1;
    EXPECT_EQ(SE_WonderTradeCheckMon(), SE_WT_MON_OK);
    gSpecialVar_0x8004 = PARTY_SIZE;
    EXPECT(!SE_WonderTradeCreate());
}
