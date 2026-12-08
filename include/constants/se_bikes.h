#ifndef GUARD_CONSTANTS_SE_BIKES_H
#define GUARD_CONSTANTS_SE_BIKES_H

// Super Emerald: Rydel's errands and the Combined Bike (VAR_SE_RYDEL_BIKE)
#define SE_RYDEL_ERRANDS_GIVEN  (1 << 0)
#define SE_RYDEL_MACH_DONE      (1 << 1) // Cycling Road (Route 110) in under a minute, Mach Bike
#define SE_RYDEL_ACRO_DONE      (1 << 2) // the white rails of Route 119, Acro Bike
#define SE_RYDEL_COMBINED_GIVEN (1 << 3)
#define SE_RYDEL_MODE_ACRO      (1 << 4) // the Combined Bike's current mode
#define SE_RYDEL_RAIL_STEPS_SHIFT 8      // bits 8-15: rail steps so far
#define SE_RYDEL_RAIL_STEPS_GOAL  20
#define SE_RYDEL_CYCLING_FRAMES   3600   // one minute

// SE_GetRydelStatus results
#define SE_RYDEL_STATUS_NOT_OFFERED 0
#define SE_RYDEL_STATUS_NONE_DONE   1
#define SE_RYDEL_STATUS_MACH_DONE   2
#define SE_RYDEL_STATUS_ACRO_DONE   3
#define SE_RYDEL_STATUS_READY       4
#define SE_RYDEL_STATUS_COMBINED    5

#endif // GUARD_CONSTANTS_SE_BIKES_H
