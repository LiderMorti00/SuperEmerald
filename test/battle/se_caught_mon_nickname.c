#include "global.h"
#include "string_util.h"
#include "constants/characters.h"
#include "test/battle.h"

// Super Emerald: declining to nickname a caught Pokémon left gBattleResults.caughtMonNick all
// zeros, without a terminator. At the end of the battle the "POKéMON Today" TV show copied that
// "name" until the next 0xFF in memory and wiped the start of SaveBlock2 (player name, trainer
// ID, options, encryption key). The nickname must always be the caught Pokémon's real name.

static bool32 IsTerminatedName(const u8 *name, u32 maxLen)
{
    for (u32 i = 0; i <= maxLen; i++)
    {
        if (name[i] == EOS)
            return TRUE;
    }
    return FALSE;
}

WILD_BATTLE_TEST("SE: Declining the nickname of a caught Pokemon leaves a valid name and the save intact")
{
    u8 savedName[PLAYER_NAME_LENGTH + 1];
    u8 savedId[TRAINER_ID_LENGTH];

    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_ZIGZAGOON) { Level(2); }
    } WHEN {
        TURN {
            memcpy(savedName, gSaveBlock2Ptr->playerName, sizeof(savedName));
            memcpy(savedId, gSaveBlock2Ptr->playerTrainerId, sizeof(savedId));
            USE_ITEM(player, ITEM_MASTER_BALL);
        }
    } SCENE {
        ANIMATION(ANIM_TYPE_SPECIAL, B_ANIM_BALL_THROW);
    } THEN {
        EXPECT_EQ(gBattleOutcome, B_OUTCOME_CAUGHT);
        EXPECT(IsTerminatedName(gBattleResults.caughtMonNick, POKEMON_NAME_LENGTH));
        EXPECT_EQ(StringCompare(gBattleResults.caughtMonNick, GetSpeciesName(SPECIES_ZIGZAGOON)), 0);
        EXPECT_EQ(memcmp(savedName, gSaveBlock2Ptr->playerName, sizeof(savedName)), 0);
        EXPECT_EQ(memcmp(savedId, gSaveBlock2Ptr->playerTrainerId, sizeof(savedId)), 0);
    }
}
