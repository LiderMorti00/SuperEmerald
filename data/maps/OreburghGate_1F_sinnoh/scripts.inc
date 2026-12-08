OreburghGate_1F_sinnoh_MapScripts::
	.byte 0


OreburghGate_1F_EventScript_Diana::
	trainerbattle_single TRAINER_AUTUMN_SINNOH, OreburghGate_1F_Text_DianaIntro, OreburghGate_1F_Text_DianaDefeat
	msgbox OreburghGate_1F_Text_DianaPost, MSGBOX_AUTOCLOSE
	end

OreburghGate_1F_Text_DianaPost::
	.string "Getting through that cave feels like\n"
	.string "an adventure.$"

OreburghGate_1F_Text_DianaDefeat::
	.string "Well, I guess losing is something to\n"
	.string "commemorate, too…$"

OreburghGate_1F_Text_DianaIntro::
	.string "To celebrate my getting through this\n"
	.string "cave, I'm going to battle you!$"

OreburghGate_1F_EventScript_Curtis::
	trainerbattle_single TRAINER_TED_SINNOH, OreburghGate_1F_Text_CurtisIntro, OreburghGate_1F_Text_CurtisDefeat
	msgbox OreburghGate_1F_Text_CurtisPost, MSGBOX_AUTOCLOSE
	end

OreburghGate_1F_Text_CurtisPost::
	.string "Pokémon can appear anywhere in a\n"
	.string "cave. It's not like the tall grass by\l"
	.string "roads.$"

OreburghGate_1F_Text_CurtisDefeat::
	.string "Hmm… Insufficiently raised?$"

OreburghGate_1F_Text_CurtisIntro::
	.string "We trainers will accept challenges\n"
	.string "anywhere! It's what we do.$"

@ Super Emerald: the two hikers had the same job (ROCK SMASH and the COAL BADGE). This one now
@ points to the basement; the other one keeps the HM gift.
OreburghGate_1F_EventScript_PtNpc1::
	msgbox OreburghGate_1F_Text_PtNpc1, MSGBOX_NPC
	end

OreburghGate_1F_Text_PtNpc1::
	.string "Those stairs up north lead down to\n"
	.string "the gate's basement.\p"
	.string "There's treasure down there, but\n"
	.string "you'll need ROCK SMASH and STRENGTH\l"
	.string "to reach all of it!$"

OreburghGate_1F_EventScript_HikerHM::
	@ Super Emerald: HMs are only found in Hoenn, so the hiker no longer gives ROCK SMASH
	msgbox OreburghGate_1F_Text_Hiker, MSGBOX_NPC
	end

OreburghGate_1F_Text_Hiker::
	.string "That PokéNav! That look on your face!\n"
	.string "You're new around here, aren't you?\p"
	.string "But it's all good! You're a new fellow\n"
	.string "friend of Pokémon!\p"
	.string "If your Pokémon know ROCK SMASH, the\n"
	.string "boulders in this gate are no problem.\p"
	.string "With your Hoenn badges, they can\n"
	.string "already use it outside of battle!$"

