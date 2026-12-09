#include "global.h"
#include "test/battle.h"

// Super Emerald (issue #5): a wild Pokemon that faints from poison, burn or other residual damage gives experience
WILD_BATTLE_TEST("SE: wild Pokemon fainting from poison gives exp")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Level(20); }
        OPPONENT(SPECIES_CATERPIE) { Level(10); HP(1); Status1(STATUS1_POISON); }
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE); }
    } SCENE {
        MESSAGE("The wild Caterpie was hurt by its poisoning!");
        MESSAGE("The wild Caterpie fainted!");
        EXPERIENCE_BAR(player);
    }
}

WILD_BATTLE_TEST("SE: wild Pokemon fainting from Toxic gives exp")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Level(20); }
        OPPONENT(SPECIES_CATERPIE) { Level(10); HP(2); }
    } WHEN {
        TURN { MOVE(player, MOVE_TOXIC); }
        TURN { MOVE(player, MOVE_CELEBRATE); }
    } SCENE {
        MESSAGE("The wild Caterpie fainted!");
        EXPERIENCE_BAR(player);
    }
}

WILD_BATTLE_TEST("SE: wild Pokemon fainting from burn gives exp")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Level(20); }
        OPPONENT(SPECIES_CATERPIE) { Level(10); HP(1); Status1(STATUS1_BURN); }
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE); }
    } SCENE {
        MESSAGE("The wild Caterpie fainted!");
        EXPERIENCE_BAR(player);
    }
}

WILD_BATTLE_TEST("SE: wild Pokemon fainting from Leech Seed gives exp")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Level(20); }
        OPPONENT(SPECIES_CATERPIE) { Level(10); HP(1); }
    } WHEN {
        TURN { MOVE(player, MOVE_LEECH_SEED); }
    } SCENE {
        MESSAGE("The wild Caterpie fainted!");
        EXPERIENCE_BAR(player);
    }
}
