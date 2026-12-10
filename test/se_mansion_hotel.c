#include "global.h"
#include "test/test.h"
#include "data.h"
#include "battle_frontier.h"
#include "wild_encounter.h"
#include "constants/maps.h"
#include "constants/opponents.h"
#include "constants/se_pwt.h"
#include "event_data.h"
#include "clock.h"
#include "constants/event_objects.h"
#include "constants/flags.h"
#include "constants/vars.h"

void SE_HotelSelectGuests(void);
void SE_HotelGuestBattledToday(void);
void SE_HotelGuestSetBattled(void);

// Super Emerald: Pokémon Mansion Hotel. The test build has no game trainer data, so the teams
// (Agatha, Lorelei, the 24 guests) are checked from the .party files (AUDIT pass 26).
extern const struct BattleFrontierTrainer gSEPwtTrainers[];
extern const struct TrainerMon gSEPwtMons[];

static bool32 UNUSED PartyHasSpecies(const struct Trainer *t, enum Species species)
{
    u32 i;
    for (i = 0; i < t->partySize; i++)
        if (t->party[i].species == species)
            return TRUE;
    return FALSE;
}

TEST("SE Hotel: each day five guests from five different regions, and the guests change")
{
    u32 day, i, j, seen = 0;
    for (day = 0; day < 30; day++)
    {
        gSaveBlock1Ptr->dailySeed = day * 2654435761u + 7;
        SE_HotelSelectGuests();
        for (i = 0; i < 5; i++)
        {
            u32 g = VarGet(VAR_TEMP_1 + i);
            EXPECT_LT(g, 24);
            EXPECT_GE(VarGet(VAR_OBJ_GFX_ID_0 + i), OBJ_EVENT_GFX_BRENDAN_NORMAL + 1);
            seen |= 1u << g;
            for (j = 0; j < i; j++)
                EXPECT_NE(g / 3, VarGet(VAR_TEMP_1 + j) / 3); // one guest per region
        }
    }
    EXPECT_GE(__builtin_popcount(seen), 20); // most of the 24 guests show up within a month
}

TEST("SE Hotel: a guest can be battled once a day")
{
    gSpecialVar_0x8009 = 2;
    FlagClear(FLAG_DAILY_SE_HOTEL_GUEST_2);
    SE_HotelGuestBattledToday();
    EXPECT_EQ(gSpecialVar_Result, FALSE);
    SE_HotelGuestSetBattled();
    SE_HotelGuestBattledToday();
    EXPECT_EQ(gSpecialVar_Result, TRUE);
    DoDailyEvents(1);
    SE_HotelGuestBattledToday();
    EXPECT_EQ(gSpecialVar_Result, FALSE);
}

TEST("SE Hotel: no wild Pokémon in the hotel")
{
    static const u16 maps[] = {MAP_POKEMON_MANSION_1F, MAP_POKEMON_MANSION_2F, MAP_POKEMON_MANSION_3F, MAP_POKEMON_MANSION_B1F};
    u32 i, h;
    for (i = 0; i < ARRAY_COUNT(maps); i++)
        for (h = 0; gWildMonHeaders[h].mapGroup != MAP_GROUP(MAP_UNDEFINED); h++)
            EXPECT(!(gWildMonHeaders[h].mapGroup == MAP_GROUP(maps[i]) && gWildMonHeaders[h].mapNum == MAP_NUM(maps[i])));
}
