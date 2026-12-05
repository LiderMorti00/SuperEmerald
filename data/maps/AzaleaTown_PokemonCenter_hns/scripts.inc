AzaleaTown_PokemonCenter_hns_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, AzaleaTown_PokemonCenter_hns_OnTransition
	.byte 0

AzaleaTown_PokemonCenter_hns_OnTransition:
	setrespawn HEAL_LOCATION_AZALEA_TOWN_HNS
	end


AzaleaPokeCenter_EventScript_PokefanF::
	lock
	faceplayer
	msgbox AzaleaPokecenter_Text_PokefanF, MSGBOX_DEFAULT
	closemessage
	release
	end

AzaleaPokecenter_Text_PokefanF::
	.string "Do you know about berries?\p"
	.string "Crack one open, hollow it out and\n"
	.string "fit it with a special device.\p"
	.string "Then you can catch Pokémon with it.\p"
	.string "Before Poké Balls were invented,\n"
	.string "everyone used berries.$"

AzaleaPokeCenter_EventScript_Fisher::
	lock
	faceplayer
	msgbox AzaleaPokecenter_Text_FishingGuru, MSGBOX_DEFAULT
	closemessage
	release
	end

AzaleaPokecenter_Text_FishingGuru::
	.string "Bill's PC can store up to 30\n"
	.string "Pokémon per BOX.$"

AzaleaPokeCenter_EventScript_Gentleman::
	lock
	faceplayer
	msgbox AzaleaPokecenter_Text_Gentleman, MSGBOX_DEFAULT
	closemessage
	release
	end

AzaleaPokecenter_Text_Gentleman::
	.string "Do your Pokémon know HM moves?\p"
	.string "Those moves can be used even if\n"
	.string "your Pokémon has fainted.$"
