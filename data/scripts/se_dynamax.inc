@ Super Emerald: Dynamax in Sinnoh's Battle Park.
@ After the Sinnoh League, Professor Magnolia meets the player in the Fight Area, explains Dynamax and
@ gives the Dynamax Band. In the Battle Park Hop runs the practice battle and Leon the exhibition.
@ Dynamax is allowed only while FLAG_SE_DYNAMAX_BATTLE is set (B_FLAG_DYNAMAX_BATTLE): around these
@ battles, during the Battle Tower's Dynamax challenge and in the PWT formats that allow it.

@ ---------------------------------------------------------------------------------------------
@ Fight Area: Magnolia (VAR_TEMP_1 = 1 set by the Fight Area's OnTransition)

SE_DMAX_EventScript_FightAreaOnTransition::
	goto_if_unset FLAG_SE_SINNOH_LEAGUE_CLEARED, SE_DMAX_EventScript_Return
	goto_if_set FLAG_SE_DMAX_GOT_BAND, SE_DMAX_EventScript_Return
	setvar VAR_TEMP_1, 1
SE_DMAX_EventScript_Return::
	end

SE_DMAX_EventScript_MagnoliaScene::
	lockall
	setvar VAR_TEMP_1, 0
	textcolor NPC_TEXT_COLOR_FEMALE
	playse SE_PIN
	applymovement LOCALID_FIGHT_AREA_MAGNOLIA, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_FIGHT_AREA_MAGNOLIA, Common_Movement_Delay48
	waitmovement 0
	msgbox SE_DMAX_Text_MagnoliaHello
	msgbox SE_DMAX_Text_MagnoliaDynamax
	giveitem ITEM_DYNAMAX_BAND
	goto_if_eq VAR_RESULT, FALSE, SE_DMAX_EventScript_MagnoliaNoRoom
	setflag FLAG_SE_DMAX_GOT_BAND
	msgbox SE_DMAX_Text_MagnoliaGoToPark
	closemessage
	applymovement LOCALID_FIGHT_AREA_MAGNOLIA, SE_DMAX_Movement_MagnoliaEnterPark
	waitmovement 0
	playse SE_EXIT
	removeobject LOCALID_FIGHT_AREA_MAGNOLIA
	releaseall
	end

SE_DMAX_EventScript_MagnoliaNoRoom::
	releaseall
	end

SE_DMAX_EventScript_MagnoliaTalk::
	lockall
	setvar VAR_TEMP_1, 1
	releaseall
	goto SE_DMAX_EventScript_MagnoliaScene

SE_DMAX_Movement_MagnoliaEnterPark::
	walk_up
	walk_right
	walk_up
	set_invisible
	step_end

SE_DMAX_Text_MagnoliaHello::
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Magnolia:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Oh my! You must be the young\n"
	.string "Trainer who beat the Sinnoh League.\p"
	.string "I'm Magnolia, a Pokémon professor\n"
	.string "from the Galar region.\p"
	.string "There is a point of strange energy\n"
	.string "inside the Battle Park, just ahead.\p"
	.string "In Galar, such energy lets Pokémon\n"
	.string "Dynamax. I came to study it.$"

SE_DMAX_Text_MagnoliaDynamax::
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Magnolia:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} When a Pokémon Dynamaxes, it grows\n"
	.string "enormous, and its HP rises too.\p"
	.string "Its moves become Max Moves for three\n"
	.string "turns. Then it returns to normal.\p"
	.string "It also returns to normal if you\n"
	.string "switch it out.\p"
	.string "A Trainer can do it only once per\n"
	.string "battle, and only where the energy\l"
	.string "allows it. You'll need this.$"

SE_DMAX_Text_MagnoliaGoToPark::
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Magnolia:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} My assistant Hop is waiting in the\n"
	.string "Battle Park. He'll show you how it\l"
	.string "works in a real battle.\p"
	.string "Come along when you're ready, dear.$"

@ ---------------------------------------------------------------------------------------------
@ Battle Park: Magnolia, Hop and Leon

