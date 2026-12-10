#include "global.h"
#include "test/test.h"
#include "item.h"
#include "constants/items.h"

// Super Emerald: the TM/HM pocket moved from SaveBlock1 (64 slots) to SaveBlock3 (AUDIT pass 32)
TEST("SE bag: an old save's TMs move once to the bigger TM/HM pocket")
{
    u32 i;
    struct ItemSlot saved[SE_BAG_TMHM_COUNT];

    memcpy(saved, gSaveBlock3Ptr->seTMsHMs, sizeof(saved));
    memset(gSaveBlock3Ptr->seTMsHMs, 0, sizeof(gSaveBlock3Ptr->seTMsHMs));
    for (i = 0; i < BAG_TMHM_COUNT; i++)
    {
        gSaveBlock1Ptr->bag.TMsHMs[i].itemId = ITEM_TM01 + i;
        gSaveBlock1Ptr->bag.TMsHMs[i].quantity = 0x1234;
    }
    gSaveBlock3Ptr->seTMsHMsMoved = FALSE;
    SE_MoveTMHMPocket();
    EXPECT(gSaveBlock3Ptr->seTMsHMsMoved);
    EXPECT_EQ(gSaveBlock3Ptr->seTMsHMs[0].itemId, ITEM_TM01);
    EXPECT_EQ(gSaveBlock3Ptr->seTMsHMs[63].itemId, ITEM_TM01 + 63);
    EXPECT_EQ(gSaveBlock3Ptr->seTMsHMs[63].quantity, 0x1234);
    EXPECT_EQ(gSaveBlock3Ptr->seTMsHMs[64].itemId, ITEM_NONE);
    EXPECT_EQ(gSaveBlock1Ptr->bag.TMsHMs[0].itemId, ITEM_NONE);
    gSaveBlock3Ptr->seTMsHMs[0].itemId = ITEM_TM02;
    SE_MoveTMHMPocket(); // only once
    EXPECT_EQ(gSaveBlock3Ptr->seTMsHMs[0].itemId, ITEM_TM02);
    SetBagItemsPointers();
    u32 cap = gBagPockets[POCKET_TM_HM].capacity;
    EXPECT_EQ(cap, SE_BAG_TMHM_COUNT);
    EXPECT(gBagPockets[POCKET_TM_HM].itemSlots == gSaveBlock3Ptr->seTMsHMs);
    memcpy(gSaveBlock3Ptr->seTMsHMs, saved, sizeof(saved));
}
