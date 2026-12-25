@ Super Emerald: NAVEL ROCK (Mystic Ticket). SOLGALEO waits at the summit and LUNALA in the lower
@ chamber, both at Lv75, instead of HO-OH and LUGIA (who stay in JOHTO). They use their own flags
@ (FLAG_SE_CAUGHT_/DEFEATED_SOLGALEO/LUNALA), so a save that already finished the old HO-OH/LUGIA
@ encounters here still meets both. The object hide flags (FLAG_HIDE_HO_OH / FLAG_HIDE_LUGIA) are
@ only temporary: every map entry recomputes them. The same scripts serve the Emerald maps
@ (NavelRock_Top/Bottom, reachable from LILYCOVE) and the retained FRLG maps
@ (NavelRock_Summit/Base_Frlg). Each map passes its own walk length in VAR_0x8009.

SE_EventScript_NavelSolgaleoState::
	setvar VAR_TEMP_1, 1
	setflag FLAG_HIDE_HO_OH
	goto_if_set FLAG_SE_CAUGHT_SOLGALEO, Common_EventScript_NopReturn
	goto_if_set FLAG_SE_DEFEATED_SOLGALEO, Common_EventScript_NopReturn
	setvar VAR_TEMP_1, 0
	clearflag FLAG_HIDE_HO_OH
	return

SE_EventScript_NavelLunalaState::
	setvar VAR_TEMP_1, 1
	setflag FLAG_HIDE_LUGIA
	goto_if_set FLAG_SE_CAUGHT_LUNALA, Common_EventScript_NopReturn
	goto_if_set FLAG_SE_DEFEATED_LUNALA, Common_EventScript_NopReturn
	setvar VAR_TEMP_1, 0
	clearflag FLAG_HIDE_LUGIA
	return

SE_EventScript_NavelSolgaleoResume::
	call_if_set FLAG_SYS_CTRL_OBJ_DELETE, SE_EventScript_NavelSolgaleoTryRemove
	return
SE_EventScript_NavelSolgaleoTryRemove::
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_ne VAR_RESULT, B_OUTCOME_CAUGHT, Common_EventScript_NopReturn
	removeobject LOCALID_NAVEL_ROCK_SOLGALEO
	return

SE_EventScript_NavelLunalaResume::
	call_if_set FLAG_SYS_CTRL_OBJ_DELETE, SE_EventScript_NavelLunalaTryRemove
	return
SE_EventScript_NavelLunalaTryRemove::
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_ne VAR_RESULT, B_OUTCOME_CAUGHT, Common_EventScript_NopReturn
	removeobject LOCALID_NAVEL_ROCK_LUNALA
	return

@ The summit: the shade lifts, SOLGALEO roars from the top of the peak and walks down to the player.
SE_EventScript_NavelSolgaleo::
	lockall
	setvar VAR_TEMP_1, 1
	special SpawnCameraObject
	applymovement LOCALID_CAMERA, SE_Movement_NavelCameraUp
	waitmovement 0
	playse SE_M_MORNING_SUN
	setweather WEATHER_NONE
	doweather
	waitse
	applymovement LOCALID_NAVEL_ROCK_SOLGALEO, Common_Movement_FaceDown
	waitmovement 0
	playmoncry SPECIES_SOLGALEO, CRY_MODE_ENCOUNTER
	delay 30
	waitmoncry
	delay 30
	applymovement LOCALID_CAMERA, SE_Movement_NavelCameraDown
	call_if_eq VAR_0x8009, 3, SE_EventScript_NavelSolgaleoWalk3
	call_if_ne VAR_0x8009, 3, SE_EventScript_NavelSolgaleoWalk5
	waitmovement 0
	special RemoveCameraObject
	setvar VAR_LAST_TALKED, LOCALID_NAVEL_ROCK_SOLGALEO
	setvar VAR_0x8004, SPECIES_SOLGALEO
	seteventmon SPECIES_SOLGALEO, 75
	setflag FLAG_SYS_CTRL_OBJ_DELETE
	special BattleSetup_StartLegendaryBattle
	clearflag FLAG_SYS_CTRL_OBJ_DELETE
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, SE_EventScript_NavelSolgaleoDefeated
	goto_if_eq VAR_RESULT, B_OUTCOME_RAN, SE_EventScript_LegendFled
	goto_if_eq VAR_RESULT, B_OUTCOME_PLAYER_TELEPORTED, SE_EventScript_LegendFled
	setflag FLAG_SE_CAUGHT_SOLGALEO
	releaseall
	end