SE_DMAX_EventScript_MagnoliaPark::
	lock
	faceplayer
	textcolor NPC_TEXT_COLOR_FEMALE
	msgbox SE_DMAX_Text_MagnoliaPark
	release
	end

SE_DMAX_Text_MagnoliaPark::
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Magnolia:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} The energy is strongest right here,\n"
	.string "in the Battle Park.\p"
	.string "In the Battle Tower, they now hold a\n"
	.string "Dynamax challenge too. Their own\l"
	.string "records, kept apart from the others.\p"
	.string "Remember: three turns, once per\n"
	.string "battle, and a switch ends it.$"

SE_DMAX_EventScript_Hop::
	lock
	faceplayer
	textcolor NPC_TEXT_COLOR_MALE
	goto_if_set FLAG_SE_DMAX_HOP_WON, SE_DMAX_EventScript_HopRematch
	msgbox SE_DMAX_Text_HopIntro
	msgbox SE_DMAX_Text_HopOffer, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SE_DMAX_EventScript_HopLater
	goto SE_DMAX_EventScript_HopBattle

SE_DMAX_EventScript_HopRematch::
	msgbox SE_DMAX_Text_HopRematch, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SE_DMAX_EventScript_HopLater
SE_DMAX_EventScript_HopBattle::
	msgbox SE_DMAX_Text_HopGo
	closemessage
	cleartrainerflag TRAINER_SE_HOP_BATTLE_PARK
	setflag FLAG_SE_NO_WHITEOUT
	setflag FLAG_SE_DYNAMAX_BATTLE
	trainerbattle_no_intro TRAINER_SE_HOP_BATTLE_PARK, SE_DMAX_Text_HopDefeat
	clearflag FLAG_SE_DYNAMAX_BATTLE
	clearflag FLAG_SE_NO_WHITEOUT
	specialvar VAR_RESULT, GetBattleOutcome
	special HealPlayerParty
	goto_if_ne VAR_RESULT, B_OUTCOME_WON, SE_DMAX_EventScript_HopLost
	goto_if_set FLAG_SE_DMAX_HOP_WON, SE_DMAX_EventScript_HopWonAgain
	setflag FLAG_SE_DMAX_HOP_WON
	msgbox SE_DMAX_Text_HopWon
	closemessage
	addobject LOCALID_BATTLE_PARK_LEON
	applymovement LOCALID_BATTLE_PARK_LEON, SE_DMAX_Movement_LeonArrives
	waitmovement 0
	textcolor NPC_TEXT_COLOR_MALE
	msgbox SE_DMAX_Text_LeonArrives
	release
	end

SE_DMAX_EventScript_HopWonAgain::
	msgbox SE_DMAX_Text_HopWonAgain
	release
	end

SE_DMAX_EventScript_HopLost::
	msgbox SE_DMAX_Text_HopLost
	release
	end

SE_DMAX_EventScript_HopLater::
	msgbox SE_DMAX_Text_HopLater
	release
	end

SE_DMAX_Movement_LeonArrives::
	walk_fast_up
	walk_fast_up
	face_left
	step_end

SE_DMAX_Text_HopIntro::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Hop:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} You're the one the Professor told\n"
	.string "me about! I'm Hop, her assistant.\p"
	.string "Let's have a practice battle!\p"
	.string "Here, both of us can Dynamax.\n"
	.string "Pick a move and press START first.\p"
	.string "Save it for your strongest Pokémon,\n"
	.string "or for when you need to turn a\l"
	.string "battle around.\p"
	.string "Max Guard blocks almost anything for\n"
	.string "a turn, so use it to stall a foe's\l"
	.string "Dynamax!\p"
	.string "And if you switch out, your Pokémon\n"
	.string "goes back to normal size.$"

SE_DMAX_Text_HopOffer::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Hop:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Ready to give it a go?$"

SE_DMAX_Text_HopRematch::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Hop:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Fancy another round of Dynamax\n"
	.string "battling?$"

