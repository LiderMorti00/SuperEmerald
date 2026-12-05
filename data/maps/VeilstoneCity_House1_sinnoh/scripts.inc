VeilstoneCity_House1_sinnoh_MapScripts::
	.byte 0


VeilstoneCity_House1_EventScript_PtNpc1::
	lock
	faceplayer
	msgbox VeilstoneCity_House1_Text_PtNpc1_0, MSGBOX_DEFAULT
	release
	end

VeilstoneCity_House1_Text_PtNpc1_0::
	.string "A myth says that Mt. Coronet parted\n"
	.string "Sinnoh into halves.\p"
	.string "Seeing the Pokémon Shellos makes me\n"
	.string "think maybe the myth is real.$"

VeilstoneCity_House1_EventScript_PtNpc2::
	lock
	faceplayer
	msgbox VeilstoneCity_House1_Text_PtNpc2_0, MSGBOX_DEFAULT
	release
	end

VeilstoneCity_House1_Text_PtNpc2_0::
	.string "If there are people who desire to see\n"
	.string "them, Pokémon will appear in\p"
	.string "many different guises.$"

VeilstoneCity_House1_EventScript_PtNpc3::
	lock
	faceplayer
	playmoncry SPECIES_BUNEARY, CRY_MODE_NORMAL
	msgbox VeilstoneCity_House1_Text_PtNpc3_0, MSGBOX_DEFAULT
	release
	end

VeilstoneCity_House1_Text_PtNpc3_0::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Buneary:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Nii nii!$"
