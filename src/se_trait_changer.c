#include "global.h"
#include "event_data.h"
#include "party_menu.h"
#include "constants/battle.h"
#include "pokemon.h"
#include "string_util.h"
#include "constants/pokemon.h"

// Super Emerald: the Psychic in the Goldenrod Pokémon Center changes the nature (like a
// mint: the hidden nature) or the gender of a party Pokémon.
// In: VAR_0x8004 = party slot.

static const u8 sText_Male[] = _("male");
static const u8 sText_Female[] = _("female");

// VAR_RESULT: 0 = fine, 1 = Egg. STR_VAR_1 = nickname, STR_VAR_2 = current nature.
void SE_TraitCheckMon(void)
{
    struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][gSpecialVar_0x8004];

    if (GetMonData(mon, MON_DATA_IS_EGG))
    {
        gSpecialVar_Result = 1;
        return;
    }
    GetMonNickname(mon, gStringVar1);
    StringCopy(gStringVar2, gNaturesInfo[GetMonData(mon, MON_DATA_HIDDEN_NATURE)].name);
    gSpecialVar_Result = 0;
}

// In: VAR_0x8005 = nature. VAR_RESULT: FALSE if it already has it. STR_VAR_2 = nature.
void SE_TraitSetNature(void)
{
    struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][gSpecialVar_0x8004];
    u32 nature = gSpecialVar_0x8005;

    if (nature >= NUM_NATURES)
        nature = NATURE_HARDY;
    StringCopy(gStringVar2, gNaturesInfo[nature].name);
    if (GetMonData(mon, MON_DATA_HIDDEN_NATURE) == nature)
    {
        gSpecialVar_Result = FALSE;
        return;
    }
    SetMonData(mon, MON_DATA_HIDDEN_NATURE, &nature);
    CalculateMonStats(mon);
    gSpecialVar_Result = TRUE;
}

// VAR_RESULT: FALSE if the species has only one gender (or none). STR_VAR_2 = new gender.
void SE_TraitSwapGender(void)
{
    struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][gSpecialVar_0x8004];
    u32 ratio = gSpeciesInfo[GetMonData(mon, MON_DATA_SPECIES)].genderRatio;
    u32 personality = GetMonData(mon, MON_DATA_PERSONALITY);
    u32 low;

    if (ratio == MON_MALE || ratio == MON_FEMALE || ratio == MON_GENDERLESS)
    {
        gSpecialVar_Result = FALSE;
        return;
    }
    if (GetMonGender(mon) == MON_FEMALE)
        low = ratio + (0xFF - ratio) / 2;  // a byte >= ratio: male
    else
        low = ratio / 2;                   // a byte < ratio: female
    SE_SetBoxMonPersonality(&mon->box, (personality & ~0xFFu) | low);
    StringCopy(gStringVar2, GetMonGender(mon) == MON_FEMALE ? sText_Female : sText_Male);
    gSpecialVar_Result = TRUE;
}
