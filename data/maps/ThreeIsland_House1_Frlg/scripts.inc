ThreeIsland_House1_Frlg_MapScripts::
	.byte 0

ThreeIsland_House1_EventScript_Lostelle::
	lock
	faceplayer
	special GetPlayerBigGuyGirlString
	msgbox ThreeIsland_House1_Text_YoureAlwaysSoCool
	release
	end

ThreeIsland_House1_EventScript_DisplayCase::
	msgbox ThreeIsland_House1_Text_RareRocksGemsDisplayed, MSGBOX_SIGN
	end

ThreeIsland_House1_Text_YoureAlwaysSoCool::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Lostelle:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Hi! Are you a trainer?\n"
	.string "You look so cool!\p"
	.string "I'll make lunch for you too, one\n"
	.string "day!$"

ThreeIsland_House1_Text_RareRocksGemsDisplayed::
	.string "Rare rocks and gems are displayed.$"

