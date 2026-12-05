BlackthornCity_hns_MapScripts::
	.byte 0


BlackthornCity_EventScript_Youngster::
	msgbox BlackthornYoungsterText, MSGBOX_NPC
	end

BlackthornYoungsterText::
	.string "Dragon masters all come from the city\n"
	.string "of Blackthorn.$"

BlackthornCity_EventScript_ClairNotBeaten::
	msgbox BlackthornCity_Text_ClairUnbeaten, MSGBOX_NPC
	end

BlackthornCity_Text_ClairUnbeaten::
	.string "Clair is the gym leader here.\p"
	.string "I've never heard of her losing to\n"
	.string "anyone other than Lance.$"

BlackthornCity_Text_ClairIsBeaten::
	.string "You defeated Clair?\p"
	.string "That's amazing!\p"
	.string "I've never heard of her losing to\n"
	.string "anyone other than Lance.$"

SE_J_BlackthornCity_hns_BlackthornCity_EventScript_GymBoy::
	goto_if_unset FLAG_JOHTO_BADGE8_GET, BlackthornCity_EventScript_ClairNotBeaten
	msgbox BlackthornCity_Text_ClairIsBeaten, MSGBOX_NPC
	end

BlackthornCity_MeetSantosText::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Santos:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} …\p"
	.string "I'm Santos of the weekday family.\p"
	.string "Take a guess.$"

SE_J_BlackthornCity_hns_BlackthornCity_EventScript_Santos::
	msgbox BlackthornCity_MeetSantosText, MSGBOX_NPC
	end

BlackthornCity_EventScript_CoolTrainerF2::
	msgbox BlackthornCooltrainerF2Text, MSGBOX_NPC
	end

BlackthornCooltrainerF2Text::
	.string "Wow, you came through the Ice Path?\p"
	.string "You must be a real hotshot trainer!$"

BlackthornCity_EventScript_CoolTrainerF::
	msgbox BlackthornCooltrainerF1Text, MSGBOX_NPC
	end

BlackthornCooltrainerF1Text::
	.string "Are you going to make your Pokémon\n"
	.string "remember some moves?$"

BlackthornCity_EventScript_BlackBelt::
	msgbox BlackBeltText_VoicesInMyHead, MSGBOX_NPC
	end

BlackBeltText_VoicesInMyHead::
	.string "Arooo! Voices in my head!\p"
	.string "Huh? I'm listening to my radio!$"

BlackthornGrampsGrantsEntryText::
	.string "If Clair allows it, her grand-\n"
	.string "father--our MASTER--will also.\p"
	.string "You may enter.$"

SE_J_BlackthornCity_hns_BlackThornCity_EventScript_Sage::
	msgbox BlackthornGrampsGrantsEntryText, MSGBOX_NPC
	end

BlackthornCity_EventScript_DragonsDenSign::
	msgbox BlackthornCity_Text_DragonDenSign, MSGBOX_SIGN
	end

BlackthornCity_Text_DragonDenSign::
	.string "Dragon's Den AHEAD$"

BlackthornCity_EventScript_GymSign::
	msgbox BlackthornGymSignText, MSGBOX_SIGN
	end

BlackthornGymSignText::
	.string "Blackthorn City POKéMON GYM\n"
	.string "Leader: Clair\p"
	.string "The Blessed User of Dragon POKéMON$"

BlackthornCity_EventScript_MoveHouseSign::
	msgbox BlackthornCity_Text_MoveDeletersHouseSign, MSGBOX_SIGN
	end

BlackthornCity_Text_MoveDeletersHouseSign::
	.string "MOVE BROS' HOUSE$"

BlackthornCity_EventScript_CitySign::
	msgbox BlackthornCitySignText, MSGBOX_SIGN
	end

BlackthornCitySignText::
	.string "Blackthorn City\p"
	.string "A Quiet Mountain Retreat$"
