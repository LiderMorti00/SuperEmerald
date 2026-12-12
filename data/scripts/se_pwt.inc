@ Super Emerald: Pokemon World Tournament (Johto, Route 40).
@ The PWT maps have their own copies of the Battle Dome scripts (data/maps/PokemonWorldTournament*);
@ the C side knows it's the PWT by the map the player is on (SE_IsPwt).
@ See src/se_pwt.c.

@ The save holds the Dome records of one facility at a time; the other's are kept in vars
@ (see SE_SwapDomeData). PWT lobby: PWT records. Hoenn's Dome lobby and the PWT outside: Hoenn's.
SE_Pwt_UsePwtRecords::
	special SE_EnterPwt
	end

SE_Dome_UseHoennRecords::
	special SE_LeavePwt
	end

@ Lobby: choose the cup instead of the level mode (always level 50)
SE_Pwt_ChooseCup::
	message SE_Text_PwtWhichCup
	waitmessage
	dynmultipush SE_Text_CupKanto, SE_PWT_CUP_KANTO
	dynmultipush SE_Text_CupJohto, SE_PWT_CUP_JOHTO
	dynmultipush SE_Text_CupHoenn, SE_PWT_CUP_HOENN
	dynmultipush SE_Text_CupSinnoh, SE_PWT_CUP_SINNOH
	dynmultipush SE_Text_CupKalos, SE_PWT_CUP_KALOS
	dynmultipush SE_Text_CupGalar, SE_PWT_CUP_GALAR
	dynmultipush SE_Text_CupPaldea, SE_PWT_CUP_PALDEA
	special SE_PwtAlolaCupOpen
	call_if_eq VAR_RESULT, TRUE, SE_Pwt_PushAlolaCup
	dynmultipush SE_Text_CupChampions, SE_PWT_CUP_CHAMPIONS
	dynmultipush SE_Text_CupWorld, SE_PWT_CUP_WORLD
	dynmultipush gText_Cancel, SE_PWT_CUPS_COUNT
	dynmultistack 0, 0, FALSE, 5, FALSE, 0, DYN_MULTICHOICE_CB_NONE
	goto_if_ge VAR_RESULT, SE_PWT_CUPS_COUNT, PokemonWorldTournamentLobby_EventScript_CancelChallenge
	copyvar VAR_SE_PWT_CUP, VAR_RESULT
	special SE_PwtCupHasEnoughTrainers
	goto_if_eq VAR_RESULT, FALSE, SE_Pwt_CupNotEnoughTrainers
	special SE_PwtBufferCupName
	msgbox SE_Text_PwtCupChosen, MSGBOX_DEFAULT
	goto SE_Pwt_ChooseFormat

@ The format (rules for Mega Evolution, Z-Moves and Dynamax), apart from the cup's roster.
@ The summary of cup, format and requirements comes before the party is entered.
SE_Pwt_ChooseFormat::
	message SE_Text_PwtWhichFormat
	waitmessage
	dynmultipush SE_Text_FormatStandard, SE_PWT_FORMAT_STANDARD
	dynmultipush SE_Text_FormatTactical, SE_PWT_FORMAT_TACTICAL
	dynmultipush SE_Text_FormatFree, SE_PWT_FORMAT_FREE
	dynmultipush SE_Text_FormatRules, SE_PWT_FORMATS_COUNT
	dynmultipush gText_Cancel, SE_PWT_FORMATS_COUNT + 1
	dynmultistack 0, 0, FALSE, 5, FALSE, 0, DYN_MULTICHOICE_CB_NONE
	goto_if_eq VAR_RESULT, SE_PWT_FORMATS_COUNT, SE_Pwt_ExplainFormats
	goto_if_gt VAR_RESULT, SE_PWT_FORMATS_COUNT, PokemonWorldTournamentLobby_EventScript_CancelChallenge
	copyvar VAR_SE_PWT_FORMAT, VAR_RESULT
	special SE_PwtBufferCupName
	special SE_PwtBufferFormatInfo
	copyvar VAR_0x8004, VAR_RESULT
	call_if_eq VAR_SE_PWT_FORMAT, SE_PWT_FORMAT_STANDARD, SE_Pwt_SummaryStandard
	call_if_eq VAR_SE_PWT_FORMAT, SE_PWT_FORMAT_TACTICAL, SE_Pwt_SummaryTactical
	call_if_eq VAR_SE_PWT_FORMAT, SE_PWT_FORMAT_FREE, SE_Pwt_SummaryFree
	call_if_ne VAR_0x8004, 0, SE_Pwt_SummaryMissing
	msgbox SE_Text_PwtConfirmFormat, MSGBOX_YESNO
	goto_if_ne VAR_RESULT, YES, SE_Pwt_ChooseFormat
	setvar VAR_RESULT, FRONTIER_LVL_50
	goto PokemonWorldTournamentLobby_EventScript_CheckEligible

