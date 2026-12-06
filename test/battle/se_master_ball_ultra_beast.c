#include "global.h"
#include "test/battle.h"

// Super Emerald: the Master Ball always catches, also an Ultra Beast at full HP (the Ultra Beast
// branch of ComputeBallData used to return before the Master Ball case). The Beast Ball bonus and
// the penalty of the other balls against Ultra Beasts stay.

WILD_BATTLE_TEST("SE: Master Ball catches an Ultra Beast at full HP")
{
    enum Species species;
    u32 catchingChance;

    PARAMETRIZE(species = SPECIES_BLACEPHALON);
    PARAMETRIZE(species = SPECIES_POIPOLE);
    PARAMETRIZE(species = SPECIES_NIHILEGO);

    GIVEN {
        ASSUME(gSpeciesInfo[species].isUltraBeast);
        WITH_CONFIG(B_MISSING_BADGE_CATCH_MALUS, GEN_7);
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(species) { Level(75); }
    } WHEN {
        TURN { USE_ITEM(player, ITEM_MASTER_BALL, WITH_RNG(RNG_BALLTHROW_SHAKE, MAX_u16)); }
    } SCENE {
        CATCHING_CHANCE(&catchingChance);
        ANIMATION(ANIM_TYPE_SPECIAL, B_ANIM_BALL_THROW);
    } THEN {
        EXPECT_GT(catchingChance, 255);
        EXPECT_EQ(gBattleOutcome, B_OUTCOME_CAUGHT);
        EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][1], MON_DATA_SPECIES), species);
    }
}

WILD_BATTLE_TEST("SE: Beast Ball bonus and other balls' penalty against Ultra Beasts are kept")
{
    enum Item item;
    u32 catchingChance;

    PARAMETRIZE(item = ITEM_BEAST_BALL);
    PARAMETRIZE(item = ITEM_ULTRA_BALL);

    GIVEN {
        WITH_CONFIG(B_MISSING_BADGE_CATCH_MALUS, GEN_7);
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_POIPOLE) { Level(70); }
    } WHEN {
        TURN { USE_ITEM(player, item, WITH_RNG(RNG_BALLTHROW_SHAKE, MAX_u16)); }
    } SCENE {
        CATCHING_CHANCE(&catchingChance);
    } THEN {
        if (item == ITEM_BEAST_BALL)
            EXPECT_GT(catchingChance, 20);
        else
            EXPECT_LT(catchingChance, 10);
    }
}
