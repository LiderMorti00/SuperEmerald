#include "global.h"
#include "test/battle.h"
#include "item.h"

ASSUMPTIONS
{
    ASSUME(GetMoveEffect(MOVE_THIEF) == EFFECT_STEAL_ITEM);
    ASSUME(GetMoveEffect(MOVE_COVET) == EFFECT_STEAL_ITEM);
}

SINGLE_BATTLE_TEST("Thief and Covet steal target's held item")
{
    enum Move move;
    PARAMETRIZE { move = MOVE_THIEF; }
    PARAMETRIZE { move = MOVE_COVET; }
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET) { Item(ITEM_HYPER_POTION); }
    } WHEN {
        TURN { MOVE(player, move); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, move, player);
        HP_BAR(opponent);
        ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_ITEM_STEAL, opponent);
    } THEN {
        EXPECT_EQ(player->item, ITEM_HYPER_POTION);
        EXPECT_EQ(opponent->item, ITEM_NONE);
    }
}

SINGLE_BATTLE_TEST("Thief and Covet steal player's held item if opponent is a trainer")
{
    enum Move move;
    PARAMETRIZE { move = MOVE_THIEF; }
    PARAMETRIZE { move = MOVE_COVET; }
    GIVEN {
        ASSUME(B_TRAINERS_KNOCK_OFF_ITEMS == TRUE);
        PLAYER(SPECIES_WOBBUFFET) { Item(ITEM_HYPER_POTION); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(opponent, move); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, move, opponent);
        HP_BAR(player);
        ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_ITEM_STEAL, player);
    } THEN {
        EXPECT_EQ(opponent->item, ITEM_HYPER_POTION);
        EXPECT_EQ(player->item, ITEM_NONE);
    }
}

WILD_BATTLE_TEST("Thief and Covet don't steal player's held item if opponent is a wild mon")
{
    enum Move move;
    PARAMETRIZE { move = MOVE_THIEF; }
    PARAMETRIZE { move = MOVE_COVET; }
    GIVEN {
        ASSUME(B_TRAINERS_KNOCK_OFF_ITEMS == TRUE);
        PLAYER(SPECIES_WOBBUFFET) { Item(ITEM_HYPER_POTION); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(opponent, move); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, move, opponent);
        HP_BAR(player);
        NOT ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_ITEM_STEAL, player);
    } THEN {
        EXPECT_EQ(player->item, ITEM_HYPER_POTION);
        EXPECT_EQ(opponent->item, ITEM_NONE);
    }
}

SINGLE_BATTLE_TEST("Thief and Covet don't steal target's held item if user is holding an item")
{
    enum Move move;
    PARAMETRIZE { move = MOVE_THIEF; }
    PARAMETRIZE { move = MOVE_COVET; }
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Item(ITEM_POTION); }
        OPPONENT(SPECIES_WOBBUFFET) { Item(ITEM_HYPER_POTION); }
    } WHEN {
        TURN { MOVE(player, move); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, move, player);
        HP_BAR(opponent);
        NOT ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_ITEM_STEAL, opponent);
    } THEN {
        EXPECT_EQ(player->item, ITEM_POTION);
        EXPECT_EQ(opponent->item, ITEM_HYPER_POTION);
    }
}

WILD_BATTLE_TEST("Thief and Covet steal target's held item but it's restored if the mon is caught (Gen 9+)")
{
    enum Move move;
    PARAMETRIZE { move = MOVE_THIEF; }
    PARAMETRIZE { move = MOVE_COVET; }
    GIVEN {
        WITH_CONFIG(B_STEAL_WILD_ITEMS, GEN_9);
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET) { Item(ITEM_HYPER_POTION); }
    } WHEN {
        TURN { MOVE(player, move); }
        TURN { USE_ITEM(player, ITEM_MASTER_BALL); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, move, player);
        HP_BAR(opponent);
        ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_ITEM_STEAL, opponent);
    } THEN {
        EXPECT_EQ(player->item, ITEM_NONE);
        EXPECT_EQ(opponent->item, ITEM_NONE);
        EXPECT_EQ(FALSE, CheckBagHasItem(ITEM_HYPER_POTION, 1));
        EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][1], MON_DATA_HELD_ITEM), ITEM_HYPER_POTION);
    }
}

