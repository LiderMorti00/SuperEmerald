ValorLakefront_House1_sinnoh_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, ValorLakefront_House1_OnTransition
	.byte 0

ValorLakefront_House1_OnTransition::
	goto_if_set FLAG_SN_RETURNED_SUITE_KEY, ValorLakefront_House1_ShowLady
	setflag FLAG_TEMP_1
	end

ValorLakefront_House1_ShowLady::
	clearflag FLAG_TEMP_1
	end

ValorLakefront_House1_EventScript_PtNpc1::
	lock
	faceplayer
	msgbox ValorLakefront_House1_Text_PtNpc1_1, MSGBOX_DEFAULT
	release
	end

ValorLakefront_House1_Text_PtNpc1_1::
	.string "Thanks again for finding my key!\p"
	.string "Blow the WHITE FLUTE if you want to\n"
	.string "attract more wild Pokémon.\p"
	.string "It was made from volcanic ash\n"
	.string "collected in Hoenn.$"
