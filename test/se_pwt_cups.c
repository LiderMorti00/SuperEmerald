#include "global.h"
#include "test/test.h"
#include "battle_frontier.h"
#include "event_data.h"
#include "daycare.h"
#include "load_save.h"
#include "pokemon.h"
#include "party_menu.h"
#include "constants/battle_dome.h"
#include "constants/moves.h"
#include "se_pwt.h"
#include "constants/battle_frontier.h"
#include "constants/se_pwt.h"
#include "constants/flags.h"
#include "constants/items.h"
#include "constants/trainers.h"
#include "frontier_util.h"
#include "constants/frontier_util.h"

void CallBattleDomeFunction(void);

// Super Emerald: Galar, Paldea and Alola cups of the PWT and the bigger World Cup (AUDIT pass 40)
static void EnterPwtCup(u32 cup)
{
    gSaveBlock1Ptr->location.mapNum = MAP_POKEMON_WORLD_TOURNAMENT_LOBBY & 0xFF;
    gSaveBlock1Ptr->location.mapGroup = MAP_POKEMON_WORLD_TOURNAMENT_LOBBY >> 8;
    VarSet(VAR_SE_PWT_CUP, cup);
}

static bool32 Picked(const u16 *ids, u32 n, u32 id)
{
    u32 i;
    for (i = 0; i < n; i++)
        if (ids[i] == id)
            return TRUE;
    return FALSE;
}

TEST("SE PWT: every cup has enough different rivals for a whole edition")
{
    u32 cup, i, j, n;
    u16 ids[SE_PWT_TRAINERS_COUNT];
    for (cup = 0; cup < SE_PWT_CUPS_COUNT; cup++)
    {
        EnterPwtCup(cup);
        SE_PwtCupHasEnoughTrainers();
        EXPECT(gSpecialVar_Result);
        n = SE_PwtPickTrainers(ids, SE_PwtEntrantsCount() - 1);
        EXPECT_EQ(n, SE_PwtEntrantsCount() - 1);
        for (i = 0; i < n; i++)
            for (j = i + 1; j < n; j++)
                EXPECT_NE(ids[i], ids[j]);
    }
}

TEST("SE PWT: the new cups gather their own stars")
{
    u16 ids[SE_PWT_TRAINERS_COUNT];
    u32 n, i;

    EnterPwtCup(SE_PWT_CUP_GALAR);
    n = SE_PwtPickTrainers(ids, SE_PWT_TRAINERS_COUNT);
    EXPECT_EQ(n, 12); // Milo..Raihan, with Bede, Marnie and Piers' successors; not Avery or Klara
    EXPECT(Picked(ids, n, SE_PWT_TRAINER_RAIHAN));
    EXPECT(!Picked(ids, n, SE_PWT_TRAINER_KLARA));
    EXPECT(!Picked(ids, n, SE_PWT_TRAINER_LEON));

    EnterPwtCup(SE_PWT_CUP_PALDEA);
    n = SE_PwtPickTrainers(ids, SE_PWT_TRAINERS_COUNT);
    EXPECT_EQ(n, 8);
    EXPECT(Picked(ids, n, SE_PWT_TRAINER_IONO));

    EnterPwtCup(SE_PWT_CUP_ALOLA);
    n = SE_PwtPickTrainers(ids, SE_PWT_TRAINERS_COUNT);
    EXPECT_EQ(n, 9); // seven captains and kahuna, Molayne and Kahili
    EXPECT(Picked(ids, n, SE_PWT_TRAINER_OLIVIA));
    EXPECT(Picked(ids, n, SE_PWT_TRAINER_KAHILI));
    EXPECT(Picked(ids, n, SE_PWT_TRAINER_MOLAYNE));
    EXPECT(!Picked(ids, n, SE_PWT_TRAINER_HAU));
    EXPECT(!Picked(ids, n, SE_PWT_TRAINER_GLADION));

    // WORLD CUP: every new star, Avery and Klara included, with the old entrants
    EnterPwtCup(SE_PWT_CUP_WORLD);
    n = SE_PwtPickTrainers(ids, SE_PWT_TRAINERS_COUNT);
    for (i = SE_PWT_TRAINER_ILIMA; i < SE_PWT_TRAINERS_COUNT; i++)
        EXPECT(Picked(ids, n, i));
    EXPECT(Picked(ids, n, SE_PWT_TRAINER_LEON));
    EXPECT(Picked(ids, n, SE_PWT_TRAINER_HAU));

    // Pass 52: Serena, Calem, Emma, Sina and Zuki (generic sprites) are retired like the generic trainers; Palmer stays
    EXPECT(!Picked(ids, n, SE_PWT_TRAINER_XT_SERENA));
    EXPECT(!Picked(ids, n, SE_PWT_TRAINER_XT_CALEM));
    EXPECT(!Picked(ids, n, SE_PWT_TRAINER_XT_EMMA));
    EXPECT(!Picked(ids, n, SE_PWT_TRAINER_XT_SINA));
    EXPECT(!Picked(ids, n, SE_PWT_TRAINER_JT_ZUKI));
    EXPECT(Picked(ids, n, SE_PWT_TRAINER_PALMER));
    EXPECT(!Picked(ids, n, SE_PWT_TRAINER_KT_GRANT));
    EXPECT(!Picked(ids, n, SE_PWT_TRAINER_XT_MIETTE));

    // CHAMPIONS CUP: Alder and Geeta join the nine champions (pass 43)
    EnterPwtCup(SE_PWT_CUP_CHAMPIONS);
    n = SE_PwtPickTrainers(ids, SE_PWT_TRAINERS_COUNT);
    EXPECT_EQ(n, 11);
    EXPECT(Picked(ids, n, SE_PWT_TRAINER_ALDER));
    EXPECT(Picked(ids, n, SE_PWT_TRAINER_GEETA));
    EnterPwtCup(SE_PWT_CUP_PALDEA);
    n = SE_PwtPickTrainers(ids, SE_PWT_TRAINERS_COUNT);
    EXPECT(!Picked(ids, n, SE_PWT_TRAINER_GEETA));
}

