#include "global.h"
#include "test/test.h"
#include "event_data.h"
#include "constants/flags.h"

bool32 SE_TERA_IsObjectHidden(u16 flagId);

TEST("SE Tera: Geeta's Route 26 rematch requires all eight Johto badges")
{
    FlagSet(FLAG_SE_TERA_GEETA_MET);
    for (u32 mask = 0; mask < 256; mask++)
    {
        for (u32 i = 0; i < 8; i++)
        {
            if (mask & (1u << i))
                FlagSet(FLAG_JOHTO_BADGE1_GET + i);
            else
                FlagClear(FLAG_JOHTO_BADGE1_GET + i);
        }
        EXPECT_EQ(SE_TERA_IsObjectHidden(FLAG_SE_TOBJ_GEETA_ROUTE26), mask != 255);
    }
    FlagSet(FLAG_SE_TERA_GEETA_REMATCH);
    EXPECT(SE_TERA_IsObjectHidden(FLAG_SE_TOBJ_GEETA_ROUTE26));
    FlagClear(FLAG_SE_TERA_GEETA_REMATCH);
    FlagClear(FLAG_SE_TERA_GEETA_MET);
    EXPECT(SE_TERA_IsObjectHidden(FLAG_SE_TOBJ_GEETA_ROUTE26));
}
