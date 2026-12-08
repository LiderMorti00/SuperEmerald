#include "global.h"
#include "test/test.h"
#include "event_data.h"
#include "item.h"
#include "se_favourites.h"
#include "constants/items.h"

// Super Emerald: four favourite key items for SELECT. Slot 0 is the old registered item.

TEST("SE favourites: slot 0 is the item registered in older saves")
{
    gSaveBlock1Ptr->registeredItem = ITEM_MACH_BIKE;
    EXPECT_EQ(SE_GetFavourite(0), ITEM_MACH_BIKE);
    EXPECT_EQ(SE_GetFavouriteSlot(ITEM_MACH_BIKE), 0);
    EXPECT_EQ(SE_GetFavourite(1), ITEM_NONE);
}

TEST("SE favourites: an item is in one slot only, and can be replaced or removed")
{
    gSaveBlock1Ptr->registeredItem = ITEM_NONE;
    SE_SetFavourite(1, ITEM_OLD_ROD);
    SE_SetFavourite(2, ITEM_ITEMFINDER);
    SE_SetFavourite(3, ITEM_OLD_ROD); // moved, not copied
    EXPECT_EQ(SE_GetFavourite(1), ITEM_NONE);
    EXPECT_EQ(SE_GetFavourite(3), ITEM_OLD_ROD);
    SE_SetFavourite(2, ITEM_SUPER_ROD); // replaces the Itemfinder
    EXPECT(!SE_IsFavourite(ITEM_ITEMFINDER));
    SE_RemoveFavourite(ITEM_OLD_ROD);
    EXPECT_EQ(SE_GetFavourite(3), ITEM_NONE);
    EXPECT_EQ(SE_GetFavourite(2), ITEM_SUPER_ROD);
}

TEST("SE favourites: the Mauville bike swap keeps the bike's slot")
{
    gSaveBlock1Ptr->registeredItem = ITEM_OLD_ROD;
    SE_SetFavourite(2, ITEM_MACH_BIKE);
    SwapRegisteredBike();
    EXPECT_EQ(SE_GetFavourite(2), ITEM_ACRO_BIKE);
    EXPECT(!SE_IsFavourite(ITEM_MACH_BIKE));
    SwapRegisteredBike();
    EXPECT_EQ(SE_GetFavourite(2), ITEM_MACH_BIKE);
    EXPECT_EQ(SE_GetFavourite(0), ITEM_OLD_ROD);
}
