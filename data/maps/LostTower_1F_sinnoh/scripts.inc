LostTower_1F_sinnoh_MapScripts::
	.byte 0


LostTower_1F_EventScript_PtNpc1::
	lock
	faceplayer
	msgbox LostTower_1F_Text_PtNpc1_0, MSGBOX_DEFAULT
	release
	end

LostTower_1F_Text_PtNpc1_0::
	.string "This is where spirits rest. Please be\n"
	.string "quiet and respectful.$"

LostTower_1F_EventScript_PtNpc2::
	lock
	faceplayer
	msgbox LostTower_1F_Text_PtNpc2_0, MSGBOX_DEFAULT
	release
	end

LostTower_1F_Text_PtNpc2_0::
	.string "This is the LOST TOWER.\p"
	.string "There is a persistent fog that\n"
	.string "thickens the higher you climb.\p"
	.string "If you can't use the hidden move DEFOG\n"
	.string "and you have no business here, there\p"
	.string "is no need to go up.$"

@ Super Emerald: these stairs are plain cave floor in the Sinnoh tileset, so their warps never
@ fired (the upper floors could not be reached by them). A trigger on the stairs warps instead.
LostTower_1F_EventScript_SEStairs3::
	warp MAP_LOST_TOWER_2F_SINNOH, 4
	waitstate
	end
