Gate_EcruteakCity_Route38_hns_MapScripts::
	.byte 0


Route38_EventScript_Officer::
	lock
	faceplayer
	msgbox Route38_Text_EcruteakGateOfficer, MSGBOX_DEFAULT
	closemessage
	release
	end

Route38_Text_EcruteakGateOfficer::
	.string "The CHAMPION of Hoenn, here on my\n"
	.string "shift! Welcome to Ecruteak.\p"
	.string "If you're heading west, Route 38\n"
	.string "takes you toward Moomoo FARM.$"
