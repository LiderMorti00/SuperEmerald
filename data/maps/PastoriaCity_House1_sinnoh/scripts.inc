PastoriaCity_House1_sinnoh_MapScripts::
	.byte 0


PastoriaCity_House1_EventScript_PtNpc1::
	lock
	faceplayer
	msgbox PastoriaCity_House1_Text_PtNpc1_0, MSGBOX_DEFAULT
	release
	end

PastoriaCity_House1_Text_PtNpc1_0::
	.string "The paths in the Great Marsh let\n"
	.string "you explore carefully.\p"
	.string "Please protect the marsh ecosystem.$"

PastoriaCity_House1_EventScript_PtNpc2::
	lock
	faceplayer
	playmoncry SPECIES_PSYDUCK, CRY_MODE_NORMAL
	msgbox PastoriaCity_House1_Text_PtNpc2_0, MSGBOX_DEFAULT
	release
	end

PastoriaCity_House1_Text_PtNpc2_0::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Psyduck:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Gwah?!$"

PastoriaCity_House1_EventScript_PtNpc3::
	lock
	faceplayer
	msgbox PastoriaCity_House1_Text_PtNpc3_0, MSGBOX_DEFAULT
	release
	end

PastoriaCity_House1_Text_PtNpc3_0::
	.string "The Great Marsh is a big place!\p"
	.string "Watch your steps so you don't run\n"
	.string "out before reaching the north.$"
