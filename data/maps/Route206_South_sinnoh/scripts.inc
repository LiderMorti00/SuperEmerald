Route206_South_sinnoh_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Route206_South_OnTransition
	.byte 0

@ Super Emerald: Cycling Road is for bikes only, as in Kanto (Route 16 and 18 gates).
Route206_South_OnTransition::
	clearflag FLAG_SYS_ON_CYCLING_ROAD
	checkitem ITEM_MACH_BIKE
	call_if_eq VAR_RESULT, TRUE, Route206_South_EventScript_DisableNeedBike
	checkitem ITEM_ACRO_BIKE
	call_if_eq VAR_RESULT, TRUE, Route206_South_EventScript_DisableNeedBike
	checkitem ITEM_COMBINED_BIKE @ Super Emerald: Rydel's upgrade
	call_if_eq VAR_RESULT, TRUE, Route206_South_EventScript_DisableNeedBike
	checkitem ITEM_BICYCLE @ a BICYCLE from an older save
	call_if_eq VAR_RESULT, TRUE, Route206_South_EventScript_DisableNeedBike
	end

Route206_South_EventScript_DisableNeedBike::
	setvar VAR_TEMP_1, 1
	return

Route206_South_EventScript_NeedBike::
	lockall
	msgbox Route16_NorthEntrance_1F_Text_ExcuseMeWaitUp
	msgbox Route16_NorthEntrance_1F_Text_NoPedestriansOnCyclingRoad
	closemessage
	applymovement LOCALID_PLAYER, Route206_South_Movement_StepBack
	waitmovement 0
	releaseall
	end

Route206_South_Movement_StepBack::
	walk_down
	step_end


Route206_South_EventScript_PtNpc1::
	msgbox Route206_South_Text_PtNpc1, MSGBOX_NPC
	end

Route206_South_Text_PtNpc1::
	.string "What's a Bicycle without this?\p"
	.string "You've got to have a Flag! It's a\n"
	.string "Pokémon Accessory!$"

Route206_South_EventScript_SNGateGuard::
	msgbox Route206_South_Text_SNGateGuard, MSGBOX_NPC
	end

Route206_South_Text_SNGateGuard::
	.string "Cycling Road is one long slope.\p"
	.string "Riding down it on your BIKE is a real\n"
	.string "thrill, but going up takes some effort!\p"
	.string "Hold tight to your handlebars and\n"
	.string "enjoy the ride!$"
