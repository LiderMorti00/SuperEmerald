VioletCity_hns_MapScripts::
	.byte 0


VioletCity_EventScript_Lass::
	lock
	faceplayer
	msgbox VioletCity_Text_Lass, MSGBOX_DEFAULT
	closemessage
	release
	end

VioletCity_Text_Lass::
	.string "Ghosts are rumored to appear\n"
	.string "in Sprout Tower.\p"
	.string "They say that GHOST-type\n"
	.string "moves can bypass the defenses\p"
	.string "of tough Pokémon like Onix\n"
	.string "and Geodude.$"

VioletCity_EventScript_Boy::
	lock
	faceplayer
	msgbox VioletCity_Text_Boy, MSGBOX_DEFAULT
	closemessage
	release
	end

VioletCity_Text_Boy::
	.string "Hey, you're a Pokémon trainer?\p"
	.string "If you head to the ACADEMY,\n"
	.string "you might learn something new!$"

VioletCity_EventScript_Gramps::
	lock
	faceplayer
	msgbox VioletCity_Text_Gramps, MSGBOX_DEFAULT
	closemessage
	release
	end

VioletCity_Text_Gramps::
	.string "Falkner, from the Violet\n"
	.string "Pokémon gym, is a fine trainer!\p"
	.string "He inherited his father's gym\n"
	.string "and has done a great job with\l"
	.string "it.$"

VioletCity_Text_EarlAsksIfYouBeatFalkner::
	.string "Hello!\n"
	.string "You are trainer?\p"
	.string "Battle gym leader,\n"
	.string "win you did?$"

SE_J_VioletCity_hns_VioletCity_EventScript_Earl::
	msgbox VioletCity_Text_EarlAsksIfYouBeatFalkner, MSGBOX_NPC
	end

VioletCity_EventScript_Youngster::
	lock
	faceplayer
	msgbox VioletCity_Text_Youngster, MSGBOX_DEFAULT
	closemessage
	release
	end

VioletCity_Text_Youngster::
	.string "There used to be a wiggly tree on\n"
	.string "Route 36.\p"
	.string "When someone watered it, it jumped\n"
	.string "up! It was a Pokémon all along!$"

VioletCity_EventScript_ItemPechaBerry::
	finditem ITEM_PECHA_BERRY
	end

VioletCity_EventScript_ItemHyperPotion::
	finditem ITEM_HYPER_POTION
	end

VioletCity_EventScript_Bellsprout::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_BELLSPROUT, CRY_MODE_NORMAL
	msgbox VioletCity_Text_Bellsprout, MSGBOX_DEFAULT
	waitmoncry
	release
	end

VioletCity_Text_Bellsprout::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Bellsprout:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Sprouuuut.$"

VioletCity_EventScript_Pichu::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_PICHU, CRY_MODE_NORMAL
	msgbox VioletCity_Text_Pichu, MSGBOX_DEFAULT
	waitmoncry
	release
	end

VioletCity_Text_Pichu::
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Pichu:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Chuuuu!$"

VioletCity_EventScript_Rattata::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_RATTATA, CRY_MODE_NORMAL
	msgbox VioletCity_Text_Rattata, MSGBOX_DEFAULT
	waitmoncry
	release
	end

VioletCity_Text_Rattata::
	.string "{TEXT_COLORS GREEN LIGHT_GREEN WHITE}Rattata:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} RATTATARATTA!$"

VioletCity_EventScript_ItemRareCandy::
	finditem ITEM_RARE_CANDY
	end

VioletCity_EventScript_GymSign::
	msgbox VioletCity_Text_GymSign, MSGBOX_SIGN
	end

VioletCity_Text_GymSign::
	.string "Violet City POKéMON GYM\p"
	.string "Leader: Falkner, The Elegant\n"
	.string "Master of Flying POKéMON$"

VioletCity_EventScript_LiquidJustice::
	msgbox VioletCity_Text_LiquidJustice, MSGBOX_NPC
	end

VioletCity_Text_LiquidJustice::
	.string "Look around!\p"
	.string "It's easy to see what Pokémon\n"
	.string "you can catch in an area without\l"
	.string "having to run around in tall\l"
	.string "grass all day!$"
