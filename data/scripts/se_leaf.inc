@ Super Emerald: Leaf, the Kanto rival.
@ She meets the player at the Vermilion dock after Prof. Oak's Kanto starter, waits at Indigo
@ Plateau with the eight Kanto badges and gives a last battle in Pallet Town after the League
@ rematch. Then she goes home to Viridian City. VAR_SE_LEAF_QUEST counts her lost battles and
@ she takes the starter that beats the player's if received before their first battle.

@ Called only after Prof. Oak successfully gives the starter.
@ If Leaf already battled, keep her existing team choice.
SE_EventScript_LeafStoreStarter::
	goto_if_ne VAR_SE_LEAF_QUEST, 0, Common_EventScript_NopReturn
	setvar VAR_SE_KANTO_STARTER, 3
	call_if_eq VAR_TEMP_TRANSFERRED_SPECIES, SPECIES_BULBASAUR, SE_EventScript_LeafStarterBulbasaur
	call_if_eq VAR_TEMP_TRANSFERRED_SPECIES, SPECIES_CHARMANDER, SE_EventScript_LeafStarterCharmander
	return

SE_EventScript_LeafStarterBulbasaur::
	setvar VAR_SE_KANTO_STARTER, 1
	return

SE_EventScript_LeafStarterCharmander::
	setvar VAR_SE_KANTO_STARTER, 2
	return

@ ---------------------------------------------------------------------------
@ Vermilion City
SE_EventScript_LeafVermilionScene::
	@ Older saves may reach Indigo or Pallet before Oak's starter scene.
	@ Match the dock's visibility rule and never send Leaf back a stage.
	goto_if_ne VAR_SE_LEAF_QUEST, 0, SE_EventScript_LeafVermilionAlreadyPassed
	addobject LOCALID_VERMILION_SE_LEAF
	playse SE_PIN
	applymovement LOCALID_VERMILION_SE_LEAF, Common_Movement_ExclamationMark
	waitmovement 0
	goto SE_EventScript_LeafVermilionStart
	end

SE_EventScript_LeafVermilionAlreadyPassed::
	releaseall
	end

SE_EventScript_LeafVermilionTalk::
	lockall
	faceplayer
SE_EventScript_LeafVermilionStart::
	msgbox SE_Text_LeafVermilionIntro, MSGBOX_DEFAULT
	switch VAR_SE_KANTO_STARTER
	case 1, SE_EventScript_Leaf1Charizard
	case 2, SE_EventScript_Leaf1Blastoise
	trainerbattle_no_intro TRAINER_SE_LEAF_1_VENUSAUR, SE_Text_LeafVermilionDefeat
	goto SE_EventScript_LeafVermilionAfter
	end

SE_EventScript_Leaf1Charizard::
	trainerbattle_no_intro TRAINER_SE_LEAF_1_CHARIZARD, SE_Text_LeafVermilionDefeat
	goto SE_EventScript_LeafVermilionAfter
	end

SE_EventScript_Leaf1Blastoise::
	trainerbattle_no_intro TRAINER_SE_LEAF_1_BLASTOISE, SE_Text_LeafVermilionDefeat
	goto SE_EventScript_LeafVermilionAfter
	end

SE_EventScript_LeafVermilionAfter::
	goto_if_set FLAG_SE_KANTO_CHAMPION, SE_EventScript_LeafVermilionChampion
	msgbox SE_Text_LeafVermilionAfter, MSGBOX_DEFAULT
	goto SE_EventScript_LeafVermilionFinish

SE_EventScript_LeafVermilionChampion::
	msgbox SE_Text_LeafVermilionChampion, MSGBOX_DEFAULT
SE_EventScript_LeafVermilionFinish::
	setvar VAR_SE_LEAF_QUEST, 1
	closemessage
	fadescreenswapbuffers FADE_TO_BLACK
	removeobject LOCALID_VERMILION_SE_LEAF
	fadescreenswapbuffers FADE_FROM_BLACK
	releaseall
	end

@ ---------------------------------------------------------------------------
@ Indigo Plateau
SE_EventScript_LeafIndigoTalk::
	lockall
	faceplayer
	goto_if_eq VAR_SE_LEAF_QUEST, 0, SE_EventScript_LeafIndigoFirst
	msgbox SE_Text_LeafIndigoIntro, MSGBOX_YESNO
	goto SE_EventScript_LeafIndigoBattle

SE_EventScript_LeafIndigoFirst::
	msgbox SE_Text_LeafIndigoFirst, MSGBOX_YESNO
