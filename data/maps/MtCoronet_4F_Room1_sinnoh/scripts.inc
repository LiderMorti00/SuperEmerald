MtCoronet_4F_Room1_sinnoh_MapScripts::
	.byte 0


@ Super Emerald: these stairs are plain cave floor in the Sinnoh tileset, so their warps never
@ fired (the upper floors could not be reached by them). A trigger on the stairs warps instead.
MtCoronet_4F_Room1_EventScript_SEStairs4::
	warp MAP_MT_CORONET_OUTSIDE_NORTH_SINNOH, 0
	waitstate
	end
