@ Super Emerald: AZ and his Eternal Floette. After the Hall of Fame, AZ waits in Sootopolis City
@ by the Pokémon Center. His Floette has wandered off to the flowers by House 7; once the player
@ finds it, AZ entrusts it to the player. Its Floettite is hidden in the Safari Zone.

SE_EventScript_AZ::
	lock
	faceplayer
	textcolor NPC_TEXT_COLOR_MALE
	goto_if_set FLAG_SE_AZ_FLOETTE_GIVEN, SE_EventScript_AZAfter
	goto_if_set FLAG_SE_AZ_FLOETTE_FOUND, SE_EventScript_AZReunion
	goto_if_set FLAG_SE_AZ_ASKED, SE_EventScript_AZWaiting
	msgbox SE_Text_AZIntro
	setflag FLAG_SE_AZ_ASKED
	release
	end

SE_EventScript_AZWaiting::
	msgbox SE_Text_AZWaiting
	release
	end

SE_EventScript_AZFloette::
	lock
	faceplayer
	playmoncry SPECIES_FLOETTE_ETERNAL, CRY_MODE_NORMAL
	msgbox SE_Text_AZFloetteFound
	waitmoncry
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject VAR_LAST_TALKED
	setflag FLAG_SE_AZ_FLOETTE_FOUND
	fadescreen FADE_FROM_BLACK
	msgbox SE_Text_AZFloetteFlewOff
	release
	end

SE_EventScript_AZReunion::
	msgbox SE_Text_AZReunion
SE_EventScript_AZGive::
	givemon SPECIES_FLOETTE_ETERNAL, 70, move1=MOVE_LIGHT_OF_RUIN, move2=MOVE_MOONBLAST, move3=MOVE_PSYCHIC, move4=MOVE_SYNTHESIS
	goto_if_eq VAR_RESULT, MON_CANT_GIVE, SE_EventScript_AZNoRoom
	bufferspeciesname STR_VAR_1, SPECIES_FLOETTE
	playfanfare MUS_OBTAIN_ITEM
	message SE_Text_AZReceivedFloette
	waitmessage
	waitfanfare
	call_if_eq VAR_RESULT, MON_GIVEN_TO_PC, Common_EventScript_TransferredToPC
	setflag FLAG_SE_AZ_FLOETTE_GIVEN
	msgbox SE_Text_AZAfterGift
	release
	end

SE_EventScript_AZNoRoom::
	msgbox SE_Text_AZNoRoom
	release
	end

SE_EventScript_AZAfter::
	msgbox SE_Text_AZAfter
	release
	end

SE_Text_AZIntro:
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}AZ:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} …You are the Trainer who\n"
	.string "calmed the ancient Pokémon here.\p"
	.string "I am called AZ. Three thousand\n"
	.string "years ago, I lost a dear friend.\p"
	.string "A Floette. I gave it eternal life,\n"
	.string "and we were apart for so long…\p"
	.string "At last we are together again.\n"
	.string "But today, in this city, it\l"
	.string "wandered off and has not returned.\p"
	.string "It has always loved flowers.\n"
	.string "Would you look for it for me?$"

SE_Text_AZWaiting:
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}AZ:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} My Floette loves flowers.\n"
	.string "Perhaps it is somewhere in the\l"
	.string "west of the city…$"

SE_Text_AZFloetteFound:
	.string "It's a Floette holding a black\n"
	.string "flower. It looks at you…\p"
	.string "It seems to be looking for\n"
	.string "someone.$"

SE_Text_AZFloetteFlewOff:
	.string "Floette flew off toward the\n"
	.string "Pokémon Center!$"

SE_Text_AZReunion:
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}AZ:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Floette came back to me.\n"
	.string "Thank you, Trainer.\p"
	.string "…It keeps looking at you. I think\n"
	.string "it wants to see the world with you.\p"
	.string "For three thousand years I could\n"
	.string "not give it a world without war.\p"
	.string "You can. Please, take my Floette\n"
	.string "with you.$"

SE_Text_AZReceivedFloette:
	.string "{PLAYER} received AZ's {STR_VAR_1}!$"

SE_Text_AZAfterGift:
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}AZ:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Long ago, my Floette could\n"
	.string "Mega Evolve with a Floettite.\p"
	.string "I hear such a stone lies hidden\n"
	.string "in the Safari Zone of this region.\p"
	.string "Take good care of it.$"

SE_Text_AZNoRoom:
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}AZ:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Your party and your boxes\n"
	.string "are full. Come back when you\l"
	.string "have room for it.$"

SE_Text_AZAfter:
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}AZ:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} I will travel the world, as\n"
	.string "my Floette does with you.\p"
	.string "Thank you, Trainer.$"
