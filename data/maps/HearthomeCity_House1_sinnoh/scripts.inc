HearthomeCity_House1_sinnoh_MapScripts::
	.byte 0


HearthomeCity_House1_EventScript_SNBebe::
	lock
	faceplayer
	setflag FLAG_SYS_PC_LANETTE
	goto_if_set FLAG_SN_RECEIVED_EEVEE, HearthomeCity_House1_EventScript_SNBebe_After
	msgbox HearthomeCity_House1_EventScript_SNBebe_T1, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, HearthomeCity_House1_EventScript_SNBebe_No
	getpartysize
	goto_if_eq VAR_RESULT, PARTY_SIZE, HearthomeCity_House1_EventScript_SNBebe_Full
	givemon SPECIES_EEVEE, 20
	playfanfare MUS_OBTAIN_ITEM
	message HearthomeCity_House1_EventScript_SNBebe_Got
	waitfanfare
	waitmessage
	setflag FLAG_SN_RECEIVED_EEVEE
	msgbox HearthomeCity_House1_EventScript_SNBebe_T2, MSGBOX_DEFAULT
	release
	end

HearthomeCity_House1_EventScript_SNBebe_T2::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Bebe:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Eevee can evolve in many\n"
	.string "different ways. Which one will it\l"
	.string "become, I wonder?$"

HearthomeCity_House1_EventScript_SNBebe_Got::
	.string "{PLAYER} received an Eevee!$"

HearthomeCity_House1_EventScript_SNBebe_Full::
	msgbox HearthomeCity_House1_EventScript_SNBebe_FullT, MSGBOX_DEFAULT
	release
	end

HearthomeCity_House1_EventScript_SNBebe_FullT::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Bebe:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Your party is full! You can use my\n"
	.string "Pokémon Storage System at any\l"
	.string "Pokémon Center.$"

HearthomeCity_House1_EventScript_SNBebe_No::
	msgbox HearthomeCity_House1_EventScript_SNBebe_NoT, MSGBOX_DEFAULT
	release
	end

HearthomeCity_House1_EventScript_SNBebe_NoT::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Bebe:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Oh… If you change your mind,\n"
	.string "come back anytime.$"

HearthomeCity_House1_EventScript_SNBebe_T1::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Bebe:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Hi! I'm Bebe. I'm the one who made\n"
	.string "the Pokémon Storage System!\p"
	.string "There's a Pokémon here I'd like you to\n"
	.string "raise. It's an Eevee. Would you like it?$"

HearthomeCity_House1_EventScript_SNBebe_After::
	msgbox HearthomeCity_House1_EventScript_SNBebe_AfterT, MSGBOX_DEFAULT
	release
	end

HearthomeCity_House1_EventScript_SNBebe_AfterT::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Bebe:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} How is that Eevee doing? I hope\n"
	.string "it's happy with you!$"
