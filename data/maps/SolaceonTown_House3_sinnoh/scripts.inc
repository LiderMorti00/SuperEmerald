SolaceonTown_House3_sinnoh_MapScripts::
	.byte 0


SolaceonTown_House3_EventScript_PtNpc1::
	lock
	faceplayer
	msgbox SolaceonTown_House3_Text_PtNpc1_0, MSGBOX_DEFAULT
	release
	end

SolaceonTown_House3_Text_PtNpc1_0::
	.string "Every so often, an egg will be found at\n"
	.string "the Pokémon Day Care.\p"
	.string "And they're found without anyone\n"
	.string "knowing how they got there.\p"
	.string "It's an enduring mystery. Is someone\n"
	.string "leaving them there?$"

SolaceonTown_House3_EventScript_PtNpc2::
	lock
	faceplayer
	msgbox SolaceonTown_House3_Text_PtNpc2_0, MSGBOX_DEFAULT
	release
	end

SolaceonTown_House3_Text_PtNpc2_0::
	.string "They say no one has ever seen a\n"
	.string "Pokémon actually lay an egg.\p"
	.string "So, it hasn't been proven that Pokémon\n"
	.string "actually lay eggs.$"
