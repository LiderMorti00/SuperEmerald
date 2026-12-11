@ Super Emerald: Kukui and Burnet's expedition in Sevii.
@ Hau meets the player on One Island, Kukui gives the Z-Power Ring and a first Z-Crystal in House2,
@ Hau teaches Z-Moves outside, four trials wait on Three, Four, One and Seven Island, and Burnet's
@ report brings out the Tapus and the Ultra Beasts. 18 type Z-Crystals are spread over the seven isles.

@ ---------------------------------------------------------------------------------------------
@ One Island: Hau by the harbor (VAR_TEMP_1 = 1 set by One Island's OnTransition)

SE_ZQ_EventScript_HauArrival::
	lockall
	setvar VAR_TEMP_1, 0
	textcolor NPC_TEXT_COLOR_MALE
	call SE_ZQ_EventScript_FaceHau
	playse SE_PIN
	applymovement LOCALID_ONE_ISLAND_HAU_ARRIVAL, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_ONE_ISLAND_HAU_ARRIVAL, Common_Movement_Delay48
	waitmovement 0
	msgbox SE_ZQ_Text_HauArrival
	msgbox SE_ZQ_Text_HauOfferToGuide, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SE_ZQ_EventScript_HauExploreFirst
	msgbox SE_ZQ_Text_HauFollowMe
	closemessage
	setvar VAR_SE_ZQ_STATE, 1
	fadescreen FADE_TO_BLACK
	warp MAP_ONE_ISLAND_HOUSE2, 0
	waitstate
	releaseall
	end

SE_ZQ_EventScript_HauExploreFirst::
	msgbox SE_ZQ_Text_HauSeeYouThere
	closemessage
	applymovement LOCALID_ONE_ISLAND_HAU_ARRIVAL, SE_ZQ_Movement_HauRunOff
	waitmovement 0
	removeobject LOCALID_ONE_ISLAND_HAU_ARRIVAL
	setvar VAR_SE_ZQ_STATE, 1
	releaseall
	end

@ The player and Hau turn to face each other, wherever the player came in from
SE_ZQ_EventScript_FaceHau::
	getdirectiontoface VAR_0x8005, LOCALID_PLAYER, LOCALID_ONE_ISLAND_HAU_ARRIVAL
	call_if_eq VAR_0x8005, DIR_NORTH, SE_ZQ_EventScript_PlayerFaceUp
	call_if_eq VAR_0x8005, DIR_SOUTH, SE_ZQ_EventScript_PlayerFaceDown
	call_if_eq VAR_0x8005, DIR_WEST, SE_ZQ_EventScript_PlayerFaceLeft
	call_if_eq VAR_0x8005, DIR_EAST, SE_ZQ_EventScript_PlayerFaceRight
	getdirectiontoface VAR_0x8005, LOCALID_ONE_ISLAND_HAU_ARRIVAL, LOCALID_PLAYER
	call_if_eq VAR_0x8005, DIR_NORTH, SE_ZQ_EventScript_HauFaceUp
	call_if_eq VAR_0x8005, DIR_SOUTH, SE_ZQ_EventScript_HauFaceDown
	call_if_eq VAR_0x8005, DIR_WEST, SE_ZQ_EventScript_HauFaceLeft
	call_if_eq VAR_0x8005, DIR_EAST, SE_ZQ_EventScript_HauFaceRight
	return
SE_ZQ_EventScript_PlayerFaceUp:
	applymovement LOCALID_PLAYER, Common_Movement_FaceUp
	waitmovement 0
	return
SE_ZQ_EventScript_PlayerFaceDown:
	applymovement LOCALID_PLAYER, Common_Movement_FaceDown
	waitmovement 0
	return
SE_ZQ_EventScript_PlayerFaceLeft:
	applymovement LOCALID_PLAYER, Common_Movement_FaceLeft
	waitmovement 0
	return
SE_ZQ_EventScript_PlayerFaceRight:
	applymovement LOCALID_PLAYER, Common_Movement_FaceRight
	waitmovement 0
	return
SE_ZQ_EventScript_HauFaceUp:
	turnobject LOCALID_ONE_ISLAND_HAU_ARRIVAL, DIR_NORTH
	return
SE_ZQ_EventScript_HauFaceDown:
	turnobject LOCALID_ONE_ISLAND_HAU_ARRIVAL, DIR_SOUTH
	return
SE_ZQ_EventScript_HauFaceLeft:
	turnobject LOCALID_ONE_ISLAND_HAU_ARRIVAL, DIR_WEST
	return
SE_ZQ_EventScript_HauFaceRight:
	turnobject LOCALID_ONE_ISLAND_HAU_ARRIVAL, DIR_EAST
	return

SE_ZQ_Movement_HauRunOff::
	walk_fast_up
	walk_fast_up
	walk_fast_left
	walk_fast_left
	walk_fast_up
	set_invisible
	step_end

@ Talking to him before the scene runs (should not happen, but costs nothing)
SE_ZQ_EventScript_HauArrivalTalk::
	lockall
	setvar VAR_TEMP_1, 1
	releaseall
	goto SE_ZQ_EventScript_HauArrival

SE_ZQ_Text_HauArrival::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Hau:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Alola! You're a Trainer, right?\n"
	.string "I'm Hau! Nice to meet you!\p"
	.string "I came over from Alola with\n"
	.string "Professor Kukui and Professor Burnet.\p"
	.string "They're studying the Alolan Pokémon\n"
	.string "that live on these islands!$"

SE_ZQ_Text_HauOfferToGuide::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Hau:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} They're in the house west of the\n"
	.string "Pokémon Center. Want me to take\l"
	.string "you there?$"

SE_ZQ_Text_HauFollowMe::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Hau:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Awesome! Come on, this way!$"

SE_ZQ_Text_HauSeeYouThere::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Hau:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} No worries! Have a look around.\p"
	.string "It's the house west of the Pokémon\n"
	.string "Center. I'll tell the professors\l"
	.string "you're coming!$"

@ The neighbour by the harbor points at the house while the player hasn't met the expedition
SE_ZQ_EventScript_OneIslandOldMan::
	lock
	faceplayer
	goto_if_ge VAR_SE_ZQ_STATE, 2, SE_ZQ_EventScript_OneIslandOldManUsual
	msgbox SE_ZQ_Text_OldManPointsHouse
	release
	end

SE_ZQ_EventScript_OneIslandOldManUsual::
	release
	goto OneIsland_EventScript_OldMan

SE_ZQ_Text_OldManPointsHouse::
	.string "Some visitors from Alola rented the\n"
	.string "house west of the Pokémon Center.\p"
	.string "A professor, his wife and a cheerful\n"
	.string "boy. They're looking for Trainers!$"

@ The lass who lived in House2 now enjoys the island outside
SE_ZQ_EventScript_OneIslandLass::
	msgbox SE_ZQ_Text_OneIslandLass, MSGBOX_NPC
	end

SE_ZQ_Text_OneIslandLass::
	.string "I lent my house to the visitors from\n"
	.string "Alola. They're so lively!\p"
	.string "Young people all want to go off to\n"
	.string "big cities. But I want to stay here\l"
	.string "forever!$"

