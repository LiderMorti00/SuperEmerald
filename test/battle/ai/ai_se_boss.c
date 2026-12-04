#include "global.h"
#include "test/battle.h"
#include "battle_ai_util.h"

// Super Emerald: AI_FLAG_SE_BOSS (leaders, Elite Four, champions, rivals, villain bosses).

AI_SINGLE_BATTLE_TEST("SE_BOSS: does not know the player's unrevealed non-STAB moves (Smart Trainer did)")
{
    u64 aiFlags = 0;
    PARAMETRIZE { aiFlags = AI_FLAG_SE_BOSS; }
    PARAMETRIZE { aiFlags = AI_FLAG_SMART_TRAINER; }
    GIVEN {
        AI_FLAGS(aiFlags);
        PLAYER(SPECIES_GOREBYSS) { Speed(5); Moves(MOVE_TACKLE, MOVE_FLAMETHROWER); }
        OPPONENT(SPECIES_ZIGZAGOON) { Speed(1); Moves(MOVE_TACKLE); Level(1); }
        OPPONENT(SPECIES_SCIZOR) { Speed(4); Moves(MOVE_TACKLE); }
        OPPONENT(SPECIES_BLISSEY) { Speed(4); Moves(MOVE_TACKLE); }
    } WHEN {
        if (aiFlags == AI_FLAG_SMART_TRAINER)
            TURN { MOVE(player, MOVE_TACKLE); EXPECT_MOVE(opponent, MOVE_TACKLE); EXPECT_SEND_OUT(opponent, 2); }
        else
            TURN { MOVE(player, MOVE_TACKLE); EXPECT_MOVE(opponent, MOVE_TACKLE); EXPECT_SEND_OUT(opponent, 1); }
    }
}

AI_SINGLE_BATTLE_TEST("SE_BOSS: expects the player's STAB moves from its visible types")
{
    GIVEN {
        AI_FLAGS(AI_FLAG_SE_BOSS);
        PLAYER(SPECIES_TYPHLOSION) { Speed(5); Moves(MOVE_TACKLE, MOVE_FLAMETHROWER); }
        OPPONENT(SPECIES_ZIGZAGOON) { Speed(1); Moves(MOVE_TACKLE); Level(1); }
        OPPONENT(SPECIES_SCIZOR) { Speed(4); Moves(MOVE_TACKLE); }
        OPPONENT(SPECIES_BLISSEY) { Speed(4); Moves(MOVE_TACKLE); }
    } WHEN {
        TURN { MOVE(player, MOVE_TACKLE); EXPECT_MOVE(opponent, MOVE_TACKLE); EXPECT_SEND_OUT(opponent, 2); }
    }
}

AI_SINGLE_BATTLE_TEST("SE_BOSS: does not use a ground move on a flying type")
{
    GIVEN {
        AI_FLAGS(AI_FLAG_SE_BOSS);
        PLAYER(SPECIES_CHARIZARD) { Moves(MOVE_CELEBRATE); }
        OPPONENT(SPECIES_GARCHOMP) { Moves(MOVE_EARTHQUAKE, MOVE_DRAGON_CLAW); }
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE); EXPECT_MOVE(opponent, MOVE_DRAGON_CLAW); }
        TURN { MOVE(player, MOVE_CELEBRATE); EXPECT_MOVE(opponent, MOVE_DRAGON_CLAW); }
    }
}

AI_SINGLE_BATTLE_TEST("SE_BOSS: does not repeat a status the target already has")
{
    GIVEN {
        AI_FLAGS(AI_FLAG_SE_BOSS);
        PLAYER(SPECIES_WOBBUFFET) { Status1(STATUS1_TOXIC_POISON); Moves(MOVE_CELEBRATE); }
        OPPONENT(SPECIES_ROSERADE) { Moves(MOVE_TOXIC, MOVE_ENERGY_BALL); }
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE); EXPECT_MOVE(opponent, MOVE_ENERGY_BALL); }
        TURN { MOVE(player, MOVE_CELEBRATE); EXPECT_MOVE(opponent, MOVE_ENERGY_BALL); }
    }
}

AI_SINGLE_BATTLE_TEST("SE_BOSS: takes the KO with priority instead of the stronger move")
{
    GIVEN {
        AI_FLAGS(AI_FLAG_SE_BOSS);
        PLAYER(SPECIES_ALAKAZAM) { HP(1); Speed(120); Moves(MOVE_CELEBRATE); }
        OPPONENT(SPECIES_INFERNAPE) { Speed(100); Moves(MOVE_CLOSE_COMBAT, MOVE_MACH_PUNCH); }
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE); EXPECT_MOVE(opponent, MOVE_MACH_PUNCH); }
    }
}

AI_SINGLE_BATTLE_TEST("SE_BOSS: switches out when none of its moves can touch the target, then stays in")
{
    GIVEN {
        AI_FLAGS(AI_FLAG_SE_BOSS);
        PLAYER(SPECIES_GASTRODON) { Ability(ABILITY_STORM_DRAIN); Moves(MOVE_CELEBRATE); }
        OPPONENT(SPECIES_LUXRAY) { Moves(MOVE_THUNDER_FANG, MOVE_SPARK); }
        OPPONENT(SPECIES_TORTERRA) { Moves(MOVE_WOOD_HAMMER, MOVE_EARTHQUAKE); }
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE); EXPECT_SWITCH(opponent, 1); }
        TURN { MOVE(player, MOVE_CELEBRATE); EXPECT_MOVE(opponent, MOVE_WOOD_HAMMER); }
    }
}

AI_DOUBLE_BATTLE_TEST("SE_BOSS: does not hit its partner with Earthquake")
{
    GIVEN {
        AI_FLAGS(AI_FLAG_SE_BOSS);
        PLAYER(SPECIES_WOBBUFFET) { Moves(MOVE_CELEBRATE); }
        PLAYER(SPECIES_WYNAUT) { Moves(MOVE_CELEBRATE); }
        OPPONENT(SPECIES_GARCHOMP) { Moves(MOVE_EARTHQUAKE, MOVE_DRAGON_CLAW); }
        OPPONENT(SPECIES_RAICHU) { Moves(MOVE_CELEBRATE); }
    } WHEN {
        TURN {
            MOVE(playerLeft, MOVE_CELEBRATE);
            MOVE(playerRight, MOVE_CELEBRATE);
            NOT_EXPECT_MOVE(opponentLeft, MOVE_EARTHQUAKE);
            EXPECT_MOVE(opponentRight, MOVE_CELEBRATE);
        }
    }
}
