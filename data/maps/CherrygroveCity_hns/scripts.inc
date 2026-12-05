CherrygroveCity_hns_MapScripts::
	.byte 0

CherryGroveCity_EventScript_Fisherman::
	lock
	faceplayer
	goto_if_set FLAG_GOT_MYSTICWATER, CherryGroveCity_EventScript_Fisherman2
	msgbox CherrygroveCity_Text_MysticWaterGuyBefore, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, CherryGroveCity_EventScript_Fisherman2
	giveitem ITEM_MYSTIC_WATER
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull 
	closemessage
	setflag FLAG_GOT_MYSTICWATER
	release
	end

CherryGroveCity_EventScript_Fisherman2::
	msgbox CherrygroveCity_Text_MysticWaterGuyAfter, MSGBOX_DEFAULT
	closemessage
	release
	end

CherrygroveCity_Text_MysticWaterGuyAfter::
	.string "Back to fishing for me, then.$"

CherrygroveCity_Text_MysticWaterGuyBefore::
	.string "A Pokémon I caught had an\n"
	.string "item.\p"
	.string "I think it's MYSTIC WATER.\p"
	.string "I don't need it, so do you\n"
	.string "want it?$"

CherryGroveCity_EventScript_Boy::
	lock
	faceplayer
	goto_if_set FLAG_SYS_POKEDEX_GET, CherryGroveCity_EventScript_Boy2
	msgbox CherrygroveCity_Text_YoungsterNoPokedex, MSGBOX_DEFAULT
	closemessage
	release
	end

CherrygroveCity_Text_YoungsterNoPokedex::
	.string "Mr. Pokémon's house is still\n"
	.string "farther up ahead.$"

CherryGroveCity_EventScript_Boy2::
	msgbox CherrygroveCity_Text_YoungsterHavePokedex, MSGBOX_DEFAULT
	closemessage
	release
	end

CherrygroveCity_Text_YoungsterHavePokedex::
	.string "I battled the trainers on the\n"
	.string "road.\p"
	.string "My Pokémon lost. They're a\n"
	.string "mess! I must take them to a\l"
	.string "Pokémon CENTER.$"

CherryGroveCity_EventScript_Lass::
	lock
	faceplayer
	msgbox CherrygroveCity_Text_TeacherHaveMapCard, MSGBOX_DEFAULT
	closemessage
	release
	end

CherrygroveCity_Text_TeacherHaveMapCard::
	.string "When you're with Pokémon,\n"
	.string "going anywhere is fun.$"

CherryGroveCity_EventScript_Corsola::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_CORSOLA, CRY_MODE_NORMAL
	msgbox CherryGroveCity_Text_Corsola, MSGBOX_DEFAULT
	waitmoncry
	release
	end

CherryGroveCity_Text_Corsola::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Corsola:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Corsola! La!$"

CherryGroveCity_EventScript_Staryu::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_STARYU, CRY_MODE_NORMAL
	msgbox CherryGroveCity_Text_Staryu, MSGBOX_DEFAULT
	waitmoncry
	release
	end

CherryGroveCity_Text_Staryu::
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Staryu:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Yuuuuuuuu.$"

CherryGroveCity_EventScript_Krabby::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_KRABBY, CRY_MODE_NORMAL
	msgbox CherryGroveCity_Text_Krabby, MSGBOX_DEFAULT
	waitmoncry
	release
	end

CherryGroveCity_Text_Krabby::
	.string "{TEXT_COLORS GREEN LIGHT_GREEN WHITE}Krabby:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} KOOOOKEEE!$"

CherryGroveCity_EventScript_Sign::
	lock
	msgbox CherrygroveCity_Text_CitySign, MSGBOX_SIGN
	closemessage
	release
	end	

CherrygroveCity_Text_CitySign::
	.string "Cherrygrove City\p"
	.string "The City of Cute, Fragrant\n"
	.string "Flowers$"
