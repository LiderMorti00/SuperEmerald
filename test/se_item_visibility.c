#include "global.h"
#include "test/test.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "overworld.h"
#include "constants/event_objects.h"
#include "constants/flags.h"
#include "constants/maps.h"

static const struct
{
    u16 map;
    u16 flag;
    s16 oldX, oldY, newX, newY;
} sRelocatedItems[] = {
    { MAP_FUEGO_IRONWORKS_INSIDE_SINNOH, FLAG_ITEM_FUEGOIRONWORKS_INSIDE_RED_SHARD, 28, 16, 28, 15 },
    { MAP_LAVARIDGE_TOWN, FLAG_SFR_ITEM_HOUNDOOMINITE, 18, 16, 17, 17 },
    { MAP_MAUVILLE_CITY, FLAG_SFR_ITEM_LOPUNNITE, 34, 18, 34, 17 },
    { MAP_NEW_MAUVILLE_INSIDE, FLAG_SFR_ITEM_AMPHAROSITE, 35, 39, 35, 38 },
    { MAP_ROCKET_HIDEOUT_B3F, FLAG_HIDE_ROCKET_HIDEOUT_B3F_TM21, 19, 14, 19, 13 },
    { MAP_CANALAVE_CITY_SINNOH, FLAG_ITEM_CANALAVECITY_TM_U_TURN, 6, 65, 8, 64 },
    { MAP_ROUTE116, FLAG_ITEM_ROUTE_116_REPEL, 10, 17, 12, 17 },
    { MAP_ROUTE102, FLAG_ITEM_ROUTE_102_POTION, 11, 15, 11, 14 },
    { MAP_ROUTE209_SINNOH, FLAG_SN_ITEM_TRICK_HOUSE_PUZZLE_2_HARBOR_MAIL, 49, 55, 47, 55 },
    { MAP_ROUTE209_SINNOH, FLAG_ITEM_SN_ROUTE209_TM47, 63, 25, 63, 24 },
    { MAP_ROUTE210_NORTH_SINNOH, FLAG_SN_ITEM_JAGGED_PASS_BURN_HEAL, 70, 20, 70, 19 },
    { MAP_FIVE_ISLAND_MEADOW, FLAG_HIDE_FIVE_ISLAND_MEADOW_MAX_POTION, 12, 11, 12, 10 },
};

TEST("SE map saves: previously obscured item balls move to their new visible tiles")
{
    for (u32 i = 0; i < ARRAY_COUNT(sRelocatedItems); i++)
    {
        u8 group = MAP_GROUP(sRelocatedItems[i].map);
        u8 num = MAP_NUM(sRelocatedItems[i].map);
        gSaveBlock1Ptr->location.mapGroup = group;
        gSaveBlock1Ptr->location.mapNum = num;
        gMapHeader = *Overworld_GetMapHeaderByGroupAndId(group, num);
        LoadObjEventTemplatesFromHeader();
        struct ObjectEventTemplate *templates = gSaveBlock1Ptr->objectEventTemplates;
        bool32 found = FALSE;
        for (u32 j = 0; j < gMapHeader.events->objectEventCount; j++)
        {
            struct ObjectEventTemplate *item = &templates[j];
            if (item->flagId != sRelocatedItems[i].flag)
                continue;
            found = TRUE;
            EXPECT_EQ(item->graphicsId, OBJ_EVENT_GFX_ITEM_BALL);
            EXPECT_EQ(item->x, sRelocatedItems[i].newX);
            EXPECT_EQ(item->y, sRelocatedItems[i].newY);
            item->x = sRelocatedItems[i].oldX;
            item->y = sRelocatedItems[i].oldY;
            gObjectEvents[0].active = TRUE;
            gObjectEvents[0].isPlayer = FALSE;
            gObjectEvents[0].mapGroup = group;
            gObjectEvents[0].mapNum = num;
            gObjectEvents[0].localId = item->localId;
            FlagSet(item->flagId);
            EXPECT(SE_RefreshSavedMapObjects());
            EXPECT_EQ(item->x, sRelocatedItems[i].newX);
            EXPECT_EQ(item->y, sRelocatedItems[i].newY);
            EXPECT(!gObjectEvents[0].active);
            EXPECT(FlagGet(item->flagId));
            EXPECT(!SE_RefreshSavedMapObjects());
            break;
        }
        EXPECT(found);
    }
}

TEST("SE map saves: both relocated Route 209 items are refreshed at once")
{
    const u8 group = MAP_GROUP(MAP_ROUTE209_SINNOH);
    const u8 num = MAP_NUM(MAP_ROUTE209_SINNOH);
    gSaveBlock1Ptr->location.mapGroup = group;
    gSaveBlock1Ptr->location.mapNum = num;
    gMapHeader = *Overworld_GetMapHeaderByGroupAndId(group, num);
    LoadObjEventTemplatesFromHeader();
    struct ObjectEventTemplate *templates = gSaveBlock1Ptr->objectEventTemplates;
    struct ObjectEventTemplate *potion = NULL, *tm = NULL;
    for (u32 i = 0; i < gMapHeader.events->objectEventCount; i++)
    {
        if (templates[i].flagId == FLAG_SN_ITEM_TRICK_HOUSE_PUZZLE_2_HARBOR_MAIL)
            potion = &templates[i];
        else if (templates[i].flagId == FLAG_ITEM_SN_ROUTE209_TM47)
            tm = &templates[i];
    }
    EXPECT(potion != NULL);
    EXPECT(tm != NULL);
    potion->x = 49;
    tm->y = 25;
    EXPECT(SE_RefreshSavedMapObjects());
    EXPECT_EQ(potion->x, 47);
    EXPECT_EQ(tm->y, 24);
    EXPECT(!SE_RefreshSavedMapObjects());
}
