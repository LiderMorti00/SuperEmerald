#ifndef GUARD_MOVE_RELEARNER_H
#define GUARD_MOVE_RELEARNER_H

#include "constants/move_relearner.h"

void TeachMoveRelearnerMove(void);
void MoveRelearnerShowHideHearts(s32 move);
void MoveRelearnerShowHideCategoryIcon(s32);
void CB2_InitLearnMove(void);
bool32 CanBoxMonRelearnMoves(struct BoxPokemon *boxMon, enum MoveRelearnerStates state);
bool32 HasMoveToRelearn(struct BoxPokemon *boxMon, enum MoveRelearnerStates state);

// Super Emerald: the summary screen's TM, egg and tutor lists
enum {
    SE_ENTRY_OK,          // can be taught now
    SE_ENTRY_KNOWN,       // the Pokémon knows it already
    SE_ENTRY_TM_MISSING,  // the TM/HM is not in the Bag
    SE_ENTRY_EGG,         // egg move: only by breeding
    SE_ENTRY_LOCKED,      // the tutor has not been met yet
    SE_ENTRY_USED,        // a once-only tutor already taught it
    SE_ENTRY_POOR,        // not enough shards / BP / items
    SE_ENTRY_FRIEND,      // the Pokémon must be as friendly as possible
};
u32 SE_BuildList(struct BoxPokemon *mon, enum MoveRelearnerStates state, u16 *moves, u8 *status, u16 *aux);
void SE_RelearnerCursorMoved(s32 itemId);
const u8 *SE_RelearnerListTitle(void);
extern enum MoveRelearnerStates gMoveRelearnerState;
extern enum RelearnMode gRelearnMode;

#endif //GUARD_MOVE_RELEARNER_H
