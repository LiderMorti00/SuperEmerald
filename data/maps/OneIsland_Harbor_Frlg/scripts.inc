OneIsland_Harbor_Frlg_MapScripts::
	map_script MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE, OneIsland_Harbor_OnWarp
	map_script MAP_SCRIPT_ON_FRAME_TABLE, OneIsland_Harbor_OnFrame
	.byte 0

OneIsland_Harbor_OnWarp::
	map_script_2 VAR_MAP_SCENE_ONE_ISLAND_HARBOR, 1, OneIsland_Harbor_EventScript_TurnPlayerNorth
	.2byte 0

OneIsland_Harbor_EventScript_TurnPlayerNorth::
	turnobject LOCALID_PLAYER, DIR_NORTH
	end

OneIsland_Harbor_OnFrame::
	map_script_2 VAR_MAP_SCENE_ONE_ISLAND_HARBOR, 1, OneIsland_Harbor_EventScript_PlayerEnterHarborFirstTime
	map_script_2 VAR_SE_SEVII_ALOLA_STORY, 0, OneIsland_Harbor_EventScript_AlolaStoryOnArrival
	.2byte 0

@ Super Emerald: on the first landing, the dock sailor tells why Sevii's Pokémon are from Alola.
@ A save that already reached One Island (world map flag) skips the scene; he tells it when talked to.
OneIsland_Harbor_EventScript_AlolaStoryOnArrival::
	goto_if_set FLAG_WORLD_MAP_ONE_ISLAND, OneIsland_Harbor_EventScript_AlolaStoryLater
	lockall
	textcolor NPC_TEXT_COLOR_MALE
	turnobject LOCALID_ONE_ISLAND_HARBOR_SAILOR, DIR_NORTH
	turnobject LOCALID_PLAYER, DIR_SOUTH
	msgbox OneIsland_Harbor_Text_AlolaStory
	closemessage
	setvar VAR_SE_SEVII_ALOLA_STORY, 1
	releaseall
	end

OneIsland_Harbor_EventScript_AlolaStoryLater::
	setvar VAR_SE_SEVII_ALOLA_STORY, 2
	end

OneIsland_Harbor_EventScript_PlayerEnterHarborFirstTime::
	lockall
	textcolor NPC_TEXT_COLOR_MALE
	applymovement LOCALID_PLAYER, OneIsland_Harbor_Movement_PlayerExitHarbor
	waitmovement 0
	setvar VAR_MAP_SCENE_ONE_ISLAND_HARBOR, 2
	warp MAP_ONE_ISLAND, 12, 18
	waitstate
	releaseall
	end

OneIsland_Harbor_Movement_PlayerExitHarbor::
	walk_up
	walk_up
	walk_up
	step_end

OneIsland_Harbor_EventScript_Sailor::
	lock
	faceplayer
	call_if_eq VAR_SE_SEVII_ALOLA_STORY, 1, OneIsland_Harbor_EventScript_AlolaStoryMore
	call_if_eq VAR_SE_SEVII_ALOLA_STORY, 2, OneIsland_Harbor_EventScript_TellAlolaStory
	message Text_WhereDoYouWantToSail
	waitmessage
	setvar VAR_0x8004, SEAGALLOP_ONE_ISLAND
	goto EventScript_ChooseDestFromOneIsland
	end

OneIsland_Harbor_EventScript_TellAlolaStory::
	msgbox OneIsland_Harbor_Text_AlolaStory
	setvar VAR_SE_SEVII_ALOLA_STORY, 1
	return

OneIsland_Harbor_EventScript_AlolaStoryMore::
	msgbox OneIsland_Harbor_Text_AlolaStoryMore
	return

OneIsland_Harbor_Text_AlolaStory::
	.string "Welcome to the SEVII ISLANDS!\p"
	.string "Generations ago, ships from ALOLA\n"
	.string "started docking at this harbor.\p"
	.string "Some of their POKéMON stayed, and\n"
	.string "over time they spread to every isle.\p"
	.string "Now all the wild POKéMON here have\n"
	.string "a bit of ALOLA in them.\p"
	.string "Even a traveler's PIKACHU evolves\n"
	.string "into ALOLA's RAICHU here.\p"
	.string "Got one with you? Try it yourself!$"

OneIsland_Harbor_Text_AlolaStoryMore::
	.string "It's not just PIKACHU, you know.\n"
	.string "EXEGGCUTE and CUBONE too!\p"
	.string "Evolve them on these islands and\n"
	.string "you get their ALOLA forms.$"