TEST("SE PWT: cup and World Cup teams of the new stars are different")
{
    u32 i, k, same;
    const u16 *cupSet, *worldSet;
    for (i = SE_PWT_TRAINER_ILIMA; i < SE_PWT_TRAINERS_COUNT; i++)
    {
        if (i == SE_PWT_TRAINER_AVERY || i == SE_PWT_TRAINER_KLARA || i == SE_PWT_TRAINER_GEETA)
            continue;
        EnterPwtCup(SE_PWT_CUP_GALAR); // any LEADERS cup: regional teams
        cupSet = SE_FrontierTrainerList()[i].monSet;
        EnterPwtCup(SE_PWT_CUP_WORLD);
        worldSet = SE_FrontierTrainerList()[i].monSet;
        same = 0;
        for (k = 0; k < 6; k++)
            same += (cupSet[k] == worldSet[k]);
        EXPECT_EQ(same, 0);
    }
}

TEST("SE PWT: the Alola trials cup opens with Burnet's report")
{
    FlagClear(FLAG_SE_ZQ_REPORTED);
    SE_PwtAlolaCupOpen();
    EXPECT(!gSpecialVar_Result);
    FlagSet(FLAG_SE_ZQ_REPORTED);
    SE_PwtAlolaCupOpen();
    EXPECT(gSpecialVar_Result);
    FlagClear(FLAG_SE_ZQ_REPORTED);
}

TEST("SE PWT: the Johto and Hoenn prizes no longer share their flags with the L menu")
{
    FlagSet(FLAG_SE_AUTO_RUN);
    FlagSet(FLAG_SE_INFINITE_REPEL);
    EnterPwtCup(SE_PWT_CUP_JOHTO);
    SE_PwtGetCupPrize();
    EXPECT(gSpecialVar_Result);
    SE_PwtSetCupPrizeReceived();
    EnterPwtCup(SE_PWT_CUP_HOENN);
    SE_PwtGetCupPrize();
    EXPECT(gSpecialVar_Result);
    EnterPwtCup(SE_PWT_CUP_ALOLA);
    SE_PwtGetCupPrize();
    EXPECT(gSpecialVar_Result);
    EXPECT_EQ(gSpecialVar_0x8004, ITEM_N_SOLARIZER);
    FlagClear(FLAG_SE_AUTO_RUN);
    FlagClear(FLAG_SE_INFINITE_REPEL);
    FlagClear(FLAG_SE_PWT_PRIZE_JOHTO);
}

TEST("SE PWT: a random mon of each cup and World team can be drawn at level 50")
{
    u32 cup, i, k;
    u16 monId;
    gSaveBlock2Ptr->frontier.lvlMode = FRONTIER_LVL_50;
    for (cup = 0; cup < SE_PWT_CUPS_COUNT; cup++)
    {
        EnterPwtCup(cup);
        for (i = 0; i < SE_PWT_TRAINERS_COUNT; i++)
        {
            const u16 *set = SE_FrontierTrainerList()[i].monSet;
            for (k = 0; k < PARTY_SIZE; k++)
                EXPECT_EQ(set[k] % PARTY_SIZE, k);
            EXPECT_EQ(set[PARTY_SIZE], 0xFFFF);
            monId = GetRandomFrontierMonFromSet(i); // used to hang when every mon lay past the high tier
            for (k = 0; set[k] != 0xFFFF && set[k] != monId; k++)
                ;
            EXPECT_NE(set[k], 0xFFFF);
        }
    }
}

