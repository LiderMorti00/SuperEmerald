#include "global.h"
#include "event_data.h"
#include "pokemon.h"
#include "overworld.h"
#include "constants/flags.h"
#include "constants/game_stat.h"

// Super Emerald: one ribbon for each League besides Hoenn's (which gives the Champion Ribbon).
// The unused gift ribbon slots hold them: Marine = Johto, Land = Kanto, Sky = Sinnoh
// (their names in the PokeNav come from pokenav_ribbons_summary.c).
// VAR_0x8004: 0 Johto, 1 Kanto, 2 Sinnoh. Every Pokemon in the party (not eggs) gets it.
void SE_GiveLeagueRibbon(void)
{
    u32 i, region = gSpecialVar_0x8004, ribbonGet = FALSE;
    u8 val = TRUE;

    if (region > 2)
        return;
    for (i = 0; i < PARTY_SIZE; i++)
    {
        struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][i];
        if (!GetMonData(mon, MON_DATA_SANITY_HAS_SPECIES) || GetMonData(mon, MON_DATA_SANITY_IS_EGG))
            continue;
        if (GetMonData(mon, MON_DATA_MARINE_RIBBON + region))
            continue;
        SetMonData(mon, MON_DATA_MARINE_RIBBON + region, &val);
        ribbonGet = TRUE;
    }
    if (ribbonGet)
    {
        IncrementGameStat(GAME_STAT_RECEIVED_RIBBONS);
        FlagSet(FLAG_SYS_RIBBON_GET);
    }
}
