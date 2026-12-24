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
	.string "This is the Lost Tower.\p"
	.string "You can take the stairs all the\n"
	.string "way to the top.\p"
	.string "Watch your step. Some holes in the\n"
	.string "floor lead down to the rooms below.$"