SE_EventScript_LeafIndigoBattle::
	goto_if_eq VAR_RESULT, NO, SE_EventScript_LeafNotNow
	switch VAR_SE_KANTO_STARTER
	case 1, SE_EventScript_Leaf2Charizard
	case 2, SE_EventScript_Leaf2Blastoise
	trainerbattle_no_intro TRAINER_SE_LEAF_2_VENUSAUR, SE_Text_LeafIndigoDefeat
	goto SE_EventScript_LeafIndigoAfter
	end

SE_EventScript_Leaf2Charizard::
	trainerbattle_no_intro TRAINER_SE_LEAF_2_CHARIZARD, SE_Text_LeafIndigoDefeat
	goto SE_EventScript_LeafIndigoAfter
	end

SE_EventScript_Leaf2Blastoise::
	trainerbattle_no_intro TRAINER_SE_LEAF_2_BLASTOISE, SE_Text_LeafIndigoDefeat
	goto SE_EventScript_LeafIndigoAfter
	end

SE_EventScript_LeafIndigoAfter::
	msgbox SE_Text_LeafIndigoAfter, MSGBOX_DEFAULT
	setvar VAR_SE_LEAF_QUEST, 2
	closemessage
	fadescreenswapbuffers FADE_TO_BLACK
	removeobject LOCALID_INDIGO_SE_LEAF
	fadescreenswapbuffers FADE_FROM_BLACK
	releaseall
	end

SE_EventScript_LeafNotNow::
	msgbox SE_Text_LeafNotNow, MSGBOX_DEFAULT
	releaseall
	end

@ ---------------------------------------------------------------------------
@ Pallet Town
SE_EventScript_LeafPalletTalk::
	lockall
	faceplayer
	goto_if_eq VAR_SE_LEAF_QUEST, 0, SE_EventScript_LeafPalletFirst
	goto_if_eq VAR_SE_LEAF_QUEST, 1, SE_EventScript_LeafPalletAfterVermilion
	msgbox SE_Text_LeafPalletIntro, MSGBOX_YESNO
	goto SE_EventScript_LeafPalletBattle

SE_EventScript_LeafPalletFirst::
	msgbox SE_Text_LeafPalletFirst, MSGBOX_YESNO
	goto SE_EventScript_LeafPalletBattle

SE_EventScript_LeafPalletAfterVermilion::
	msgbox SE_Text_LeafPalletAfterVermilion, MSGBOX_YESNO
SE_EventScript_LeafPalletBattle::
	goto_if_eq VAR_RESULT, NO, SE_EventScript_LeafNotNow
	switch VAR_SE_KANTO_STARTER
	case 1, SE_EventScript_Leaf3Charizard
	case 2, SE_EventScript_Leaf3Blastoise
	trainerbattle_no_intro TRAINER_SE_LEAF_3_VENUSAUR, SE_Text_LeafPalletDefeat
	goto SE_EventScript_LeafPalletAfter
	end

SE_EventScript_Leaf3Charizard::
	trainerbattle_no_intro TRAINER_SE_LEAF_3_CHARIZARD, SE_Text_LeafPalletDefeat
	goto SE_EventScript_LeafPalletAfter
	end

SE_EventScript_Leaf3Blastoise::
	trainerbattle_no_intro TRAINER_SE_LEAF_3_BLASTOISE, SE_Text_LeafPalletDefeat
	goto SE_EventScript_LeafPalletAfter
	end

SE_EventScript_LeafPalletAfter::
	msgbox SE_Text_LeafPalletAfter, MSGBOX_DEFAULT
	setvar VAR_SE_LEAF_QUEST, 3
	closemessage
	fadescreenswapbuffers FADE_TO_BLACK
	removeobject LOCALID_PALLET_SE_LEAF
	fadescreenswapbuffers FADE_FROM_BLACK
	releaseall
	end

@ ---------------------------------------------------------------------------
@ Viridian City: Leaf's house
ViridianCity_EventScript_LeafHouseSign::
	msgbox ViridianCity_Text_LeafHouseSign, MSGBOX_SIGN
	end

ViridianCity_Leaf_House_EventScript_Dad::
	lock
	faceplayer
	goto_if_ge VAR_SE_LEAF_QUEST, 3, ViridianCity_Leaf_House_EventScript_DadHome
	msgbox ViridianCity_Leaf_House_Text_DadWaiting, MSGBOX_DEFAULT
	release
	end

ViridianCity_Leaf_House_EventScript_DadHome::
	msgbox ViridianCity_Leaf_House_Text_DadHome, MSGBOX_DEFAULT
	release
	end