@ ---------------------------------------------------------------------------------------------
@ House2: the introduction (VAR_TEMP_1 = 1 set by House2's OnTransition while VAR_SE_ZQ_STATE < 2)

SE_ZQ_EventScript_HouseIntro::
	lockall
	setvar VAR_TEMP_1, 0
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	textcolor NPC_TEXT_COLOR_MALE
	msgbox SE_ZQ_Text_IntroHau
	applymovement LOCALID_ONE_ISLAND_HOUSE2_KUKUI, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	msgbox SE_ZQ_Text_IntroKukui
	textcolor NPC_TEXT_COLOR_FEMALE
	applymovement LOCALID_ONE_ISLAND_HOUSE2_BURNET, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	msgbox SE_ZQ_Text_IntroBurnet
	textcolor NPC_TEXT_COLOR_MALE
	msgbox SE_ZQ_Text_IntroZMoves
	giveitem ITEM_Z_POWER_RING
	call_if_eq VAR_RESULT, FALSE, SE_ZQ_EventScript_RingPending
	special SE_ZQ_ChooseKukuiCrystal
	bufferitemname STR_VAR_1, VAR_SE_ZQ_KUKUI_CRYSTAL
	msgbox SE_ZQ_Text_IntroCrystal
	giveitem VAR_SE_ZQ_KUKUI_CRYSTAL
	call_if_eq VAR_RESULT, FALSE, SE_ZQ_EventScript_CrystalPending
	msgbox SE_ZQ_Text_IntroHowToHold
	msgbox SE_ZQ_Text_IntroHauPractice
	closemessage
	applymovement LOCALID_ONE_ISLAND_HOUSE2_HAU, SE_ZQ_Movement_HauLeaveHouse
	waitmovement 0
	playse SE_EXIT
	removeobject LOCALID_ONE_ISLAND_HOUSE2_HAU
	textcolor NPC_TEXT_COLOR_FEMALE
	msgbox SE_ZQ_Text_IntroTrials
	setvar VAR_SE_ZQ_STATE, 2
	releaseall
	end

SE_ZQ_EventScript_RingPending::
	setflag FLAG_SE_ZQ_RING_PENDING
	msgbox SE_ZQ_Text_BagFullComeBack
	return

SE_ZQ_EventScript_CrystalPending::
	setflag FLAG_SE_ZQ_CRYSTAL_PENDING
	msgbox SE_ZQ_Text_BagFullComeBack
	return

SE_ZQ_Movement_HauLeaveHouse::
	walk_down
	walk_left
	set_invisible
	step_end

SE_ZQ_Text_IntroHau::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Hau:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Professors! I found a Trainer\n"
	.string "by the harbor!$"

SE_ZQ_Text_IntroKukui::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Kukui:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Alola, cousin!\n"
	.string "I'm Kukui, a Pokémon professor.\p"
	.string "This is my wife, Professor Burnet.\n"
	.string "We came all the way from Alola!$"

SE_ZQ_Text_IntroBurnet::
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Burnet:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Hi there!\p"
	.string "Ships from Alola have docked here\n"
	.string "for generations.\p"
	.string "The Pokémon on board stayed, and\n"
	.string "their Alolan forms took root on\l"
	.string "every island of Sevii.\p"
	.string "We're here to find out how they\n"
	.string "settled in, island by island!$"

SE_ZQ_Text_IntroZMoves::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Kukui:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} And where there are Alolan\n"
	.string "Pokémon, there's Alolan battling!\p"
	.string "Ever heard of Z-Moves? They're the\n"
	.string "big finish of an Alolan battle!\p"
	.string "Give a Z-Crystal to a Pokémon that\n"
	.string "knows a move of the crystal's type.\p"
	.string "Wear a Z-Power Ring, and that move\n"
	.string "can become a Z-Move!\p"
	.string "It takes everything you and your\n"
	.string "Pokémon have, so you only get one\l"
	.string "Z-Move per battle. Pick your moment!\p"
	.string "Here, this is for you!$"

SE_ZQ_Text_IntroCrystal::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Kukui:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} And a crystal to go with it!\n"
	.string "The {STR_VAR_1} suits your team.$"

SE_ZQ_Text_IntroHowToHold::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Kukui:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Open your Bag, choose the crystal\n"
	.string "and GIVE it to your Pokémon.\p"
	.string "In battle, pick a move of the same\n"
	.string "type and press START to power it\l"
	.string "up into a Z-Move!$"

SE_ZQ_Text_IntroHauPractice::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Hau:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Let's try it out for real!\n"
	.string "I'll wait for you by the door!$"

SE_ZQ_Text_IntroTrials::
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Burnet:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} One more thing!\p"
	.string "Four friends from Alola came along,\n"
	.string "and each one has a trial for you.\p"
	.string "Mallow is in Berry Forest,\n"
	.string "on Three Island.\p"
	.string "Lana is on Four Island,\n"
	.string "by Icefall Cave.\p"
	.string "Olivia is on Mt. Ember,\n"
	.string "right here on One Island.\p"
	.string "And Mina is on Seven Island.\p"
	.string "Our map on the wall shows where\n"
	.string "they are. You can take them on in\l"
	.string "any order!\p"
	.string "Come and tell me once you've\n"
	.string "cleared all four, okay?$"

SE_ZQ_Text_BagFullComeBack::
	.string "Oh, your Bag is full!\n"
	.string "Come back for it when there's room.$"

@ ---------------------------------------------------------------------------------------------
@ House2: Kukui

SE_ZQ_EventScript_Kukui::
	lock
	faceplayer
	textcolor NPC_TEXT_COLOR_MALE
	call_if_set FLAG_SE_ZQ_RING_PENDING, SE_ZQ_EventScript_GiveRingAgain
	call_if_set FLAG_SE_ZQ_CRYSTAL_PENDING, SE_ZQ_EventScript_GiveCrystalAgain
	call_if_set FLAG_SE_ZQ_KUKUI_BURNET_WON, SE_ZQ_EventScript_KukuiCheckReward
	goto_if_ge VAR_SE_ZQ_STATE, 3, SE_ZQ_EventScript_KukuiMenuReported
	msgbox SE_ZQ_Text_KukuiHello
	dynmultichoice 0, 0, FALSE, 4, 0, DYN_MULTICHOICE_CB_NONE, SE_ZQ_Text_ChoiceZMoves, SE_ZQ_Text_ChoiceStarters, SE_ZQ_Text_ChoiceBye
	goto_if_eq VAR_RESULT, 0, SE_ZQ_EventScript_KukuiZMoves
	goto_if_eq VAR_RESULT, 1, SE_ZQ_EventScript_KukuiStarters
	goto SE_ZQ_EventScript_KukuiBye

SE_ZQ_EventScript_KukuiMenuReported::
	msgbox SE_ZQ_Text_KukuiHello
	dynmultichoice 0, 0, FALSE, 4, 0, DYN_MULTICHOICE_CB_NONE, SE_ZQ_Text_ChoiceZMoves, SE_ZQ_Text_ChoiceStarters, SE_ZQ_Text_ChoiceDouble, SE_ZQ_Text_ChoiceBye
	goto_if_eq VAR_RESULT, 0, SE_ZQ_EventScript_KukuiZMoves
	goto_if_eq VAR_RESULT, 1, SE_ZQ_EventScript_KukuiStarters
	goto_if_eq VAR_RESULT, 2, SE_ZQ_EventScript_KukuiDouble
	goto SE_ZQ_EventScript_KukuiBye

SE_ZQ_EventScript_GiveRingAgain::
	giveitem ITEM_Z_POWER_RING
	goto_if_eq VAR_RESULT, FALSE, SE_ZQ_EventScript_StillNoRoom
	clearflag FLAG_SE_ZQ_RING_PENDING
	return

