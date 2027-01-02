GreatMarsh_sinnoh_MapScripts::
	.byte 0


GreatMarsh_EventScript_PtNpc1::
	lock
	faceplayer
	msgbox GreatMarsh_Text_PtNpc1_0, MSGBOX_DEFAULT
	release
	end

GreatMarsh_Text_PtNpc1_0::
	.string "Ask the attendant at the entrance\n"
	.string "about the Safari Game.\p"
	.string "You can look through the binoculars\n"
	.string "to see a Pokémon you may find here.$"

GreatMarsh_EventScript_PtNpc2::
	lock
	faceplayer
	msgbox GreatMarsh_Text_PtNpc2_0, MSGBOX_DEFAULT
	release
	end

GreatMarsh_Text_PtNpc2_0::
	.string "The Pokémon you see here are\n"
	.string "different from day to day. Don't you\l"
	.string "think so?$"

GreatMarsh_EventScript_PtNpc3::
	lock
	faceplayer
	msgbox GreatMarsh_Text_PtNpc3_0, MSGBOX_DEFAULT
	release
	end

GreatMarsh_Text_PtNpc3_0::
	.string "You can offer a Pokéblock or get\n"
	.string "closer to a wild Pokémon.\p"
	.string "Getting closer may make catching it\n"
	.string "easier, but it might run away!$"

GreatMarsh_EventScript_PtNpc4::
	lock
	faceplayer
	msgbox GreatMarsh_Text_PtNpc4_0, MSGBOX_DEFAULT
	release
	end

GreatMarsh_Text_PtNpc4_0::
	.string "When you're walking on boggy parts,\n"
	.string "sometimes you get sucked down.\p"
	.string "Pokémon may appear while you're\n"
	.string "struggling to get out, too.$"

GreatMarsh_EventScript_PtNpc5::
	lock
	faceplayer
	msgbox GreatMarsh_Text_PtNpc5_0, MSGBOX_DEFAULT
	release
	end

GreatMarsh_Text_PtNpc5_0::
	.string "If you're thinking about going deep\n"
	.string "into the marsh, watch your step count.\p"
	.string "The Safari Game ends when you run\n"
	.string "out of steps.$"

GreatMarsh_EventScript_PtNpc6::
	msgbox GreatMarsh_Text_PtNpc6, MSGBOX_NPC
	end

GreatMarsh_Text_PtNpc6::
	.string "Do those Shards turn into something\n"
	.string "good if you collect them?\p"
	.string "I'll try finding more tomorrow.$"
