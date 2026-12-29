#ifndef GUARD_SE_REMATCH_H
#define GUARD_SE_REMATCH_H

#include "constants/rematches.h"
#include "constants/se_rematches.h"

// Super Emerald: rematches outside Hoenn. A rematch index below REMATCH_TABLE_ENTRIES is
// Emerald's gRematchTable (state in trainerRematches, registration in its flags); from
// REMATCH_TABLE_ENTRIES up it is gSeRematchTable (Kanto, Sevii, Johto, Sinnoh), whose trainers
// are registered once they have been beaten (with Match Call) and keep their "wants a
// rematch" state in one flag each, so the save layout does not change.
#define SE_REMATCH_START       REMATCH_TABLE_ENTRIES
#define REMATCH_TOTAL_ENTRIES  (REMATCH_TABLE_ENTRIES + SE_REMATCH_COUNT)


static inline bool32 IsSeRematchIndex(u32 idx)
{
    return idx >= SE_REMATCH_START && idx < REMATCH_TOTAL_ENTRIES;
}

// Normal (not special: gym leaders, Wally, Elite Four) rematch trainers
static inline bool32 IsNormalRematchIndex(u32 idx)
{
    return idx < REMATCH_SPECIAL_TRAINER_START || IsSeRematchIndex(idx);
}

struct RematchTrainer;
const struct RematchTrainer *GetRematchEntry(u32 idx);
u32 GetRematchState(u32 idx);
void SetRematchState(u32 idx, u32 value);
bool32 IsRematchIndexRegistered(u32 idx);
bool32 IsSeRematchLocked(u32 idx);
bool8 SE_TrainerWantsRematch(void);
bool32 SE_TryLeaderCallRematch(u32 idx);
s32 FindRematchIndexByFirstTrainer(u16 trainerId);
s32 FindRematchIndexByAnyTrainer(u16 trainerId);
const u8 *GetSeRematchFlavorText(u32 idx, u32 checkPageEntry);

#endif // GUARD_SE_REMATCH_H
