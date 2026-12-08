IronIsland_sinnoh_MapScripts::
	.byte 0


IronIsland_EventScript_SailorBack::
	lock
	faceplayer
	msgbox IronIsland_Text_SailorBack, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, IronIsland_EventScript_SailorBackNo
	msgbox CanalaveCity_Text_SailorAllAboard, MSGBOX_DEFAULT
	closemessage
	warp MAP_CANALAVE_CITY_SINNOH, 15, 51
	waitstate
	release
	end

IronIsland_EventScript_SailorBackNo::
	release
	end

IronIsland_Text_SailorBack::
	.string "Shall we head back to\n"
	.string "Canalave City?$"

IronIsland_EventScript_SNRiley::
	lock
	faceplayer
	@ Super Emerald: HMs are only found in Hoenn, so Riley no longer gives STRENGTH
	msgbox IronIsland_EventScript_SNRiley_T1, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	setflag FLAG_SN_HIDE_IRON_RILEY
	fadescreen FADE_FROM_BLACK
	release
	end

IronIsland_EventScript_SNRiley_T1::
	.string "…You are?\p"
	.string "OK, you're {PLAYER}. I'm Riley.\p"
	.string "I'm a trainer, and yes, it is a bit odd\n"
	.string "that I would be training here.\p"
	.string "Anyway, it's always nice to meet\n"
	.string "another trainer.\p"
	.string "I'll be training inside. You can join me\n"
	.string "if you'd like.$"