SE_DMAX_Text_HopGo::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Hop:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Right! Here I come!$"

SE_DMAX_Text_HopDefeat::
	.string "Brilliant! You've got the hang of it!$"

SE_DMAX_Text_HopWon::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Hop:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} You're a natural!\n"
	.string "Wait till my brother hears about…\p"
	.string "Huh? Lee?!$"

SE_DMAX_Text_LeonArrives::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Leon:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} I saw that whole battle!\n"
	.string "I'm Leon, Hop's brother. We both\n"
	.string "help Professor Magnolia with her\l"
	.string "Dynamax research.\p"
	.string "In Galar I'm the Champion, and a\n"
	.string "Champion never misses a good match.\p"
	.string "Talk to me when you want to see\n"
	.string "a real Dynamax exhibition!$"

SE_DMAX_Text_HopWonAgain::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Hop:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Beaten again! I'll catch up, you'll\n"
	.string "see!$"

SE_DMAX_Text_HopLost::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Hop:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Good battle! Rest up and try me\n"
	.string "again anytime!$"

SE_DMAX_Text_HopLater::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Hop:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} No rush! I'll be right here.$"

SE_DMAX_EventScript_Leon::
	lock
	faceplayer
	textcolor NPC_TEXT_COLOR_MALE
	goto_if_set FLAG_SE_DMAX_LEON_WON, SE_DMAX_EventScript_LeonAfter
	msgbox SE_DMAX_Text_LeonOffer, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SE_DMAX_EventScript_LeonLater
	goto SE_DMAX_EventScript_LeonBattle

SE_DMAX_EventScript_LeonAfter::
	goto_if_unset FLAG_SE_DMAX_LEON_REWARD, SE_DMAX_EventScript_LeonReward
	msgbox SE_DMAX_Text_LeonRematch, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SE_DMAX_EventScript_LeonLater
SE_DMAX_EventScript_LeonBattle::
	msgbox SE_DMAX_Text_LeonGo
	closemessage
	cleartrainerflag TRAINER_SE_LEON_BATTLE_PARK
	setflag FLAG_SE_NO_WHITEOUT
	setflag FLAG_SE_DYNAMAX_BATTLE
	trainerbattle_no_intro TRAINER_SE_LEON_BATTLE_PARK, SE_DMAX_Text_LeonDefeat
	clearflag FLAG_SE_DYNAMAX_BATTLE
	clearflag FLAG_SE_NO_WHITEOUT
	specialvar VAR_RESULT, GetBattleOutcome
	special HealPlayerParty
	goto_if_ne VAR_RESULT, B_OUTCOME_WON, SE_DMAX_EventScript_LeonLost
	setflag FLAG_SE_DMAX_LEON_WON
	msgbox SE_DMAX_Text_LeonWon
	goto_if_set FLAG_SE_DMAX_LEON_REWARD, SE_DMAX_EventScript_LeonEnd
SE_DMAX_EventScript_LeonReward::
	msgbox SE_DMAX_Text_LeonReward
	giveitem ITEM_ABILITY_PATCH
	goto_if_eq VAR_RESULT, FALSE, SE_DMAX_EventScript_LeonEnd
	setflag FLAG_SE_DMAX_LEON_REWARD
SE_DMAX_EventScript_LeonEnd::
	release
	end

SE_DMAX_EventScript_LeonLost::
	msgbox SE_DMAX_Text_LeonLost
	release
	end

SE_DMAX_EventScript_LeonLater::
	msgbox SE_DMAX_Text_LeonLater
	release
	end

SE_DMAX_Text_LeonOffer::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Leon:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} An exhibition match, Champion to\n"
	.string "Champion! Both sides can Dynamax.\l"
	.string "Shall we put on a show?$"

SE_DMAX_Text_LeonRematch::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Leon:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} The crowd wants an encore!\n"
	.string "Another exhibition?$"

SE_DMAX_Text_LeonGo::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Leon:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Let's have a champion time!$"

SE_DMAX_Text_LeonDefeat::
	.string "What a battle! That's the spirit!$"