SINGLE_BATTLE_TEST("Thief and Covet don't steal target's held item if target has no item")
{
    enum Move move;
    PARAMETRIZE { move = MOVE_THIEF; }
    PARAMETRIZE { move = MOVE_COVET; }
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, move); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, move, player);
        HP_BAR(opponent);
        NOT ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_ITEM_STEAL, opponent);
    }
}

WILD_BATTLE_TEST("Thief and Covet steal target's held item and it's added to Bag in wild battles (Gen 9+)")
{
    enum Move move;
    PARAMETRIZE { move = MOVE_THIEF; }
    PARAMETRIZE { move = MOVE_COVET; }
    GIVEN {
        WITH_CONFIG(B_STEAL_WILD_ITEMS, GEN_9);
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET) { Item(ITEM_HYPER_POTION); }
    } WHEN {
        TURN { MOVE(player, move); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, move, player);
        HP_BAR(opponent);
        ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_ITEM_STEAL, opponent);
    } THEN {
        EXPECT_EQ(player->item, ITEM_NONE);
        EXPECT_EQ(opponent->item, ITEM_NONE);
        EXPECT_EQ(TRUE, CheckBagHasItem(ITEM_HYPER_POTION, 1));
    }
}

WILD_BATTLE_TEST("Thief and Covet steal target's held item but it's restored if the mon is caught (Gen 9+)")
{
    enum Move move;
    PARAMETRIZE { move = MOVE_THIEF; }
    PARAMETRIZE { move = MOVE_COVET; }
    GIVEN {
        WITH_CONFIG(B_STEAL_WILD_ITEMS, GEN_9);
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET) { Item(ITEM_HYPER_POTION); }
    } WHEN {
        TURN { MOVE(player, move); }
        TURN { USE_ITEM(player, ITEM_MASTER_BALL); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, move, player);
        HP_BAR(opponent);
        ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_ITEM_STEAL, opponent);
    } THEN {
        EXPECT_EQ(player->item, ITEM_NONE);
        EXPECT_EQ(opponent->item, ITEM_NONE);
        EXPECT_EQ(FALSE, CheckBagHasItem(ITEM_HYPER_POTION, 1));
        EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][1], MON_DATA_HELD_ITEM), ITEM_HYPER_POTION);
    }
}

SINGLE_BATTLE_TEST("Thief and Covet can't steal target's held item if user faints before (Gen9)")
{
    enum Move move;
    PARAMETRIZE { move = MOVE_THIEF; }
    PARAMETRIZE { move = MOVE_COVET; }
    GIVEN {
        WITH_CONFIG(B_FAINT_MOVE_EFFECT_TIMING, GEN_9);
        PLAYER(SPECIES_WOBBUFFET) { HP(1); }
        OPPONENT(SPECIES_WOBBUFFET) { Item(ITEM_ROCKY_HELMET); }
    } WHEN {
        TURN { MOVE(player, move); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, move, player);
        HP_BAR(opponent);
        NOT ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_ITEM_STEAL, opponent);
    } THEN {
        EXPECT_EQ(player->item, ITEM_NONE);
        EXPECT_EQ(opponent->item, ITEM_ROCKY_HELMET);
    }
}

SINGLE_BATTLE_TEST("Thief and Covet can steal target's held item if user faints before (Champions)")
{
    enum Move move;
    PARAMETRIZE { move = MOVE_THIEF; }
    PARAMETRIZE { move = MOVE_COVET; }
    GIVEN {
        WITH_CONFIG(B_FAINT_MOVE_EFFECT_TIMING, GEN_CHAMPIONS);
        PLAYER(SPECIES_WOBBUFFET) { HP(1); }
        OPPONENT(SPECIES_WOBBUFFET) { Item(ITEM_ROCKY_HELMET); }
    } WHEN {
        TURN { MOVE(player, move); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, move, player);
        HP_BAR(opponent);
    } THEN {
        EXPECT_EQ(player->item, ITEM_ROCKY_HELMET);
        EXPECT_EQ(opponent->item, ITEM_NONE);
    }
}

SINGLE_BATTLE_TEST("Thief and Covet: Berries that activate on HP thresholds are stolen before they can activate")
{
    enum Move move;
    PARAMETRIZE { move = MOVE_THIEF; }
    PARAMETRIZE { move = MOVE_COVET; }

    GIVEN {
        PLAYER(SPECIES_WYNAUT);
        OPPONENT(SPECIES_WOBBUFFET) { MaxHP(200); HP(101); Item(ITEM_ORAN_BERRY); }
    } WHEN {
        TURN { MOVE(player, move); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, move, player);
        HP_BAR(opponent);
        NOT ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_HELD_ITEM_BERRY, opponent);
        ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_ITEM_STEAL, opponent);
    }
}

