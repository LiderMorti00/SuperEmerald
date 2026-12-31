#include "global.h"
#include "test/test.h"
#include "event_data.h"
#include "field_player_avatar.h"
#include "item.h"
#include "se_bikes.h"
#include "se_favourites.h"
#include "constants/items.h"
#include "constants/maps.h"
#include "constants/metatile_behaviors.h"

// Super Emerald: Rydel's errands and the Combined Bike.

u16 SE_GetRydelStatus(void);
void SE_RydelOfferErrands(void);
u16 SE_RydelGiveCombinedBike(void);
u16 SE_GetPlayerBikeKind(void);

TEST("SE bikes: the errands count only once Rydel has asked, in any order")
{
    gPlayerAvatar.flags = PLAYER_AVATAR_FLAG_MACH_BIKE;
    SE_CyclingRoadFinished(30 * 60);
    EXPECT_EQ(SE_GetRydelStatus(), SE_RYDEL_STATUS_NOT_OFFERED);
    SE_RydelOfferErrands();
    EXPECT_EQ(SE_GetRydelStatus(), SE_RYDEL_STATUS_NONE_DONE);
    SE_CyclingRoadFinished(SE_RYDEL_CYCLING_FRAMES); // a minute is too slow
    EXPECT_EQ(SE_GetRydelStatus(), SE_RYDEL_STATUS_NONE_DONE);
    gPlayerAvatar.flags = PLAYER_AVATAR_FLAG_ACRO_BIKE;
    SE_CyclingRoadFinished(SE_RYDEL_CYCLING_FRAMES - 1);
    EXPECT_EQ(SE_GetRydelStatus(), SE_RYDEL_STATUS_NONE_DONE);
    gPlayerAvatar.flags = PLAYER_AVATAR_FLAG_MACH_BIKE;
    SE_CyclingRoadFinished(SE_RYDEL_CYCLING_FRAMES - 1);
    EXPECT_EQ(SE_GetRydelStatus(), SE_RYDEL_STATUS_MACH_DONE);
}

TEST("SE bikes: 20 rail steps on the Acro Bike finish the Acro errand")
{
    u32 i;
    SE_RydelOfferErrands();
    gPlayerAvatar.flags = PLAYER_AVATAR_FLAG_ACRO_BIKE;
    gSaveBlock1Ptr->location.mapGroup = MAP_GROUP(MAP_ROUTE110);
    gSaveBlock1Ptr->location.mapNum = MAP_NUM(MAP_ROUTE110);
    for (i = 0; i < SE_RYDEL_RAIL_STEPS_GOAL; i++)
        SE_BikeErrandStep(MB_HORIZONTAL_RAIL);
    EXPECT_EQ(SE_GetRydelStatus(), SE_RYDEL_STATUS_NONE_DONE);

    gSaveBlock1Ptr->location.mapGroup = MAP_GROUP(MAP_ROUTE119);
    gSaveBlock1Ptr->location.mapNum = MAP_NUM(MAP_ROUTE119);
    for (i = 0; i < SE_RYDEL_RAIL_STEPS_GOAL - 1; i++)
        SE_BikeErrandStep(MB_HORIZONTAL_RAIL);
    SE_BikeErrandStep(MB_NORMAL); // not a rail
    EXPECT_EQ(SE_GetRydelStatus(), SE_RYDEL_STATUS_NONE_DONE);
    gPlayerAvatar.flags = PLAYER_AVATAR_FLAG_MACH_BIKE;
    SE_BikeErrandStep(MB_VERTICAL_RAIL); // wrong bike
    EXPECT_EQ(SE_GetRydelStatus(), SE_RYDEL_STATUS_NONE_DONE);
    gPlayerAvatar.flags = PLAYER_AVATAR_FLAG_ACRO_BIKE;
    SE_BikeErrandStep(MB_ISOLATED_VERTICAL_RAIL);
    EXPECT_EQ(SE_GetRydelStatus(), SE_RYDEL_STATUS_ACRO_DONE);
}

TEST("SE bikes: the Mach Bike becomes the Combined Bike once, in Mach mode and the same slot")
{
    AddBagItem(ITEM_MACH_BIKE, 1);
    SE_SetFavourite(2, ITEM_MACH_BIKE);
    VarSet(VAR_SE_RYDEL_BIKE, SE_RYDEL_ERRANDS_GIVEN | SE_RYDEL_MACH_DONE | SE_RYDEL_ACRO_DONE);
    EXPECT_EQ(SE_GetRydelStatus(), SE_RYDEL_STATUS_READY);
    EXPECT(SE_RydelGiveCombinedBike());
    EXPECT(!CheckBagHasItem(ITEM_MACH_BIKE, 1));
    EXPECT(CheckBagHasItem(ITEM_COMBINED_BIKE, 1));
    EXPECT_EQ(SE_GetFavourite(2), ITEM_COMBINED_BIKE);
    EXPECT_EQ(SE_CombinedBikeModeFlag(), PLAYER_AVATAR_FLAG_MACH_BIKE);
    EXPECT_EQ(SE_GetRydelStatus(), SE_RYDEL_STATUS_COMBINED);
    EXPECT(!SE_RydelGiveCombinedBike()); // no second bike
    EXPECT(!CheckBagHasItem(ITEM_COMBINED_BIKE, 2));
    EXPECT_EQ(SE_GetPlayerBikeKind(), 2);
}

TEST("SE bikes: from the Acro Bike the Combined Bike starts in Acro mode; no bike, no upgrade")
{
    VarSet(VAR_SE_RYDEL_BIKE, SE_RYDEL_ERRANDS_GIVEN | SE_RYDEL_MACH_DONE | SE_RYDEL_ACRO_DONE);
    EXPECT(!SE_RydelGiveCombinedBike()); // the bike is in the PC
    EXPECT_EQ(SE_GetRydelStatus(), SE_RYDEL_STATUS_READY);
    AddBagItem(ITEM_ACRO_BIKE, 1);
    EXPECT_EQ(SE_GetPlayerBikeKind(), 1);
    EXPECT(SE_RydelGiveCombinedBike());
    EXPECT(!CheckBagHasItem(ITEM_ACRO_BIKE, 1));
    EXPECT_EQ(SE_CombinedBikeModeFlag(), PLAYER_AVATAR_FLAG_ACRO_BIKE);
    EXPECT_EQ(SE_GetBikeToForceOn(), PLAYER_AVATAR_FLAG_ACRO_BIKE);
}
