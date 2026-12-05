EcruteakCity_Mart_hns_MapScripts::
	.byte 0


EcruteakCity_Mart_EventScript_Granny::
	lock
	faceplayer
	msgbox EcruteakMart_Text_Granny, MSGBOX_DEFAULT
	closemessage
	release
	end

EcruteakMart_Text_Granny::
	.string "If you use REVIVE, a Pokémon that's\n"
	.string "fainted will wake right up.$"

EcruteakCity_Mart_EventScript_Nerd::
	lock
	faceplayer
	msgbox EcruteakMart_Text_SuperNerd, MSGBOX_DEFAULT
	closemessage
	release
	end

EcruteakMart_Text_SuperNerd::
	.string "My Eevee evolved into an Espeon.\p"
	.string "But my friend's Eevee turned into\n"
	.string "an Umbreon.\p"
	.string "I wonder why? We both were raising\n"
	.string "our Eevee in the same way…$"

SE_J_EcruteakCity_Mart_hns_Cherrygrove_Pokemart_EventScript_Clerk::
	goto SE_EventScript_JohtoMartClerk
