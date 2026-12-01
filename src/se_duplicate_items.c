#include "global.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "se_duplicate_items.h"
#include "constants/event_objects.h"
#include "constants/flags.h"

extern const u8 Common_EventScript_FindItem[];

// Super Emerald: item balls that were duplicated in older versions.
//
// Some Sinnoh maps had two visible balls for the same reward (a TM under its move name and
// under its number, or the Up-Grade under its old and new item names). The extra ball now
// uses FLAG_SE_DUPLICATE_ITEM_REMOVED, so it never shows up, but it keeps its object slot.
//
// A player who picked up the extra ball in an older version has its old flag set. That
// counts as picking up the reward, so the ball that stays hides too.
// Each pair is { old flag of the removed ball, flag of the ball that stays }.
// The old flags must not be reused by other objects.
static const u16 sDuplicateItemFlags[][2] =
{
    { FLAG_SN_ITEM_OLD_MAGMA_HIDEOUT_B2F_NEST_BALL,        FLAG_ITEM_SN_ETERNACITY_TM46 },                 // Eterna City, TM46 (Thief)
    { FLAG_ITEM_LAKEACUITY_TM_BLIZZARD,                    FLAG_ITEM_SN_LAKEACUITY_TM14 },                 // Lake Acuity, TM14 (Blizzard)
    { FLAG_ITEM_LAKEVALOR_TM_THUNDER,                      FLAG_ITEM_SN_LAKEVALOR_TM25 },                  // Lake Valor, TM25 (Thunder)
    { FLAG_SN_ITEM_ROUTE_114_RARE_CANDY,                   FLAG_ITEM_SN_LAKEVERITY_TM38 },                 // Lake Verity, TM38 (Fire Blast)
    { FLAG_ITEM_MTCORONET_1F_NORTH_ROOM1_TM_DRAGON_CLAW,   FLAG_ITEM_SN_MTCORONET_1F_NORTH_ROOM1_TM02 },   // Mt. Coronet, TM02 (Dragon Claw)
    { FLAG_SN_ITEM_ROUTE_120_FULL_HEAL,                    FLAG_ITEM_SN_RAVAGEDPATH_TM39 },                // Ravaged Path, TM39 (Rock Tomb)
    { FLAG_SN_ITEM_ROUTE_127_ZINC,                         FLAG_ITEM_SN_RAVAGEDPATH_TM03 },                // Ravaged Path, TM03 (Water Pulse)
    { FLAG_SN_ITEM_ROUTE_110_DIRE_HIT,                     FLAG_ITEM_SN_ROUTE204_TM09 },                   // Route 204, TM09 (Bullet Seed)
    { FLAG_SN_ITEM_TRICK_HOUSE_PUZZLE_2_WAVE_MAIL,         FLAG_ITEM_SN_ROUTE209_TM47 },                   // Route 209, TM47 (Steel Wing)
    { FLAG_SN_ITEM_TRICK_HOUSE_PUZZLE_3_WOOD_MAIL,         FLAG_ITEM_SN_ROUTE209_TM19 },                   // Route 209, TM19 (Giga Drain)
    { FLAG_SN_ITEM_TRICK_HOUSE_PUZZLE_7_TROPIC_MAIL,       FLAG_ITEM_SN_ROUTE210_NORTH_TM30 },             // Route 210, TM30 (Shadow Ball)
    { FLAG_SN_ITEM_NEW_MAUVILLE_ULTRA_BALL,                FLAG_ITEM_SN_ROUTE211_EAST_TM29 },              // Route 211, TM29 (Psychic)
    { FLAG_SN_ITEM_ABANDONED_SHIP_HIDDEN_FLOOR_ROOM_6_LUXURY_BALL, FLAG_ITEM_SN_ROUTE211_WEST_TM12 },      // Route 211, TM12 (Taunt)
    { FLAG_SN_ITEM_SCORCHED_SLAB_TM_SUNNY_DAY,             FLAG_ITEM_SN_ROUTE212_NORTH_TM11 },             // Route 212, TM11 (Sunny Day)
    { FLAG_SN_ITEM_VICTORY_ROAD_B1F_TM_PSYCHIC,            FLAG_ITEM_SN_ROUTE212_SOUTH_TM06 },             // Route 212, TM06 (Toxic)
    { FLAG_SN_ITEM_SEAFLOOR_CAVERN_ROOM_9_TM_EARTHQUAKE,   FLAG_ITEM_SN_ROUTE213_TM40 },                   // Route 213, TM40 (Aerial Ace)
    { FLAG_SN_ITEM_SAFARI_ZONE_NORTH_WEST_TM_SOLAR_BEAM,   FLAG_ITEM_SN_ROUTE213_TM05 },                   // Route 213, TM05 (Roar)
    { FLAG_SN_ITEM_ROUTE_126_GREEN_SHARD,                  FLAG_ITEM_SN_ROUTE215_TM34 },                   // Route 215, TM34 (Shock Wave)
    { FLAG_SN_ITEM_ROUTE_120_NEST_BALL,                    FLAG_ITEM_SN_ROUTE216_TM13 },                   // Route 216, TM13 (Ice Beam)
    { FLAG_SN_ITEM_ROUTE_104_X_ACCURACY,                   FLAG_ITEM_SN_ROUTE217_TM07 },                   // Route 217, TM07 (Hail)
    { FLAG_SN_ITEM_MAGMA_HIDEOUT_2F_2R_FULL_RESTORE,       FLAG_ITEM_SN_ROUTE228_TM37 },                   // Route 228, TM37 (Sandstorm)
    { FLAG_SN_ITEM_ROUTE_114_PROTEIN,                      FLAG_ITEM_SN_VALLEYWINDWORKS_TM24 },            // Valley Windworks, TM24 (Thunderbolt)
    { FLAG_SN_ITEM_ROUTE_120_REVIVE,                       FLAG_ITEM_ROUTE224_UPGRADE },                   // Route 224, Up-Grade
    { FLAG_ITEM_ETERNA_GALACTIC_4F_UPGRADE,                FLAG_ITEM_ETERNACITY_GALACTICBUILDING_4F_UPGRADE }, // Galactic Eterna Building 4F, Up-Grade
};

