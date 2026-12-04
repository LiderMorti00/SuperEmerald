#ifndef GUARD_SE_SHIPS_H
#define GUARD_SE_SHIPS_H

#include "constants/se_ships.h"

bool32 SeIsShipRouteOpen(u32 from, u32 to);
bool8 SeShipRouteOpen(void);
const u8 *SeGetPortDestinations(u32 port);
bool32 SeIsExpeditionDest(u32 dest);
const u8 *SeGetPortName(u32 port);
const u8 *SeGetShipRequirement(u32 from, u32 to);

// POKéNAV region map card
enum { SE_CARD_NONE, SE_CARD_SHIPS, SE_CARD_REMATCHES };
enum { SE_CARD_LINE_OPEN, SE_CARD_LINE_CLOSED, SE_CARD_LINE_NOTE };
#define SE_CARD_MAX_LINES 10
struct SePokenavCardLine
{
    const u8 *text;
    u8 style;
};
u32 SeGetPokenavCardType(u32 mapSecId);
const u8 *SeGetPokenavCardTitle(u32 mapSecId);
u32 SeBuildPokenavCard(u32 mapSecId, struct SePokenavCardLine *lines);

#endif // GUARD_SE_SHIPS_H
