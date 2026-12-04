GalacticHQ_3F_sinnoh_MapScripts::
	.byte 0

GalacticHQ_3F_EventScript_PtNpc1::
	lock
	faceplayer
	msgbox GalacticHQ_3F_Text_PtNpc1_0, MSGBOX_DEFAULT
	release
	end

GalacticHQ_3F_Text_PtNpc1_0::
	.string "The locked doors only open with a\n"
	.string "special key.\p"
	.string "…Not that there's anything left\n"
	.string "behind them now.$"

GalacticHQ_3F_EventScript_PtSign1::
	msgbox GalacticHQ_3F_Text_PtSign1, MSGBOX_SIGN
	end

GalacticHQ_3F_Text_PtSign1::
	.string "The Team Galactic credo! Everything\n"
	.string "belongs to Team Galactic!\p"
	.string "Look beyond the world--space will\n"
	.string "become Team Galactic's!$"

@ Super Emerald: these stairs are plain floor tiles in the Sinnoh tilesets, so their warps never
@ fired (the upper floors could not be reached or left by them). A trigger on the stairs warps instead.
GalacticHQ_3F_EventScript_SEStairs0::
	warp MAP_GALACTIC_HQ_2F_SINNOH, 3
	waitstate
	end

GalacticHQ_3F_EventScript_SEStairs1::
	warp MAP_GALACTIC_HQ_2F_SINNOH, 4
	waitstate
	end

GalacticHQ_3F_EventScript_SEStairs2::
	warp MAP_GALACTIC_HQ_4F_SINNOH, 0
	waitstate
	end
