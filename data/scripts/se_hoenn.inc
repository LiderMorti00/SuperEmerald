@ Super Emerald: Hoenn story additions (MEGA STONES thread, COZMO and the BIRTH ISLAND meteorite,
@ HOENN after the crisis).

@ ROUTE 120, after the DEVON SCOPE: STEVEN points to the MEGA STONE of the player's HOENN starter.
@ The three stones lie on ROUTE 114, reachable on foot from FALLARBOR before the LEAGUE.
SE_EventScript_StevenStarterStoneHint::
	specialvar VAR_RESULT, SeBufferStarterMegaStone
	goto_if_eq VAR_RESULT, TRUE, SE_EventScript_StevenStarterStoneFound
	msgbox SE_Text_StevenStarterStoneHint, MSGBOX_DEFAULT
	return

SE_EventScript_StevenStarterStoneFound::
	msgbox SE_Text_StevenStarterStoneFound, MSGBOX_DEFAULT
	return

SE_Text_StevenStarterStoneHint::
	.string "{TEXT_COLORS GREEN LIGHT_GREEN WHITE}Steven:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} About those MEGA STONES…\p"
	.string "I found a {STR_VAR_1}.\n"
	.string "It works with {STR_VAR_2}.\p"
	.string "It's on Route 114, just west of\n"
	.string "Lanette's house near Fallarbor.\p"
	.string "Pick it up before you head\n"
	.string "to the Pokémon League.$"

SE_Text_StevenStarterStoneFound::
	.string "{TEXT_COLORS GREEN LIGHT_GREEN WHITE}Steven:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} And you already found the\n"
	.string "{STR_VAR_1}, I see.\p"
	.string "I'd love to see your {STR_VAR_2}\n"
	.string "MEGA EVOLVE someday.$"