SINGLE_BATTLE_TEST("Thief and Covet: Berries that activate on a Status activate before the item can be stolen")
{
    enum Move move;
    PARAMETRIZE { move = MOVE_THIEF; }
    PARAMETRIZE { move = MOVE_COVET; }

    GIVEN {
        PLAYER(SPECIES_TOXICROAK) { Ability(ABILITY_POISON_TOUCH); }
        OPPONENT(SPECIES_WOBBUFFET) { Item(ITEM_LUM_BERRY); }
    } WHEN {
        TURN { MOVE(player, move); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, move, player);
        ABILITY_POPUP(player, ABILITY_POISON_TOUCH);
        ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_HELD_ITEM_BERRY, opponent);
        NOT ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_ITEM_STEAL, opponent);
    }
}


WILD_BATTLE_TEST("Thief and Covet do not remove a wild held item when its Bag stack is full")
{
    enum Move move;
    PARAMETRIZE { move = MOVE_THIEF; }
    PARAMETRIZE { move = MOVE_COVET; }
    GIVEN {
        WITH_CONFIG(B_STEAL_WILD_ITEMS, GEN_9);
        // Berries only permit a single stack. The test runner restores this
        // inventory before beginning the actual battle.
        ClearBag();
        GIVE_PLAYER_ITEM(ITEM_ORAN_BERRY, MAX_BAG_ITEM_CAPACITY);
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET) { MaxHP(200); HP(200); Item(ITEM_ORAN_BERRY); }
    } WHEN {
        TURN { MOVE(player, move); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, move, player);
        HP_BAR(opponent);
        NOT ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_ITEM_STEAL, opponent);
    } THEN {
        EXPECT_EQ(player->item, ITEM_NONE);
        EXPECT_EQ(opponent->item, ITEM_ORAN_BERRY);
        EXPECT(CheckBagHasItem(ITEM_ORAN_BERRY, MAX_BAG_ITEM_CAPACITY));
        EXPECT(!CheckBagHasSpace(ITEM_ORAN_BERRY, 1));
        ClearBag();
    }
}

WILD_BATTLE_TEST("Thief and Covet recover a player's transferred berry even when the wild mon is caught")
{
    enum Move exchange, steal;
    bool32 catchMon;
    PARAMETRIZE { exchange = MOVE_TRICK; steal = MOVE_THIEF; catchMon = FALSE; }
    PARAMETRIZE { exchange = MOVE_TRICK; steal = MOVE_THIEF; catchMon = TRUE; }
    PARAMETRIZE { exchange = MOVE_SWITCHEROO; steal = MOVE_COVET; catchMon = FALSE; }
    PARAMETRIZE { exchange = MOVE_SWITCHEROO; steal = MOVE_COVET; catchMon = TRUE; }
    GIVEN {
        WITH_CONFIG(B_STEAL_WILD_ITEMS, GEN_9);
        ClearBag();
        PLAYER(SPECIES_WOBBUFFET) { Item(ITEM_ORAN_BERRY); }
        OPPONENT(SPECIES_WOBBUFFET) { MaxHP(200); HP(200); }
    } WHEN {
        TURN { MOVE(player, exchange); }
        TURN { MOVE(player, steal); }
        if (catchMon)
            TURN { USE_ITEM(player, ITEM_MASTER_BALL); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, exchange, player);
        ANIMATION(ANIM_TYPE_MOVE, steal, player);
        HP_BAR(opponent);
        ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_ITEM_STEAL, opponent);
    } THEN {
        EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_HELD_ITEM), ITEM_NONE);
        EXPECT(CheckBagHasItem(ITEM_ORAN_BERRY, 1));
        EXPECT(!CheckBagHasItem(ITEM_ORAN_BERRY, 2));
        if (catchMon)
            EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][1], MON_DATA_HELD_ITEM), ITEM_NONE);
        ClearBag();
    }
}

