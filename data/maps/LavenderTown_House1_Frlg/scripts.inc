LavenderTown_House1_Frlg_MapScripts::
	.byte 0

LavenderTown_House1_EventScript_CooltrainerF::
	lock
	faceplayer
	goto_if_ge VAR_SE_SPIRIT_QUEST, 4, LavenderTown_House1_EventScript_CooltrainerFTowerCalm
	goto_if_set FLAG_RESCUED_MR_FUJI, LavenderTown_House1_EventScript_CooltrainerFGhostGone
	msgbox LavenderTown_House1_Text_RocketsKilledCubonesMother
	release
	end

LavenderTown_House1_EventScript_CooltrainerFGhostGone::
	msgbox LavenderTown_House1_Text_GhostOfPokemonTowerIsGone
	release
	end

LavenderTown_House1_EventScript_CooltrainerFTowerCalm::
	msgbox LavenderTown_House1_Text_TowerIsCalmAgain
	release
	end

LavenderTown_House1_EventScript_Cubone::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_CUBONE, CRY_MODE_NORMAL
	msgbox LavenderTown_House1_Text_Cubone
	waitmoncry
	release
	end

LavenderTown_House1_Text_Cubone::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Cubone:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Kyarugoo!$"

LavenderTown_House1_Text_RocketsKilledCubonesMother::
	.string "Those horrible ROCKETS!\n"
	.string "They deserve no mercy!\p"
	.string "That poor Cubone's mother…\p"
	.string "It was killed trying to escape from\n"
	.string "Team Rocket.$"

LavenderTown_House1_Text_TowerIsCalmAgain::
	.string "Pokémon Tower feels peaceful again.\p"
	.string "Someone must have soothed the\n"
	.string "restless spirits up there!$"

LavenderTown_House1_Text_GhostOfPokemonTowerIsGone::
	.string "The spirits in Pokémon Tower still\n"
	.string "can't rest, they say.\p"
	.string "Even the CHANNELERS who went up to\n"
	.string "calm them haven't come back down…$"

