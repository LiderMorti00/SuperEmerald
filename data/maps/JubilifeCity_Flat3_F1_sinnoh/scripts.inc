JubilifeCity_Flat3_F1_sinnoh_MapScripts::
	.byte 0


JubilifeCity_Flat3_F1_EventScript_PtNpc1::
	msgbox JubilifeCity_Flat3_F1_Text_PtNpc1, MSGBOX_NPC
	end

JubilifeCity_Flat3_F1_Text_PtNpc1::
	.string "Oh, hello, darlings. Isn't my PokéNav\n"
	.string "quite fetching?\p"
	.string "It's the latest design that just came\n"
	.string "out. I obtained it instantly, of\l"
	.string "course.\p"
	.string "A trainer would be simply lost without\n"
	.string "a PokéNav, after all.$"

JubilifeCity_Flat3_F1_EventScript_PtNpc2::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_PACHIRISU, CRY_MODE_NORMAL
	msgbox JubilifeCity_Flat3_F1_Text_PtNpc2, MSGBOX_DEFAULT
	waitmoncry
	release
	end

JubilifeCity_Flat3_F1_Text_PtNpc2::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Pachirisu:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Pachipachii?$"

JubilifeCity_Flat3_F1_EventScript_PtNpc3::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_PIKACHU, CRY_MODE_NORMAL
	msgbox JubilifeCity_Flat3_F1_Text_PtNpc3, MSGBOX_DEFAULT
	waitmoncry
	release
	end

JubilifeCity_Flat3_F1_Text_PtNpc3::
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Pikachu:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Piika pi!$"

JubilifeCity_Flat3_F1_EventScript_PtNpc4::
	msgbox JubilifeCity_Flat3_F1_Text_PtNpc4, MSGBOX_NPC
	end

JubilifeCity_Flat3_F1_Text_PtNpc4::
	.string "I moved here for the view of the\n"
	.string "city lights at night.$"