SE_ZQ_EventScript_GiveCrystalAgain::
	bufferitemname STR_VAR_1, VAR_SE_ZQ_KUKUI_CRYSTAL
	msgbox SE_ZQ_Text_HereIsYourCrystal
	giveitem VAR_SE_ZQ_KUKUI_CRYSTAL
	goto_if_eq VAR_RESULT, FALSE, SE_ZQ_EventScript_StillNoRoom
	clearflag FLAG_SE_ZQ_CRYSTAL_PENDING
	msgbox SE_ZQ_Text_IntroHowToHold
	return

SE_ZQ_EventScript_KukuiCheckReward::
	goto_if_unset FLAG_SE_ZQ_GOT_DOUBLE_REWARD, SE_ZQ_EventScript_KukuiDoubleReward
	return

SE_ZQ_EventScript_StillNoRoom::
	msgbox SE_ZQ_Text_BagFullComeBack
	release
	end

SE_ZQ_EventScript_KukuiZMoves::
	msgbox SE_ZQ_Text_KukuiZMovesAgain
	release
	end

SE_ZQ_EventScript_KukuiStarters::
	release
	goto SE_EventScript_Starters_ALOLA

SE_ZQ_EventScript_KukuiBye::
	msgbox SE_ZQ_Text_KukuiBye
	release
	end

SE_ZQ_EventScript_KukuiDouble::
	msgbox SE_ZQ_Text_KukuiDoubleOffer, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SE_ZQ_EventScript_KukuiBye
	special HasEnoughMonsForDoubleBattle
	goto_if_ne VAR_RESULT, PLAYER_HAS_TWO_USABLE_MONS, SE_ZQ_EventScript_KukuiNeedTwo
	msgbox SE_ZQ_Text_KukuiDoubleGo
	closemessage
	cleartrainerflag TRAINER_PROF_KUKUI
	cleartrainerflag TRAINER_PROF_BURNET
	setflag FLAG_SE_NO_WHITEOUT
	trainerbattle_two_trainers_sn TRAINER_PROF_KUKUI, SE_ZQ_Text_KukuiDefeat, TRAINER_PROF_BURNET, SE_ZQ_Text_BurnetDefeat
	clearflag FLAG_SE_NO_WHITEOUT
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_ne VAR_RESULT, B_OUTCOME_WON, SE_ZQ_EventScript_KukuiDoubleLost
	special HealPlayerParty
	msgbox SE_ZQ_Text_KukuiDoubleWon
	setflag FLAG_SE_ZQ_KUKUI_BURNET_WON
	goto_if_set FLAG_SE_ZQ_GOT_DOUBLE_REWARD, SE_ZQ_EventScript_KukuiBye
SE_ZQ_EventScript_KukuiDoubleReward::
	giveitem ITEM_GOLD_BOTTLE_CAP
	goto_if_eq VAR_RESULT, FALSE, SE_ZQ_EventScript_StillNoRoom
	setflag FLAG_SE_ZQ_GOT_DOUBLE_REWARD
	msgbox SE_ZQ_Text_KukuiDoubleReward
	release
	end

SE_ZQ_EventScript_KukuiDoubleLost::
	special HealPlayerParty
	msgbox SE_ZQ_Text_KukuiDoubleLost
	release
	end

SE_ZQ_EventScript_KukuiNeedTwo::
	msgbox SE_ZQ_Text_KukuiNeedTwo
	release
	end

SE_ZQ_Text_ChoiceZMoves::
	.string "Z-Moves$"
SE_ZQ_Text_ChoiceStarters::
	.string "Alolan partners$"
SE_ZQ_Text_ChoiceDouble::
	.string "Double battle$"
SE_ZQ_Text_ChoiceBye::
	.string "See you$"

SE_ZQ_Text_KukuiHello::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Kukui:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Alola, cousin! What's up?$"

SE_ZQ_Text_HereIsYourCrystal::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Kukui:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} There's room in your Bag now?\n"
	.string "Then here's your {STR_VAR_1}!$"

SE_ZQ_Text_KukuiZMovesAgain::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Kukui:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} A Z-Move needs three things:\p"
	.string "The Z-Power Ring, a Z-Crystal held\n"
	.string "by your Pokémon, and a move of the\l"
	.string "crystal's type.\p"
	.string "Pick that move, press START, and\n"
	.string "let it rip! Only once per battle,\l"
	.string "so save it for the right moment.$"

SE_ZQ_Text_KukuiBye::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Kukui:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Keep pushing, cousin!$"

SE_ZQ_Text_KukuiDoubleOffer::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Kukui:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} You cleared all four trials!\p"
	.string "Burnet and I make a pretty good\n"
	.string "team, you know.\p"
	.string "Want to take us on in a double\n"
	.string "battle?$"

SE_ZQ_Text_KukuiDoubleGo::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Kukui:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Woo! Give it everything you've got!$"

SE_ZQ_Text_KukuiDefeat::
	.string "Yeah! That's what I call a battle!$"

SE_ZQ_Text_BurnetDefeat::
	.string "We fought as one, and still lost!$"

SE_ZQ_Text_KukuiDoubleWon::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Kukui:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Your team really clicked!\n"
	.string "Come back for a rematch anytime!$"

SE_ZQ_Text_KukuiDoubleReward::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Kukui:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} That's a little thank-you from the\n"
	.string "both of us!$"

SE_ZQ_Text_KukuiDoubleLost::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Kukui:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Good battle, cousin!\n"
	.string "We're here whenever you want\l"
	.string "another shot!$"

SE_ZQ_Text_KukuiNeedTwo::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Kukui:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} You'll need at least two Pokémon\n"
	.string "that can battle!$"

@ ---------------------------------------------------------------------------------------------
@ House2: Burnet, the wall map and the notes

SE_ZQ_EventScript_Burnet::
	lock
	faceplayer
	textcolor NPC_TEXT_COLOR_FEMALE
	goto_if_ge VAR_SE_ZQ_STATE, 3, SE_ZQ_EventScript_BurnetReported
	special SE_ZQ_CountTrials
	goto_if_eq VAR_RESULT, 4, SE_ZQ_EventScript_BurnetReport
	msgbox SE_ZQ_Text_BurnetTrialsLeft
	call SE_ZQ_EventScript_ListTrials
	release
	end

SE_ZQ_EventScript_BurnetReport::
	msgbox SE_ZQ_Text_BurnetReport
	setflag FLAG_SE_ZQ_REPORTED
	setvar VAR_SE_ZQ_STATE, 3
	msgbox SE_ZQ_Text_BurnetKukuiWantsBattle
	release
	end

SE_ZQ_EventScript_BurnetReported::
	msgbox SE_ZQ_Text_BurnetHints
	release
	end

SE_ZQ_EventScript_ListTrials::
	call_if_unset FLAG_SE_ZQ_TRIAL_MALLOW, SE_ZQ_EventScript_ListMallow
	call_if_unset FLAG_SE_ZQ_TRIAL_LANA, SE_ZQ_EventScript_ListLana
	call_if_unset FLAG_SE_ZQ_TRIAL_OLIVIA, SE_ZQ_EventScript_ListOlivia
	call_if_unset FLAG_SE_ZQ_TRIAL_MINA, SE_ZQ_EventScript_ListMina
	return

