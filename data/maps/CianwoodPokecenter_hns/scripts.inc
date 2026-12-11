CianwoodPokecenter_hns_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, CianwoodPokecenter_hns_OnTransition
	.byte 0

CianwoodPokecenter_hns_OnTransition:
	setrespawn HEAL_LOCATION_CIANWOOD_CITY_HNS
	end


CianwoodPokecenter_EventScript_Nerd::
	lock
	faceplayer
	msgbox CianwoodCity_Text_PokecenterSuperNerd, MSGBOX_DEFAULT
	closemessage
	release
	end

CianwoodCity_Text_PokecenterSuperNerd::
	.string "I love showing off the Pokémon\n"
	.string "that I've raised.\p"
	.string "Don't you?\p"
	.string "I'm going to get into a bunch of\n"
	.string "battles, and show off my Pokémon!$"

CianwoodGym_EventScript_GymGuide::
	lock
	faceplayer
	goto_if_set FLAG_JOHTO_BADGE5_GET, CianwoodGym_EventScript_GymGuideAfter
	msgbox CianwoodCity_Text_GymGuide, MSGBOX_DEFAULT
	closemessage
	release
	end

CianwoodCity_Text_GymGuide::
	.string "The Pokémon gym trainers here are\n"
	.string "macho bullies.\p"
	.string "If I stick around, they might\n"
	.string "come after me.\p"
	.string "Here's some advice: The gym leader\n"
	.string "uses the FIGHTING-type.\p"
	.string "So you should confound him with\n"
	.string "psychic Pokémon.\p"
	.string "Wipe out his Pokémon before they\n"
	.string "can use their physical strength.\p"
	.string "And those boulders in the middle\n"
	.string "of the gym?\p"
	.string "If you don't move them correctly,\n"
	.string "you won't reach the gym leader.\p"
	.string "If you get stuck, go outside.$"

CianwoodGym_EventScript_GymGuideAfter::
	msgbox CianwoodCity_Text_GymGuideWin, MSGBOX_DEFAULT
	closemessage
	release
	end

CianwoodCity_Text_GymGuideWin::
	.string "{PLAYER}! You won!\n"
	.string "I could tell by looking at you!$"

CianwoodPokecenter_EventScript_Lass::
	lock
	faceplayer
	msgbox CianwoodCity_Text_PokecenterLass, MSGBOX_DEFAULT
	closemessage
	release
	end

CianwoodCity_Text_PokecenterLass::
	.string "Did you meet the POKéMANIAC?\p"
	.string "He's always bragging about his\n"
	.string "rare Pokémon.$"

CianwoodPokemoncenter_Text_Fisher2::
	.string "My WATER Pokémon carried me here\n"
	.string "from Olivine. Now it's their turn\l"
	.string "to rest.$"

SE_J_CianwoodPokecenter_hns_CianwoodPokemoncenter_EventScript_Fisher::
	msgbox CianwoodPokemoncenter_Text_Fisher2, MSGBOX_NPC
	end
