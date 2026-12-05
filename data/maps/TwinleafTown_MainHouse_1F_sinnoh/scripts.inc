TwinleafTown_MainHouse_1F_sinnoh_MapScripts::
	.byte 0

@ Super Emerald: the player is a TRAINER from HOENN, not this family's child
TwinleafTown_MainHouse_1F_EventScript_Mom::
	lock
	faceplayer
	msgbox TwinleafTown_MainHouse_1F_Text_SNMomRest, MSGBOX_DEFAULT
	closemessage
	call Common_EventScript_OutOfCenterPartyHeal
	msgbox TwinleafTown_MainHouse_1F_Text_MomTalk, MSGBOX_DEFAULT
	release
	end

TwinleafTown_MainHouse_1F_Text_SNMomRest::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Woman:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Oh! You must be the champion\n"
	.string "from Hoenn everyone is talking about!\p"
	.string "My son is out traveling with his\n"
	.string "friend Barry, so the house is so\l"
	.string "quiet…\p"
	.string "Please, take a quick rest here.$"

TwinleafTown_MainHouse_1F_Text_MomTalk::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Woman:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Always treat your Pokémon\n"
	.string "with kindness.\p"
	.string "Your Pokémon work hard, not for\n"
	.string "themselves, but for you!$"
