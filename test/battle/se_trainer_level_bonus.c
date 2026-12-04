#include "global.h"
#include "test/test.h"
#include "battle_setup.h"
#include "event_data.h"
#include "malloc.h"
#include "constants/trainers.h"

// Super Emerald: Sinnoh story trainers are 6 levels stronger once the player is the KANTO CHAMPION.
static u32 LevelAfterBonus(bool32 kantoChampion, u16 trainerNum)
{
    struct Pokemon *party = AllocZeroed(PARTY_SIZE * sizeof(struct Pokemon));
    u32 level;

    CreateMon(&party[0], SPECIES_GARCHOMP, 70, 0, OTID_STRUCT_PRESET(0));
    if (kantoChampion)
        FlagSet(FLAG_SE_KANTO_CHAMPION);
    else
        FlagClear(FLAG_SE_KANTO_CHAMPION);
    ApplySeTrainerLevelBonus(party, trainerNum);
    level = GetMonData(&party[0], MON_DATA_LEVEL);
    FlagClear(FLAG_SE_KANTO_CHAMPION);
    Free(party);
    return level;
}

TEST("SE level bonus: Sinnoh story trainers gain 6 levels after the player beats RED")
{
    EXPECT_EQ(LevelAfterBonus(FALSE, TRAINER_SE_CHAMPION_CYNTHIA), 70);
    EXPECT_EQ(LevelAfterBonus(TRUE, TRAINER_SE_CHAMPION_CYNTHIA), 76);
    EXPECT_EQ(LevelAfterBonus(TRUE, TRAINER_SE_LEADER_ROARK), 76);
}

TEST("SE level bonus: rematches and other regions are not affected")
{
    EXPECT_EQ(LevelAfterBonus(TRUE, TRAINER_SE_CHAMPION_CYNTHIA_REMATCH), 70);
    EXPECT_EQ(LevelAfterBonus(TRUE, TRAINER_SE_LEADER_CLAIR), 70);
}
