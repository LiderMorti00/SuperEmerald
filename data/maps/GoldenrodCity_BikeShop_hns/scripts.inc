GoldenrodCity_BikeShop_hns_MapScripts::
	.byte 0


@ Super Emerald: the player brings Rydel's bike from Hoenn; the clerk only talks about it
GoldenrodCity_BikeShop_EventScript_Clerk::
	lock
	faceplayer
	specialvar VAR_RESULT, SE_GetPlayerBikeKind
	goto_if_eq VAR_RESULT, 2, GoldenrodCity_BikeShop_EventScript_ClerkCombined
	goto_if_eq VAR_RESULT, 1, GoldenrodCity_BikeShop_EventScript_ClerkBike
	msgbox GoldenrodCity_BikeShop_Text_ClerkNoBike, MSGBOX_DEFAULT
	release
	end

GoldenrodCity_BikeShop_EventScript_ClerkBike::
	msgbox GoldenrodCity_BikeShop_Text_ClerkBike, MSGBOX_DEFAULT
	release
	end

GoldenrodCity_BikeShop_EventScript_ClerkCombined::
	msgbox GoldenrodCity_BikeShop_Text_ClerkCombined, MSGBOX_DEFAULT
	release
	end

GoldenrodCity_BikeShop_Text_ClerkNoBike::
	.string "…sigh… I moved here, but I can't\n"
	.string "sell my BICYCLES. Why is that?\p"
	.string "You don't ride a BIKE either?\n"
	.string "In HOENN, RYDEL of MAUVILLE\l"
	.string "gives them to travelers.$"

GoldenrodCity_BikeShop_Text_ClerkBike::
	.string "Oh, a BIKE from RYDEL'S CYCLES!\n"
	.string "He's famous even in JOHTO.\p"
	.string "Ride it all over town. That's the\n"
	.string "best advertising for any BIKE!$"

GoldenrodCity_BikeShop_Text_ClerkCombined::
	.string "Is that RYDEL's COMBINED BIKE?\n"
	.string "MACH and ACRO in one frame!\p"
	.string "I could never build that…\n"
	.string "Take good care of it!$"

GoldenrodCity_BikeShop_Text_Refused::
    .string "…sigh… Oh, for the kindness of\n"
    .string "people…$"

GoldenrodCity_BikeShop_EventScript_Clerk_BikeAgreed::
	msgbox GoldenrodCity_BikeShop_Text_ClerkAgreed, MSGBOX_DEFAULT
	giveitem ITEM_BICYCLE
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_J_RECEIVED_BIKE
	closemessage
	release
	end

GoldenrodCity_BikeShop_Text_ClerkAgreed::
    .string "Really? Great!\p"
    .string "Give me your name and phone number,\n"
    .string "and I'll loan you a BICYCLE.$"

GoldenrodCity_BikeShop_Text_ClerkIntro::
    .string "…sigh… I moved here, but I can't\n"
    .string "sell my BICYCLES. Why is that?\p"
    .string "Could you ride a BICYCLE and\n"
    .string "advertise for me?$"

GoldenrodCity_BikeShop_EventScript_Clerk_BikeReceived::
	msgbox GoldenrodCity_BikeShop_Text_Mainshop, MSGBOX_DEFAULT
	closemessage
	release
	end

GoldenrodCity_BikeShop_Text_Mainshop::
	.string "When we moved here from Kanto,\n"
	.string "hardly anyone knew our shop.\p"
	.string "Then a kid started riding one of\n"
	.string "our bikes all over Johto. Best\l"
	.string "advertising we ever had!$"

GoldenrodCity_BikeShop_EventScript_Clerk2::
	lock
	faceplayer
	msgbox GoldenrodCity_BikeShop_Text_Clerk2, MSGBOX_DEFAULT
	closemessage
	release
	end

GoldenrodCity_BikeShop_Text_Clerk2::
	.string "Riding the BIKE is as simple as\n"
	.string "pressing a button if you\l"
	.string "REGISTER it from the Bag.\p"
	.string "If you need to go faster,\n"
	.string "you first need to come to a stop!\p"
	.string "That might seem like strange\n"
	.string "advice, but you can only change\l"
	.string "gears on the BIKE while stopped.\p"
	.string "Press your R button when stopped\n"
	.string "and the next time you pedal,\l"
	.string "you will reach greater speeds!$"

GoldenrodCity_BikeShop_EventScript_Bike::
	lock
	msgbox GoldenrodCity_BikeShop_Text_Bicycle, MSGBOX_DEFAULT
	closemessage
	release
	end

GoldenrodCity_BikeShop_Text_Bicycle::
    .string "It's a shiny new BICYCLE!$"