void SyncDuplicateItemFlags(void)
{
    u32 i;

    for (i = 0; i < ARRAY_COUNT(sDuplicateItemFlags); i++)
    {
        if (FlagGet(sDuplicateItemFlags[i][0]))
            FlagSet(sDuplicateItemFlags[i][1]);
    }
}

// Continue keeps the object templates and object events of the map the player saved in.
// A save from an older version may still hold a duplicate ball with its old flag, already
// visible. Refresh item ball flags from the ROM and drop item balls whose flag is set.
void RefreshSavedItemBalls(void)
{
    const struct ObjectEventTemplate *romTemplates = gMapHeader.events->objectEvents;
    struct ObjectEventTemplate *savTemplates = gSaveBlock1Ptr->objectEventTemplates;
    u32 i, j;

    SyncDuplicateItemFlags();
    for (i = 0; i < gMapHeader.events->objectEventCount && i < OBJECT_EVENT_TEMPLATES_COUNT; i++)
    {
        if (romTemplates[i].kind == OBJ_KIND_CLONE || romTemplates[i].script != Common_EventScript_FindItem)
            continue;
        if (savTemplates[i].localId != romTemplates[i].localId)
            continue;
        savTemplates[i].flagId = romTemplates[i].flagId;
        if (!FlagGet(romTemplates[i].flagId))
            continue;
        for (j = 0; j < OBJECT_EVENTS_COUNT; j++)
        {
            if (gObjectEvents[j].active && !gObjectEvents[j].isPlayer
             && gObjectEvents[j].localId == romTemplates[i].localId
             && gObjectEvents[j].mapNum == gSaveBlock1Ptr->location.mapNum
             && gObjectEvents[j].mapGroup == gSaveBlock1Ptr->location.mapGroup)
                gObjectEvents[j].active = FALSE;
        }
    }
}
