@ Super Emerald: Sinnoh's Battle Tower (Battle Park). It runs Emerald's Battle Tower scripts;
@ FLAG_SE_SINNOH_TOWER makes their warps lead to the Sinnoh maps and Palmer the Frontier Brain.
@ Only single and double battles are offered here.
BattleTower_Sinnoh_MapScripts::
	map_script MAP_SCRIPT_ON_RESUME, BattleFrontier_BattleTowerLobby_OnResume
	map_script MAP_SCRIPT_ON_TRANSITION, BattleTower_Sinnoh_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, BattleFrontier_BattleTowerLobby_OnFrame
	map_script MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE, BattleFrontier_BattleTowerLobby_OnWarp
	.byte 0

BattleTower_Sinnoh_OnTransition:
	setflag FLAG_SE_SINNOH_TOWER
	special SE_UseSinnohTowerData
	goto SE_BattleTowerLobby_OnTransition

@ Sinnoh offers Singles and Doubles, not Hoenn's Multi and Link Multi modes.
BattleTower_Sinnoh_EventScript_RulesBoard::
	lockall
	msgbox BattleTower_Sinnoh_Text_RulesBoard, MSGBOX_DEFAULT
	msgbox SE_Text_PwtExplainFormats, MSGBOX_DEFAULT
	releaseall
	end

BattleTower_Sinnoh_Text_RulesBoard:
	.string "The Battle Tower offers Single\n"
	.string "and Double Battles.\p"
	.string "Bring three Pokémon for Singles\n"
	.string "or four for Doubles.\p"
	.string "Choose Level 50 or Open Level.\n"
	.string "Pokémon above Lv. 50 cannot enter\l"
	.string "the Level 50 challenge.\p"
	.string "Each rule set has its own records.\n"
	.string "Check the boards in the lobby.$"
