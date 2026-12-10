#include "global.h"
#include "event_data.h"

// Super Emerald: Dynamax in Sinnoh's Battle Park. Objects of Magnolia, Hop and Leon (FLAG_SE_DOBJ_*):
// TRUE if hidden at this point.
bool32 SE_DMAX_IsObjectHidden(u16 flagId)
{
    switch (flagId)
    {
    case FLAG_SE_DOBJ_MAGNOLIA_FIGHT_AREA:
        return !FlagGet(FLAG_SE_SINNOH_LEAGUE_CLEARED) || FlagGet(FLAG_SE_DMAX_GOT_BAND);
    case FLAG_SE_DOBJ_BATTLE_PARK:
        return !FlagGet(FLAG_SE_DMAX_GOT_BAND);
    case FLAG_SE_DOBJ_LEON:
        return !FlagGet(FLAG_SE_DMAX_HOP_WON);
    }
    return FALSE;
}