SE_ZQ_EventScript_ListMallow::
	msgbox SE_ZQ_Text_ListMallow
	return
SE_ZQ_EventScript_ListLana::
	msgbox SE_ZQ_Text_ListLana
	return
SE_ZQ_EventScript_ListOlivia::
	msgbox SE_ZQ_Text_ListOlivia
	return
SE_ZQ_EventScript_ListMina::
	msgbox SE_ZQ_Text_ListMina
	return

SE_ZQ_EventScript_WallMap::
	lockall
	goto_if_ge VAR_SE_ZQ_STATE, 3, SE_ZQ_EventScript_WallMapReported
	goto_if_lt VAR_SE_ZQ_STATE, 2, SE_ZQ_EventScript_WallMapEmpty
	msgbox SE_ZQ_Text_WallMapTrials
	special SE_ZQ_CountTrials
	goto_if_eq VAR_RESULT, 4, SE_ZQ_EventScript_WallMapAllDone
	call SE_ZQ_EventScript_ListTrials
	releaseall
	end

SE_ZQ_EventScript_WallMapAllDone::
	msgbox SE_ZQ_Text_WallMapAllDone
	releaseall
	end

SE_ZQ_EventScript_WallMapEmpty::
	msgbox SE_ZQ_Text_WallMapEmpty
	releaseall
	end

SE_ZQ_EventScript_WallMapReported::
	msgbox SE_ZQ_Text_WallMapGuardians
	releaseall
	end

SE_ZQ_EventScript_Notes::
	lockall
	goto_if_ge VAR_SE_ZQ_STATE, 3, SE_ZQ_EventScript_NotesReported
	msgbox SE_ZQ_Text_NotesForms
	releaseall
	end

SE_ZQ_EventScript_NotesReported::
	msgbox SE_ZQ_Text_NotesAnomalies
	releaseall
	end

SE_ZQ_Text_BurnetTrialsLeft::
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Burnet:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} How are the trials going?\n"
	.string "These are the ones left:$"

SE_ZQ_Text_ListMallow::
	.string "Mallow, Berry Forest,\n"
	.string "Three Island.$"
SE_ZQ_Text_ListLana::
	.string "Lana, by Icefall Cave,\n"
	.string "Four Island.$"
SE_ZQ_Text_ListOlivia::
	.string "Olivia, Mt. Ember,\n"
	.string "One Island.$"
SE_ZQ_Text_ListMina::
	.string "Mina, Seven Island.$"

SE_ZQ_Text_BurnetReport::
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Burnet:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} You cleared all four trials?\n"
	.string "That's amazing!\p"
	.string "And just in time. Our sensors have\n"
	.string "picked up two things.\p"
	.string "First, the island guardians, the\n"
	.string "Tapus, have been seen around Sevii,\l"
	.string "each one in a different place.\p"
	.string "Second, strange anomalies, like the\n"
	.string "ones where Ultra Beasts show up in\l"
	.string "Alola, on several islands.\p"
	.string "Lusamine went to Cape Brink, on Two\n"
	.string "Island, to look into one of them.\p"
	.string "I've marked everything we know on\n"
	.string "the map and in my notes!$"

SE_ZQ_Text_BurnetKukuiWantsBattle::
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Burnet:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Oh, and Kukui's been itching to\n"
	.string "battle you. Go say hi!$"

SE_ZQ_Text_BurnetHints::
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Burnet:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} The guardians like places\n"
	.string "that feel like home to them.\p"
	.string "A long road of hot springs, a forest\n"
	.string "full of Berries, a beach where things\l"
	.string "wash up, a memorial by the sea…\p"
	.string "As for the anomalies, my notes have\n"
	.string "every reading we've had so far!$"

SE_ZQ_Text_WallMapEmpty::
	.string "It's a map of the Sevii Islands,\n"
	.string "covered in notes about Alolan forms.$"

SE_ZQ_Text_WallMapTrials::
	.string "A map of the Sevii Islands.\n"
	.string "Four pins mark the trials left:$"

SE_ZQ_Text_WallMapAllDone::
	.string "All four pins have a check mark.\n"
	.string "Better tell Burnet!$"

SE_ZQ_Text_WallMapGuardians::
	.string "New pins on the map…\p"
	.string "Guardians: Kindle Road, Berry Forest,\n"
	.string "Treasure Beach, Memorial Pillar.\p"
	.string "Anomalies: Cape Brink, Mt. Ember,\n"
	.string "Treasure Beach, Berry Forest, Pattern\l"
	.string "Bush, Water Path, Sevault Canyon.$"

SE_ZQ_Text_NotesForms::
	.string "Burnet's notes: “Alolan Raichu,\n"
	.string "Exeggutor and Marowak appear when\l"
	.string "their kind evolves on these islands.\p"
	.string "Sevii's wild Pokémon carry a bit of\n"
	.string "Alola, just like the old sailors\l"
	.string "say at the harbor.”$"

SE_ZQ_Text_NotesAnomalies::
	.string "Burnet's notes: “Readings are\n"
	.string "strongest at Cape Brink.\p"
	.string "Lusamine says anomalies come and go\n"
	.string "where the land feels out of place:\l"
	.string "A volcano summit, a canyon, a bush\l"
	.string "in strange patterns, open water…”$"

@ ---------------------------------------------------------------------------------------------
@ One Island: Hau's Z-Move practice outside House2

SE_ZQ_EventScript_HauOutside::
	lock
	faceplayer
	textcolor NPC_TEXT_COLOR_MALE
	goto_if_set FLAG_SE_ZQ_PRACTICE_WON, SE_ZQ_EventScript_HauRematch
	special SE_ZQ_CheckPractice
	goto_if_eq VAR_RESULT, 0, SE_ZQ_EventScript_HauGiveCrystalFirst
	goto_if_eq VAR_RESULT, 2, SE_ZQ_EventScript_HauWrongMove
	goto_if_eq VAR_RESULT, 3, SE_ZQ_EventScript_HauMissingRing
	goto_if_eq VAR_RESULT, 4, SE_ZQ_EventScript_HauNeedsRecovery
	msgbox SE_ZQ_Text_HauReady, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SE_ZQ_EventScript_HauLater
	goto SE_ZQ_EventScript_HauBattle

SE_ZQ_EventScript_HauRematch::
	msgbox SE_ZQ_Text_HauRematch, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SE_ZQ_EventScript_HauLater
SE_ZQ_EventScript_HauBattle::
	msgbox SE_ZQ_Text_HauGo
	closemessage
	cleartrainerflag TRAINER_HAU_PRACTICE
	setflag FLAG_SE_NO_WHITEOUT
	trainerbattle_no_intro TRAINER_HAU_PRACTICE, SE_ZQ_Text_HauDefeat
	clearflag FLAG_SE_NO_WHITEOUT
	specialvar VAR_RESULT, GetBattleOutcome
	special HealPlayerParty
	goto_if_ne VAR_RESULT, B_OUTCOME_WON, SE_ZQ_EventScript_HauLost
	setflag FLAG_SE_ZQ_PRACTICE_WON
	msgbox SE_ZQ_Text_HauWon
	release
	end

SE_ZQ_EventScript_HauLost::
	msgbox SE_ZQ_Text_HauLost
	release
	end

SE_ZQ_EventScript_HauLater::
	msgbox SE_ZQ_Text_HauLater
	release
	end

