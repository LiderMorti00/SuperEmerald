SolaceonTown_Mart_sinnoh_MapScripts::
	.byte 0


SolaceonTown_Mart_EventScript_PtNpc1::
	lock
	faceplayer
	msgbox SolaceonTown_Mart_Text_PtNpc1_0, MSGBOX_DEFAULT
	release
	end

SolaceonTown_Mart_Text_PtNpc1_0::
	.string "I'm off to the Pokémon Center.\p"
	.string "I need to get my team ready\n"
	.string "before exploring the ruins.$"

SolaceonTown_Mart_EventScript_PtNpc2::
	lock
	faceplayer
	msgbox SolaceonTown_Mart_Text_PtNpc2_0, MSGBOX_DEFAULT
	release
	end

SolaceonTown_Mart_Text_PtNpc2_0::
	.string "If you're not totally happy with REPEL,\n"
	.string "consider moving up to a SUPER REPEL.$"
