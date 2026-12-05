GalacticHQ_B2F_sinnoh_MapScripts::
	.byte 0

GalacticHQ_B2F_EventScript_PtNpc1::
	lock
	faceplayer
	msgbox GalacticHQ_B2F_Text_PtNpc1_0, MSGBOX_DEFAULT
	release
	end

GalacticHQ_B2F_Text_PtNpc1_0::
	.string "Master Cyrus's speech… That feels\n"
	.string "like ages ago.\p"
	.string "Now there's nobody left to give us\n"
	.string "orders around here.$"

GalacticHQ_B2F_EventScript_PtNpc2::
	lock
	faceplayer
	msgbox GalacticHQ_B2F_Text_PtNpc2_0, MSGBOX_DEFAULT
	release
	end

GalacticHQ_B2F_Text_PtNpc2_0::
	.string "Team Galactic was going to set free\n"
	.string "all Pokémon, and then own it all!\p"
	.string "Now look at us. We're just cleaning\n"
	.string "up the labs.$"

@ Super Emerald: these stairs are plain floor tiles in the Sinnoh tilesets, so their warps never
@ fired (the upper floors could not be reached or left by them). A trigger on the stairs warps instead.
GalacticHQ_B2F_EventScript_SEStairs2::
	warp MAP_VEILSTONE_CITY_GALACTIC_WAREHOUSE_SINNOH, 1
	waitstate
	end
