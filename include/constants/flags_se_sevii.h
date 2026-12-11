#ifndef GUARD_CONSTANTS_FLAGS_SE_SEVII_H
#define GUARD_CONSTANTS_FLAGS_SE_SEVII_H

// Super Emerald: Kukui and Burnet's expedition in Sevii (Z-Moves, the four trials, the Tapus and the
// Ultra Beasts). Free part of the Johto extended block (0x2600-0x26FF), never touched by older saves.
// Plain numbers on purpose (scripts pass flags to macros).

#define FLAG_SE_ZQ_PRACTICE_WON          0x2600 // beat Hau's Z-Move practice battle outside the house
#define FLAG_SE_ZQ_TRIAL_MALLOW          0x2601 // Berry Forest (Three Island), Grass
#define FLAG_SE_ZQ_TRIAL_LANA            0x2602 // Four Island, by Icefall Cave, Water
#define FLAG_SE_ZQ_TRIAL_OLIVIA          0x2603 // Ruin Valley (Six Island), Rock (Mt. Ember before pass 41)
#define FLAG_SE_ZQ_TRIAL_MINA            0x2604 // Seven Island, Fairy
#define FLAG_SE_ZQ_REPORTED              0x2605 // told Burnet the four trials are done: Tapus and Ultra Beasts appear
#define FLAG_SE_ZQ_KUKUI_BURNET_WON      0x2606 // first win of the double battle in the house (reward given)
#define FLAG_SE_ZQ_LUSAMINE_WON          0x2607 // first win against Lusamine at Cape Brink (reward given)
#define FLAG_SE_ZQ_GLADION_WON           0x2608 // first win against Gladion on Five Island (reward given)
#define FLAG_SE_ZQ_CRYSTAL_PENDING       0x2609 // Kukui's first crystal did not fit in the Bag yet
#define FLAG_SE_ZQ_RING_PENDING          0x260A // the Z-Power Ring did not fit in the Bag yet (never expected)
// The three trials added later (AUDIT pass 39): Ilima (Five Island), Kiawe (Six Island), Sophocles (Two Island)
#define FLAG_SE_ZQ_TRIAL_ILIMA           0x260B // Five Island, Normal
#define FLAG_SE_ZQ_TRIAL_KIAWE           0x260C // Mt. Ember summit (One Island), Fire (Ruin Valley before pass 41)
#define FLAG_SE_ZQ_TRIAL_SOPHOCLES       0x260D // Cape Brink (Two Island), Electric

// The three One Island crystals: whichever source comes first gives the one it prefers, the others give
// the ones still missing, so the three always end up obtainable.
#define FLAG_SE_ZC_PRIMA_NORMALIUM       0x2610
#define FLAG_SE_ZC_PRIMA_FIRIUM          0x2611
#define FLAG_SE_ZC_PRIMA_ROCKIUM         0x2612
// Sources of the One Island crystals (Kukui's gift is FLAG_SE_ZQ_INTRO stage of VAR_SE_ZQ_STATE)
#define FLAG_SE_ZC_MT_EMBER_BALL         0x2613 // Mt. Ember's crystal: its item ball before pass 41, now Kiawe's reward
#define FLAG_SE_ZC_OLIVIA_REWARD         0x2614 // Olivia's trial reward
// Item balls and gifts of the other islands (hidden once taken)
#define FLAG_SE_ZC_ELECTRIUM             0x2615 // Two Island, Cape Brink
#define FLAG_SE_ZC_BUGINIUM              0x2616 // Three Island, Berry Forest
#define FLAG_SE_ZC_POISONIUM             0x2617 // Three Island, Bond Bridge
#define FLAG_SE_ZC_ICIUM                 0x2618 // Four Island, Icefall Cave
#define FLAG_SE_ZC_DRAGONIUM             0x2619 // Four Island, by the Day-Care
#define FLAG_SE_ZC_GHOSTIUM              0x261A // Five Island, Lost Cave
#define FLAG_SE_ZC_GROUNDIUM             0x261B // Six Island, Ruin Valley (item ball again since pass 41)
#define FLAG_SE_ZC_STEELIUM              0x261C // Six Island, Pattern Bush
#define FLAG_SE_ZC_FLYINIUM              0x261D // Seven Island, Sevault Canyon
#define FLAG_SE_ZC_FIGHTINIUM            0x261E // Seven Island, the karate fan's errand

