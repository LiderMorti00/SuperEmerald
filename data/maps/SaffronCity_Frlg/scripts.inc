SaffronCity_Frlg_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, SaffronCity_OnTransition
	.byte 0

SaffronCity_OnTransition::
	setworldmapflag FLAG_WORLD_MAP_SAFFRON_CITY
	end

@ Super Emerald: HGSS look, texts from Pokemon Heart & Soul (tools/sfr/hns/import_kanto_hgss.py)

SE_KH_SaffronCity_Frlg_Lass1A::
	msgbox SE_KH_SaffronCity_Frlg_Lass1A_Text, MSGBOX_NPC
	end

SE_KH_SaffronCity_Frlg_Lass1A_Text:
	.string "The COPYCAT girl loves POKé DOLLS.\p"
	.string "She says her favorite one is\n"
	.string "Clefairy.$"

SE_KH_SaffronCity_Frlg_Lass2::
	msgbox SE_KH_SaffronCity_Frlg_Lass2_Text, MSGBOX_NPC
	end

SE_KH_SaffronCity_Frlg_Lass2_Text:
	.string "Our city was featured on a radio\n"
	.string "program.\p"
	.string "It's nice to hear praise for your\n"
	.string "city, but it's a bit embarrassing\l"
	.string "too.$"

SE_KH_SaffronCity_Frlg_Youngster2::
	msgbox SE_KH_SaffronCity_Frlg_Youngster2_Text, MSGBOX_NPC
	end

SE_KH_SaffronCity_Frlg_Youngster2_Text:
	.string "There's a Fighting Dojo right next\n"
	.string "to the gym.\p"
	.string "Trainers gather there from all\n"
	.string "over the place.$"

SE_KH_SaffronCity_Frlg_PokefanM::
	msgbox SE_KH_SaffronCity_Frlg_PokefanM_Text, MSGBOX_NPC
	end

SE_KH_SaffronCity_Frlg_PokefanM_Text:
	.string "You came over from Johto?\p"
	.string "You can zip back there by hopping\n"
	.string "on the Magnet Train.$"

SE_KH_SaffronCity_Frlg_CooltrainerF::
	msgbox SE_KH_SaffronCity_Frlg_CooltrainerF_Text, MSGBOX_NPC
	end

SE_KH_SaffronCity_Frlg_CooltrainerF_Text:
	.string "This is Silph Co., famous for\n"
	.string "Pokémon merchandise.\p"
	.string "In the past, Team Rocket wanted\n"
	.string "the company because of that.$"

SE_KH_SaffronCity_Frlg_Youngster1::
	msgbox SE_KH_SaffronCity_Frlg_Youngster1_Text, MSGBOX_NPC
	end

SE_KH_SaffronCity_Frlg_Youngster1_Text:
	.string "Going into an alley for the first\n"
	.string "time makes me sorta anxious.$"

SE_KH_SaffronCity_Frlg_Fisher::
	msgbox SE_KH_SaffronCity_Frlg_Fisher_Text, MSGBOX_NPC
	end

SE_KH_SaffronCity_Frlg_Fisher_Text:
	.string "Chew… Chew…\p"
	.string "I hear a powerful ELECTRIC Pokémon\n"
	.string "nests at the Power Plant.\p"
	.string "Chew… Chew… Haaah, I'm full!$"

SE_KH_SaffronCity_Frlg_CooltrainerM::
	msgbox SE_KH_SaffronCity_Frlg_CooltrainerM_Text, MSGBOX_NPC
	end

SE_KH_SaffronCity_Frlg_CooltrainerM_Text:
	.string "I went to the gym, raring for\n"
	.string "battles against trainers…\p"
	.string "It turns out, I stumbled into the\n"
	.string "Fighting Dojo next door.\p"
	.string "Boy, I was pretty embarrassed.$"

SE_KH_SaffronCity_Frlg_Elli::
	msgbox SE_KH_SaffronCity_Frlg_Elli_Text, MSGBOX_NPC
	end

SE_KH_SaffronCity_Frlg_Elli_Text:
	.string "I love Vulpix! :D$"

SE_KH_SaffronCity_Frlg_Vulpix::
	msgbox SE_KH_SaffronCity_Frlg_Vulpix_Text, MSGBOX_NPC
	end

SE_KH_SaffronCity_Frlg_Vulpix_Text:
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Vulpix:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Vullll Pix!$"

SE_KH_SaffronCity_Frlg_MagnetTrainSign::
	msgbox SE_KH_SaffronCity_Frlg_MagnetTrainSign_Text, MSGBOX_SIGN
	end

SE_KH_SaffronCity_Frlg_MagnetTrainSign_Text:
	.string "Saffron City\n"
	.string "Magnet Train STATION$"

SE_KH_SaffronCity_Frlg_MrPsychicSign::
	msgbox SE_KH_SaffronCity_Frlg_MrPsychicSign_Text, MSGBOX_SIGN
	end

SE_KH_SaffronCity_Frlg_MrPsychicSign_Text:
	.string "Mr. Psychic's\n"
	.string "HOUSE$"

SE_KH_SaffronCity_Frlg_SilphCoSign::
	msgbox SE_KH_SaffronCity_Frlg_SilphCoSign_Text, MSGBOX_SIGN
	end

SE_KH_SaffronCity_Frlg_SilphCoSign_Text:
	.string "Silph Co. Office BUILDING$"

SE_KH_SaffronCity_Frlg_DojoSign::
	msgbox SE_KH_SaffronCity_Frlg_DojoSign_Text, MSGBOX_SIGN
	end

SE_KH_SaffronCity_Frlg_DojoSign_Text:
	.string "Fighting Dojo$"

SE_KH_SaffronCity_Frlg_GymSign::
	msgbox SE_KH_SaffronCity_Frlg_GymSign_Text, MSGBOX_SIGN
	end

SE_KH_SaffronCity_Frlg_GymSign_Text:
	.string "Saffron City POKéMON GYM\n"
	.string "Leader: Sabrina\l"
	.string "The Master of PSYCHIC POKéMON!$"

SE_KH_SaffronCity_Frlg_CitySign::
	msgbox SE_KH_SaffronCity_Frlg_CitySign_Text, MSGBOX_SIGN
	end

SE_KH_SaffronCity_Frlg_CitySign_Text:
	.string "Saffron City\n"
	.string "Shining, Golden Land of Commerce$"