SE_ZQ_EventScript_HauGiveCrystalFirst::
	msgbox SE_ZQ_Text_HauGiveCrystalFirst
	release
	end

SE_ZQ_EventScript_HauWrongMove::
	msgbox SE_ZQ_Text_HauWrongMove
	release
	end

SE_ZQ_EventScript_HauMissingRing::
	msgbox SE_ZQ_Text_HauMissingRing
	release
	end

SE_ZQ_EventScript_HauNeedsRecovery::
	msgbox SE_ZQ_Text_HauNeedsRecovery
	release
	end

SE_ZQ_Text_HauMissingRing::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Hau:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} You'll need a Z-Power Ring first!\p"
	.string "Go see Professor Kukui inside.\n"
	.string "I'll be here when you're ready!$"

SE_ZQ_Text_HauNeedsRecovery::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Hau:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} You've got the right move!\p"
	.string "Make sure the Pokémon holding the\n"
	.string "crystal can battle and has PP left\l"
	.string "for that move. Then let's practice!$"

SE_ZQ_Text_HauReady::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Hau:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Ready for some Z-Move practice?\p"
	.string "Pick a move of your crystal's type\n"
	.string "and press START before choosing it.\l"
	.string "I'll show you mine too!$"

SE_ZQ_Text_HauRematch::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Hau:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Want to go again? I've been\n"
	.string "practicing my Z-Move!$"

SE_ZQ_Text_HauGo::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Hau:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Alola! Here I come!$"

SE_ZQ_Text_HauDefeat::
	.string "Whoa! What a Z-Move!$"

SE_ZQ_Text_HauWon::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Hau:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} You've totally got it!\p"
	.string "Remember, only one per battle.\n"
	.string "Good luck with the trials!$"

SE_ZQ_Text_HauLost::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Hau:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} That was fun! Rest up and try\n"
	.string "again whenever you want!$"

SE_ZQ_Text_HauLater::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Hau:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} No problem! I'll be right here.$"

SE_ZQ_Text_HauGiveCrystalFirst::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Hau:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Hold on! None of your Pokémon\n"
	.string "is holding a Z-Crystal.\p"
	.string "Open your Bag, choose the crystal\n"
	.string "and GIVE it to a Pokémon.\p"
	.string "Then come back and we'll practice!$"

SE_ZQ_Text_HauWrongMove::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Hau:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Your crystal needs a\n"
	.string "{STR_VAR_1}-type move to work!\p"
	.string "Give it to a Pokémon that knows one,\n"
	.string "or teach it a move of that type.$"

@ ---------------------------------------------------------------------------------------------
@ Before Kukui's introduction, the captains send the player to One Island

SE_ZQ_EventScript_MallowNotYet::
	msgbox SE_ZQ_Text_MallowNotYet
	release
	end

SE_ZQ_Text_MallowNotYet::
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Mallow:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Alola! I'm Mallow, a Trial\n"
	.string "Captain from Alola.\p"
	.string "Professor Kukui is holding a Sevii\n"
	.string "Islands challenge: Four trials with\l"
	.string "Z-Crystals as prizes!\p"
	.string "If you want to take part, talk to\n"
	.string "him first. He's on One Island, in\l"
	.string "the house west of the Pokémon Center.$"

SE_ZQ_EventScript_LanaNotYet::
	msgbox SE_ZQ_Text_LanaNotYet
	release
	end

SE_ZQ_Text_LanaNotYet::
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Lana:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} …Alola. I'm Lana, a Trial\n"
	.string "Captain from Alola.\p"
	.string "Professor Kukui is holding a Sevii\n"
	.string "Islands challenge: Four trials with\l"
	.string "Z-Crystals as prizes!\p"
	.string "If you want to take part, talk to\n"
	.string "him first. He's on One Island, in\l"
	.string "the house west of the Pokémon Center.$"

SE_ZQ_EventScript_OliviaNotYet::
	msgbox SE_ZQ_Text_OliviaNotYet
	release
	end

SE_ZQ_Text_OliviaNotYet::
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Olivia:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Well, hello! I'm Olivia,\n"
	.string "a Kahuna from Alola.\p"
	.string "Professor Kukui is holding a Sevii\n"
	.string "Islands challenge: Four trials with\l"
	.string "Z-Crystals as prizes!\p"
	.string "If you want to take part, talk to\n"
	.string "him first. He's on One Island, in\l"
	.string "the house west of the Pokémon Center.$"

SE_ZQ_EventScript_MinaNotYet::
	msgbox SE_ZQ_Text_MinaNotYet
	release
	end

SE_ZQ_Text_MinaNotYet::
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Mina:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Oh, hey. I'm Mina. I paint,\n"
	.string "and sometimes I give trials.\p"
	.string "Professor Kukui is holding a Sevii\n"
	.string "Islands challenge: Four trials with\l"
	.string "Z-Crystals as prizes!\p"
	.string "If you want to take part, talk to\n"
	.string "him first. He's on One Island, in\l"
	.string "the house west of the Pokémon Center.$"

@ ---------------------------------------------------------------------------------------------
@ The four trials. Each one: a question about the place, then a battle. The crystal is the reward.

SE_ZQ_EventScript_Mallow::
	lock
	faceplayer
	textcolor NPC_TEXT_COLOR_FEMALE
	goto_if_lt VAR_SE_ZQ_STATE, 2, SE_ZQ_EventScript_MallowNotYet
	goto_if_set FLAG_SE_ZQ_TRIAL_MALLOW, SE_ZQ_EventScript_MallowDone
	msgbox SE_ZQ_Text_MallowIntro, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SE_ZQ_EventScript_TrialLater
	msgbox SE_ZQ_Text_MallowQuestion
	dynmultichoice 0, 0, TRUE, 4, 0, DYN_MULTICHOICE_CB_NONE, SE_ZQ_Text_BerryCheri, SE_ZQ_Text_BerryChesto, SE_ZQ_Text_BerryPecha
	goto_if_ne VAR_RESULT, 1, SE_ZQ_EventScript_TrialWrong
	msgbox SE_ZQ_Text_MallowRight
	closemessage
	cleartrainerflag TRAINER_CAPTAIN_MALLOW
	trainerbattle_no_intro TRAINER_CAPTAIN_MALLOW, SE_ZQ_Text_MallowDefeat
	setflag FLAG_SE_ZQ_TRIAL_MALLOW
	msgbox SE_ZQ_Text_MallowCleared
SE_ZQ_EventScript_MallowReward::
	giveitem ITEM_GRASSIUM_Z
	goto_if_eq VAR_RESULT, FALSE, SE_ZQ_EventScript_TrialNoRoom
	setflag FLAG_SE_ZC_GOT_GRASSIUM
	msgbox SE_ZQ_Text_TrialReturnToBurnet
	release
	end

SE_ZQ_EventScript_MallowDone::
	goto_if_unset FLAG_SE_ZC_GOT_GRASSIUM, SE_ZQ_EventScript_MallowReward
	msgbox SE_ZQ_Text_MallowDone
	release
	end

SE_ZQ_Text_MallowIntro::
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Mallow:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Alola! I'm Mallow, a Trial\n"
	.string "Captain. Grass types are my thing!\p"
	.string "This forest is a chef's dream,\n"
	.string "Berries everywhere!\p"
	.string "Ready to take my trial?$"

SE_ZQ_Text_MallowQuestion::
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Mallow:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} First, a cooking question!\n"
	.string "Which Berry wakes up a sleepy\l"
	.string "Pokémon?$"

