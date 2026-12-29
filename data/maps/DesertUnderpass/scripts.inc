DesertUnderpass_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, DesertUnderpass_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, DesertUnderpass_OnFrame
	.byte 0

@ Super Emerald: saves that caught Zygarde before the Zygarde Cube was added get it here
DesertUnderpass_OnFrame:
	map_script_2 VAR_TEMP_1, 0, DesertUnderpass_EventScript_CheckZygardeCube
	.2byte 0

DesertUnderpass_EventScript_CheckZygardeCube::
	setvar VAR_TEMP_1, 1
	goto_if_unset FLAG_SE_LEG_ZYGARDE, DesertUnderpass_EventScript_NoCube
	goto_if_set FLAG_SE_RECEIVED_ZYGARDE_CUBE, DesertUnderpass_EventScript_NoCube
	lockall
	goto SE_EventScript_GiveZygardeCube

DesertUnderpass_EventScript_NoCube::
	end

DesertUnderpass_OnTransition:
	setflag FLAG_LANDMARK_DESERT_UNDERPASS
	end

DesertUnderpass_EventScript_Fossil::
	lock
	faceplayer
	goto_if_set FLAG_CHOSE_ROOT_FOSSIL, DesertUnderpass_EventScript_GiveClawFossil
	goto_if_set FLAG_CHOSE_CLAW_FOSSIL, DesertUnderpass_EventScript_GiveRootFossil
	release
	end

DesertUnderpass_EventScript_GiveClawFossil::
	giveitem ITEM_CLAW_FOSSIL
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	removeobject LOCALID_UNDERPASS_FOSSIL
	release
	end

DesertUnderpass_EventScript_GiveRootFossil::
	giveitem ITEM_ROOT_FOSSIL
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	removeobject LOCALID_UNDERPASS_FOSSIL
	release
	end

@ Unused
DesertUnderpass_Text_FoundRootFossil::
	.string "{PLAYER} found the ROOT FOSSIL.$"

@ Unused
DesertUnderpass_Text_FoundClawFossil::
	.string "{PLAYER} found the CLAW FOSSIL.$"

