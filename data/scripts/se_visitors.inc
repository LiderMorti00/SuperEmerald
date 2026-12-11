@ Super Emerald: PWT stars with no gym on the map, visiting other regions (AUDIT pass 41). Greetings only, no battles.
@ They stand where they don't block doors, counters or paths, and they are always there, whatever
@ the order the regions are visited in. The PWT line changes once the player has reached Olivine
@ City, next to Route 40 and the PWT (FLAG_SE_VISITED_OLIVINE_CITY).

@ Kabu, Motostoke's Gym Leader (Galar), eating at Celadon's restaurant (Kanto)
SE_EventScript_VisitorKabu::
	lock
	faceplayer
	textcolor NPC_TEXT_COLOR_MALE
	msgbox SE_Text_VisitorKabu, MSGBOX_DEFAULT
	goto_if_set FLAG_SE_VISITED_OLIVINE_CITY, SE_EventScript_VisitorKabuPwt
	msgbox SE_Text_VisitorKabuNoPwt, MSGBOX_DEFAULT
	release
	end

SE_EventScript_VisitorKabuPwt:
	msgbox SE_Text_VisitorKabuPwt, MSGBOX_DEFAULT
	release
	end

@ Kofu, Cascarrafa's Gym Leader (Paldea), buying ingredients at Veilstone's department store (Sinnoh)
SE_EventScript_VisitorKofu::
	lock
	faceplayer
	textcolor NPC_TEXT_COLOR_MALE
	msgbox SE_Text_VisitorKofu, MSGBOX_DEFAULT
	goto_if_set FLAG_SE_VISITED_OLIVINE_CITY, SE_EventScript_VisitorKofuPwt
	msgbox SE_Text_VisitorKofuNoPwt, MSGBOX_DEFAULT
	release
	end

SE_EventScript_VisitorKofuPwt:
	msgbox SE_Text_VisitorKofuPwt, MSGBOX_DEFAULT
	release
	end

@ Iono, Levincia's Gym Leader, outside Hearthome's Contest Hall (Sinnoh)
SE_EventScript_VisitorIono::
	lock
	faceplayer
	textcolor NPC_TEXT_COLOR_FEMALE
	msgbox SE_Text_VisitorIono, MSGBOX_DEFAULT
	goto_if_set FLAG_SE_VISITED_OLIVINE_CITY, SE_EventScript_VisitorIonoPwt
	msgbox SE_Text_VisitorIonoNoPwt, MSGBOX_DEFAULT
	release
	end

SE_EventScript_VisitorIonoPwt:
	msgbox SE_Text_VisitorIonoPwt, MSGBOX_DEFAULT
	release
	end

@ Battle Park (Sinnoh): plans for more Battle Frontiers
SE_EventScript_BattleParkPlans::
	msgbox SE_Text_BattleParkPlans, MSGBOX_NPC
	end

SE_Text_VisitorKabu:
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Kabu:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} I'm Kabu, the Gym Leader of\n"
	.string "Motostoke, in the Galar region.\p"
	.string "I came to Kanto to run along\n"
	.string "Cycling Road, west of this city.\p"
	.string "After a long run, a good meal is\n"
	.string "part of the training!$"

SE_Text_VisitorKabuNoPwt:
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Kabu:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} They say leaders from all over\n"
	.string "meet at a tournament in Johto.\l"
	.string "I'll go there when I'm ready.$"

SE_Text_VisitorKabuPwt:
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Kabu:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} So you've seen the PWT too.\n"
	.string "I'll be in the Galar Leaders Cup.\l"
	.string "My flames won't hold back!$"

SE_Text_VisitorKofu:
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Kofu:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Vamonos! I'm Kofu, Gym Leader of\n"
	.string "Cascarrafa, and a chef from Paldea!\p"
	.string "This store in Veilstone sells\n"
	.string "spices from every corner of Sinnoh.\p"
	.string "With these, my seafood dishes will\n"
	.string "be a whole new taste!$"

SE_Text_VisitorKofuNoPwt:
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Kofu:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Next, I'm off to a tournament in\n"
	.string "Johto. Leaders from every region\l"
	.string "will be there!$"

SE_Text_VisitorKofuPwt:
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Kofu:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} You've been to the PWT? Find me\n"
	.string "in the Paldea Leaders Cup. I'll\l"
	.string "serve you a spicy battle!$"

SE_Text_VisitorIono:
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Iono:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Hey-hey! Iono here, streamer\n"
	.string "and Gym Leader from Paldea!\p"
	.string "I'm making a report on Sinnoh's\n"
	.string "Contests for my channel.\p"
	.string "Cute moves, cool moves… Contests\n"
	.string "are made for streaming!$"

SE_Text_VisitorIonoNoPwt:
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Iono:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} After this, I'm off to a big\n"
	.string "tournament in Johto. Stay tuned!$"

SE_Text_VisitorIonoPwt:
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Iono:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Next stream: The Paldea Leaders\n"
	.string "Cup at the PWT! Come and battle me\l"
	.string "live, okay?$"

SE_Text_BattleParkPlans:
	.string "I heard there are plans to expand\n"
	.string "this Battle Park.\p"
	.string "The PWT site in Johto too! Both\n"
	.string "could become Battle Frontiers!$"
