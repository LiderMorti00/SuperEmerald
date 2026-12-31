FloaromaTown_Mart_sinnoh_MapScripts::
	.byte 0


FloaromaTown_Mart_EventScript_Clerk::
	goto SE_SinnohMartClerk_Floaroma

FloaromaTown_Mart_EventScript_PtNpc1::
	msgbox FloaromaTown_Mart_Text_PtNpc1, MSGBOX_NPC
	end

FloaromaTown_Mart_Text_PtNpc1::
	.string "I'm going to raise my Pokémon for\n"
	.string "a Contest in Hearthome City.\p"
	.string "That way, everyone will be able\n"
	.string "to see how wonderful it is!$"

FloaromaTown_Mart_EventScript_PtNpc2::
	msgbox FloaromaTown_Mart_Text_PtNpc2, MSGBOX_NPC
	end

FloaromaTown_Mart_Text_PtNpc2::
	.string "I always stop by the florist's\n"
	.string "when I visit Floaroma Town.\p"
	.string "It's hard to resist all those\n"
	.string "beautiful flowers and Berries!$"
