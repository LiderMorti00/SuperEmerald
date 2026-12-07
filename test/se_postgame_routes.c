#include "global.h"
#include "test/test.h"
#include "event_data.h"
#include "item.h"
#include "se_ships.h"
#include "string_util.h"
#include "constants/items.h"
#include "constants/se_ships.h"

// Super Emerald: after the Johto League the player picks the next region. Both orders must
// open the same ships, whichever region comes first, and never strand the player away from Hoenn.

static void SetUpJohtoLeagueCleared(void)
{
    FlagSet(FLAG_SYS_GAME_CLEAR);
    AddBagItem(ITEM_JOHTO_TICKET, 1);
    VarSet(VAR_SE_JOHTO_ARRIVAL, 1);
    FlagSet(FLAG_SE_JOHTO_LEAGUE_CLEARED);
}

TEST("SE postgame: before the Johto League only Olivine and Slateport are linked")
{
    FlagSet(FLAG_SYS_GAME_CLEAR);
    AddBagItem(ITEM_JOHTO_TICKET, 1);
    VarSet(VAR_SE_JOHTO_ARRIVAL, 1);

    EXPECT(SeIsShipRouteOpen(SE_PORT_SLATEPORT, SE_PORT_OLIVINE));
    EXPECT(SeIsShipRouteOpen(SE_PORT_OLIVINE, SE_PORT_SLATEPORT));
    EXPECT(!SeIsShipRouteOpen(SE_PORT_OLIVINE, SE_PORT_VERMILION));
    EXPECT(!SeIsShipRouteOpen(SE_PORT_OLIVINE, SE_PORT_CANALAVE));
    EXPECT(!SeIsShipRouteOpen(SE_PORT_SLATEPORT, SE_PORT_CANALAVE));
}

TEST("SE postgame: Sinnoh first, then Kanto and the Sevii Islands")
{
    SetUpJohtoLeagueCleared();
    // Kanto opens with the League; Sinnoh waits for Prof. Birch's ticket.
    EXPECT(SeIsShipRouteOpen(SE_PORT_OLIVINE, SE_PORT_VERMILION));
    EXPECT(!SeIsShipRouteOpen(SE_PORT_SLATEPORT, SE_PORT_CANALAVE));

    AddBagItem(ITEM_CANALAVE_TICKET, 1);
    EXPECT(SeIsShipRouteOpen(SE_PORT_SLATEPORT, SE_PORT_CANALAVE));
    EXPECT(SeIsShipRouteOpen(SE_PORT_OLIVINE, SE_PORT_CANALAVE));
    VarSet(VAR_SE_SINNOH_ARRIVAL, 1);
    // Home is always one ship away from Canalave.
    EXPECT(SeIsShipRouteOpen(SE_PORT_CANALAVE, SE_PORT_SLATEPORT));
    EXPECT(SeIsShipRouteOpen(SE_PORT_CANALAVE, SE_PORT_OLIVINE));
    EXPECT(SeIsShipRouteOpen(SE_PORT_CANALAVE, SE_PORT_VERMILION));

    // Losing the ticket (sold or tossed) keeps the route once the player has arrived.
    RemoveBagItem(ITEM_CANALAVE_TICKET, 1);
    EXPECT(SeIsShipRouteOpen(SE_PORT_SLATEPORT, SE_PORT_CANALAVE));

    // Kanto afterwards: Vermilion is still open, the islands wait for Bill's pass.
    EXPECT(SeIsShipRouteOpen(SE_PORT_CANALAVE, SE_PORT_VERMILION));
    EXPECT(!SeIsShipRouteOpen(SE_PORT_VERMILION, SE_PORT_SEVII));
    AddBagItem(ITEM_RAINBOW_PASS, 1);
    EXPECT(SeIsShipRouteOpen(SE_PORT_VERMILION, SE_PORT_SEVII));
    EXPECT(SeIsShipRouteOpen(SE_PORT_VERMILION, SE_PORT_SLATEPORT));
}

TEST("SE postgame: Kanto and the Sevii Islands first, then Sinnoh")
{
    SetUpJohtoLeagueCleared();
    EXPECT(SeIsShipRouteOpen(SE_PORT_OLIVINE, SE_PORT_VERMILION));
    FlagSet(FLAG_SE_KANTO_INITIALIZED);
    AddBagItem(ITEM_RAINBOW_PASS, 1);
    EXPECT(SeIsShipRouteOpen(SE_PORT_VERMILION, SE_PORT_SEVII));
    EXPECT(SeIsShipRouteOpen(SE_PORT_VERMILION, SE_PORT_SLATEPORT));
    EXPECT(SeIsShipRouteOpen(SE_PORT_VERMILION, SE_PORT_OLIVINE));

    // Canalave still needs Prof. Birch, from any port.
    EXPECT(!SeIsShipRouteOpen(SE_PORT_VERMILION, SE_PORT_CANALAVE));
    EXPECT(!SeIsShipRouteOpen(SE_PORT_SLATEPORT, SE_PORT_CANALAVE));
    AddBagItem(ITEM_CANALAVE_TICKET, 1);
    EXPECT(SeIsShipRouteOpen(SE_PORT_VERMILION, SE_PORT_CANALAVE));
    EXPECT(SeIsShipRouteOpen(SE_PORT_SLATEPORT, SE_PORT_CANALAVE));
}

TEST("SE postgame: the port card names what a closed route still needs")
{
    SetUpJohtoLeagueCleared();
    EXPECT(SeGetShipRequirement(SE_PORT_SLATEPORT, SE_PORT_CANALAVE) != NULL);
    EXPECT_EQ(StringCompare(SeGetShipRequirement(SE_PORT_SLATEPORT, SE_PORT_CANALAVE), COMPOUND_STRING("Ask Prof. Birch")), 0);
}
