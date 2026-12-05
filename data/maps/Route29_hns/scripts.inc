Route29_hns_MapScripts::
	.byte 0


Route29_EventScript_OldMan::
	lock
	faceplayer
	goto_if_set FLAG_J_ADVENTURE_STARTED, Route29_EventScript_OldMan2
	msgbox Route29_Text_OldMan1, MSGBOX_DEFAULT
	closemessage
	release
	end

Route29_Text_OldMan1::
	.string "Pokémon hide in the grass.\n"
	.string "Who knows when they'll pop out…$"

Route29_EventScript_OldMan2::
	msgbox Route29_Text_OldMan2, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, Route29_EventScript_OldMan_Tutorial
	waitmessage
	msgbox Route29_Text_OldManDeclined, MSGBOX_DEFAULT
	closemessage
	release
	end

Route29_Text_OldManDeclined::
	.string "Oh. Fine, then.\p"
	.string "Check every route to find\n"
	.string "different types of Pokémon.\p"
	.string "Your Pokédex shows where you can\n"
	.string "find them too!\p"
	.string "If you want to learn more,\n"
	.string "go to the ACADEMY in Violet City!\p"
	.string "The students know a lot about\n"
	.string "Pokémon.$"

Route29_EventScript_OldMan_Tutorial::
	msgbox Route29_Text_OldManExplanation, MSGBOX_DEFAULT
	closemessage
	release
	end

Route29_Text_OldManExplanation::
	.string "If you weaken them first,\n"
	.string "Pokémon are easier to catch.\p"
	.string "Then, throw a ball at them from\n"
	.string "your bag! Any ball will do.\p"
	.string "If you want to learn more,\n"
	.string "go to the ACADEMY in Violet City!\p"
	.string "The students there know a lot\n"
	.string "about Pokémon.$"

Route29_Text_OldMan2::
	.string "I've seen you a couple times.\n"
	.string "How many Pokémon have you caught?\p"
	.string "Would you like me to tell you\n"
	.string "how to catch Pokémon?$"

Route29_EventScript_Youngster::
	lock
	faceplayer
	msgbox Route29_Text_Youngster, MSGBOX_DEFAULT
	closemessage
	release
	end

Route29_Text_Youngster::
	.string "Yo. How are your Pokémon?\p"
	.string "If they're weak and not ready\n"
	.string "for battle, keep out of the grass.$"

Route29_EventScript_Boy::
	lock
	faceplayer
	goto_if_set FLAG_NIGHT_POKEMON, Route29_EventScript_Boy2
	msgbox Route29_Text_Boy_WaitingForDay, MSGBOX_DEFAULT
	closemessage
	release
	end

Route29_Text_Boy_WaitingForDay::
	.string "I'm waiting for Pokémon that\n"
	.string "appear only later in the day.$"

Route29_EventScript_Boy2::
	msgbox Route29_Text_Boy_WaitingForNight, MSGBOX_DEFAULT
	closemessage
	release
	end

Route29_Text_Boy_WaitingForNight::
	.string "I'm waiting for Pokémon that\n"
	.string "appear only at night.$"

Route29_Text_MeetTuscany::
    .string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Tuscany:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Tuesday is my day!\p"
    .string "On this route, I get to meet trainers\n"
    .string "just setting out from New Bark Town.$"

SE_J_Route29_hns_Route29_EventScript_Tuscany::
	msgbox Route29_Text_MeetTuscany, MSGBOX_NPC
	end

Route29_EventScript_Girl::
	lock
	faceplayer
	msgbox Route29_Text_Girl, MSGBOX_DEFAULT
	closemessage
	release
	end

Route29_Text_Girl::
	.string "I wanted to take a break,\n"
	.string "so I saved to record my progress.$"

Route29_EventScript_Lass::
	lock
	faceplayer
	msgbox Route29_Text_Lass, MSGBOX_DEFAULT
	closemessage
	release
	end

Route29_Text_Lass::
	.string "See those ledges?\n"
	.string "It's scary to jump off them.\p"
	.string "But you can go to New Bark\n"
	.string "without walking through the grass.$"

Route29_EventScript_ItemPotion::
	finditem ITEM_POTION
	end

Route29_EventScript_Sign::
	lock
	msgbox Route29_Text_Sign1, MSGBOX_SIGN
	closemessage
	release
	end

Route29_Text_Sign1::
	.string "Route 29\p"
	.string "Cherrygrove City - New Bark Town$"