SE_Pwt_ExplainFormats:
	msgbox SE_Text_PwtExplainFormats, MSGBOX_DEFAULT
	goto SE_Pwt_ChooseFormat

SE_Pwt_SummaryStandard:
	msgbox SE_Text_PwtSummaryStandard, MSGBOX_DEFAULT
	return

SE_Pwt_SummaryTactical:
	msgbox SE_Text_PwtSummaryTactical, MSGBOX_DEFAULT
	return

SE_Pwt_SummaryFree:
	msgbox SE_Text_PwtSummaryFree, MSGBOX_DEFAULT
	return

SE_Pwt_SummaryMissing:
	msgbox SE_Text_PwtSummaryMissing, MSGBOX_DEFAULT
	return

SE_Pwt_CupNotEnoughTrainers:
	msgbox SE_Text_PwtCupNotEnoughTrainers, MSGBOX_DEFAULT
	goto PokemonWorldTournamentLobby_EventScript_CancelChallenge

@ First win of each cup: a prize typical of the region
SE_Pwt_GiveCupPrize::
	special SE_PwtGetCupPrize
	goto_if_eq VAR_RESULT, FALSE, SE_Pwt_GiveCupPrizeEnd
	special SE_PwtBufferCupName
	msgbox SE_Text_PwtFirstWinPrize, MSGBOX_DEFAULT
	giveitem VAR_0x8004
	goto_if_eq VAR_RESULT, FALSE, SE_Pwt_GiveCupPrizeBagFull
	special SE_PwtSetCupPrizeReceived
SE_Pwt_GiveCupPrizeEnd:
	return
SE_Pwt_GiveCupPrizeBagFull:
	msgbox SE_Text_PwtPrizeBagFull, MSGBOX_DEFAULT
	return

@ The Alola trials cup opens with Burnet's report on the seven trials
SE_Pwt_PushAlolaCup:
	dynmultipush SE_Text_CupAlola, SE_PWT_CUP_ALOLA
	return

SE_Pwt_ExplainCups::
	msgbox SE_Text_PwtExplainCups, MSGBOX_DEFAULT
	return

SE_Text_CupKanto:
	.string "KANTO LEADERS$"
SE_Text_CupJohto:
	.string "JOHTO LEADERS$"
SE_Text_CupHoenn:
	.string "HOENN LEADERS$"
SE_Text_CupSinnoh:
	.string "SINNOH LEADERS$"
SE_Text_CupKalos:
	.string "KALOS LEADERS$"
SE_Text_CupGalar:
	.string "GALAR LEADERS$"
SE_Text_CupPaldea:
	.string "PALDEA LEADERS$"
SE_Text_CupAlola:
	.string "ALOLA TRIALS$"
SE_Text_CupChampions:
	.string "CHAMPIONS CUP$"
SE_Text_CupWorld:
	.string "WORLD CUP$"

SE_Text_FormatStandard:
	.string "STANDARD$"
SE_Text_FormatTactical:
	.string "TACTICAL$"
SE_Text_FormatFree:
	.string "FREE$"
