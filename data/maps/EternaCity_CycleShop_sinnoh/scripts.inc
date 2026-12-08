EternaCity_CycleShop_sinnoh_MapScripts::
	.byte 0


EternaCity_CycleShop_EventScript_Clerk::
	goto_if_set FLAG_HIDE_ETERNA_GALACTIC, EternaCity_CycleShop_EventScript_ClerkAfter
	msgbox EternaCity_CycleShop_Text_Clerk, MSGBOX_NPC
	end

EternaCity_CycleShop_Text_Clerk::
	.string "Sorry, we're closed! Our boss went\n"
	.string "to talk to those Galactic people\l"
	.string "and hasn't come back…\p"
	.string "Without him, I can't sell any\n"
	.string "bikes. I'm so worried!$"

EternaCity_CycleShop_EventScript_ClerkAfter::
	msgbox EternaCity_CycleShop_Text_ClerkAfter, MSGBOX_NPC
	end

EternaCity_CycleShop_Text_ClerkAfter::
	.string "What was Team Galactic trying to do\n"
	.string "with other people's Pokémon?$"

EternaCity_CycleShop_EventScript_PtNpc1::
	goto_if_set FLAG_HIDE_ETERNA_GALACTIC, EternaCity_CycleShop_EventScript_PtNpc1After
	msgbox EternaCity_CycleShop_Text_PtNpc1, MSGBOX_NPC
	end

EternaCity_CycleShop_Text_PtNpc1::
	.string "The manager's gone off to the TEAM\n"
	.string "Galactic building and hasn't\l"
	.string "returned.\p"
	.string "I wonder what's holding him up?$"

EternaCity_CycleShop_EventScript_PtNpc1After::
	msgbox EternaCity_CycleShop_Text_PtNpc1After, MSGBOX_NPC
	end

EternaCity_CycleShop_Text_PtNpc1After::
	.string "The manager's back!\p"
	.string "I was worried he wouldn't make it\n"
	.string "out of the Galactic building.$"

@ Super Emerald: the owner no longer gives a BICYCLE; he talks about the player's own bike
EternaCity_CycleShop_EventScript_Owner::
	lock
	faceplayer
	specialvar VAR_RESULT, SE_GetPlayerBikeKind
	goto_if_eq VAR_RESULT, 2, EternaCity_CycleShop_EventScript_OwnerCombined
	goto_if_eq VAR_RESULT, 1, EternaCity_CycleShop_EventScript_OwnerManual
	msgbox EternaCity_CycleShop_Text_OwnerNoBike, MSGBOX_DEFAULT
	release
	end

EternaCity_CycleShop_EventScript_OwnerCombined::
	msgbox EternaCity_CycleShop_Text_OwnerCombined, MSGBOX_DEFAULT
	release
	end

EternaCity_CycleShop_Text_OwnerNoBike::
	.string "Welcome to the CYCLE SHOP!\p"
	.string "No BIKE? They say RYDEL of\n"
	.string "MAUVILLE in HOENN gives them away.\p"
	.string "You'll want one for CYCLING ROAD\n"
	.string "on ROUTE 206.$"

EternaCity_CycleShop_Text_OwnerCombined::
	.string "Welcome to the CYCLE SHOP!\p"
	.string "A COMBINED BIKE by RYDEL? Press A\n"
	.string "to switch MACH and ACRO, right?\p"
	.string "Even I haven't built one of those.\n"
	.string "What a machine!$"

EternaCity_CycleShop_EventScript_OwnerBagFull::
	call Common_EventScript_BagIsFull
	release
	end

EternaCity_CycleShop_Text_OwnerManual::
	.string "Welcome to the CYCLE SHOP!\p"
	.string "That's a fine BIKE you have.\n"
	.string "Ride it on roads and paths.\p"
	.string "Register it from your Bag to use\n"
	.string "it without opening the menu.$"

EternaCity_CycleShop_Text_OwnerThanks::
	.string "Welcome to the CYCLE SHOP!\p"
	.string "A BIKE is a good way to see Sinnoh.\n"
	.string "Here, I'd like you to have one.$"

EternaCity_CycleShop_EventScript_OwnerManual::
	msgbox EternaCity_CycleShop_Text_OwnerManual, MSGBOX_DEFAULT
	release
	end

EternaCity_CycleShop_EventScript_Clefairy::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_CLEFAIRY, CRY_MODE_NORMAL
	msgbox EternaCity_CycleShop_Text_Clefairy, MSGBOX_DEFAULT
	waitmoncry
	release
	end

EternaCity_CycleShop_Text_Clefairy::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Clefairy:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Pip piih!$"
