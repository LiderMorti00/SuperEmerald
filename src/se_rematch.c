#include "global.h"
#include "battle_main.h"
#include "battle_setup.h"
#include "data.h"
#include "event_data.h"
#include "international_string_util.h"
#include "pokemon.h"
#include "pokenav.h"
#include "overworld.h"
#include "region_map.h"
#include "se_rematch.h"
#include "string_util.h"
#include "text.h"
#include "constants/flags.h"
#include "constants/opponents.h"

// Super Emerald: rematches outside Hoenn (see se_rematch.h)
#include "data/se_rematches.h"

// The "wants a rematch" flags use the end of the Sinnoh trainer flags
STATIC_ASSERT(SINNOH_TRAINER_FLAGS_START + TRAINERS_COUNT_SINNOH <= SE_REMATCH_WANT_FLAGS_START, SeRematchFlagsOverlapSinnohTrainerFlags);
STATIC_ASSERT(SE_REMATCH_WANT_FLAGS_START + SE_REMATCH_COUNT <= SE_SINNOH_FLAGS_START, SeRematchFlagsOverlapSeSinnohFlags);

const struct RematchTrainer *GetRematchEntry(u32 idx)
{
    if (IsSeRematchIndex(idx))
        return &gSeRematchTable[idx - SE_REMATCH_START];
    if (idx >= REMATCH_TABLE_ENTRIES)
        idx = 0;
    return &gRematchTable[idx];
}

u32 GetRematchState(u32 idx)
{
#if FREE_MATCH_CALL == FALSE
    if (IsSeRematchIndex(idx))
        return FlagGet(SE_REMATCH_WANT_FLAGS_START + idx - SE_REMATCH_START) ? 1 : 0;
    if (idx < MAX_REMATCH_ENTRIES)
        return gSaveBlock1Ptr->trainerRematches[idx];
#endif
    return 0;
}

void SetRematchState(u32 idx, u32 value)
{
#if FREE_MATCH_CALL == FALSE
    if (IsSeRematchIndex(idx))
    {
        if (value)
            FlagSet(SE_REMATCH_WANT_FLAGS_START + idx - SE_REMATCH_START);
        else
            FlagClear(SE_REMATCH_WANT_FLAGS_START + idx - SE_REMATCH_START);
    }
    else if (idx < MAX_REMATCH_ENTRIES)
    {
        gSaveBlock1Ptr->trainerRematches[idx] = value;
    }
#endif
}

bool32 IsRematchIndexRegistered(u32 idx)
{
    if (IsSeRematchIndex(idx))
        return FlagGet(FLAG_HAS_MATCH_CALL) && HasTrainerBeenFought(gSeRematchTable[idx - SE_REMATCH_START].trainerIds[0]);
    if (idx < REMATCH_TABLE_ENTRIES)
        return FlagGet(TRAINER_REGISTERED_FLAGS_START + idx);
    return FALSE;
}

// Gym Leaders, Trial Captains...: no rematch before the League of their region
bool32 IsSeRematchLocked(u32 idx)
{
    u16 flag;

    if (!IsSeRematchIndex(idx))
        return FALSE;
    flag = gSeRematchGateFlags[idx - SE_REMATCH_START];
    return flag != 0 && !FlagGet(flag);
}

STATIC_ASSERT(SE_REMATCH_COUNT - SE_REMATCH_LEADERS_START == FLAG_DAILY_SE_LEADER_CALL_END - FLAG_DAILY_SE_LEADER_CALL_START + 1, SeLeaderCallFlagsCount);

// Calling a Gym Leader (or Trial Captain...) with Match Call: once a day, after their region's
// League, they ask for a rematch and wait in their Gym. TRUE if they want one after the call.
bool32 SE_TryLeaderCallRematch(u32 idx)
{
    u32 flag;

    if (!IsSeRematchIndex(idx) || idx < SE_REMATCH_START + SE_REMATCH_LEADERS_START)
        return FALSE;
    if (IsSeRematchLocked(idx) || !IsRematchIndexRegistered(idx))
        return FALSE;
    flag = FLAG_DAILY_SE_LEADER_CALL_START + idx - SE_REMATCH_START - SE_REMATCH_LEADERS_START;
    if (FlagGet(flag))
        return FALSE;
    FlagSet(flag);
    return TRUE;
}

// Script special. In: VAR_0x8004 = the trainer's first battle. VAR_RESULT: TRUE if the trainer
// (a Gym Leader outside Hoenn, a Trial Captain...) is registered and wants a rematch now.
bool8 SE_TrainerWantsRematch(void)
{
    s32 idx = FindRematchIndexByFirstTrainer(gSpecialVar_0x8004);

    if (idx < 0 || IsSeRematchLocked(idx) || !IsRematchIndexRegistered(idx))
        return FALSE;
    return GetRematchState(idx) != 0;
}

