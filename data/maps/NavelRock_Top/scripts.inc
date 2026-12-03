NavelRock_Top_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, NavelRock_Top_OnTransition
	map_script MAP_SCRIPT_ON_RESUME, NavelRock_Top_OnResume
	.byte 0

@ Super Emerald: SOLGALEO (see data/scripts/se_navel_rock.inc)
NavelRock_Top_OnTransition:
	call SE_EventScript_NavelSolgaleoState
	end

NavelRock_Top_OnResume:
	call SE_EventScript_NavelSolgaleoResume
	end

NavelRock_Top_EventScript_Solgaleo::
	setvar VAR_0x8009, 5
	goto SE_EventScript_NavelSolgaleo
	end