WILD_BATTLE_TEST("Thief does not duplicate a transferred non-berry already restored to its original holder")
{
    bool32 catchMon;
    PARAMETRIZE { catchMon = FALSE; }
    PARAMETRIZE { catchMon = TRUE; }
    GIVEN {
        WITH_CONFIG(B_STEAL_WILD_ITEMS, GEN_9);
        ASSUME(B_RESTORE_HELD_BATTLE_ITEMS >= GEN_9 || B_TRAINERS_KNOCK_OFF_ITEMS);
        ClearBag();
        PLAYER(SPECIES_WOBBUFFET) { Item(ITEM_LEFTOVERS); }
        OPPONENT(SPECIES_WOBBUFFET) { MaxHP(200); HP(200); }
    } WHEN {
        TURN { MOVE(player, MOVE_TRICK); }
        TURN { MOVE(player, MOVE_THIEF); }
        if (catchMon)
            TURN { USE_ITEM(player, ITEM_MASTER_BALL); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_TRICK, player);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_THIEF, player);
        HP_BAR(opponent);
        ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_ITEM_STEAL, opponent);
    } THEN {
        EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_HELD_ITEM), ITEM_LEFTOVERS);
        EXPECT(!CheckBagHasItem(ITEM_LEFTOVERS, 1));
        if (catchMon)
            EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][1], MON_DATA_HELD_ITEM), ITEM_NONE);
        ClearBag();
    }
}

AI_SINGLE_BATTLE_TEST("Trainer held items cannot leave the battle via a previously empty player slot")
{
    enum Move move;
    enum Item item;
    PARAMETRIZE { move = MOVE_THIEF; item = ITEM_LEFTOVERS; }
    PARAMETRIZE { move = MOVE_COVET; item = ITEM_ORAN_BERRY; }
    PARAMETRIZE { move = MOVE_TRICK; item = ITEM_LEFTOVERS; }
    PARAMETRIZE { move = MOVE_SWITCHEROO; item = ITEM_ORAN_BERRY; }
    GIVEN {
        ASSUME(B_RETURN_STOLEN_NPC_ITEMS >= GEN_5);
        AI_FLAGS(0);
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET) { MaxHP(200); HP(200); Item(item); Moves(MOVE_CELEBRATE); }
    } WHEN {
        TURN { MOVE(player, move); EXPECT_MOVE(opponent, MOVE_CELEBRATE); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, move, player);
    } THEN {
        // During the battle the transfer happened, but NPC items are temporary.
        EXPECT_EQ(player->item, item);
        EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_HELD_ITEM), ITEM_NONE);
    }
}

AI_SINGLE_BATTLE_TEST("Switching out before battle end cannot make a borrowed trainer item permanent")
{
    GIVEN {
        ASSUME(B_RETURN_STOLEN_NPC_ITEMS >= GEN_5);
        AI_FLAGS(0);
        PLAYER(SPECIES_WOBBUFFET);
        PLAYER(SPECIES_DITTO);
        OPPONENT(SPECIES_WOBBUFFET) { MaxHP(200); HP(200); Item(ITEM_LEFTOVERS); Ability(ABILITY_TELEPATHY); Moves(MOVE_CELEBRATE); }
    } WHEN {
        TURN { MOVE(player, MOVE_THIEF); EXPECT_MOVE(opponent, MOVE_CELEBRATE); }
        TURN { SWITCH(player, 1); EXPECT_MOVE(opponent, MOVE_CELEBRATE); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_THIEF, player);
        HP_BAR(opponent);
        ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_ITEM_STEAL, opponent);
    } THEN {
        EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_HELD_ITEM), ITEM_NONE);
        EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][1], MON_DATA_HELD_ITEM), ITEM_NONE);
    }
}

