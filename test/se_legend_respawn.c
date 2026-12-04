#include "global.h"
#include "test/test.h"
#include "event_data.h"
#include "pokedex.h"

void SeRespawnDefeatedLegendaries(void);

// Super Emerald: knocked-out legendaries come back after a HALL OF FAME entry, caught ones do not.
TEST("SE legend respawn: a defeated legendary comes back, a caught one stays gone")
{
    u32 regirock = SpeciesToNationalPokedexNum(SPECIES_REGIROCK);
    u32 uxie = SpeciesToNationalPokedexNum(SPECIES_UXIE);

    FlagSet(FLAG_DEFEATED_REGIROCK);
    FlagSet(FLAG_HIDE_REGIROCK);
    FlagSet(FLAG_SN_DONE_UXIE);
    FlagSet(FLAG_SN_HIDE_UXIE);
    GetSetPokedexFlag(uxie, FLAG_SET_SEEN);
    GetSetPokedexFlag(uxie, FLAG_SET_CAUGHT);
    EXPECT(!GetSetPokedexFlag(regirock, FLAG_GET_CAUGHT));

    SeRespawnDefeatedLegendaries();

    EXPECT(!FlagGet(FLAG_DEFEATED_REGIROCK));
    EXPECT(!FlagGet(FLAG_HIDE_REGIROCK));
    EXPECT(FlagGet(FLAG_SN_DONE_UXIE));
    EXPECT(FlagGet(FLAG_SN_HIDE_UXIE));
}
