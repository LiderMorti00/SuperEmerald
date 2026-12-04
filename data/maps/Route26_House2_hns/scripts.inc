Route26_House2_hns_MapScripts::
	.byte 0


Route26_House2_EventScript_Book::
	lock
	msgbox DayOfWeekSiblingsHouse_Text_Pokedex1, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, TRUE,Route26_House2_EventScript_BookRead
	closemessage
	release
	end

Route26_House2_EventScript_BookRead::
	msgbox DayOfWeekSiblingsHouse_Text_Pokedex2, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, TRUE, Route26_House2_EventScript_BookRead2
	closemessage
	release
	end

Route26_House2_EventScript_BookRead2::
	msgbox DayOfWeekSiblingsHouse_Text_Pokedex3, MSGBOX_DEFAULT
	closemessage
	release
	end

DayOfWeekSiblingsHouse_Text_Pokedex3::
    .string "Monday, Monica\n"
    .string "Route 40\p"
    .string "Tuesday, Tuscany\n"
    .string "Route 29\p"
    .string "Wednesday, Wesley\n"
    .string "Lake of Rage\p"
    .string "Thursday, Arthur\n"
    .string "Route 36\p"
    .string "Friday, Frieda\n"
    .string "Route 32\p"
    .string "Saturday, Santos\n"
    .string "Blackthorn City\p"
    .string "Sunday, SUNNY\n"
    .string "Route 37$"

DayOfWeekSiblingsHouse_Text_Pokedex2::
    .string "To my brothers and sisters:\p"
    .string "We take pride in serving POKéMON\n"
    .string "trainers.\p"
    .string "When TRAINERS stop for a chat, tell\n"
    .string "them about your favorite spot.\p"
    .string "Love,\n"
    .string "Monica\p"
    .string "Keep reading?$"

DayOfWeekSiblingsHouse_Text_Pokedex1::
    .string "There's something written here.\p"
    .string "Read it?$"
