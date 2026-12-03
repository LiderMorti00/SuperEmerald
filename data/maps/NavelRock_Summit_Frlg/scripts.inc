NavelRock_Summit_Frlg_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, NavelRock_Summit_Frlg_OnTransition
	map_script MAP_SCRIPT_ON_RESUME, NavelRock_Summit_Frlg_OnResume
	.byte 0

@ Super Emerald: SOLGALEO (see data/scripts/se_navel_rock.inc)
NavelRock_Summit_Frlg_OnTransition:
	call SE_EventScript_NavelSolgaleoState
	end

NavelRock_Summit_Frlg_OnResume:
	call SE_EventScript_NavelSolgaleoResume
	end

NavelRock_Summit_Frlg_EventScript_Solgaleo::
	setvar VAR_0x8009, 3
	goto SE_EventScript_NavelSolgaleo
	end
