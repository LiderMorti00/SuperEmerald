EcruteakCity_hns_MapScripts::
	.byte 0

EcruteakCity_EventScript_Lass::
	lock
	faceplayer
	msgbox EcruteakCity_Text_Lass1, MSGBOX_DEFAULT
	closemessage
	release
	end

EcruteakCity_Text_Lass1::
	.string "I'm going to practice at the DANCE\n"
	.string "THEATER. Care to join me?$"

EcruteakCity_EventScript_SageRight::
	lock
	faceplayer
	msgbox EcruteakCity_Text_Gramps2, MSGBOX_DEFAULT
	closemessage
	release
	end

EcruteakCity_Text_Gramps2::
	.string "Have you seen the Kimono Girls dance?\p"
	.string "Watch their feet when the music slows.\n"
	.string "All five turn as one!$"

EcruteakCity_EventScript_Gramps::
	lock
	faceplayer
	msgbox EcruteakCity_Text_Gramps1, MSGBOX_DEFAULT
	closemessage
	release
	end

EcruteakCity_Text_Gramps1::
	.string "Ecruteak used to have two towers:\n"
	.string "One each in the east and west.$"

EcruteakCity_EventScript_SageTower::
	lock
	faceplayer
	msgbox EcruteakCity_Text_Gramps3, MSGBOX_DEFAULT
	closemessage
	release
	end

EcruteakCity_Text_Gramps3::
	.string "In the distant past…\p"
	.string "This tower burned in a fire. Three\n"
	.string "nameless Pokémon perished in it.\p"
	.string "A rainbow-colored Pokémon descended\n"
	.string "from the sky and resurrected them…\p"
	.string "It's a legend that has been passed\n"
	.string "down by Ecruteak Gym leaders.\p"
	.string "Me?\p"
	.string "I was a trainer way back when.\n"
	.string "Hohoho!$"

EcruteakCity_EventScrip_Man::
	lock
	faceplayer
	goto_if_set FLAG_AMPHAROS_HEALED, EcruteakCity_EventScrip_Man2
	msgbox EcruteakCity_Text_Fisher, MSGBOX_DEFAULT
	closemessage
	release
	end

EcruteakCity_Text_Fisher::
	.string "I heard a rumor about Olivine\n"
	.string "LIGHTHOUSE.\p"
	.string "The Pokémon that serves as the\n"
	.string "beacon fell ill. Sounds like they\l"
	.string "are in trouble.$"

EcruteakCity_EventScrip_Man2::
	msgbox EcruteakCity_Text_Fisher_JasmineReturned, MSGBOX_DEFAULT
	closemessage
	release
	end

EcruteakCity_Text_Fisher_JasmineReturned::
	.string "The Pokémon at Olivine Lighthouse\n"
	.string "has been cured.\p"
	.string "Boats can safely sail out to sea at\n"
	.string "night again.$"

EcruteakCity_EventScript_Girl::
	lock
	faceplayer
	goto_if_set FLAG_SE_BEASTS_RELEASED, EcruteakCity_EventScript_Girl2
	msgbox EcruteakCity_Text_Lass2, MSGBOX_DEFAULT
	closemessage
	release
	end

EcruteakCity_Text_Lass2::
	.string "The tower that used to be here…\p"
	.string "My grandma told me it used to be\n"
	.string "much taller.\p"
	.string "I hear there are ghosts in it now.$"

EcruteakCity_EventScript_Girl2::
	msgbox EcruteakCity_Text_Lass2_ReleasedBeasts, MSGBOX_DEFAULT
	closemessage
	release
	end

EcruteakCity_Text_Lass2_ReleasedBeasts::
	.string "Three big Pokémon ran off in different\n"
	.string "directions. What were they?$"

EcruteakCity_EventScript_Item_RareCandy::
	finditem ITEM_RARE_CANDY
	end

EcruteakCity_EventScript_Vulpix::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_VULPIX, CRY_MODE_NORMAL
	msgbox EcruteakCity_Text_Vulpix, MSGBOX_DEFAULT
	waitmoncry
	release
	end

EcruteakCity_Text_Vulpix::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Vulpix:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Vullll Pix!$"

EcruteakCity_EventScript_Eevee::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_EEVEE, CRY_MODE_NORMAL
	msgbox EcruteakCity_Text_Eevee, MSGBOX_DEFAULT
	waitmoncry
	release
	end

EcruteakCity_Text_Eevee::
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Eevee:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Veee!$"

EcruteakCity_EventScript_Youngster::
	lock
	faceplayer
	msgbox EcruteakCity_Text_Youngster, MSGBOX_DEFAULT
	closemessage
	release
	end

EcruteakCity_Text_Youngster::
	.string "My grandpa saw a red Gyarados at the\n"
	.string "Lake of Rage. Imagine seeing that!$"

EcruteakCity_EventScript_GymSign::
	lock
	msgbox EcruteakCity_Text_GymSign, MSGBOX_SIGN
	closemessage
	release
	end

EcruteakCity_Text_GymSign::
	.string "Ecruteak City POKéMON GYM\n"
	.string "Leader: Morty\p"
	.string "The Mystic Seer of the Future$"

EcruteakCity_EventScript_TheaterSign::
	lock
	msgbox EcruteakCity_Text_DanceTheaterSign, MSGBOX_SIGN
	closemessage
	release
	end	

EcruteakCity_Text_DanceTheaterSign::
	.string "Ecruteak DANCE THEATER$"

EcruteakCity_EventScript_OfficeSign::
	lock
	msgbox EcruteakCity_Text_OfficeSign, MSGBOX_SIGN
	closemessage
	release
	end	

EcruteakCity_Text_OfficeSign::
	.string "Barrier Station to Tin Tower\p"
	.string "No Trespassing by the Unworthy.$"

EcruteakCity_EventScript_BurnedSign::
	lock
	msgbox EcruteakCity_Text_BurnedTowerSign, MSGBOX_SIGN
	closemessage
	release
	end	

EcruteakCity_Text_BurnedTowerSign::
	.string "Burned Tower\p"
	.string "It was destroyed by a mysterious\n"
	.string "fire.\p"
	.string "Please stay away, as it is unsafe.$"

EcruteakCity_EventScript_CitySign::
	lock
	msgbox EcruteakCity_Text_Sign, MSGBOX_SIGN
	closemessage
	release
	end	

EcruteakCity_Text_Sign::
	.string "Ecruteak City\n"
	.string "A Historical City\p"
	.string "Where the Past Meets the PRESENT$"