AI_SINGLE_BATTLE_TEST("Recycling a borrowed trainer berry does not make it permanent")
{
    GIVEN {
        ASSUME(B_RETURN_STOLEN_NPC_ITEMS >= GEN_5);
        AI_FLAGS(0);
        PLAYER(SPECIES_WOBBUFFET) { MaxHP(200); HP(100); }
        OPPONENT(SPECIES_WOBBUFFET) { MaxHP(200); HP(200); Item(ITEM_ORAN_BERRY); Moves(MOVE_CELEBRATE); }
    } WHEN {
        TURN { MOVE(player, MOVE_THIEF); EXPECT_MOVE(opponent, MOVE_CELEBRATE); }
        TURN { MOVE(player, MOVE_RECYCLE); EXPECT_MOVE(opponent, MOVE_CELEBRATE); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_THIEF, player);
        HP_BAR(opponent);
        ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_ITEM_STEAL, opponent);
        ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_HELD_ITEM_BERRY, player);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_RECYCLE, player);
    } THEN {
        EXPECT_EQ(player->item, ITEM_ORAN_BERRY);
        EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_HELD_ITEM), ITEM_NONE);
    }
}
AI_SINGLE_BATTLE_TEST("An NPC berry identical to a player's consumed berry still cannot leave a trainer battle")
{
    GIVEN {
        ASSUME(B_RETURN_STOLEN_NPC_ITEMS >= GEN_5);
        AI_FLAGS(0);
        PLAYER(SPECIES_WOBBUFFET) { MaxHP(200); HP(100); Item(ITEM_ORAN_BERRY); }
        OPPONENT(SPECIES_WOBBUFFET) { MaxHP(500); HP(500); Item(ITEM_ORAN_BERRY); Moves(MOVE_CELEBRATE); }
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE); EXPECT_MOVE(opponent, MOVE_CELEBRATE); }
        TURN { MOVE(player, MOVE_THIEF); EXPECT_MOVE(opponent, MOVE_CELEBRATE); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_THIEF, player);
        ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_ITEM_STEAL, opponent);
    } THEN {
        EXPECT_EQ(player->item, ITEM_ORAN_BERRY);
        EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_HELD_ITEM), ITEM_NONE);
    }
}

AI_SINGLE_BATTLE_TEST("Recycling the player's own original berry preserves it after a trainer battle")
{
    GIVEN {
        ASSUME(B_RETURN_STOLEN_NPC_ITEMS >= GEN_5);
        AI_FLAGS(0);
        PLAYER(SPECIES_WOBBUFFET) { MaxHP(200); HP(100); Item(ITEM_ORAN_BERRY); }
        OPPONENT(SPECIES_WOBBUFFET) { MaxHP(500); HP(500); Item(ITEM_ORAN_BERRY); Moves(MOVE_CELEBRATE); }
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE); EXPECT_MOVE(opponent, MOVE_CELEBRATE); }
        TURN { MOVE(player, MOVE_RECYCLE); EXPECT_MOVE(opponent, MOVE_CELEBRATE); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_RECYCLE, player);
    } THEN {
        EXPECT_EQ(player->item, ITEM_ORAN_BERRY);
        EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_HELD_ITEM), ITEM_ORAN_BERRY);
    }
}

AI_SINGLE_BATTLE_TEST("The player's own berry recovered after swapping identical berries is not confiscated")
{
    GIVEN {
        ASSUME(B_RETURN_STOLEN_NPC_ITEMS >= GEN_5);
        AI_FLAGS(0);
        PLAYER(SPECIES_WOBBUFFET) { Item(ITEM_ORAN_BERRY); }
        OPPONENT(SPECIES_WOBBUFFET) { MaxHP(500); HP(500); Item(ITEM_ORAN_BERRY); Moves(MOVE_CELEBRATE); }
    } WHEN {
        TURN { MOVE(player, MOVE_TRICK); EXPECT_MOVE(opponent, MOVE_CELEBRATE); }
        TURN { MOVE(player, MOVE_FLING); EXPECT_MOVE(opponent, MOVE_CELEBRATE); }
        TURN { MOVE(player, MOVE_THIEF); EXPECT_MOVE(opponent, MOVE_CELEBRATE); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_TRICK, player);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_FLING, player);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_THIEF, player);
    } THEN {
        EXPECT_EQ(player->item, ITEM_ORAN_BERRY);
        EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_HELD_ITEM), ITEM_ORAN_BERRY);
    }
}

AI_SINGLE_BATTLE_TEST("Recycling an identically named borrowed berry remains temporary")
{
    GIVEN {
        ASSUME(B_RETURN_STOLEN_NPC_ITEMS >= GEN_5);
        AI_FLAGS(0);
        PLAYER(SPECIES_WOBBUFFET) { MaxHP(200); HP(90); Item(ITEM_ORAN_BERRY); }
        OPPONENT(SPECIES_WOBBUFFET) { MaxHP(500); HP(500); Item(ITEM_ORAN_BERRY); Moves(MOVE_CELEBRATE); }
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE); EXPECT_MOVE(opponent, MOVE_CELEBRATE); }
        TURN { MOVE(player, MOVE_THIEF); EXPECT_MOVE(opponent, MOVE_CELEBRATE); }
        TURN { MOVE(player, MOVE_RECYCLE); EXPECT_MOVE(opponent, MOVE_CELEBRATE); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_THIEF, player);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_RECYCLE, player);
    } THEN {
        EXPECT_EQ(player->item, ITEM_ORAN_BERRY);
        EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_HELD_ITEM), ITEM_NONE);
    }
}

