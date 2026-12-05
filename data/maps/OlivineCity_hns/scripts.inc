OlivineCity_hns_MapScripts::
	.byte 0

OlivineCity_EventScript_Youngster::
	lock
	faceplayer
	msgbox OlivineCity_Text_YoungsterPokegear, MSGBOX_DEFAULT
	closemessage
	release
	end

OlivineCity_Text_YoungsterPokegear::
	.string "That thing you have--\n"
	.string "it's a PokéNav, right?\l"
	.string "Wow, that's cool.$"

OlivineCity_EventScript_Sailor2::
	lock
	faceplayer
	msgbox OlivineCity_Text_Sailor2, MSGBOX_DEFAULT
	closemessage
	release
	end

OlivineCity_Text_Sailor2::
	.string "The league has Jasmine\n"
	.string "pegged as the sixth\l"
	.string "strongest gym leader!\p"
	.string "Hah! That's a load of crud.\p"
	.string "There's no way Pryce could\n"
	.string "hurt Jasmine's STEEL-type\l"
	.string "Pokémon!\p"
	.string "Bureaucracy if you ask me.\p"
	.string "She's something to be feared,\n"
	.string "that's for sure!$"

OlivineCity_EventScript_Sailor1::
	lock
	faceplayer
	msgbox OlivineCity_Text_Sailor1, MSGBOX_DEFAULT
	closemessage
	release
	end

OlivineCity_Text_Sailor1::
	.string "Dark roads are dangerous\n"
	.string "at night.\p"
	.string "But in the pitch-black of\n"
	.string "night, the sea is even more\l"
	.string "treacherous!\p"
	.string "Without the beacon of the\n"
	.string "LIGHTHOUSE to guide it,\l"
	.string "no ship can sail.$"

OlivineCity_EventScript_Machoke::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_MACHOKE, CRY_MODE_NORMAL
	msgbox OlivineCity_Text_Machoke, MSGBOX_DEFAULT
	waitmoncry
	release
	end

OlivineCity_Text_Machoke::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Machoke:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} CHO!$"

SE_J_OlivineCity_hns_OlivineCity_EventScript_Item_ChargeBeam::
	finditem ITEM_TM_SHOCK_WAVE
	end

OlivineCity_EventScript_EonTicketWoman::
	lock
	faceplayer
	goto_if_set FLAG_SE_KANTO_CHAMPION, OlivineCity_EventScript_EonTicketWomanChamp
	msgbox OlivineCity_Text_EonTicketWoman1, MSGBOX_DEFAULT
	closemessage
	release
	end

OlivineCity_Text_EonTicketWoman1::
	.string "My name is Mary!\p"
	.string "Just kidding, but I love Mary's\n"
	.string "radio show!$"

OlivineCity_EventScript_EonTicketWomanChamp::
	msgbox OlivineCity_Text_EonTicketWoman2, MSGBOX_DEFAULT
	closemessage
	release
	end

OlivineCity_Text_EonTicketWoman2::
	.string "You must be {PLAYER}!!!\p"
	.string "Oh my goodness! The champion!\p"
	.string "I heard about your win in Kanto\n"
	.string "on Mary's radio show!$"

OlivineCity_EventScript_GymSign::
	lock
	msgbox OlivineCity_Text_GymSign, MSGBOX_SIGN
	end

OlivineCity_Text_GymSign::
	.string "Olivine City POKéMON GYM\n"
	.string "Leader: Jasmine\p"
	.string "The Steel-Clad Defense Girl$"

OlivineCity_EventScript_LighthouseSign::
	lock
	msgbox OlivineCity_Text_LighthouseSign, MSGBOX_SIGN
	end

OlivineCity_Text_LighthouseSign::
	.string "Olivine Lighthouse\n"
	.string "Also known as the GLITTER\l"
	.string "LIGHTHOUSE$"

OlivineCity_EventScript_PortSign::
	lock
	msgbox OlivineCity_Text_PortSign, MSGBOX_SIGN
	end

OlivineCity_Text_PortSign::
	.string "Olivine PORT\n"
	.string "FAST SHIP PIER$"

OlivineCity_EventScript_Sign::
	lock
	msgbox OlivineCity_Text_Sign, MSGBOX_SIGN
	end

OlivineCity_Text_Sign::
	.string "Olivine City\p"
	.string "The Port Closest to Foreign Lands$"

OlivineCity_EventScript_CafeSign::
	msgbox OlivineCity_Text_CafeSign, MSGBOX_SIGN
	end

OlivineCity_Text_CafeSign::
	.string "Olivine Cafe\n"
	.string "WHERE STRONG SAILORS ENJOY\l"
	.string "HEARTY MEALS OF STRENGTH$"
