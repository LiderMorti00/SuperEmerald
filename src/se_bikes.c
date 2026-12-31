#include "global.h"
#include "bike.h"
#include "event_data.h"
#include "field_player_avatar.h"
#include "fieldmap.h"
#include "item.h"
#include "metatile_behavior.h"
#include "se_bikes.h"
#include "se_favourites.h"
#include "sound.h"
#include "constants/items.h"
#include "constants/maps.h"
#include "constants/songs.h"

// Super Emerald: Rydel's errands (one per bike, in any order, swapping bikes in between)
// and the Combined Bike, which rides in Mach or Acro mode and switches with L+R.

static bool32 HasState(u16 bit)
{
    return (VarGet(VAR_SE_RYDEL_BIKE) & bit) != 0;
}

static void SetState(u16 bit)
{
    VarSet(VAR_SE_RYDEL_BIKE, VarGet(VAR_SE_RYDEL_BIKE) | bit);
}

u8 SE_CombinedBikeModeFlag(void)
{
    return HasState(SE_RYDEL_MODE_ACRO) ? PLAYER_AVATAR_FLAG_ACRO_BIKE : PLAYER_AVATAR_FLAG_MACH_BIKE;
}

// Cycling roads put the player on a bike: the one they have, in its mode
u8 SE_GetBikeToForceOn(void)
{
    if (CheckBagHasItem(ITEM_COMBINED_BIKE, 1))
        return SE_CombinedBikeModeFlag();
    if (CheckBagHasItem(ITEM_MACH_BIKE, 1) && !CheckBagHasItem(ITEM_ACRO_BIKE, 1))
        return PLAYER_AVATAR_FLAG_MACH_BIKE;
    return PLAYER_AVATAR_FLAG_ACRO_BIKE;
}

bool8 SE_IsRidingCombinedBike(void)
{
    u8 flags = gPlayerAvatar.flags & (PLAYER_AVATAR_FLAG_MACH_BIKE | PLAYER_AVATAR_FLAG_ACRO_BIKE);
    return (flags == PLAYER_AVATAR_FLAG_MACH_BIKE || flags == PLAYER_AVATAR_FLAG_ACRO_BIKE)
        && CheckBagHasItem(ITEM_COMBINED_BIKE, 1);
}

// L+R while stationary, riding the Combined Bike: Mach <-> Acro
bool8 SE_TrySwitchCombinedBikeMode(void)
{
    u8 flags = gPlayerAvatar.flags & (PLAYER_AVATAR_FLAG_MACH_BIKE | PLAYER_AVATAR_FLAG_ACRO_BIKE);
    s16 x, y;
    u16 behavior;

    if (flags == 0 || flags == (PLAYER_AVATAR_FLAG_MACH_BIKE | PLAYER_AVATAR_FLAG_ACRO_BIKE)) // on foot, or the Bicycle
        return FALSE;
    if (!CheckBagHasItem(ITEM_COMBINED_BIKE, 1))
        return FALSE;
    PlayerGetDestCoords(&x, &y);
    behavior = MapGridGetMetatileBehaviorAt(x, y);
    if (FlagGet(FLAG_SYS_CYCLING_ROAD) || FlagGet(FLAG_SYS_ON_CYCLING_ROAD)
     || gPlayerAvatar.acroBikeState != ACRO_STATE_NORMAL
     || gPlayerAvatar.tileTransitionState != T_NOT_MOVING
     || ((MetatileBehavior_IsVerticalRail(behavior) || MetatileBehavior_IsHorizontalRail(behavior)
       || MetatileBehavior_IsIsolatedVerticalRail(behavior) || MetatileBehavior_IsIsolatedHorizontalRail(behavior))
      && !SE_IsPlayerUnderCyclingBridge())
     || MetatileBehavior_IsMuddySlope(behavior) || MetatileBehavior_IsBumpySlope(behavior))
    {
        PlaySE(SE_FAILURE);
        return TRUE;
    }
    if (flags == PLAYER_AVATAR_FLAG_MACH_BIKE)
    {
        SetState(SE_RYDEL_MODE_ACRO);
        SetPlayerAvatarTransitionFlags(PLAYER_AVATAR_FLAG_ACRO_BIKE);
    }
    else
    {
        VarSet(VAR_SE_RYDEL_BIKE, VarGet(VAR_SE_RYDEL_BIKE) & ~SE_RYDEL_MODE_ACRO);
        SetPlayerAvatarTransitionFlags(PLAYER_AVATAR_FLAG_MACH_BIKE);
    }
    PlaySE(SE_BIKE_BELL);
    return TRUE;
}

