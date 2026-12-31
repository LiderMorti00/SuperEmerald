SunyshoreCity_Market_sinnoh_MapScripts::
	.byte 0


SunyshoreCity_Market_EventScript_PtNpc1::
	msgbox SunyshoreCity_Market_Text_PtNpc1, MSGBOX_NPC
	end

SunyshoreCity_Market_Text_PtNpc1::
	.string "Effort Ribbons go to Pokémon that\n"
	.string "train really hard.\p"
	.string "I hope my Pokémon gets one someday!$"

SunyshoreCity_Market_EventScript_PtNpc2::
	msgbox SunyshoreCity_Market_Text_PtNpc2, MSGBOX_NPC
	end

SunyshoreCity_Market_Text_PtNpc2::
	.string "See the shopkeeper there?$"

SunyshoreCity_Market_EventScript_PtNpc3::
	lock
	faceplayer
	msgbox SunyshoreCity_Market_Text_PtNpc3_0, MSGBOX_DEFAULT
	release
	end

SunyshoreCity_Market_Text_PtNpc3_0::
	.string "The Sunyshore Market is a handy\n"
	.string "place to stock up before traveling.$"

SunyshoreCity_Market_EventScript_PtNpc4::
	msgbox SunyshoreCity_Market_Text_PtNpc4, MSGBOX_NPC
	end

SunyshoreCity_Market_Text_PtNpc4::
	.string "Ah, please, allow me a little of your\n"
	.string "time, if you will.\p"
	.string "Make sure to have enough supplies\n"
	.string "before you set out on a long trip.$"

SunyshoreCity_Market_EventScript_PtNpc5::
	lock
	faceplayer
	msgbox SunyshoreCity_Market_Text_PtNpc5_0, MSGBOX_DEFAULT
	release
	end

SunyshoreCity_Market_Text_PtNpc5_0::
	.string "I love playing games!\p"
	.string "I'm a huge fan of the Game Corner in\n"
	.string "Veilstone, so I'm promoting it!$"