SE_ZQ_Text_BerryCheri::
	.string "Cheri Berry$"
SE_ZQ_Text_BerryChesto::
	.string "Chesto Berry$"
SE_ZQ_Text_BerryPecha::
	.string "Pecha Berry$"

SE_ZQ_Text_MallowRight::
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Mallow:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Right! Chesto Berries are hard,\n"
	.string "but they work every time.\p"
	.string "Now for the main course!$"

SE_ZQ_Text_MallowDefeat::
	.string "Well done! A perfect dish!$"

SE_ZQ_Text_MallowCleared::
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Mallow:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} You cleared my trial!\n"
	.string "Here's the Grassium Z!$"

SE_ZQ_Text_MallowDone::
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Mallow:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Try the Berries around here.\n"
	.string "Some only grow in this forest!$"

SE_ZQ_EventScript_Lana::
	lock
	faceplayer
	textcolor NPC_TEXT_COLOR_FEMALE
	goto_if_lt VAR_SE_ZQ_STATE, 2, SE_ZQ_EventScript_LanaNotYet
	goto_if_set FLAG_SE_ZQ_TRIAL_LANA, SE_ZQ_EventScript_LanaDone
	msgbox SE_ZQ_Text_LanaIntro, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SE_ZQ_EventScript_TrialLater
	msgbox SE_ZQ_Text_LanaQuestion
	dynmultichoice 0, 0, TRUE, 4, 0, DYN_MULTICHOICE_CB_NONE, SE_ZQ_Text_MonLapras, SE_ZQ_Text_MonSeel, SE_ZQ_Text_MonDelibird
	goto_if_ne VAR_RESULT, 2, SE_ZQ_EventScript_TrialWrong
	msgbox SE_ZQ_Text_LanaRight
	closemessage
	cleartrainerflag TRAINER_CAPTAIN_LANA
	trainerbattle_no_intro TRAINER_CAPTAIN_LANA, SE_ZQ_Text_LanaDefeat
	setflag FLAG_SE_ZQ_TRIAL_LANA
	msgbox SE_ZQ_Text_LanaCleared
SE_ZQ_EventScript_LanaReward::
	giveitem ITEM_WATERIUM_Z
	goto_if_eq VAR_RESULT, FALSE, SE_ZQ_EventScript_TrialNoRoom
	setflag FLAG_SE_ZC_GOT_WATERIUM
	msgbox SE_ZQ_Text_TrialReturnToBurnet
	release
	end

SE_ZQ_EventScript_LanaDone::
	goto_if_unset FLAG_SE_ZC_GOT_WATERIUM, SE_ZQ_EventScript_LanaReward
	msgbox SE_ZQ_Text_LanaDone
	release
	end

SE_ZQ_Text_LanaIntro::
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Lana:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} …Alola. I'm Lana, the Water\n"
	.string "Trial Captain.\p"
	.string "The cave behind me is full of\n"
	.string "Pokémon that love the cold sea.\p"
	.string "Will you take my trial?$"

SE_ZQ_Text_LanaQuestion::
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Lana:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Three Pokémon live around Icefall\n"
	.string "Cave. Which one is not a Water type?$"

SE_ZQ_Text_MonLapras::
	.string "Lapras$"
SE_ZQ_Text_MonSeel::
	.string "Seel$"
SE_ZQ_Text_MonDelibird::
	.string "Delibird$"

SE_ZQ_Text_LanaRight::
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Lana:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} That's right. Delibird is Ice and\n"
	.string "Flying. It just likes the cold.\p"
	.string "Now, let's battle. I won't go easy.$"

SE_ZQ_Text_LanaDefeat::
	.string "…You reeled me in.$"

SE_ZQ_Text_LanaCleared::
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Lana:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} You passed. This Waterium Z\n"
	.string "is yours.$"

SE_ZQ_Text_LanaDone::
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Lana:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Some say there's a crystal\n"
	.string "that shines like ice in the cave.$"

SE_ZQ_EventScript_Olivia::
	lock
	faceplayer
	textcolor NPC_TEXT_COLOR_FEMALE
	goto_if_lt VAR_SE_ZQ_STATE, 2, SE_ZQ_EventScript_OliviaNotYet
	goto_if_set FLAG_SE_ZQ_TRIAL_OLIVIA, SE_ZQ_EventScript_OliviaDone
	msgbox SE_ZQ_Text_OliviaIntro, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SE_ZQ_EventScript_TrialLater
	msgbox SE_ZQ_Text_OliviaQuestion
	dynmultichoice 0, 0, TRUE, 4, 0, DYN_MULTICHOICE_CB_NONE, SE_ZQ_Text_MoveEarthquake, SE_ZQ_Text_MoveStoneEdge, SE_ZQ_Text_MoveIronHead
	goto_if_ne VAR_RESULT, 1, SE_ZQ_EventScript_TrialWrong
	msgbox SE_ZQ_Text_OliviaRight
	closemessage
	cleartrainerflag TRAINER_KAHUNA_OLIVIA
	trainerbattle_no_intro TRAINER_KAHUNA_OLIVIA, SE_ZQ_Text_OliviaDefeat
	setflag FLAG_SE_ZQ_TRIAL_OLIVIA
	msgbox SE_ZQ_Text_OliviaCleared
SE_ZQ_EventScript_OliviaReward::
	setvar VAR_0x8004, ITEM_ROCKIUM_Z
	special SE_ZQ_PickPrimaCrystal
	copyvar VAR_0x8004, VAR_RESULT
	giveitem VAR_0x8004
	goto_if_eq VAR_RESULT, FALSE, SE_ZQ_EventScript_TrialNoRoom
	special SE_ZQ_MarkPrimaCrystal
	setflag FLAG_SE_ZC_OLIVIA_REWARD
	msgbox SE_ZQ_Text_TrialReturnToBurnet
	release
	end

SE_ZQ_EventScript_OliviaDone::
	goto_if_unset FLAG_SE_ZC_OLIVIA_REWARD, SE_ZQ_EventScript_OliviaReward
	msgbox SE_ZQ_Text_OliviaDone
	release
	end

SE_ZQ_Text_OliviaIntro::
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Olivia:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Well, hello! I'm Olivia,\n"
	.string "a Kahuna from Alola.\p"
	.string "Rocks this fine are hard to find,\n"
	.string "even back home.\p"
	.string "Shall we see if you're as solid\n"
	.string "as this mountain?$"

SE_ZQ_Text_OliviaQuestion::
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Olivia:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Let's start with an easy one.\n"
	.string "Which of these is a Rock-type move?$"

SE_ZQ_Text_MoveEarthquake::
	.string "Earthquake$"
SE_ZQ_Text_MoveStoneEdge::
	.string "Stone Edge$"
SE_ZQ_Text_MoveIronHead::
	.string "Iron Head$"

SE_ZQ_Text_OliviaRight::
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Olivia:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Sharp as a gem! Now show me what\n"
	.string "your team is made of!$"

SE_ZQ_Text_OliviaDefeat::
	.string "Rock solid. I'm impressed!$"

SE_ZQ_Text_OliviaCleared::
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Olivia:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Take this crystal.\n"
	.string "Make it shine!$"

SE_ZQ_Text_OliviaDone::
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Olivia:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Up this mountain, things get\n"
	.string "hot. Something fiery glitters there.$"

