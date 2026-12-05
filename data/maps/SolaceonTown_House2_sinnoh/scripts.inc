SolaceonTown_House2_sinnoh_MapScripts::
	.byte 0


SolaceonTown_House2_EventScript_PtNpc1::
	msgbox SolaceonTown_House2_Text_PtNpc1, MSGBOX_NPC
	end

SolaceonTown_House2_Text_PtNpc1::
	.string "Do you know your Pokémon's nature?\p"
	.string "Did you know that a Pokémon's nature\n"
	.string "determines how it will grow?$"

SolaceonTown_House2_EventScript_PtNpc2::
	lock
	faceplayer
	msgbox SolaceonTown_House2_Text_PtNpc2_0, MSGBOX_DEFAULT
	release
	end

SolaceonTown_House2_Text_PtNpc2_0::
	.string "This area had many Pokémon from the\n"
	.string "olden days.\p"
	.string "They say there were big Pokémon\n"
	.string "ranches 'round these parts.$"