SE_DMAX_Text_LeonWon::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Leon:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Now that was a champion time!\p"
	.string "I'll be at the Pokémon World\n"
	.string "Tournament too. See you there!$"

SE_DMAX_Text_LeonReward::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Leon:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Take this, for the show!$"

SE_DMAX_Text_LeonLost::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Leon:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Great effort! Come back whenever\n"
	.string "you want a rematch.$"

SE_DMAX_Text_LeonLater::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Leon:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} I'll be waiting right here!$"

@ ---------------------------------------------------------------------------------------------
@ Sinnoh Battle Tower: the Dynamax challenge (single battles, Dynamax for both sides, own records)

SE_DMAX_EventScript_TowerSinglesAttendant::
	lock
	faceplayer
	call SE_EventScript_CheckFrontierPass
	goto_if_unset FLAG_SE_DMAX_GOT_BAND, SE_DMAX_EventScript_TowerNormalSingles
	msgbox SE_DMAX_Text_TowerWhichChallenge
	dynmultichoice 0, 0, FALSE, 3, 0, DYN_MULTICHOICE_CB_NONE, SE_DMAX_Text_ChoiceSingles, SE_DMAX_Text_ChoiceDynamax
	goto_if_eq VAR_RESULT, 0, SE_DMAX_EventScript_TowerNormalSingles
	goto_if_eq VAR_RESULT, 1, SE_DMAX_EventScript_TowerDmaxSingles
	release
	end

SE_DMAX_EventScript_TowerNormalSingles::
	special SE_UseNormalTowerSlot
	release
	goto BattleFrontier_BattleTowerLobby_EventScript_SinglesAttendant

SE_DMAX_EventScript_TowerDmaxSingles::
	msgbox SE_DMAX_Text_TowerDmaxIntro
	special SE_UseDmaxTowerData
	release
	goto BattleFrontier_BattleTowerLobby_EventScript_SinglesAttendant

SE_DMAX_EventScript_TowerDoublesAttendant::
	lock
	faceplayer
	call SE_EventScript_CheckFrontierPass
	special SE_UseNormalTowerSlot
	goto BattleFrontier_BattleTowerLobby_EventScript_DoublesAttendant

SE_DMAX_EventScript_TowerSinglesResults::
	lockall
	goto_if_unset FLAG_SE_DMAX_GOT_BAND, SE_DMAX_EventScript_TowerNormalResults
	msgbox SE_DMAX_Text_TowerWhichRecords
	dynmultichoice 0, 0, FALSE, 3, 0, DYN_MULTICHOICE_CB_NONE, SE_DMAX_Text_ChoiceSingles, SE_DMAX_Text_ChoiceDynamax
	goto_if_eq VAR_RESULT, 0, SE_DMAX_EventScript_TowerNormalResults
	goto_if_eq VAR_RESULT, 1, SE_DMAX_EventScript_TowerDmaxResults
	releaseall
	end

SE_DMAX_EventScript_TowerNormalResults::
	special SE_UseNormalTowerSlot
	releaseall
	goto BattleFrontier_BattleTowerLobby_EventScript_ShowSinglesResults

SE_DMAX_EventScript_TowerDmaxResults::
	special SE_UseDmaxTowerData
	releaseall
	goto BattleFrontier_BattleTowerLobby_EventScript_ShowSinglesResults

SE_DMAX_Text_TowerWhichChallenge::
	.string "Which challenge would you like to\n"
	.string "take on?$"

SE_DMAX_Text_TowerWhichRecords::
	.string "Which records would you like to see?$"

SE_DMAX_Text_ChoiceSingles::
	.string "Single Battles$"

SE_DMAX_Text_ChoiceDynamax::
	.string "Dynamax Challenge$"

SE_DMAX_Text_TowerDmaxIntro::
	.string "The Dynamax Challenge: single\n"
	.string "battles where you and every opponent\l"
	.string "can Dynamax once.\p"
	.string "Its records are kept apart from the\n"
	.string "usual single battles.$"
