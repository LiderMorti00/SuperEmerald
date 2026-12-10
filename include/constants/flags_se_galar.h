#ifndef GUARD_CONSTANTS_FLAGS_SE_GALAR_H
#define GUARD_CONSTANTS_FLAGS_SE_GALAR_H

// Super Emerald: Dynamax in Sinnoh's Battle Park (Magnolia, Hop, Leon) and the PWT battle formats.
// Free part of the Johto extended block (0x2500-0x25FF), never touched by older saves.

#define FLAG_SE_DYNAMAX_BATTLE           0x2500 // B_FLAG_DYNAMAX_BATTLE: the player may Dynamax in this battle (set only around such battles)
#define FLAG_SE_DMAX_GOT_BAND            0x2501 // Magnolia gave the Dynamax Band (Fight Area)
#define FLAG_SE_DMAX_HOP_WON             0x2502 // beat Hop's practice battle in the Battle Park
#define FLAG_SE_DMAX_LEON_WON            0x2503 // beat Leon's exhibition battle in the Battle Park
#define FLAG_SE_DMAX_LEON_REWARD         0x2504 // Leon's first-win gift received
#define FLAG_SE_TOWER_DATA_DMAX          0x2505 // Sinnoh Battle Tower: the singles records slot holds the Dynamax challenge's records

// Characters, shown or hidden in IsObjectTemplateHidden (event_object_movement.c). Never set.
#define FLAG_SE_DOBJ_START               0x2510
#define FLAG_SE_DOBJ_MAGNOLIA_FIGHT_AREA 0x2510 // Fight Area, after the Sinnoh League, until she gives the Dynamax Band
#define FLAG_SE_DOBJ_BATTLE_PARK         0x2511 // Magnolia and Hop in the Battle Park, after the Dynamax Band
#define FLAG_SE_DOBJ_LEON                0x2512 // Leon in the Battle Park, after Hop's practice
#define FLAG_SE_DOBJ_END                 0x2512

#endif // GUARD_CONSTANTS_FLAGS_SE_GALAR_H