@ Knocked out: it flies away and is back the next time you enter, like the other legends
SE_EventScript_NavelSolgaleoDefeated::
	goto SE_EventScript_LegendFled
	end

SE_EventScript_NavelSolgaleoWalk3::
	applymovement LOCALID_NAVEL_ROCK_SOLGALEO, SE_Movement_NavelWalk3
	return
SE_EventScript_NavelSolgaleoWalk5::
	applymovement LOCALID_NAVEL_ROCK_SOLGALEO, SE_Movement_NavelWalk5
	return

@ The lower chamber: a cold light, the cave darkens and LUNALA glides down from the back.
SE_EventScript_NavelLunala::
	lockall
	setvar VAR_TEMP_1, 1
	special SpawnCameraObject
	applymovement LOCALID_CAMERA, SE_Movement_NavelCameraUp
	waitmovement 0
	playse SE_M_MOONLIGHT
	setweather WEATHER_SHADE
	doweather
	waitse
	playmoncry SPECIES_LUNALA, CRY_MODE_ENCOUNTER
	delay 30
	waitmoncry
	delay 30
	applymovement LOCALID_CAMERA, SE_Movement_NavelCameraDown
	call_if_eq VAR_0x8009, 3, SE_EventScript_NavelLunalaGlide3
	call_if_ne VAR_0x8009, 3, SE_EventScript_NavelLunalaGlide4
	waitmovement 0
	special RemoveCameraObject
	setvar VAR_LAST_TALKED, LOCALID_NAVEL_ROCK_LUNALA
	setvar VAR_0x8004, SPECIES_LUNALA
	seteventmon SPECIES_LUNALA, 75
	setflag FLAG_SYS_CTRL_OBJ_DELETE
	special BattleSetup_StartLegendaryBattle
	clearflag FLAG_SYS_CTRL_OBJ_DELETE
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, SE_EventScript_NavelLunalaDefeated
	goto_if_eq VAR_RESULT, B_OUTCOME_RAN, SE_EventScript_LegendFled
	goto_if_eq VAR_RESULT, B_OUTCOME_PLAYER_TELEPORTED, SE_EventScript_LegendFled
	setflag FLAG_SE_CAUGHT_LUNALA
	releaseall
	end

@ Knocked out: it flies away and is back the next time you enter, like the other legends
SE_EventScript_NavelLunalaDefeated::
	goto SE_EventScript_LegendFled
	end

SE_EventScript_NavelLunalaGlide3::
	applymovement LOCALID_NAVEL_ROCK_LUNALA, SE_Movement_NavelGlide3
	return
SE_EventScript_NavelLunalaGlide4::
	applymovement LOCALID_NAVEL_ROCK_LUNALA, SE_Movement_NavelGlide4
	return

SE_Movement_NavelCameraUp:
	walk_up
	walk_up
	walk_up
	step_end

SE_Movement_NavelCameraDown:
	walk_down
	walk_down
	walk_down
	step_end

SE_Movement_NavelWalk3:
	delay_16
	walk_down
	walk_down
	walk_down
	walk_in_place_down
	step_end

SE_Movement_NavelWalk5:
	delay_16
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_in_place_down
	step_end

SE_Movement_NavelGlide3:
	walk_slow_down
	walk_slow_down
	walk_slow_down
	step_end

SE_Movement_NavelGlide4:
	walk_slow_down
	walk_slow_down
	walk_slow_down
	walk_slow_down
	step_end

@ Signs at the fork, one per branch
SE_EventScript_NavelForkUp::
	msgbox SE_Text_NavelForkUp, MSGBOX_SIGN
	end

SE_EventScript_NavelForkDown::
	msgbox SE_Text_NavelForkDown, MSGBOX_SIGN
	end

SE_Text_NavelForkUp:
	.string "Deep claw marks run up the rock\n"
	.string "toward the summit.\p"
	.string "The stone around them is still warm,\n"
	.string "as if the sun had touched it.$"

SE_Text_NavelForkDown:
	.string "A pale, cold light drifts up from\n"
	.string "the passage below.\p"
	.string "For a moment, the cave looks like\n"
	.string "a night sky.$"
