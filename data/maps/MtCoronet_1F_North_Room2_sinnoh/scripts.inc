MtCoronet_1F_North_Room2_sinnoh_MapScripts::
	.byte 0


@ Super Emerald: the Iceberg Ruins entrance at (10,1) is a walk-in cave entrance. Stepping on it
@ runs this trigger first: before the Sinnoh League is cleared the way is sealed and the player
@ steps back; afterwards the player goes in (same rule as the sign in front of it).
MtCoronet_1F_North_Room2_EventScript_SEIcebergDoor::
	lockall
	goto_if_unset FLAG_SE_SINNOH_LEAGUE_CLEARED, MtCoronet_1F_North_Room2_EventScript_SEIcebergSealed
	playse SE_EXIT
	warp MAP_ICEBERG_RUINS_SINNOH, 0
	waitstate
	releaseall
	end

MtCoronet_1F_North_Room2_EventScript_SEIcebergSealed::
	msgbox SE_Text_RuinsEntranceSealed, MSGBOX_DEFAULT
	closemessage
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_WalkDown
	waitmovement 0
	releaseall
	end
