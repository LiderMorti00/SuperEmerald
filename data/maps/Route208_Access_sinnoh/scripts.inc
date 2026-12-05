Route208_Access_sinnoh_MapScripts::
	.byte 0


Route208_Access_EventScript_PtNpc1::
	msgbox Route208_Access_Text_PtNpc1, MSGBOX_NPC
	end

Route208_Access_Text_PtNpc1::
	.string "Hearthome City is a great place.\p"
	.string "Every year, it gets voted the most\n"
	.string "desirable place to live in Sinnoh.$"

Route208_Access_EventScript_PtNpc2::
	msgbox Route208_Access_Text_PtNpc2, MSGBOX_NPC
	end

Route208_Access_Text_PtNpc2::
	.string "If you say Hearthome City, I only say\n"
	.string "this: Pokémon contests!\p"
	.string "I'm going to enter my darling Pokémon\n"
	.string "in them!$"

Route208_Access_EventScript_PtNpc3::
	lock
	faceplayer
	playmoncry SPECIES_CLEFAIRY, CRY_MODE_NORMAL
	msgbox Route208_Access_Text_PtNpc3_0, MSGBOX_DEFAULT
	release
	end

Route208_Access_Text_PtNpc3_0::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Clefairy:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Pippii?!$"
