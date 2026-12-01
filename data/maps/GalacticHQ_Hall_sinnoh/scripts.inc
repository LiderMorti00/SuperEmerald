GalacticHQ_Hall_sinnoh_MapScripts::
	.byte 0


@ Super Emerald: these stairs are plain floor tiles in the Sinnoh tilesets, so their warps never
@ fired (the upper floors could not be reached or left by them). A trigger on the stairs warps instead.
GalacticHQ_Hall_EventScript_SEStairs0::
	warp MAP_GALACTIC_HQ_2F_SINNOH, 10
	waitstate
	end