// Rewards received (the battle can be won with a full Bag: the reward waits for the next talk)
#define FLAG_SE_ZC_GOT_GRASSIUM          0x2620 // Mallow
#define FLAG_SE_ZC_GOT_WATERIUM          0x2621 // Lana
#define FLAG_SE_ZC_GOT_FAIRIUM           0x2622 // Mina
#define FLAG_SE_ZC_GOT_PSYCHIUM          0x2623 // Lusamine
#define FLAG_SE_ZC_GOT_DARKINIUM         0x2624 // Gladion
#define FLAG_SE_ZQ_GOT_DOUBLE_REWARD     0x2625 // Kukui and Burnet's Gold Bottle Cap
#define FLAG_SE_ZC_GOT_ILIMA             0x2626 // Ilima's reward (Ghostium Z, once Lost Cave's)
#define FLAG_SE_ZC_GOT_KIAWE             0x2627 // Kiawe's reward (Mt. Ember's crystal; Groundium Z before pass 41)
#define FLAG_SE_ZC_GOT_SOPHOCLES         0x2628 // Sophocles' reward (Electrium Z, once Cape Brink's)
// Steps of the three new trials
#define FLAG_SE_ZQ_SOPH_STARTED          0x2629 // Sophocles asked to check his three sensors
#define FLAG_SE_ZQ_SOPH_SENSOR_1         0x262A // north tip of Cape Brink
#define FLAG_SE_ZQ_SOPH_SENSOR_2         0x262B // west path
#define FLAG_SE_ZQ_SOPH_SENSOR_3         0x262C // by the rocks in the middle (the odd one)
#define FLAG_SE_ZQ_SOPH_EXPLAINED        0x262D // Molayne read the results
#define FLAG_SE_ZQ_ILIMA_STARTED         0x262E // Ilima asked which Alolan Pokémon settled in the meadow
#define FLAG_SE_ZQ_ILIMA_ASKED           0x262F // the neighbour told the player about it
#define FLAG_SE_ZQ_KIAWE_STARTED         0x2631 // Kiawe sent the player to the dancing ground
#define FLAG_SE_ZQ_KIAWE_SAW_RING        0x2632 // the player saw the ring of scorched stones
#define FLAG_SE_ZQ_KAHILI_WON            0x2633 // optional battle with Kahili (Bond Bridge)
#define FLAG_SE_ZQ_MOLAYNE_WON           0x2634 // optional battle with Molayne (Cape Brink)
#define FLAG_SE_ZQ_SEVEN_THANKED         0x2635 // Burnet's word once the seven trials are done (saves that reported four)
// Olivia in Ruin Valley and Kiawe on Mt. Ember's summit (AUDIT pass 41; KIAWE_STARTED = he showed the
// order of the vents, KIAWE_SAW_RING belonged to his old Ruin Valley trial and is no longer used)
#define FLAG_SE_ZQ_OLIVIA_ASKED          0x2636 // Olivia sent the player to the two carved stones
#define FLAG_SE_ZQ_OLIVIA_MARK_SUN       0x2637 // read the stone with the sun
#define FLAG_SE_ZQ_OLIVIA_MARK_MOON      0x2638 // read the stone with the moon
#define FLAG_SE_ZQ_KIAWE_LIT             0x2639 // lit the three vents of the summit in Kiawe's order

#define FLAG_SE_NO_WHITEOUT              0x2630 // B_FLAG_NO_WHITEOUT: set around the practice battles only

// Characters of the expedition, shown or hidden by the quest state in IsObjectTemplateHidden
// (event_object_movement.c). Never set.
#define FLAG_SE_ZOBJ_START               0x2640
#define FLAG_SE_ZOBJ_HAU_ARRIVAL         0x2640 // One Island, by the harbor, until the introduction
#define FLAG_SE_ZOBJ_HAU_HOUSE           0x2641 // inside House2 for the introduction
#define FLAG_SE_ZOBJ_HAU_OUTSIDE         0x2642 // One Island, by House2's door, after the introduction
#define FLAG_SE_ZOBJ_TRIAL_CAPTAIN       0x2643 // the seven trial leaders and Molayne (always shown; their trials wait for Kukui's introduction)
#define FLAG_SE_ZOBJ_LUSAMINE_TOWN       0x2644 // Two Island, by the market, until the report
#define FLAG_SE_ZOBJ_LUSAMINE_CAPE       0x2645 // Cape Brink, after the report
#define FLAG_SE_ZOBJ_GLADION             0x2646 // Five Island, after Team Rocket's case is closed
#define FLAG_SE_ZOBJ_KAHILI              0x2647 // Bond Bridge, after Kukui's introduction
#define FLAG_SE_ZOBJ_END                 0x2647

// 0x2660-0x2664: PWT first-win prizes (FLAG_SE_PWT_PRIZE_JOHTO..ALOLA, flags_se_sinnoh.h)

#endif // GUARD_CONSTANTS_FLAGS_SE_SEVII_H
