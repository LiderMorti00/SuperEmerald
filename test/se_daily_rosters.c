#include "global.h"
#include "test/test.h"
#include "clock.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "overworld.h"
#include "script.h"
#include "sinnoh_specials.h"
#include "constants/event_objects.h"
#include "constants/flags.h"
#include "constants/maps.h"
#include "constants/species.h"
#include "constants/vars.h"

void SE_HotelGuestSetBattled(void);
void SinnohRestaurantCouple(void);

static void SetMapWithSavedGuest(u16 map)
{
    const u8 group = MAP_GROUP(map);
    const u8 num = MAP_NUM(map);
    gSaveBlock1Ptr->location.mapGroup = group;
    gSaveBlock1Ptr->location.mapNum = num;
    gMapHeader = *Overworld_GetMapHeaderByGroupAndId(group, num);

    for (u32 i = 0; i < gMapHeader.events->objectEventCount; i++)
    {
        const struct ObjectEventTemplate *template = &gMapHeader.events->objectEvents[i];
        if (template->graphicsId == OBJ_EVENT_GFX_VAR_0)
            gObjectEvents[0].localId = template->localId;
    }

    gObjectEvents[0].active = TRUE;
    gObjectEvents[0].mapGroup = group;
    gObjectEvents[0].mapNum = num;
    gObjectEvents[0].graphicsId = OBJ_EVENT_GFX_POKE_BALL;
    VarSet(VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_POKE_BALL);
    VarSet(VAR_DAYS, 10);
}

TEST("SE Hotel: loading the saved floor refreshes the guests and their graphics")
{
    SetMapWithSavedGuest(MAP_POKEMON_MANSION_2F);
    gSaveBlock1Ptr->dailySeed = 123;
    VarSet(VAR_TEMP_6, 9);
    VarSet(VAR_TEMP_1, 0xFFFF);
    RunOnLoadMapScript();

    EXPECT_EQ(VarGet(VAR_TEMP_6), 10);
    EXPECT(VarGet(VAR_TEMP_1) < 24);
    EXPECT_EQ(gObjectEvents[0].graphicsId, VarGet(VAR_OBJ_GFX_ID_0));
    EXPECT(gObjectEvents[0].graphicsId != OBJ_EVENT_GFX_POKE_BALL);

    u16 guest = VarGet(VAR_TEMP_1);
    FlagSet(FLAG_DAILY_SE_HOTEL_GUEST_0);
    RunOnLoadMapScript();
    EXPECT_EQ(VarGet(VAR_TEMP_1), guest);
    EXPECT(FlagGet(FLAG_DAILY_SE_HOTEL_GUEST_0));
}

TEST("SE Saffron Dojo: the restored FRLG trainers and prizes are static")
{
    const struct MapHeader *header = Overworld_GetMapHeaderByGroupAndId(MAP_GROUP(MAP_SAFFRON_CITY_DOJO), MAP_NUM(MAP_SAFFRON_CITY_DOJO));
    u32 trainers = 0, gifts = 0;

    for (u32 i = 0; i < header->events->objectEventCount; i++)
    {
        const struct ObjectEventTemplate *obj = &header->events->objectEvents[i];
        EXPECT_NE(obj->graphicsId, OBJ_EVENT_GFX_VAR_0);
        if (obj->graphicsId == OBJ_EVENT_GFX_BLACK_BELT_FRLG)
        {
            EXPECT_EQ(obj->flagId, 0);
            trainers++;
        }
        else if (obj->graphicsId == OBJ_EVENT_GFX_ITEM_BALL)
            gifts++;
    }

    EXPECT_EQ(trainers, 5);
    EXPECT_EQ(gifts, 2);
}

TEST("SE Valor restaurant: loading the map assigns the day's diners to tables")
{
    SetMapWithSavedGuest(MAP_VALOR_LAKEFRONT_RESTAURANT_SINNOH);
    RunOnLoadMapScript();

    EXPECT_EQ(VarGet(VAR_TEMP_6), 10);
    EXPECT_EQ(gObjectEvents[0].graphicsId, VarGet(VAR_OBJ_GFX_ID_0));
    EXPECT(gObjectEvents[0].graphicsId != OBJ_EVENT_GFX_POKE_BALL);

    for (u32 table = 0, assigned = 0; table < 5; table++)
    {
        gSpecialVar_0x8004 = table;
        SinnohRestaurantCouple();
        EXPECT(gSpecialVar_Result < 9);
        EXPECT(!(assigned & (1u << gSpecialVar_Result)));
        assigned |= 1u << gSpecialVar_Result;
    }
}