SE_Text_FormatRules:
	.string "RULES$"

SE_Text_PwtWhichFormat:
	.string "And which rules would you like\n"
	.string "to battle under?$"

SE_Text_PwtExplainFormats:
	.string "STANDARD: The usual rules. Mega\n"
	.string "Evolution and Z-Moves, no Dynamax\l"
	.string "or Terastallization.\p"
	.string "TACTICAL: Mega Evolution, Z-Move,\n"
	.string "Dynamax or Terastallization. Each\l"
	.string "Trainer may use only one of them\l"
	.string "per battle.\p"
	.string "In Double Battles, both your\n"
	.string "Pokémon share that one use.\p"
	.string "FREE: One Mega Evolution, one\n"
	.string "Z-Move, one Dynamax and one\l"
	.string "Terastallization per battle, each\l"
	.string "on a different Pokémon.\p"
	.string "Your opponents follow the same\n"
	.string "rules, and every match starts\l"
	.string "afresh.$"

SE_Text_PwtSummaryStandard:
	.string "{STR_VAR_3}, {STR_VAR_1} rules.\p"
	.string "Mega Evolution and Z-Moves are\n"
	.string "allowed. Dynamax and\l"
	.string "Terastallization are not.$"

SE_Text_PwtSummaryTactical:
	.string "{STR_VAR_3}, {STR_VAR_1} rules.\p"
	.string "One Mega Evolution, Z-Move,\n"
	.string "Dynamax or Terastallization per\l"
	.string "Trainer and battle. Choose wisely!$"

SE_Text_PwtSummaryFree:
	.string "{STR_VAR_3}, {STR_VAR_1} rules.\p"
	.string "One Mega Evolution, one Z-Move,\n"
	.string "one Dynamax and one Terastallization\l"
	.string "per Trainer and battle.$"

SE_Text_PwtSummaryMissing:
	.string "To use them yourself, you'll\n"
	.string "need these:\p"
	.string "{STR_VAR_2}.\p"
	.string "Your opponents can still use them.$"

SE_Text_PwtConfirmFormat:
	.string "Enter with these rules?$"

SE_Text_PwtWhichCup:
	.string "Which tournament would you like\n"
	.string "to enter?$"

SE_Text_PwtCupChosen:
	.string "The {STR_VAR_3}!\p"
	.string "In the Pokémon World Tournament,\n"
	.string "every Pokémon battles at level 50.$"

SE_Text_PwtExplainCups:
	.string "At the Pokémon World Tournament,\n"
	.string "you face the gym leaders, Elite Four\l"
	.string "and champions of every region!\p"
	.string "In the LEADERS CUPS you battle seven\n"
	.string "gym leaders of Kanto, Johto, Hoenn,\l"
	.string "Sinnoh, Kalos, Galar or Paldea.\p"
	.string "Once Burnet files her Sevii report,\n"
	.string "the ALOLA TRIALS CUP opens, with\l"
	.string "captains, a kahuna and Elite Four.\p"
	.string "The CHAMPIONS CUP gathers seven\n"
	.string "champions.\p"
	.string "Win three matches to take one\n"
	.string "of these cups.\p"
	.string "In the WORLD CUP, sixteen trainers\n"
	.string "compete: Gym leaders, Elite Four,\l"
	.string "champions and famous trainers.\p"
	.string "It takes four wins!\p"
	.string "Every Pokémon is set to level 50\n"
	.string "while battling, whatever its level.\p"
	.string "Win the tournament to earn\n"
	.string "battle POINTS!$"

SE_Text_PwtCupNotEnoughTrainers:
	.string "I'm sorry, this tournament can't be\n"
	.string "held: There aren't enough trainers.$"

SE_Text_PwtFirstWinPrize:
	.string "This is your first win in the\n"
	.string "{STR_VAR_3}!\p"
	.string "Please accept this special prize!$"

SE_Text_PwtPrizeBagFull:
	.string "Oh, your Bag is full…\n"
	.string "Win this cup again to get your prize!$"