ViridianCity_Leaf_House_EventScript_Leaf::
	msgbox ViridianCity_Leaf_House_Text_Leaf, MSGBOX_NPC
	end

@ ---------------------------------------------------------------------------
SE_Text_LeafVermilionIntro:
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Leaf:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Hi! So you're the Trainer\n"
	.string "Prof. Oak was waiting for.\p"
	.string "I'm Leaf, from Viridian City. Years\n"
	.string "ago, I set off from Pallet Town\l"
	.string "with Red and Blue.\p"
	.string "Red went off to train somewhere,\n"
	.string "and Blue runs the Viridian Gym now.\p"
	.string "But I'm still traveling all over\n"
	.string "Kanto!\p"
	.string "Prof. Oak gave you a starter?\n"
	.string "Let me show you how strong one can\l"
	.string "get!$"

SE_Text_LeafVermilionDefeat:
	.string "Wow… You're the real deal!$"

SE_Text_LeafVermilionAfter:
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Leaf:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Kanto has eight Gyms.\n"
	.string "Once you have all eight Badges,\l"
	.string "I'll be at Indigo Plateau.\p"
	.string "See you there!$"

SE_Text_LeafVermilionChampion:
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Leaf:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} You've already conquered the\n"
	.string "Kanto League? That's amazing!\p"
	.string "Come to Pallet Town sometime.\n"
	.string "I'd love to battle you there!$"

SE_Text_LeafIndigoFirst:
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Leaf:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Hi! You're {PLAYER}, right?\p"
	.string "I'm Leaf, from Viridian City.\n"
	.string "I traveled with Red and Blue.\p"
	.string "You've earned all eight Badges!\n"
	.string "How about a battle before you face\l"
	.string "the League? Ready?$"

SE_Text_LeafIndigoIntro:
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Leaf:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} There you are! Eight\n"
	.string "Kanto Badges, just like I thought.\p"
	.string "Before you take on the League, let's\n"
	.string "see how much you've grown. Ready?$"

SE_Text_LeafIndigoDefeat:
	.string "That's it… You're ready for the\n"
	.string "League!$"

SE_Text_LeafIndigoAfter:
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Leaf:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Go on, the Elite Four\n"
	.string "are waiting.\p"
	.string "When you're done, come to Pallet\n"
	.string "Town. I'll be there.$"

SE_Text_LeafNotNow:
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Leaf:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} OK! Come back when\n"
	.string "you're ready.$"

SE_Text_LeafPalletFirst:
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Leaf:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Hey, {PLAYER}!\p"
	.string "You're the Kanto champion, right?\p"
	.string "I'm Leaf, from Viridian City.\n"
	.string "I began my journey here with\l"
	.string "Red and Blue.\p"
	.string "I'd love to see how you battle!\n"
	.string "How about a battle? Ready?$"

SE_Text_LeafPalletAfterVermilion:
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Leaf:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} {PLAYER}! You made it through\n"
	.string "the League! That's great.\p"
	.string "This is where my journey started.\n"
	.string "How about a battle here? Ready?$"

SE_Text_LeafPalletIntro:
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Leaf:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Champion of Kanto…\n"
	.string "Red and Blue would be impressed.\p"
	.string "This is where my journey started.\n"
	.string "One last battle, here. Ready?$"

SE_Text_LeafPalletDefeat:
	.string "I gave it everything… Thank you!$"

SE_Text_LeafPalletAfter:
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Leaf:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} I think it's time I\n"
	.string "went home for a while. My dad must\l"
	.string "miss me.\p"
	.string "If you're ever in Viridian City,\n"
	.string "come and say hi!$"

ViridianCity_Text_LeafHouseSign:
	.string "Leaf's House$"

ViridianCity_Leaf_House_Text_DadWaiting:
	.string "Years ago, my daughter left on a\n"
	.string "journey with two boys from Pallet\l"
	.string "Town.\p"
	.string "She still hasn't come home. She's\n"
	.string "out there somewhere in Kanto,\l"
	.string "traveling and battling.\p"
	.string "If you meet her, tell her that her\n"
	.string "dad misses her. Ha ha!$"

ViridianCity_Leaf_House_Text_DadHome:
	.string "Leaf finally came home! The house\n"
	.string "feels full again.\p"
	.string "She says you beat her fair and\n"
	.string "square. Thank you for sending her\l"
	.string "back to us!$"

ViridianCity_Leaf_House_Text_Leaf:
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Leaf:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Welcome! My dad still\n"
	.string "can't believe I'm back.\p"
	.string "I bet Red is still training on\n"
	.string "Mt. Silver. Some things never\l"
	.string "change!$"