TEST("SE Hotel: an old guest battle cannot use up the next day's slot")
{
    gSpecialVar_0x8009 = 0;
    FlagClear(FLAG_DAILY_SE_HOTEL_GUEST_0);
    VarSet(VAR_TEMP_6, 9);
    VarSet(VAR_DAYS, 10);
    SE_HotelGuestSetBattled();
    EXPECT(!FlagGet(FLAG_DAILY_SE_HOTEL_GUEST_0));

    VarSet(VAR_TEMP_6, 10);
    SE_HotelGuestSetBattled();
    EXPECT(FlagGet(FLAG_DAILY_SE_HOTEL_GUEST_0));
}

TEST("SE News Press: a request persists until the game processes a new day")
{
    VarSet(VAR_SN_NEWSPRESS_SPECIES, SPECIES_PIKACHU);
    SinnohNewsPressPick();
    EXPECT_EQ(gSpecialVar_0x8004, SPECIES_PIKACHU);

    DoDailyEvents(1);
    EXPECT_EQ(VarGet(VAR_SN_NEWSPRESS_SPECIES), SPECIES_NONE);
    SinnohNewsPressPick();
    EXPECT_NE(gSpecialVar_0x8004, SPECIES_NONE);
    EXPECT_EQ(VarGet(VAR_SN_NEWSPRESS_SPECIES), gSpecialVar_0x8004);
}

TEST("SE honey trees: two trees and the pending tree from an older save stay independent")
{
    VarSet(VAR_DAYS, 10);
    VarSet(VAR_SN_HONEY_TREE, 2);
    VarSet(VAR_SN_HONEY_DAY, 10);

    gSpecialVar_0x8004 = 1;
    SinnohHoneySlather();
    SinnohHoneyState();
    EXPECT_EQ(gSpecialVar_Result, 1);
    gSpecialVar_0x8004 = 21;
    SinnohHoneySlather();
    SinnohHoneyState();
    EXPECT_EQ(gSpecialVar_Result, 1);

    DoDailyEvents(1);
    VarSet(VAR_DAYS, 11);
    gSpecialVar_0x8004 = 1;
    SinnohHoneyState();
    EXPECT_EQ(gSpecialVar_Result, 2);
    SinnohHoneyClear();
    SinnohHoneyState();
    EXPECT_EQ(gSpecialVar_Result, 0);

    gSpecialVar_0x8004 = 21;
    SinnohHoneyState();
    EXPECT_EQ(gSpecialVar_Result, 2);
    gSpecialVar_0x8004 = 2;
    SinnohHoneyState();
    EXPECT_EQ(gSpecialVar_Result, 2);
    EXPECT_EQ(VarGet(VAR_SN_HONEY_TREE), 0);
}

TEST("SE berry masters: Hoenn and Sinnoh have independent daily gifts")
{
    FlagClear(FLAG_DAILY_BERRY_MASTER_RECEIVED_BERRY);
    FlagClear(FLAG_DAILY_SE_SINNOH_BERRY_MASTER);

    FlagSet(FLAG_DAILY_BERRY_MASTER_RECEIVED_BERRY);
    EXPECT(!FlagGet(FLAG_DAILY_SE_SINNOH_BERRY_MASTER));

    FlagSet(FLAG_DAILY_SE_SINNOH_BERRY_MASTER);
    FlagClear(FLAG_DAILY_BERRY_MASTER_RECEIVED_BERRY);
    EXPECT(FlagGet(FLAG_DAILY_SE_SINNOH_BERRY_MASTER));

    FlagSet(FLAG_DAILY_BERRY_MASTER_RECEIVED_BERRY);
    DoDailyEvents(1);
    EXPECT(!FlagGet(FLAG_DAILY_BERRY_MASTER_RECEIVED_BERRY));
    EXPECT(!FlagGet(FLAG_DAILY_SE_SINNOH_BERRY_MASTER));
}
