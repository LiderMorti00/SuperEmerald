#ifndef GUARD_SE_BIKES_H
#define GUARD_SE_BIKES_H

#include "constants/se_bikes.h"

u8 SE_CombinedBikeModeFlag(void);
u8 SE_GetBikeToForceOn(void);
bool8 SE_TrySwitchCombinedBikeMode(void);
void SE_BikeErrandStep(u16 metatileBehavior);
void SE_CyclingRoadFinished(u32 numFrames);

#endif // GUARD_SE_BIKES_H