TEST("SE PWT: resuming an old tournament preserves each rival's selected team slots")
{
    struct BattleFrontier *frontier = &gSaveBlock2Ptr->frontier;
    EnterPwtCup(SE_PWT_CUP_WORLD);
    VarSet(VAR_FRONTIER_FACILITY, FRONTIER_FACILITY_DOME);
    frontier->challengeStatus = CHALLENGE_STATUS_PAUSED;
    for (u32 i = 0; i < DOME_TOURNAMENT_TRAINERS_COUNT; i++)
        frontier->domeTrainers[i].trainerId = 0x3FF;
    frontier->domeTrainers[0].trainerId = TRAINER_PLAYER;
    frontier->domeTrainers[1].trainerId = SE_PWT_TRAINER_LEON;
    frontier->domeMonIds[0][0] = 77;
    frontier->domeMonIds[1][0] = 888;
    frontier->domeMonIds[1][1] = 893;
    frontier->domeMonIds[1][2] = 890;
    const u16 *team = SE_FrontierTrainerList()[SE_PWT_TRAINER_LEON].monSet;

    SE_ResumeChallengeFormat();
    SE_ResumeChallengeFormat(); // loading the repaired save is idempotent
    EXPECT_EQ(frontier->domeMonIds[0][0], 77);
    EXPECT_EQ(frontier->domeMonIds[1][0], team[0]);
    EXPECT_EQ(frontier->domeMonIds[1][1], team[5]);
    EXPECT_EQ(frontier->domeMonIds[1][2], team[2]);
}


TEST("SE PWT: resetting moves preserves every original party slot, even with banned mons and Eggs")
{
    bool32 gaps = FALSE;
    PARAMETRIZE { gaps = FALSE; }
    PARAMETRIZE { gaps = TRUE; }
    static const enum Species species[PARTY_SIZE] = {
        SPECIES_BULBASAUR, SPECIES_CHARMANDER, SPECIES_SQUIRTLE,
        SPECIES_PIKACHU, SPECIES_SMEARGLE, SPECIES_EEVEE,
    };
    struct Pokemon original[PARTY_SIZE];
    EnterPwtCup(SE_PWT_CUP_WORLD);
    gSEPwtPartyScaled = FALSE;
    ZeroPlayerPartyMons();
    for (u32 i = 0; i < PARTY_SIZE; i++)
    {
        CreateMon(&gParties[B_TRAINER_PLAYER][i], species[i], 20 + i, 100 + i, OTID_STRUCT_PLAYER_ID);
        SetMonMoveSlot(&gParties[B_TRAINER_PLAYER][i], MOVE_SKETCH, 0);
    }
    if (gaps)
    {
        CreateMon(&gParties[B_TRAINER_PLAYER][0], SPECIES_MEWTWO, 70, 555, OTID_STRUCT_PLAYER_ID);
        CreateEgg(&gParties[B_TRAINER_PLAYER][2], SPECIES_TORCHIC, TRUE);
    }
    CalculatePlayerPartyCount();
    SavePlayerParty();
    for (u32 i = 0; i < PARTY_SIZE; i++)
        original[i] = *GetSavedPlayerPartyMon(i);

    u32 count = SE_PwtBuildPartyOrder();
    EXPECT_EQ(count, gaps ? PARTY_SIZE - 2 : PARTY_SIZE);
    // The vanilla Frontier save stores at most four indices, but the PWT can enter six.
    for (u32 i = 0; i < MAX_FRONTIER_PARTY_SIZE; i++)
        gSaveBlock2Ptr->frontier.selectedPartyMons[i] = gSelectedOrderFromParty[i];
    SE_PwtReduceParty();
    EXPECT_EQ(gPartiesCount[B_TRAINER_PLAYER], count);

    // Exercise both dispatchers used by the real PWT scripts, before and after each round.
    for (u32 phase = 0; phase < 2; phase++)
    {
        for (u32 i = 0; i < count; i++)
            SetMonMoveSlot(&gParties[B_TRAINER_PLAYER][i], MOVE_PROTECT, 0);
        if (phase == 0)
        {
            gSpecialVar_0x8004 = FRONTIER_UTIL_FUNC_RESET_SKETCH_MOVES;
            CallFrontierUtilFunc();
        }
        else
        {
            SE_PwtRestoreHeldItems();
            gSpecialVar_0x8004 = BATTLE_DOME_FUNC_RESET_SKETCH;
            CallBattleDomeFunction();
        }
        for (u32 i = 0; i < count; i++)
        {
            EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][i], MON_DATA_MOVE1), MOVE_SKETCH);
            EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][i], MON_DATA_LEVEL), 50);
        }
        for (u32 slot = 0; slot < PARTY_SIZE; slot++)
        {
            struct Pokemon *saved = GetSavedPlayerPartyMon(slot);
            EXPECT_EQ(GetMonData(saved, MON_DATA_PERSONALITY), GetMonData(&original[slot], MON_DATA_PERSONALITY));
            EXPECT_EQ(GetMonData(saved, MON_DATA_SPECIES_OR_EGG), GetMonData(&original[slot], MON_DATA_SPECIES_OR_EGG));
            EXPECT_EQ(GetMonData(saved, MON_DATA_EXP), GetMonData(&original[slot], MON_DATA_EXP));
            EXPECT_EQ(GetMonData(saved, MON_DATA_LEVEL), GetMonData(&original[slot], MON_DATA_LEVEL));
            EXPECT_EQ(GetMonData(saved, MON_DATA_MOVE1), GetMonData(&original[slot], MON_DATA_MOVE1));
        }
    }
    LoadPlayerParty();
}
