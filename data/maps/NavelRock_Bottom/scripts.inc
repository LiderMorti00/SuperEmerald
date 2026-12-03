NavelRock_Bottom_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, NavelRock_Bottom_OnTransition
	map_script MAP_SCRIPT_ON_RESUME, NavelRock_Bottom_OnResume
	.byte 0

@ Super Emerald: LUNALA (see data/scripts/se_navel_rock.inc)
NavelRock_Bottom_OnTransition:
	call SE_EventScript_NavelLunalaState
	end

NavelRock_Bottom_OnResume:
	call SE_EventScript_NavelLunalaResume
	end

NavelRock_Bottom_EventScript_Lunala::
	setvar VAR_0x8009, 4
	goto SE_EventScript_NavelLunala
	end
