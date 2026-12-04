SnowpointCity_sinnoh_MapScripts::
	.byte 0

SnowpointCity_EventScript_FerrySailor::
	lock
	faceplayer
	goto_if_unset FLAG_SYS_GAME_CLEAR, SnowpointCity_EventScript_FerryNotYet
	msgbox SnowpointCity_Text_SailToBattleZone, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SnowpointCity_EventScript_FerryNo
	msgbox SnowpointCity_Text_LetsSetSail, MSGBOX_DEFAULT
	closemessage
	warp MAP_FIGHT_AREA_SINNOH, 19, 18
	waitstate
	release
	end

SnowpointCity_Text_LetsSetSail::
	.string "Aye, aye, then! Let's set sail!$"

SnowpointCity_EventScript_FerryNo::
	msgbox SnowpointCity_Text_PtNpc1, MSGBOX_DEFAULT
	release
	end

SnowpointCity_Text_PtNpc1::
	.string "There is nothing exceptional here.\n"
	.string "That makes Snowpoint unique.\p"
	.string "There's nothing exceptional about me.\n"
	.string "That's what makes me stand out!$"

SnowpointCity_Text_SailToBattleZone::
	.string "What is it? Do you want to sail to the\n"
	.string "Fight Area?$"

SnowpointCity_EventScript_FerryNotYet::
	msgbox SnowpointCity_Text_GreatTrainer, MSGBOX_DEFAULT
	release
	end

SnowpointCity_Text_GreatTrainer::
	.string "A great TRAINER recognized by the\n"
	.string "Pokémon League…\p"
	.string "I look forward to carrying someone like\n"
	.string "that on this ship!$"

SnowpointCity_EventScript_PtNpc2::
	lock
	faceplayer
	msgbox SnowpointCity_Text_PtNpc2_0, MSGBOX_DEFAULT
	release
	end

SnowpointCity_Text_PtNpc2_0::
	.string "Brrr… This snowbound town is always\n"
	.string "freezing cold.\p"
	.string "But the spirits of the TRAINERS and\n"
	.string "their POKéMON burn hot and bright.\p"
	.string "Especially the GYM LEADER.$"

SnowpointCity_EventScript_PtNpc3::
	lock
	faceplayer
	msgbox SnowpointCity_Text_PtNpc3_0, MSGBOX_DEFAULT
	release
	end

SnowpointCity_Text_PtNpc3_0::
	.string "Your scarf looks nice and warm. I wish I\n"
	.string "had one like it.$"

@ Super Emerald: she stands in front of the right half of the temple door. After letting the
@ player pass she steps aside (once per visit), so the door is clear on both tiles.
SnowpointCity_EventScript_PtNpc4::
	lock
	faceplayer
	msgbox SnowpointCity_Text_PtNpc4, MSGBOX_DEFAULT
	closemessage
	goto_if_set FLAG_TEMP_1, SnowpointCity_EventScript_PtNpc4End
	setflag FLAG_TEMP_1
	getplayerxy VAR_0x8004, VAR_0x8005
	goto_if_ge VAR_0x8004, 18, SnowpointCity_EventScript_PtNpc4StepLeft
	applymovement VAR_LAST_TALKED, SnowpointCity_Movement_PtNpc4StepRight
	waitmovement 0
SnowpointCity_EventScript_PtNpc4End::
	release
	end

SnowpointCity_EventScript_PtNpc4StepLeft::
	applymovement VAR_LAST_TALKED, SnowpointCity_Movement_PtNpc4StepLeft
	waitmovement 0
	release
	end

SnowpointCity_Movement_PtNpc4StepRight:
	walk_right
	face_left
	step_end

SnowpointCity_Movement_PtNpc4StepLeft:
	walk_left
	face_right
	step_end

SnowpointCity_Text_PtNpc4::
	.string "Only the chosen may enter the\n"
	.string "Snowpoint Temple.\p"
	.string "…You're the CHAMPION from Hoenn?\n"
	.string "Then you may pass. Take care inside.$"

SnowpointCity_EventScript_PtNpc5::
	lock
	faceplayer
	msgbox SnowpointCity_Text_PtNpc5_0, MSGBOX_DEFAULT
	release
	end

SnowpointCity_Text_PtNpc5_0::
	.string "Candice is teaching me about POKéMON.\p"
	.string "She says I have to start by making\n"
	.string "friends with POKéMON.$"

SnowpointCity_EventScript_SNPtSNOWPOINTNPCM::
	msgbox SnowpointCity_EventScript_SNPtSNOWPOINTNPCM_Text, MSGBOX_NPC
	end

SnowpointCity_EventScript_SNPtSNOWPOINTNPCM_Text::
	.string "POKéMON are said to have dragged\n"
	.string "Snowpoint City here.\p"
	.string "The Snowpoint Temple is their resting\n"
	.string "place, they say.\p"
	.string "I want to take a look around in the\n"
	.string "Snowpoint Temple.\p"
	.string "But only really tough TRAINERS are\n"
	.string "allowed inside.$"

SnowpointCity_EventScript_PtSign1::
	msgbox SnowpointCity_Text_PtSign1, MSGBOX_SIGN
	end

SnowpointCity_Text_PtSign1::
	.string "Snowpoint City City of Snow$"

SnowpointCity_EventScript_PtSign2::
	msgbox SnowpointCity_Text_PtSign2, MSGBOX_SIGN
	end

SnowpointCity_Text_PtSign2::
	.string "Snowpoint City POKéMON GYM LEADER:\n"
	.string "Candice The Diamond Dust Girl!$"
