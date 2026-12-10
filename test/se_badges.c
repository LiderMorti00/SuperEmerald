#include "global.h"
#include "test/test.h"
#include "event_data.h"
#include "constants/flags.h"

// Super Emerald: the save window and the Continue screen count the 32 badges of the four regions
TEST("SE badges: the save window counts the badges of every region")
{
    u32 i;
    static const u16 firsts[] = {FLAG_BADGE01_GET, FLAG_JOHTO_BADGE1_GET, FLAG_BADGE09_GET, FLAG_SINNOH_BADGE1_GET};

    for (i = 0; i < 4; i++)
    {
        u32 j;
        for (j = 0; j < 8; j++)
            FlagClear(firsts[i] + j);
    }
    EXPECT_EQ(SE_CountAllBadges(), 0);
    FlagSet(FLAG_BADGE01_GET);
    FlagSet(FLAG_JOHTO_BADGE8_GET);
    FlagSet(FLAG_BADGE16_GET);
    FlagSet(FLAG_SINNOH_BADGE1_GET);
    EXPECT_EQ(SE_CountAllBadges(), 4);
    for (i = 0; i < 4; i++)
    {
        u32 j;
        for (j = 0; j < 8; j++)
            FlagSet(firsts[i] + j);
    }
    EXPECT_EQ(SE_CountAllBadges(), 32);
}
