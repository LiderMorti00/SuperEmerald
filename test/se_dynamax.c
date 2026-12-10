#include "global.h"
#include "test/test.h"
#include "event_data.h"
#include "constants/flags.h"
#include "constants/frontier_util.h"
#include "constants/battle_frontier.h"
#include "constants/vars.h"
#include "constants/se_pwt.h"
#include "se_pwt.h"

// Super Emerald: Dynamax in the Battle Park (AUDIT pass 28) and the frontier formats' records (pass 31)
void SE_UseSinnohTowerData(void);
void SE_UseHoennTowerData(void);
bool32 SE_DMAX_IsObjectHidden(u16 flagId);

static void ResetFormatSlots(void)
{
    u32 i;
    memset(&gSaveBlock3Ptr->seFormats, 0, sizeof(gSaveBlock3Ptr->seFormats));
    FlagClear(FLAG_SE_TOWER_DATA_DMAX);
    FlagClear(FLAG_SE_DYNAMAX_BATTLE);
    FlagClear(FLAG_SE_TOWER_DATA_SINNOH);
    FlagClear(FLAG_SE_DOME_DATA_PWT);
    for (i = 0; i < 5; i++)
        VarSet(VAR_SE_DMAX_TOWER_DATA + i, 0);
}

TEST("SE formats: each Battle Tower format keeps its own streaks and records")
{
    struct BattleFrontier *f = &gSaveBlock2Ptr->frontier;

    ResetFormatSlots();
    f->towerWinStreaks[FRONTIER_MODE_SINGLES][FRONTIER_LVL_50] = 12;
    f->towerRecordWinStreaks[FRONTIER_MODE_DOUBLES][FRONTIER_LVL_OPEN] = 40;
    f->winStreakActiveFlags |= STREAK_TOWER_SINGLES_50;

    VarSet(VAR_SE_PWT_FORMAT, SE_PWT_FORMAT_TACTICAL);
    SE_SetTowerFormat();
    EXPECT_EQ(f->towerWinStreaks[FRONTIER_MODE_SINGLES][FRONTIER_LVL_50], 0);
    EXPECT_EQ(f->towerRecordWinStreaks[FRONTIER_MODE_DOUBLES][FRONTIER_LVL_OPEN], 0);
    EXPECT(!(f->winStreakActiveFlags & STREAK_TOWER_SINGLES_50));
    f->towerWinStreaks[FRONTIER_MODE_SINGLES][FRONTIER_LVL_50] = 3; // a TACTICAL streak
    SE_SetTowerFormat(); // twice: no second swap
    EXPECT_EQ(f->towerWinStreaks[FRONTIER_MODE_SINGLES][FRONTIER_LVL_50], 3);

    VarSet(VAR_SE_PWT_FORMAT, SE_PWT_FORMAT_FREE);
    SE_SetTowerFormat();
    EXPECT_EQ(f->towerWinStreaks[FRONTIER_MODE_SINGLES][FRONTIER_LVL_50], 0);
    f->towerWinStreaks[FRONTIER_MODE_DOUBLES][FRONTIER_LVL_50] = 5; // a FREE streak

    VarSet(VAR_SE_PWT_FORMAT, SE_PWT_FORMAT_STANDARD);
    SE_SetTowerFormat();
    EXPECT_EQ(f->towerWinStreaks[FRONTIER_MODE_SINGLES][FRONTIER_LVL_50], 12);
    EXPECT_EQ(f->towerRecordWinStreaks[FRONTIER_MODE_DOUBLES][FRONTIER_LVL_OPEN], 40);
    EXPECT(f->winStreakActiveFlags & STREAK_TOWER_SINGLES_50);
    VarSet(VAR_SE_PWT_FORMAT, SE_PWT_FORMAT_TACTICAL);
    SE_SetTowerFormat();
    EXPECT_EQ(f->towerWinStreaks[FRONTIER_MODE_SINGLES][FRONTIER_LVL_50], 3);
    VarSet(VAR_SE_PWT_FORMAT, SE_PWT_FORMAT_FREE);
    SE_SetTowerFormat();
    EXPECT_EQ(f->towerWinStreaks[FRONTIER_MODE_DOUBLES][FRONTIER_LVL_50], 5);
    SE_TowerFormatToStandard();
    EXPECT_EQ(f->towerWinStreaks[FRONTIER_MODE_SINGLES][FRONTIER_LVL_50], 12);
}

