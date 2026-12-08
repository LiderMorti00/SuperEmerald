SaffronCity_CopycatsHouse_2F_Frlg_MapScripts::
	.byte 0

SaffronCity_CopycatsHouse_2F_EventScript_Doduo::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_DODUO, CRY_MODE_NORMAL
	msgbox SaffronCity_CopycatsHouse_2F_Text_Doduo
	waitmoncry
	release
	end

SaffronCity_CopycatsHouse_2F_EventScript_Doll::
	lock
	msgbox SaffronCity_CopycatsHouse_2F_Text_RareMonOnlyDoll
	release
	end

SaffronCity_CopycatsHouse_2F_EventScript_Copycat::
	se_tutor_met 15 @ SE_TUTOR_* id: the summary screen can use this tutor now
	lock
	faceplayer
	checkitem ITEM_POKE_DOLL
	goto_if_eq VAR_RESULT, TRUE, EventScript_MimicTutor
	checkplayergender
	call_if_eq VAR_RESULT, MALE, SaffronCity_CopycatsHouse_2F_EventScript_MimicPlayerMale
	call_if_eq VAR_RESULT, FEMALE, SaffronCity_CopycatsHouse_2F_EventScript_MimicPlayerFemale
	release
	end

SaffronCity_CopycatsHouse_2F_EventScript_MimicPlayerMale::
	msgbox SaffronCity_CopycatsHouse_2F_Text_MimickingFavoriteHobbyMale
	return

SaffronCity_CopycatsHouse_2F_EventScript_MimicPlayerFemale::
	msgbox SaffronCity_CopycatsHouse_2F_Text_MimickingFavoriteHobbyFemale
	return

SaffronCity_CopycatsHouse_2F_EventScript_Computer::
	msgbox SaffronCity_CopycatsHouse_2F_Text_MySecrets, MSGBOX_SIGN
	end

SaffronCity_CopycatsHouse_2F_EventScript_Game::
	msgbox SaffronCity_CopycatsHouse_2F_Text_MarioWearingABucket, MSGBOX_SIGN
	end

SaffronCity_CopycatsHouse_2F_Text_MimickingFavoriteHobbyMale::
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}{PLAYER}:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Hi!\n"
	.string "Do you like Pokémon?\p"
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}{PLAYER}:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Uh, no, I just asked you.\p"
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}{PLAYER}:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Huh?\n"
	.string "You're strange!\p"
	.string "{TEXT_COLORS GREEN LIGHT_GREEN WHITE}Copycat:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Hmm? Quit mimicking?\n"
	.string "But, that's my favorite hobby!$"

SaffronCity_CopycatsHouse_2F_Text_MimickingFavoriteHobbyFemale::
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}{PLAYER}:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Hi.\n"
	.string "You must like Pokémon.\p"
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}{PLAYER}:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} No, not me.\n"
	.string "I asked you.\p"
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}{PLAYER}:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Pardon?\n"
	.string "You're weird!\l"
	.string " \l"
	.string "{TEXT_COLORS GREEN LIGHT_GREEN WHITE}Copycat:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Hmm? Quit mimicking?\l"
	.string "But that's my favorite hobby!$"

Text_MimicTeach::
	.string "Oh wow!\n"
	.string "A POKé DOLL!\p"
	.string "For me?\n"
	.string "Thank you!\p"
	.string "You know what?\n"
	.string "I can teach the move MIMIC.$"

Text_MimicDeclined::
	.string "Don't you like MIMIC?$"

Text_MimicWhichMon::
	.string "I really love MIMIC!\n"
	.string "Who's going to learn it?$"

Text_MimicTaughtMale::
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}{PLAYER}:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Hi!\n"
	.string "Thanks for earlier!\p"
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}{PLAYER}:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Pardon?\p"
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}{PLAYER}:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Is it that fun to mimic my\n"
	.string "every move?\p"
	.string "{TEXT_COLORS GREEN LIGHT_GREEN WHITE}Copycat:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} You bet!\n"
	.string "It's a scream!$"

Text_MimicTaughtFemale::
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}{PLAYER}:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Hi!\n"
	.string "Thanks for what you did for us.\p"
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}{PLAYER}:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Pardon?\p"
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}{PLAYER}:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Is it really that fun to\n"
	.string "copy what I say and do?\p"
	.string "{TEXT_COLORS GREEN LIGHT_GREEN WHITE}Copycat:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} You bet!\n"
	.string "It's a scream!$"

SaffronCity_CopycatsHouse_2F_Text_Doduo::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Doduo:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Giiih!\p"
	.string "PRETTY MIRROR LOOK AT ME,\n"
	.string "SEE HOW PRETTY I CAN BE?$"

SaffronCity_CopycatsHouse_2F_Text_RareMonOnlyDoll::
	.string "This is a rare Pokémon!\n"
	.string "Huh? It's only a doll!$"

SaffronCity_CopycatsHouse_2F_Text_MarioWearingABucket::
	.string "A game with Mario wearing a bucket\n"
	.string "on his head!$"

SaffronCity_CopycatsHouse_2F_Text_MySecrets::
	.string "…\p"
	.string "My Secrets!\p"
	.string "Skill: Mimicry!\n"
	.string "Hobby: Collecting dolls!\l"
	.string "Favorite POKéMON: Clefairy!$"

