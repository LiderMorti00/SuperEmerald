#include "global.h"
#include "test/test.h"
#include "bug_contest.h"
#include "event_data.h"
#include "pokemon.h"
#include "constants/items.h"
#include "constants/battle.h"
#include "constants/pokemon.h"
#include "constants/species.h"
#include "constants/vars.h"

TEST("SE Bug Contest: use the submitted catch, not a reused special variable")
{
    CreateMon(&gParties[B_TRAINER_PLAYER][0], SPECIES_MUDKIP, 50, 0, OTID_STRUCT_PLAYER_ID);
    CreateMon(&gParties[B_TRAINER_PLAYER][1], SPECIES_CATERPIE, 50, 0, OTID_STRUCT_PLAYER_ID);
    CreateMon(&gParties[B_TRAINER_PLAYER][2], SPECIES_SCYTHER, 50, 0, OTID_STRUCT_PLAYER_ID);

    VarSet(VAR_BUG_CONTEST_SELECTED_MON, 2);
    VarSet(VAR_0x8004, 1); // another field script reused the menu selection variable
    ShowBugContestChosenMon();
    EXPECT_EQ(gSpecialVar_Result, 30); // Scyther's judging scene object

    JudgeBugContestMon();
    EXPECT(gSpecialVar_Result >= 1 && gSpecialVar_Result <= 3);
    EXPECT_NE(VarGet(VAR_0x8005), ITEM_NONE);

    // An invalid or reset slot cannot select the original lead or index beyond the party.
    VarSet(VAR_BUG_CONTEST_SELECTED_MON, PARTY_SIZE);
    ShowBugContestChosenMon();
    EXPECT_EQ(gSpecialVar_Result, 0);
    JudgeBugContestMon();
    EXPECT_EQ(gSpecialVar_Result, 0);
    EXPECT_EQ(VarGet(VAR_0x8005), ITEM_NONE);
    TransferBugContestMon();
    EXPECT_EQ(gSpecialVar_Result, MON_CANT_GIVE);
    EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_SPECIES), SPECIES_MUDKIP);
}

TEST("SE Bug Contest: ending a session clears the submitted slot but not an owed prize")
{
    VarSet(VAR_BUG_CONTEST_SELECTED_MON, 2);
    VarSet(VAR_BUG_CONTEST_PENDING_PRIZE, ITEM_SUN_STONE);
    FlagSet(FLAG_SYS_BUG_CONTEST_MODE);
    ExitBugContestMode();

    EXPECT(!FlagGet(FLAG_SYS_BUG_CONTEST_MODE));
    EXPECT_EQ(VarGet(VAR_BUG_CONTEST_SELECTED_MON), 0);
    EXPECT_EQ(VarGet(VAR_BUG_CONTEST_PENDING_PRIZE), ITEM_SUN_STONE);
}