TEST("SE formats: changing region puts the tower back on STANDARD and keeps each region's formats apart")
{
    struct BattleFrontier *f = &gSaveBlock2Ptr->frontier;

    ResetFormatSlots();
    f->towerWinStreaks[FRONTIER_MODE_SINGLES][FRONTIER_LVL_50] = 9; // Hoenn STANDARD
    VarSet(VAR_SE_PWT_FORMAT, SE_PWT_FORMAT_FREE);
    SE_SetTowerFormat();
    f->towerWinStreaks[FRONTIER_MODE_SINGLES][FRONTIER_LVL_50] = 4; // Hoenn FREE
    SE_UseSinnohTowerData();
    EXPECT_EQ(gSaveBlock3Ptr->seFormats.towerLive, SE_PWT_FORMAT_STANDARD);
    SE_SetTowerFormat(); // Sinnoh FREE: empty
    EXPECT_EQ(f->towerWinStreaks[FRONTIER_MODE_SINGLES][FRONTIER_LVL_50], 0);
    SE_UseHoennTowerData();
    EXPECT_EQ(f->towerWinStreaks[FRONTIER_MODE_SINGLES][FRONTIER_LVL_50], 9);
    SE_SetTowerFormat();
    EXPECT_EQ(f->towerWinStreaks[FRONTIER_MODE_SINGLES][FRONTIER_LVL_50], 4);
    SE_TowerFormatToStandard();
}

TEST("SE formats: the old Sinnoh Dynamax Challenge records become Sinnoh's FREE records")
{
    struct BattleFrontier *f = &gSaveBlock2Ptr->frontier;

    ResetFormatSlots();
    FlagSet(FLAG_SE_TOWER_DATA_SINNOH);
    VarSet(VAR_SE_DMAX_TOWER_DATA + 0, 6);  // singles lvl 50 streak
    VarSet(VAR_SE_DMAX_TOWER_DATA + 3, 21); // singles open record
    VarSet(VAR_SE_DMAX_TOWER_DATA + 4, 1);  // singles lvl 50 streak active
    f->towerWinStreaks[FRONTIER_MODE_SINGLES][FRONTIER_LVL_50] = 2;
    VarSet(VAR_SE_PWT_FORMAT, SE_PWT_FORMAT_FREE);
    SE_SetTowerFormat();
    EXPECT_EQ(f->towerWinStreaks[FRONTIER_MODE_SINGLES][FRONTIER_LVL_50], 6);
    EXPECT_EQ(f->towerRecordWinStreaks[FRONTIER_MODE_SINGLES][FRONTIER_LVL_OPEN], 21);
    EXPECT(f->winStreakActiveFlags & STREAK_TOWER_SINGLES_50);
    EXPECT_EQ(VarGet(VAR_SE_DMAX_TOWER_DATA), 0);
    SE_TowerFormatToStandard();
    EXPECT_EQ(f->towerWinStreaks[FRONTIER_MODE_SINGLES][FRONTIER_LVL_50], 2);
    FlagClear(FLAG_SE_TOWER_DATA_SINNOH);
    ResetFormatSlots();
}

TEST("SE formats: the Battle Dome keeps TACTICAL and FREE records apart")
{
    struct BattleFrontier *f = &gSaveBlock2Ptr->frontier;

    ResetFormatSlots();
    f->domeWinStreaks[FRONTIER_MODE_SINGLES][FRONTIER_LVL_50] = 8;
    f->domeHasWonSingles50 = TRUE;
    VarSet(VAR_SE_PWT_FORMAT, SE_PWT_FORMAT_TACTICAL);
    SE_SetDomeFormat();
    EXPECT_EQ(f->domeWinStreaks[FRONTIER_MODE_SINGLES][FRONTIER_LVL_50], 0);
    EXPECT(!f->domeHasWonSingles50);
    SE_DomeFormatToStandard();
    EXPECT_EQ(f->domeWinStreaks[FRONTIER_MODE_SINGLES][FRONTIER_LVL_50], 8);
    EXPECT(f->domeHasWonSingles50);
}

TEST("SE Dynamax: Magnolia, Hop and Leon appear in order")
{
    FlagClear(FLAG_SE_SINNOH_LEAGUE_CLEARED);
    FlagClear(FLAG_SE_DMAX_GOT_BAND);
    FlagClear(FLAG_SE_DMAX_HOP_WON);
    EXPECT(SE_DMAX_IsObjectHidden(FLAG_SE_DOBJ_MAGNOLIA_FIGHT_AREA));
    FlagSet(FLAG_SE_SINNOH_LEAGUE_CLEARED);
    EXPECT(!SE_DMAX_IsObjectHidden(FLAG_SE_DOBJ_MAGNOLIA_FIGHT_AREA));
    EXPECT(SE_DMAX_IsObjectHidden(FLAG_SE_DOBJ_BATTLE_PARK));
    FlagSet(FLAG_SE_DMAX_GOT_BAND);
    EXPECT(SE_DMAX_IsObjectHidden(FLAG_SE_DOBJ_MAGNOLIA_FIGHT_AREA));
    EXPECT(!SE_DMAX_IsObjectHidden(FLAG_SE_DOBJ_BATTLE_PARK));
    EXPECT(SE_DMAX_IsObjectHidden(FLAG_SE_DOBJ_LEON));
    FlagSet(FLAG_SE_DMAX_HOP_WON);
    EXPECT(!SE_DMAX_IsObjectHidden(FLAG_SE_DOBJ_LEON));
}
