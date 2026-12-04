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
	.string "STEVEN: About those MEGA STONES…\p"
	.string "I followed the trail of the shower\n"
	.string "and spotted a {STR_VAR_1}.\p"
	.string "It answers {STR_VAR_2}, doesn't it?\n"
	.string "Your partner could use it.\p"
	.string "It landed on ROUTE 114, west of\n"
	.string "LANETTE's house, near FALLARBOR.\p"
	.string "Pick it up before you take on the\n"
	.string "POKéMON LEAGUE!$"

SE_Text_StevenStarterStoneFound::
	.string "STEVEN: And you already found the\n"
	.string "{STR_VAR_1}, I see.\p"
	.string "I'd love to see your {STR_VAR_2}\n"
	.string "MEGA EVOLVE someday.$"
