#include "global.h"
#include "test/test.h"
#include "event_data.h"
#include "constants/flags.h"
#include "constants/frontier_util.h"
#include "constants/battle_frontier.h"
#include "constants/vars.h"

// Super Emerald: Dynamax in the Battle Park and the Battle Tower's Dynamax challenge (AUDIT pass 28)
void SE_UseDmaxTowerData(void);
void SE_UseNormalTowerSlot(void);
bool32 SE_DMAX_IsObjectHidden(u16 flagId);

TEST("SE Dynamax: the Battle Tower's Dynamax challenge keeps its own singles records")
{
    struct BattleFrontier *f = &gSaveBlock2Ptr->frontier;
    u32 i;

    FlagClear(FLAG_SE_TOWER_DATA_DMAX);
    FlagClear(FLAG_SE_DYNAMAX_BATTLE);
    for (i = 0; i < 5; i++)
        VarSet(VAR_SE_DMAX_TOWER_DATA + i, 0);
    f->towerWinStreaks[FRONTIER_MODE_SINGLES][FRONTIER_LVL_50] = 12;
    f->towerRecordWinStreaks[FRONTIER_MODE_SINGLES][FRONTIER_LVL_OPEN] = 40;
    f->towerWinStreaks[FRONTIER_MODE_DOUBLES][FRONTIER_LVL_50] = 7;
    f->winStreakActiveFlags |= STREAK_TOWER_SINGLES_50;

    SE_UseDmaxTowerData();
    EXPECT(FlagGet(FLAG_SE_DYNAMAX_BATTLE));
    EXPECT_EQ(f->towerWinStreaks[FRONTIER_MODE_SINGLES][FRONTIER_LVL_50], 0);
    EXPECT_EQ(f->towerRecordWinStreaks[FRONTIER_MODE_SINGLES][FRONTIER_LVL_OPEN], 0);
    EXPECT_EQ(f->towerWinStreaks[FRONTIER_MODE_DOUBLES][FRONTIER_LVL_50], 7);
    EXPECT(!(f->winStreakActiveFlags & STREAK_TOWER_SINGLES_50));
    f->towerWinStreaks[FRONTIER_MODE_SINGLES][FRONTIER_LVL_50] = 3; // a Dynamax streak
    SE_UseDmaxTowerData(); // twice: no second swap
    EXPECT_EQ(f->towerWinStreaks[FRONTIER_MODE_SINGLES][FRONTIER_LVL_50], 3);

    SE_UseNormalTowerSlot();
    EXPECT(!FlagGet(FLAG_SE_DYNAMAX_BATTLE));
    EXPECT_EQ(f->towerWinStreaks[FRONTIER_MODE_SINGLES][FRONTIER_LVL_50], 12);
    EXPECT_EQ(f->towerRecordWinStreaks[FRONTIER_MODE_SINGLES][FRONTIER_LVL_OPEN], 40);
    EXPECT(f->winStreakActiveFlags & STREAK_TOWER_SINGLES_50);
    SE_UseDmaxTowerData();
    EXPECT_EQ(f->towerWinStreaks[FRONTIER_MODE_SINGLES][FRONTIER_LVL_50], 3);
    SE_UseNormalTowerSlot();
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
