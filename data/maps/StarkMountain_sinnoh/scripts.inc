StarkMountain_sinnoh_MapScripts::
	.byte 0

StarkMountain_EventScript_Darien::
	trainerbattle_single TRAINER_FERNANDO_1_SINNOH, StarkMountain_Text_DarienIntro, StarkMountain_Text_DarienDefeat
	msgbox StarkMountain_Text_DarienPost, MSGBOX_AUTOCLOSE
	end

StarkMountain_Text_DarienPost::
	.string "I failed my Pokémon! I wasn't prepared\n"
	.string "enough to lead it!\p"
	.string "I don't ever want my precious Pokémon\n"
	.string "to be humiliated again!$"

StarkMountain_Text_DarienDefeat::
	.string "Arrrgh! My Pokémon…$"

StarkMountain_Text_DarienIntro::
	.string "My Pokémon and I seek only victory!$"

