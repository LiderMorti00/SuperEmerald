AzaleaTown_KurtsHouse_hns_MapScripts::
	.byte 0

KurtsHouse_Text_GranddaughterSlowpokeGone::
	.string "The Slowpoke came back to town!\p"
	.string "Grandpa says they were just\n"
	.string "foolin' around somewhere.$"

SE_J_AzaleaTown_KurtsHouse_hns_AzaleaTown_KurtsHouse_EventScript_Girl::
	msgbox KurtsHouse_Text_GranddaughterSlowpokeGone, MSGBOX_NPC
	end

KurtsHouse_Text_KurtAskYouHaveAnApricorn::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Kurt:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} You have berries for me?\p"
	.string "Fine! I'll turn them into Poké Balls.$"

AzaleaTown_KurtsHouse_EventScript_CelebiStatue::
	msgbox KurtsHouse_Text_CelebiStatue, MSGBOX_SIGN
	closemessage
	end

KurtsHouse_Text_CelebiStatue::
	.string "It's a statue of the forest's\n"
	.string "protector.$"

AzaleaTown_KurtsHouse_EventScript_OakPhoto::
	msgbox KurtsHouse_Text_OakPhoto, MSGBOX_SIGN
	closemessage
	end

KurtsHouse_Text_OakPhoto::
	.string "…A young Prof. Oak?$"
