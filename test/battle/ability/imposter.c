#include "global.h"
#include "test/battle.h"

SINGLE_BATTLE_TEST("Imposter animates the opposing Ditto, not the player")
{
    GIVEN {
        PLAYER(SPECIES_GARDEVOIR) { Ability(ABILITY_SYNCHRONIZE); Moves(MOVE_CELEBRATE); }
        OPPONENT(SPECIES_DITTO) { Ability(ABILITY_IMPOSTER); Moves(MOVE_TRANSFORM); }
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE); MOVE(opponent, moveSlot: 0); }
    } SCENE {
        ABILITY_POPUP(opponent, ABILITY_IMPOSTER);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_TRANSFORM, opponent);
        NOT { ANIMATION(ANIM_TYPE_MOVE, MOVE_TRANSFORM, player); }
    } THEN {
        EXPECT_EQ(opponent->species, SPECIES_GARDEVOIR);
        EXPECT_EQ(player->species, SPECIES_GARDEVOIR);
        EXPECT_EQ(opponent->moves[0], MOVE_CELEBRATE);
    }
}

SINGLE_BATTLE_TEST("Imposter animates the player's Ditto, not the opponent")
{
    GIVEN {
        PLAYER(SPECIES_DITTO) { Ability(ABILITY_IMPOSTER); Moves(MOVE_TRANSFORM); }
        OPPONENT(SPECIES_GARDEVOIR) { Ability(ABILITY_SYNCHRONIZE); Moves(MOVE_CELEBRATE); }
    } WHEN {
        TURN { MOVE(player, moveSlot: 0); MOVE(opponent, MOVE_CELEBRATE); }
    } SCENE {
        ABILITY_POPUP(player, ABILITY_IMPOSTER);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_TRANSFORM, player);
        NOT { ANIMATION(ANIM_TYPE_MOVE, MOVE_TRANSFORM, opponent); }
    } THEN {
        EXPECT_EQ(player->species, SPECIES_GARDEVOIR);
        EXPECT_EQ(opponent->species, SPECIES_GARDEVOIR);
        EXPECT_EQ(player->moves[0], MOVE_CELEBRATE);
    }
}
