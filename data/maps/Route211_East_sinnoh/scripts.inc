Route211_East_sinnoh_MapScripts::
	.byte 0


Route211_East_EventScript_Katherine::
	trainerbattle_single TRAINER_DUDLEY_SINNOH, Route211_East_Text_KatherineIntro, Route211_East_Text_KatherineDefeat
	msgbox Route211_East_Text_KatherinePost, MSGBOX_AUTOCLOSE
	end

Route211_East_Text_KatherinePost::
	.string "Even on cold days, just being with my\n"
	.string "Noctowl keeps me warm!$"

Route211_East_Text_KatherineDefeat::
	.string "We did our best. That's what matters.\n"
	.string "Right?$"

Route211_East_Text_KatherineIntro::
	.string "I go everywhere with my Noctowl. We're\n"
	.string "gonna show you owl best! Ha!$"

Route211_East_EventScript_Nick::
	trainerbattle_single TRAINER_CHAD_SINNOH, Route211_East_Text_NickIntro, Route211_East_Text_NickDefeat
	msgbox Route211_East_Text_NickPost, MSGBOX_AUTOCLOSE
	end

Route211_East_Text_NickPost::
	.string "I'll wait here for a weaker-looking\n"
	.string "trainer and then ambush them!$"

Route211_East_Text_NickDefeat::
	.string "I did a lot to conceal myself, too…$"

Route211_East_Text_NickIntro::
	.string "Speed is a ninja's best weapon! Can\n"
	.string "you keep up?$"

Route211_East_EventScript_Sean::
	trainerbattle_single TRAINER_HITOSHI_SINNOH, Route211_East_Text_SeanIntro, Route211_East_Text_SeanDefeat
	msgbox Route211_East_Text_SeanPost, MSGBOX_AUTOCLOSE
	end

Route211_East_Text_SeanPost::
	.string "I don't reminisce over yesterday. I\n"
	.string "don't think about tomorrow.\p"
	.string "I only live today to the fullest.\p"
	.string "That's my policy!$"

Route211_East_Text_SeanDefeat::
	.string "I don't get why we can't win.$"

Route211_East_Text_SeanIntro::
	.string "Hah! Hah! I'm psyched for this! Here\n"
	.string "goes!$"

Route211_East_EventScript_Harry::
	trainerbattle_single TRAINER_KIYO_SINNOH, Route211_East_Text_HarryIntro, Route211_East_Text_HarryDefeat
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route211_East_EventScript_Harry_Rematch
	msgbox Route211_East_Text_HarryPost, MSGBOX_AUTOCLOSE
	end

Route211_East_Text_HarryPost::
	.string "Celestic Town is an old town. I'm sure\n"
	.string "to find something cool.$"

Route211_East_EventScript_Harry_Rematch::
	trainerbattle_rematch TRAINER_KIYO_SINNOH, Route211_East_Text_HarryIntro, Route211_East_Text_HarryDefeat
	msgbox Route211_East_Text_HarryPost, MSGBOX_AUTOCLOSE
	end

Route211_East_Text_HarryDefeat::
	.string "My investigation has revealed the\n"
	.string "trainer to be tough! Ouch…$"

Route211_East_Text_HarryIntro::
	.string "Whilst exploring the ruins, I spotted\n"
	.string "a trainer! I must investigate!$"

Route211_East_EventScript_SNPtACETRAINERM::
	msgbox Route211_East_EventScript_SNPtACETRAINERM_Text, MSGBOX_NPC
	end

Route211_East_EventScript_SNPtACETRAINERM_Text::
	.string "Let me explain how that move works\n"
	.string "without getting too technical.\p"
	.string "Let's say your opponent raises its\n"
	.string "Defense using HARDEN.\p"
	.string "Your Pokémon can use PSYCH UP to get\n"
	.string "the same Defense boost as its foe.\p"
	.string "Basically, your Pokémon gets the same\n"
	.string "status boosts as its target.$"

Route211_East_EventScript_PtSign1::
	msgbox Route211_East_Text_PtSign1, MSGBOX_SIGN
	end

Route211_East_Text_PtSign1::
	.string "TRAINER Tips Even Veterans can get\n"
	.string "lost inside of Mt. Coronet.\p"
	.string "TRAINERS should check their supply of\n"
	.string "medicine and items before trying to\l"
	.string "venture through.$"

Route211_East_EventScript_PtSign2::
	msgbox Route211_East_Text_PtSign2, MSGBOX_SIGN
	end

Route211_East_Text_PtSign2::
	.string "Rt. 211 Mt. Coronet$"

Route211_East_EventScript_PtSign3::
	msgbox Route211_East_Text_PtSign3, MSGBOX_SIGN
	end

Route211_East_Text_PtSign3::
	.string "Rt. 211 Celestic Town$"

Route211_East_sinnoh_EventScript_SNHoneyTree::
	lock
	setvar VAR_0x8004, 20
	special SinnohHoneyState
	goto_if_eq VAR_RESULT, 0, Route211_East_sinnoh_EventScript_SNHoneyTree_Fresh
	goto_if_eq VAR_RESULT, 2, Route211_East_sinnoh_EventScript_SNHoneyTree_Battle
	msgbox SN_HoneyTree_Text_Wait, MSGBOX_DEFAULT
	release
	end

Route211_East_sinnoh_EventScript_SNHoneyTree_Battle::
	setvar VAR_0x8004, 20
	special SinnohHoneyClear
	setwildbattle SPECIES_WURMPLE, 5
	special SinnohHoneyTreeMon
	msgbox SN_HoneyTree_Text_Mon, MSGBOX_DEFAULT
	closemessage
	dowildbattle
	release
	end

Route211_East_sinnoh_EventScript_SNHoneyTree_End::
	release
	end

Route211_East_sinnoh_EventScript_SNHoneyTree_Fresh::
	msgbox SN_HoneyTree_Text_Scent, MSGBOX_DEFAULT
	checkitem ITEM_HONEY
	goto_if_eq VAR_RESULT, FALSE, Route211_East_sinnoh_EventScript_SNHoneyTree_End
	msgbox SN_HoneyTree_Text_Ask, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Route211_East_sinnoh_EventScript_SNHoneyTree_End
	removeitem ITEM_HONEY
	setvar VAR_0x8004, 20
	special SinnohHoneySlather
	msgbox SN_HoneyTree_Text_Done, MSGBOX_DEFAULT
	goto Route211_East_sinnoh_EventScript_SNHoneyTree_End