SE_ZQ_EventScript_Mina::
	lock
	faceplayer
	textcolor NPC_TEXT_COLOR_FEMALE
	goto_if_lt VAR_SE_ZQ_STATE, 2, SE_ZQ_EventScript_MinaNotYet
	goto_if_set FLAG_SE_ZQ_TRIAL_MINA, SE_ZQ_EventScript_MinaDone
	msgbox SE_ZQ_Text_MinaIntro, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SE_ZQ_EventScript_TrialLater
	msgbox SE_ZQ_Text_MinaQuestion
	dynmultichoice 0, 0, TRUE, 4, 0, DYN_MULTICHOICE_CB_NONE, SE_ZQ_Text_MonJigglypuff, SE_ZQ_Text_MonClefairy, SE_ZQ_Text_MonSnubbull
	goto_if_ne VAR_RESULT, 0, SE_ZQ_EventScript_TrialWrong
	msgbox SE_ZQ_Text_MinaRight
	closemessage
	cleartrainerflag TRAINER_CAPTAIN_MINA
	trainerbattle_no_intro TRAINER_CAPTAIN_MINA, SE_ZQ_Text_MinaDefeat
	setflag FLAG_SE_ZQ_TRIAL_MINA
	msgbox SE_ZQ_Text_MinaCleared
SE_ZQ_EventScript_MinaReward::
	giveitem ITEM_FAIRIUM_Z
	goto_if_eq VAR_RESULT, FALSE, SE_ZQ_EventScript_TrialNoRoom
	setflag FLAG_SE_ZC_GOT_FAIRIUM
	msgbox SE_ZQ_Text_TrialReturnToBurnet
	release
	end

SE_ZQ_EventScript_MinaDone::
	goto_if_unset FLAG_SE_ZC_GOT_FAIRIUM, SE_ZQ_EventScript_MinaReward
	msgbox SE_ZQ_Text_MinaDone
	release
	end

SE_ZQ_Text_MinaIntro::
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Mina:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Oh, hey. I'm Mina. I paint,\n"
	.string "and sometimes I give trials.\p"
	.string "I'm painting a Fairy-type Pokémon,\n"
	.string "but it's not done yet.\p"
	.string "Want to try my trial?$"

SE_ZQ_Text_MinaQuestion::
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Mina:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Look at my painting. It's round and\n"
	.string "pink, with big eyes, and it's\l"
	.string "singing everyone to sleep.\p"
	.string "Who is it?$"

SE_ZQ_Text_MonJigglypuff::
	.string "Jigglypuff$"
SE_ZQ_Text_MonClefairy::
	.string "Clefairy$"
SE_ZQ_Text_MonSnubbull::
	.string "Snubbull$"

SE_ZQ_Text_MinaRight::
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Mina:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Yup. You've got a good eye.\n"
	.string "Now let's see your battling.$"

SE_ZQ_Text_MinaDefeat::
	.string "Nice colors. I like your style.$"

SE_ZQ_Text_MinaCleared::
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Mina:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Trial cleared.\n"
	.string "Here, the Fairium Z.$"

SE_ZQ_Text_MinaDone::
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Mina:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} I'll paint your team next.\n"
	.string "Hold still… just kidding.$"

SE_ZQ_EventScript_TrialLater::
	msgbox SE_ZQ_Text_TrialLater
	release
	end

SE_ZQ_EventScript_TrialWrong::
	msgbox SE_ZQ_Text_TrialWrong
	release
	end

SE_ZQ_EventScript_TrialNoRoom::
	msgbox SE_ZQ_Text_TrialNoRoom
	release
	end

SE_ZQ_Text_TrialLater::
	.string "Come back whenever you're ready!$"

SE_ZQ_Text_TrialWrong::
	.string "Hmm, not quite! Think it over and\n"
	.string "talk to me again.$"

SE_ZQ_Text_TrialNoRoom::
	.string "Your Bag is full! Make some room and\n"
	.string "come back for your crystal.$"

SE_ZQ_Text_TrialReturnToBurnet::
	.string "Tell Burnet you cleared this trial!$"

@ ---------------------------------------------------------------------------------------------
@ Z-Crystals found on the isles (object flag = FLAG_SE_ZC_*)

SE_ZQ_EventScript_ItemMtEmber::
	setvar VAR_0x8004, ITEM_FIRIUM_Z
	special SE_ZQ_PickPrimaCrystal
	copyvar VAR_TEMP_2, VAR_RESULT
	finditem VAR_TEMP_2
	goto_if_ne VAR_0x8007, TRUE, SE_ZQ_EventScript_End
	copyvar VAR_0x8004, VAR_TEMP_2
	special SE_ZQ_MarkPrimaCrystal
	end

SE_ZQ_EventScript_End::
	end

SE_ZQ_EventScript_ItemElectrium::
	finditem ITEM_ELECTRIUM_Z
	end
SE_ZQ_EventScript_ItemBuginium::
	finditem ITEM_BUGINIUM_Z
	end
SE_ZQ_EventScript_ItemPoisonium::
	finditem ITEM_POISONIUM_Z
	end
SE_ZQ_EventScript_ItemIcium::
	finditem ITEM_ICIUM_Z
	end
SE_ZQ_EventScript_ItemDragonium::
	finditem ITEM_DRAGONIUM_Z
	end
SE_ZQ_EventScript_ItemGhostium::
	finditem ITEM_GHOSTIUM_Z
	end
SE_ZQ_EventScript_ItemGroundium::
	finditem ITEM_GROUNDIUM_Z
	end
SE_ZQ_EventScript_ItemSteelium::
	finditem ITEM_STEELIUM_Z
	end
SE_ZQ_EventScript_ItemFlyinium::
	finditem ITEM_FLYINIUM_Z
	end

@ Seven Island: the karate fan's errand (Fightinium Z)
SE_ZQ_EventScript_KarateFan::
	lock
	faceplayer
	goto_if_set FLAG_SE_ZC_FIGHTINIUM, SE_ZQ_EventScript_KarateFanDone
	msgbox SE_ZQ_Text_KarateFanAsk
	setvar VAR_0x8004, TYPE_FIGHTING
	special SE_ZQ_PartyKnowsMoveType
	goto_if_eq VAR_RESULT, FALSE, SE_ZQ_EventScript_KarateFanNotYet
	msgbox SE_ZQ_Text_KarateFanThanks
	giveitem ITEM_FIGHTINIUM_Z
	goto_if_eq VAR_RESULT, FALSE, SE_ZQ_EventScript_TrialNoRoom
	setflag FLAG_SE_ZC_FIGHTINIUM
	release
	end

SE_ZQ_EventScript_KarateFanNotYet::
	msgbox SE_ZQ_Text_KarateFanNotYet
	release
	end

SE_ZQ_EventScript_KarateFanDone::
	msgbox SE_ZQ_Text_KarateFanDone
	release
	end

SE_ZQ_Text_KarateFanAsk::
	.string "I came to Sevii to train like the\n"
	.string "Black Belts of the canyon!\p"
	.string "Show me a Pokémon that knows a\n"
	.string "Fighting-type move!$"

SE_ZQ_Text_KarateFanNotYet::
	.string "None of your Pokémon knows one?\n"
	.string "Come back when one does!$"

SE_ZQ_Text_KarateFanThanks::
	.string "Hiyah! What form! Take this crystal,\n"
	.string "it's wasted on me!$"

