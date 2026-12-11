FuegoIronworks_sinnoh_MapScripts::
	.byte 0


FuegoIronworks_EventScript_SNHoneyTree::
	lock
	setvar VAR_0x8004, 19
	special SinnohHoneyState
	goto_if_eq VAR_RESULT, 0, FuegoIronworks_EventScript_SNHoneyTree_Fresh
	goto_if_eq VAR_RESULT, 2, FuegoIronworks_EventScript_SNHoneyTree_Battle
	msgbox SN_HoneyTree_Text_Wait, MSGBOX_DEFAULT
	release
	end

FuegoIronworks_EventScript_SNHoneyTree_Battle::
	setvar VAR_0x8004, 19
	special SinnohHoneyClear
	setwildbattle SPECIES_WURMPLE, 5
	special SinnohHoneyTreeMon
	msgbox SN_HoneyTree_Text_Mon, MSGBOX_DEFAULT
	closemessage
	dowildbattle
	release
	end

FuegoIronworks_EventScript_SNHoneyTree_End::
	release
	end

FuegoIronworks_EventScript_SNHoneyTree_Fresh::
	msgbox SN_HoneyTree_Text_Scent, MSGBOX_DEFAULT
	checkitem ITEM_HONEY
	goto_if_eq VAR_RESULT, FALSE, FuegoIronworks_EventScript_SNHoneyTree_End
	msgbox SN_HoneyTree_Text_Ask, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, FuegoIronworks_EventScript_SNHoneyTree_End
	removeitem ITEM_HONEY
	setvar VAR_0x8004, 19
	special SinnohHoneySlather
	msgbox SN_HoneyTree_Text_Done, MSGBOX_DEFAULT
	goto FuegoIronworks_EventScript_SNHoneyTree_End
