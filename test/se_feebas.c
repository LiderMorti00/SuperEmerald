#include "global.h"
#include "test/test.h"
#include "wild_encounter.h"
#include "constants/maps.h"

// Super Emerald: Feebas bites anywhere on Route 119 with any rod, 5% of the time.
TEST("SE Feebas: 5% bite anywhere on Route 119, never elsewhere")
{
    u32 i, bites = 0;
    gSaveBlock1Ptr->location.mapGroup = MAP_GROUP(MAP_ROUTE119);
    gSaveBlock1Ptr->location.mapNum = MAP_NUM(MAP_ROUTE119);
    for (i = 0; i < 2000; i++)
        bites += SE_IsRoute119FeebasBite();
    EXPECT_GT(bites, 50);   // expected 100
    EXPECT_LT(bites, 160);
    gSaveBlock1Ptr->location.mapGroup = MAP_GROUP(MAP_ROUTE118);
    gSaveBlock1Ptr->location.mapNum = MAP_NUM(MAP_ROUTE118);
    for (i = 0; i < 500; i++)
        EXPECT_EQ(SE_IsRoute119FeebasBite(), FALSE);
}