SE_ZQ_Text_KarateFanDone::
	.string "One day, I'll unleash my own\n"
	.string "Z-Move! Hiyah!$"

@ ---------------------------------------------------------------------------------------------
@ Lusamine: Two Island's market, then Cape Brink after the report

SE_ZQ_EventScript_LusamineTown::
	lock
	faceplayer
	textcolor NPC_TEXT_COLOR_FEMALE
	msgbox SE_ZQ_Text_LusamineTown
	release
	end

SE_ZQ_EventScript_LusamineCape::
	lock
	faceplayer
	textcolor NPC_TEXT_COLOR_FEMALE
	call_if_set FLAG_SE_ZQ_LUSAMINE_WON, SE_ZQ_EventScript_LusamineCheckReward
	call_if_unset FLAG_SE_LEG_NIHILEGO, SE_ZQ_EventScript_LusamineNihilegoPresent
	call_if_set FLAG_SE_LEG_NIHILEGO, SE_ZQ_EventScript_LusamineNihilegoCaught
	msgbox SE_ZQ_Text_LusamineAnomalyHints
	msgbox SE_ZQ_Text_LusamineOffer, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SE_ZQ_EventScript_LusamineLater
	msgbox SE_ZQ_Text_LusamineGo
	closemessage
	cleartrainerflag TRAINER_LUSAMINE_CAPE
	trainerbattle_no_intro TRAINER_LUSAMINE_CAPE, SE_ZQ_Text_LusamineDefeat
	setflag FLAG_SE_ZQ_LUSAMINE_WON
	goto_if_set FLAG_SE_ZC_GOT_PSYCHIUM, SE_ZQ_EventScript_LusamineAfter
SE_ZQ_EventScript_LusamineReward::
	msgbox SE_ZQ_Text_LusamineReward
	giveitem ITEM_PSYCHIUM_Z
	goto_if_eq VAR_RESULT, FALSE, SE_ZQ_EventScript_TrialNoRoom
	setflag FLAG_SE_ZC_GOT_PSYCHIUM
SE_ZQ_EventScript_LusamineAfter::
	msgbox SE_ZQ_Text_LusamineAfter
	release
	end

SE_ZQ_EventScript_LusamineCheckReward::
	goto_if_unset FLAG_SE_ZC_GOT_PSYCHIUM, SE_ZQ_EventScript_LusamineReward
	return

SE_ZQ_EventScript_LusamineNihilegoPresent::
	msgbox SE_ZQ_Text_LusamineCape
	return

SE_ZQ_EventScript_LusamineNihilegoCaught::
	msgbox SE_ZQ_Text_LusamineNihilegoCaught
	return

SE_ZQ_EventScript_LusamineLater::
	msgbox SE_ZQ_Text_LusamineLater
	release
	end

SE_ZQ_Text_LusamineTown::
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Lusamine:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} I am Lusamine, of the\n"
	.string "Aether Foundation.\p"
	.string "I came with Kukui's expedition to\n"
	.string "watch over the Pokémon of Sevii.\p"
	.string "This market sells such charming\n"
	.string "things… Isn't that lovely?$"

SE_ZQ_Text_LusamineCape::
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Lusamine:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Ah, it's you.\p"
	.string "The readings here are unlike\n"
	.string "anything else in Sevii.\p"
	.string "In Alola, such anomalies open the\n"
	.string "way for Ultra Beasts, creatures from\l"
	.string "another world.\p"
	.string "One seems to have settled right\n"
	.string "here, on this cape.$"

SE_ZQ_Text_LusamineNihilegoCaught::
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Lusamine:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Ah, you caught the Nihilego here.\p"
	.string "There's still more to learn about\n"
	.string "the other anomalies.$"

SE_ZQ_Text_LusamineAnomalyHints::
	.string "Other Ultra Beasts may be resting\n"
	.string "where the land feels strange:\l"
	.string "A summit, a canyon, the open water…$"

SE_ZQ_Text_LusamineOffer::
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Lusamine:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Before you go looking, show me how\n"
	.string "you treat your Pokémon.\l"
	.string "Will you battle me?$"

SE_ZQ_Text_LusamineGo::
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Lusamine:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} How delightful. Let us begin.$"

SE_ZQ_Text_LusamineDefeat::
	.string "Such beautiful bonds…$"

SE_ZQ_Text_LusamineReward::
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Lusamine:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} You've earned this.$"

SE_ZQ_Text_LusamineAfter::
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Lusamine:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Be careful with the\n"
	.string "Ultra Beasts. They are not\l"
	.string "from our world.$"

SE_ZQ_Text_LusamineLater::
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Lusamine:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} As you wish.$"

@ ---------------------------------------------------------------------------------------------
@ Gladion: Five Island, once Team Rocket's case is closed

SE_ZQ_EventScript_Gladion::
	lock
	faceplayer
	textcolor NPC_TEXT_COLOR_MALE
	call_if_set FLAG_SE_ZQ_GLADION_WON, SE_ZQ_EventScript_GladionCheckReward
	msgbox SE_ZQ_Text_GladionIntro
	msgbox SE_ZQ_Text_GladionOffer, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SE_ZQ_EventScript_GladionLater
	msgbox SE_ZQ_Text_GladionGo
	closemessage
	cleartrainerflag TRAINER_GLADION_FIVE_ISLAND
	trainerbattle_no_intro TRAINER_GLADION_FIVE_ISLAND, SE_ZQ_Text_GladionDefeat
	setflag FLAG_SE_ZQ_GLADION_WON
	goto_if_set FLAG_SE_ZC_GOT_DARKINIUM, SE_ZQ_EventScript_GladionAfter
SE_ZQ_EventScript_GladionReward::
	msgbox SE_ZQ_Text_GladionReward
	giveitem ITEM_DARKINIUM_Z
	goto_if_eq VAR_RESULT, FALSE, SE_ZQ_EventScript_TrialNoRoom
	setflag FLAG_SE_ZC_GOT_DARKINIUM
SE_ZQ_EventScript_GladionAfter::
	msgbox SE_ZQ_Text_GladionAfter
	release
	end

SE_ZQ_EventScript_GladionCheckReward::
	goto_if_unset FLAG_SE_ZC_GOT_DARKINIUM, SE_ZQ_EventScript_GladionReward
	return

SE_ZQ_EventScript_GladionLater::
	msgbox SE_ZQ_Text_GladionLater
	release
	end

SE_ZQ_Text_GladionIntro::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Gladion:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} …So you're the one who\n"
	.string "ran Team Rocket off these islands.\p"
	.string "I'm Gladion. I came with Kukui's\n"
	.string "expedition, though not for the\l"
	.string "research.\p"
	.string "My mother runs the Aether\n"
	.string "Foundation. Lusamine.\p"
	.string "When she gets interested in\n"
	.string "something, I like to keep an eye\l"
	.string "on it myself.$"

SE_ZQ_Text_GladionOffer::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Gladion:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Enough talk. Battle me.$"

SE_ZQ_Text_GladionGo::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Gladion:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Don't hold back.$"

SE_ZQ_Text_GladionDefeat::
	.string "…Not bad. Not bad at all.$"

SE_ZQ_Text_GladionReward::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Gladion:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Take it. I don't need two.$"

SE_ZQ_Text_GladionAfter::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Gladion:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} If you see my mother at the\n"
	.string "cape, tell her… never mind.$"

SE_ZQ_Text_GladionLater::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Gladion:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Tch. Suit yourself.$"