AI_SINGLE_BATTLE_TEST("Pickup cannot keep an NPC berry identical to the player's consumed berry")
{
    GIVEN {
        ASSUME(B_RETURN_STOLEN_NPC_ITEMS >= GEN_5);
        AI_FLAGS(0);
        PLAYER(SPECIES_ZIGZAGOON) { Ability(ABILITY_PICKUP); MaxHP(200); HP(100); Item(ITEM_ORAN_BERRY); }
        OPPONENT(SPECIES_WOBBUFFET) { MaxHP(200); HP(101); Item(ITEM_ORAN_BERRY); Moves(MOVE_CELEBRATE); }
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE); EXPECT_MOVE(opponent, MOVE_CELEBRATE); }
        TURN { MOVE(player, MOVE_SCRATCH); EXPECT_MOVE(opponent, MOVE_CELEBRATE); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_SCRATCH, player);
        ABILITY_POPUP(player, ABILITY_PICKUP);
    } THEN {
        EXPECT_EQ(player->item, ITEM_ORAN_BERRY);
        EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_HELD_ITEM), ITEM_NONE);
    }
}

AI_DOUBLE_BATTLE_TEST("A borrowed berry stays temporary when bestowed onto a player slot with the same original item ID")
{
    GIVEN {
        ASSUME(B_RETURN_STOLEN_NPC_ITEMS >= GEN_5);
        AI_FLAGS(0);
        PLAYER(SPECIES_WOBBUFFET) { MaxHP(200); HP(100); Item(ITEM_ORAN_BERRY); }
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET) { MaxHP(500); HP(500); Item(ITEM_ORAN_BERRY); Moves(MOVE_CELEBRATE); }
        OPPONENT(SPECIES_WOBBUFFET) { Moves(MOVE_CELEBRATE); }
    } WHEN {
        TURN { MOVE(playerLeft, MOVE_CELEBRATE); MOVE(playerRight, MOVE_THIEF, target: opponentLeft); EXPECT_MOVE(opponentLeft, MOVE_CELEBRATE); EXPECT_MOVE(opponentRight, MOVE_CELEBRATE); }
        TURN { MOVE(playerLeft, MOVE_CELEBRATE); MOVE(playerRight, MOVE_BESTOW, target: playerLeft); EXPECT_MOVE(opponentLeft, MOVE_CELEBRATE); EXPECT_MOVE(opponentRight, MOVE_CELEBRATE); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_BESTOW, playerRight);
    } THEN {
        EXPECT_EQ(playerLeft->item, ITEM_ORAN_BERRY);
        EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_HELD_ITEM), ITEM_NONE);
        EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][1], MON_DATA_HELD_ITEM), ITEM_NONE);
    }
}

AI_SINGLE_BATTLE_TEST("Harvest preserves borrowed origin when restoring a berry with the same original item ID")
{
    GIVEN {
        ASSUME(B_RETURN_STOLEN_NPC_ITEMS >= GEN_5);
        AI_FLAGS(0);
        PLAYER(SPECIES_WOBBUFFET) { Ability(ABILITY_TELEPATHY); MaxHP(200); HP(100); Item(ITEM_ORAN_BERRY); }
        OPPONENT(SPECIES_WOBBUFFET) { Ability(ABILITY_HARVEST); MaxHP(500); HP(500); Item(ITEM_ORAN_BERRY); Moves(MOVE_CELEBRATE); }
    } WHEN {
        TURN { MOVE(player, MOVE_SUNNY_DAY); EXPECT_MOVE(opponent, MOVE_CELEBRATE); }
        TURN { MOVE(player, MOVE_THIEF); EXPECT_MOVE(opponent, MOVE_CELEBRATE); }
        TURN { MOVE(player, MOVE_SKILL_SWAP); EXPECT_MOVE(opponent, MOVE_CELEBRATE); }
        TURN { MOVE(player, MOVE_FLING); EXPECT_MOVE(opponent, MOVE_CELEBRATE); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_FLING, player);
        ABILITY_POPUP(player, ABILITY_HARVEST);
    } THEN {
        EXPECT_EQ(player->item, ITEM_ORAN_BERRY);
        EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_HELD_ITEM), ITEM_NONE);
    }
}