// Acro errand: ride the white rails of Route 119
void SE_BikeErrandStep(u16 metatileBehavior)
{
    u16 v, steps;

    if (!HasState(SE_RYDEL_ERRANDS_GIVEN) || HasState(SE_RYDEL_ACRO_DONE))
        return;
    if (gSaveBlock1Ptr->location.mapGroup != MAP_GROUP(MAP_ROUTE119)
     || gSaveBlock1Ptr->location.mapNum != MAP_NUM(MAP_ROUTE119))
        return;
    if (!(gPlayerAvatar.flags & PLAYER_AVATAR_FLAG_ACRO_BIKE) || (gPlayerAvatar.flags & PLAYER_AVATAR_FLAG_MACH_BIKE))
        return;
    if (!MetatileBehavior_IsVerticalRail(metatileBehavior) && !MetatileBehavior_IsHorizontalRail(metatileBehavior)
     && !MetatileBehavior_IsIsolatedVerticalRail(metatileBehavior) && !MetatileBehavior_IsIsolatedHorizontalRail(metatileBehavior))
        return;
    v = VarGet(VAR_SE_RYDEL_BIKE);
    steps = (v >> SE_RYDEL_RAIL_STEPS_SHIFT) + 1;
    v = (v & 0xFF) | (steps << SE_RYDEL_RAIL_STEPS_SHIFT);
    if (steps >= SE_RYDEL_RAIL_STEPS_GOAL)
    {
        v |= SE_RYDEL_ACRO_DONE;
        PlaySE(SE_BIKE_BELL);
    }
    VarSet(VAR_SE_RYDEL_BIKE, v);
}

// Mach errand: the Cycling Road challenge (Mach Bike only) in under a minute
void SE_CyclingRoadFinished(u32 numFrames)
{
    if (HasState(SE_RYDEL_ERRANDS_GIVEN) && numFrames < SE_RYDEL_CYCLING_FRAMES
     && (gPlayerAvatar.flags & (PLAYER_AVATAR_FLAG_MACH_BIKE | PLAYER_AVATAR_FLAG_ACRO_BIKE)) == PLAYER_AVATAR_FLAG_MACH_BIKE)
        SetState(SE_RYDEL_MACH_DONE);
}

// --- Rydel's specials ---

u16 SE_GetRydelStatus(void)
{
    if (HasState(SE_RYDEL_COMBINED_GIVEN))
        return SE_RYDEL_STATUS_COMBINED;
    if (!HasState(SE_RYDEL_ERRANDS_GIVEN))
        return SE_RYDEL_STATUS_NOT_OFFERED;
    if (HasState(SE_RYDEL_MACH_DONE) && HasState(SE_RYDEL_ACRO_DONE))
        return SE_RYDEL_STATUS_READY;
    if (HasState(SE_RYDEL_MACH_DONE))
        return SE_RYDEL_STATUS_MACH_DONE;
    if (HasState(SE_RYDEL_ACRO_DONE))
        return SE_RYDEL_STATUS_ACRO_DONE;
    return SE_RYDEL_STATUS_NONE_DONE;
}

void SE_RydelOfferErrands(void)
{
    SetState(SE_RYDEL_ERRANDS_GIVEN);
}

// The held Mach/Acro Bike becomes the Combined Bike, in the same mode and favourite slot.
// Returns FALSE (and changes nothing) if the player has no basic bike on them.
u16 SE_RydelGiveCombinedBike(void)
{
    u16 old;

    if (HasState(SE_RYDEL_COMBINED_GIVEN))
        return FALSE;
    if (CheckBagHasItem(ITEM_MACH_BIKE, 1))
        old = ITEM_MACH_BIKE;
    else if (CheckBagHasItem(ITEM_ACRO_BIKE, 1))
        old = ITEM_ACRO_BIKE;
    else
        return FALSE;
    if (!AddBagItem(ITEM_COMBINED_BIKE, 1))
        return FALSE;
    RemoveBagItem(old, 1);
    SE_ReplaceFavourite(old, ITEM_COMBINED_BIKE);
    if (old == ITEM_ACRO_BIKE)
        SetState(SE_RYDEL_MODE_ACRO);
    SetState(SE_RYDEL_COMBINED_GIVEN);
    return TRUE;
}

// For the bike shops of the other regions: 0 no bike, 1 basic bike, 2 Combined Bike
u16 SE_GetPlayerBikeKind(void)
{
    if (CheckBagHasItem(ITEM_COMBINED_BIKE, 1))
        return 2;
    if (CheckBagHasItem(ITEM_MACH_BIKE, 1) || CheckBagHasItem(ITEM_ACRO_BIKE, 1) || CheckBagHasItem(ITEM_BICYCLE, 1))
        return 1;
    return 0;
}
