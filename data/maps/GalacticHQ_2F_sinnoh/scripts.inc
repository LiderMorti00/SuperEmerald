GalacticHQ_2F_sinnoh_MapScripts::
	.byte 0

GalacticHQ_2F_EventScript_PtSign1::
	msgbox GalacticHQ_2F_Text_PtSign1, MSGBOX_SIGN
	end

GalacticHQ_2F_Text_PtSign1::
	.string "It's a bed… Want to take a rest?$"

GalacticHQ_2F_EventScript_PtSign2::
	msgbox GalacticHQ_2F_Text_PtSign2, MSGBOX_SIGN
	end

GalacticHQ_2F_Text_PtSign2::
	.string "TEAM GALACTIC Nap Room\p"
	.string "Ensure the bed is unoccupied before\n"
	.string "getting into it!$"

GalacticHQ_2F_EventScript_PtSign3::
	msgbox GalacticHQ_2F_Text_PtSign3, MSGBOX_SIGN
	end

GalacticHQ_2F_Text_PtSign3::
	.string "TEAM GALACTIC TV Room\p"
	.string "State-of-the-art audio & video\n"
	.string "system for member use only!\p"
	.string "Onward to a new universe! Team\n"
	.string "GALACTIC!$"

GalacticHQ_2F_EventScript_PtSign4::
	msgbox GalacticHQ_2F_Text_PtSign4, MSGBOX_SIGN
	end

GalacticHQ_2F_Text_PtSign4::
	.string "The TEAM GALACTIC credo! Everything\n"
	.string "belongs to TEAM GALACTIC!\p"
	.string "Look beyond the world--space will\n"
	.string "become TEAM GALACTIC's!$"

GalacticHQ_2F_EventScript_PtSign5::
	msgbox GalacticHQ_2F_Text_PtSign5, MSGBOX_SIGN
	end

GalacticHQ_2F_Text_PtSign5::
	.string "There is a notice taped on to the\n"
	.string "refrigerator.\p"
	.string "“Drink all you wish and gain the energy\n"
	.string "to move us forward!”\p"
	.string "The refrigerator is filled with murky,\n"
	.string "sinister drinks and nothing else…$"

GalacticHQ_2F_EventScript_PtSign6::
	msgbox GalacticHQ_2F_Text_PtSign6, MSGBOX_SIGN
	end

GalacticHQ_2F_Text_PtSign6::
	.string "There is a notice tacked on to the\n"
	.string "kitchen sink.\p"
	.string "“Health and prosperity through the\n"
	.string "partaking of favorite foods!”\p"
	.string "Foul, unidentifiable substances are\n"
	.string "caked around the sink…$"

GalacticHQ_2F_EventScript_PtSign7::
	msgbox GalacticHQ_2F_Text_PtSign7, MSGBOX_SIGN
	end

GalacticHQ_2F_Text_PtSign7::
	.string "There is a notice tacked on to the\n"
	.string "kitchen sink.\p"
	.string "“Health and prosperity through the\n"
	.string "partaking of favorite foods!”\p"
	.string "Foul, unidentifiable substances are\n"
	.string "caked around the sink…$"

GalacticHQ_2F_EventScript_PtSign8::
	msgbox GalacticHQ_2F_Text_PtSign8, MSGBOX_SIGN
	end

GalacticHQ_2F_Text_PtSign8::
	.string "It's a bed… Want to take a rest?$"

GalacticHQ_2F_EventScript_PtSign9::
	msgbox GalacticHQ_2F_Text_PtSign9, MSGBOX_SIGN
	end

GalacticHQ_2F_Text_PtSign9::
	.string "It's a bed… Want to take a rest?$"

GalacticHQ_2F_EventScript_PtSign10::
	msgbox GalacticHQ_2F_Text_PtSign10, MSGBOX_SIGN
	end

GalacticHQ_2F_Text_PtSign10::
	.string "It's a bed… Want to take a rest?$"

@ Super Emerald: these stairs are plain floor tiles in the Sinnoh tilesets, so their warps never
@ fired (the upper floors could not be reached or left by them). A trigger on the stairs warps instead.
GalacticHQ_2F_EventScript_SEStairs0::
	warp MAP_GALACTIC_HQ_1F_SINNOH, 3
	waitstate
	end

GalacticHQ_2F_EventScript_SEStairs1::
	warp MAP_GALACTIC_HQ_1F_SINNOH, 5
	waitstate
	end

GalacticHQ_2F_EventScript_SEStairs3::
	warp MAP_GALACTIC_HQ_3F_SINNOH, 0
	waitstate
	end

GalacticHQ_2F_EventScript_SEStairs4::
	warp MAP_GALACTIC_HQ_3F_SINNOH, 1
	waitstate
	end
