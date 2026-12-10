OneIsland_House2_Frlg_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, OneIsland_House2_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, OneIsland_House2_OnFrame
	.byte 0

@ Super Emerald: Kukui and Burnet's house. The introduction runs on the first visit.
OneIsland_House2_OnTransition::
	call_if_lt VAR_SE_ZQ_STATE, 2, OneIsland_House2_EventScript_SetIntro
	end

@ First visit: the professors stand together in the middle of the room, talking
OneIsland_House2_EventScript_SetIntro::
	setvar VAR_TEMP_1, 1
	setobjectxyperm LOCALID_ONE_ISLAND_HOUSE2_KUKUI, 3, 5
	setobjectmovementtype LOCALID_ONE_ISLAND_HOUSE2_KUKUI, MOVEMENT_TYPE_FACE_RIGHT
	setobjectxyperm LOCALID_ONE_ISLAND_HOUSE2_BURNET, 4, 5
	setobjectmovementtype LOCALID_ONE_ISLAND_HOUSE2_BURNET, MOVEMENT_TYPE_FACE_LEFT
	return

OneIsland_House2_OnFrame::
	map_script_2 VAR_TEMP_1, 1, SE_ZQ_EventScript_HouseIntro
	.2byte 0

OneIsland_House2_EventScript_Lass::
	msgbox OneIsland_House2_Text_IWantToStayHereForever, MSGBOX_NPC
	end

OneIsland_House2_Text_IWantToStayHereForever::
	.string "Young people all want to go off to\n"
	.string "big cities.\p"
	.string "But I want to stay here forever!$"