s32 FindRematchIndexByFirstTrainer(u16 trainerId)
{
    u32 i;
    for (i = 0; i < REMATCH_TABLE_ENTRIES; i++)
    {
        if (gRematchTable[i].trainerIds[0] == trainerId)
            return i;
    }
    for (i = 0; i < SE_REMATCH_COUNT; i++)
    {
        if (gSeRematchTable[i].trainerIds[0] == trainerId)
            return SE_REMATCH_START + i;
    }
    return -1;
}

s32 FindRematchIndexByAnyTrainer(u16 trainerId)
{
    u32 i, j;
    for (i = 0; i < REMATCH_TOTAL_ENTRIES; i++)
    {
        const struct RematchTrainer *entry = GetRematchEntry(i);
        for (j = 0; j < REMATCHES_COUNT; j++)
        {
            if (entry->trainerIds[j] == 0)
                break;
            if (entry->trainerIds[j] == trainerId)
                return i;
        }
    }
    return -1;
}

// Check page (STRATEGY, TRAINER'S POKéMON, SELF-INTRODUCTION) of the trainers outside Hoenn,
// written from their current team instead of a text for each of them.
#define FLAVOR_WIDTH 122

static EWRAM_DATA u8 sFlavorBuffers[CHECK_PAGE_ENTRY_COUNT][64] = {0};

static void AppendClipped(u8 *dest, const u8 *src)
{
    u8 tmp[64];
    StringCopy(tmp, dest);
    StringAppend(tmp, src);
    if (GetStringWidth(FONT_NARROW, tmp, 0) <= FLAVOR_WIDTH)
        StringCopy(dest, tmp);
}

const u8 *GetSeRematchFlavorText(u32 idx, u32 checkPageEntry)
{
    const struct RematchTrainer *entry = GetRematchEntry(idx);
    u16 trainerId = GetLastBeatenRematchTrainerId(entry->trainerIds[0]);
    const struct TrainerMon *party = GetTrainerPartyFromId(trainerId);
    u32 partySize = GetTrainerPartySizeFromId(trainerId);
    u8 *dest = sFlavorBuffers[checkPageEntry];
    u32 i;

    dest[0] = EOS;
    switch (checkPageEntry)
    {
    case CHECK_PAGE_STRATEGY:
    {
        u8 counts[NUMBER_OF_MON_TYPES] = {0};
        u32 best = TYPE_NONE;
        for (i = 0; party != NULL && i < partySize; i++)
        {
            enum Type t1 = GetSpeciesType(party[i].species, 0), t2 = GetSpeciesType(party[i].species, 1);
            counts[t1]++;
            if (t2 != t1)
                counts[t2]++;
        }
        for (i = 0; i < NUMBER_OF_MON_TYPES; i++)
        {
            if (counts[i] > counts[best])
                best = i;
        }
        if (best != TYPE_NONE && counts[best] * 2 >= partySize && counts[best] > 0)
        {
            StringCopy(gStringVar1, gTypesInfo[best].name);
            StringExpandPlaceholders(dest, COMPOUND_STRING("Mostly {STR_VAR_1}-type Pokémon."));
        }
        else
        {
            StringCopy(dest, COMPOUND_STRING("Uses a varied team."));
        }
        break;
    }
    case CHECK_PAGE_POKEMON:
        for (i = 0; party != NULL && i < partySize; i++)
        {
            if (i != 0)
                AppendClipped(dest, COMPOUND_STRING(", "));
            AppendClipped(dest, GetSpeciesName(party[i].species));
        }
        break;
    case CHECK_PAGE_INTRO_1:
        GetMapName(gStringVar1, Overworld_GetMapHeaderByGroupAndId(entry->mapGroup, entry->mapNum)->regionMapSectionId, 0);
        StringExpandPlaceholders(dest, COMPOUND_STRING("We battled in {STR_VAR_1}."));
        break;
    case CHECK_PAGE_INTRO_2:
        ConvertIntToDecimalStringN(gStringVar1, CountBattledRematchTeams(idx) > 0 ? CountBattledRematchTeams(idx) - 1 : 0, STR_CONV_MODE_LEFT_ALIGN, 1);
        ConvertIntToDecimalStringN(gStringVar2, CountMaxPossibleRematch(idx) - 1, STR_CONV_MODE_LEFT_ALIGN, 1);
        StringExpandPlaceholders(dest, COMPOUND_STRING("Rematches won: {STR_VAR_1}/{STR_VAR_2}"));
        break;
    }
    return dest;
}
STATIC_ASSERT(ARRAY_COUNT(gSeRematchTable) == SE_REMATCH_COUNT, SeRematchTableCount);
