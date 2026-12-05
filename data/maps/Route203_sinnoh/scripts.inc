Route203_sinnoh_MapScripts::
	.byte 0

Route203_EventScript_Sebastian::
	trainerbattle_single TRAINER_EDDIE_SINNOH, Route203_Text_SebastianIntro, Route203_Text_SebastianDefeat
	msgbox Route203_Text_SebastianPost, MSGBOX_AUTOCLOSE
	end

Route203_Text_SebastianPost::
	.string "I guess if you don't have a single gym\n"
	.string "badge, you're a total nobody…$"

Route203_Text_SebastianDefeat::
	.string "I guess it means I'm not ready for the\n"
	.string "gym challenge yet…$"

Route203_Text_SebastianIntro::
	.string "Before I challenge the Pokémon gym\n"
	.string "leader, I'll test my strength on you!$"

Route203_EventScript_Michael::
	trainerbattle_single TRAINER_ALLEN_SINNOH, Route203_Text_MichaelIntro, Route203_Text_MichaelDefeat
	msgbox Route203_Text_MichaelPost, MSGBOX_AUTOCLOSE
	end

Route203_Text_MichaelPost::
	.string "Keep out of the grass or dodge the\n"
	.string "eyes of trainers…?\p"
	.string "I always have a tough time choosing.$"

Route203_Text_MichaelDefeat::
	.string "Ack! My Pokémon…$"

Route203_Text_MichaelIntro::
	.string "I get my get-up-and-go from my\n"
	.string "Pokémon!\p"
	.string "Here we go! Kricketot! Zubat!$"

Route203_EventScript_Kaitlin::
	trainerbattle_single TRAINER_DILLON_SINNOH, Route203_Text_KaitlinIntro, Route203_Text_KaitlinDefeat
	msgbox Route203_Text_KaitlinPost, MSGBOX_AUTOCLOSE
	end

Route203_Text_KaitlinPost::
	.string "I walk through tall grass until I find\n"
	.string "the Pokémon I want.$"

Route203_Text_KaitlinDefeat::
	.string "Hunh? You're finished so soon?$"

Route203_Text_KaitlinIntro::
	.string "I found a trainer while looking for\n"
	.string "some Pokémon!$"

Route203_EventScript_Dallas::
	trainerbattle_single TRAINER_JAYLEN_SINNOH, Route203_Text_DallasIntro, Route203_Text_DallasDefeat
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route203_EventScript_Dallas_Rematch
	msgbox Route203_Text_DallasPost, MSGBOX_AUTOCLOSE
	end

Route203_Text_DallasPost::
	.string "I don't bear grudges over losing. But I\n"
	.string "promise I'll get tougher!$"

Route203_EventScript_Dallas_Rematch::
	trainerbattle_rematch TRAINER_JAYLEN_SINNOH, Route203_Text_DallasIntro, Route203_Text_DallasDefeat
	msgbox Route203_Text_DallasPost, MSGBOX_AUTOCLOSE
	end

Route203_Text_DallasDefeat::
	.string "So sad… And so crushed…$"

Route203_Text_DallasIntro::
	.string "I'm never apart from my Shinx. Our\n"
	.string "bond is strong!$"

Route203_EventScript_Madeline::
	trainerbattle_single TRAINER_TRAVIS_SINNOH, Route203_Text_MadelineIntro, Route203_Text_MadelineDefeat
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route203_EventScript_Madeline_Rematch
	msgbox Route203_Text_MadelinePost, MSGBOX_AUTOCLOSE
	end

Route203_Text_MadelinePost::
	.string "I'm collecting lots of gym badges.\n"
	.string "They're so sparkly and pretty!$"

Route203_EventScript_Madeline_Rematch::
	trainerbattle_rematch TRAINER_TRAVIS_SINNOH, Route203_Text_MadelineIntro, Route203_Text_MadelineDefeat
	msgbox Route203_Text_MadelinePost, MSGBOX_AUTOCLOSE
	end

Route203_Text_MadelineDefeat::
	.string "Oh, I lost! Lalala!$"

Route203_Text_MadelineIntro::
	.string "I got a nifty-keen gym badge from the\n"
	.string "gym leader in Oreburgh City!$"

Route203_EventScript_PtNpc1::
	msgbox Route203_Text_PtNpc1, MSGBOX_NPC
	end

Route203_Text_PtNpc1::
	.string "Your favorite Pokémon should be\n"
	.string "placed at the top left of your party\l"
	.string "list.\p"
	.string "That way, it will be the first to go out\n"
	.string "in a battle.$"

Route203_EventScript_Sign1::
	msgbox Route203_Text_Sign1, MSGBOX_SIGN
	end

Route203_Text_Sign1::
	.string "Route 203\p"
	.string "West: Jubilife City East: Oreburgh\n"
	.string "GATE$"

Route203_EventScript_Sign2::
	msgbox Route203_Text_Sign2, MSGBOX_SIGN
	end

Route203_Text_Sign2::
	.string "TRAINER TIPS\p"
	.string "Some items can only be found by\n"
	.string "searching carefully. Look closely\l"
	.string "at odd-looking spots!$"

Route203_EventScript_Sign3::
	msgbox Route203_Text_Sign3, MSGBOX_SIGN
	end

Route203_Text_Sign3::
	.string "TRAINER TIPS\p"
	.string "Zubat fly out in dark caves. REPEL\n"
	.string "keeps weak wild POKéMON away.$"

Route203_EventScript_Sign4::
	msgbox Route203_Text_Sign4, MSGBOX_SIGN
	end

Route203_Text_Sign4::
	.string "Oreburgh Gate\p"
	.string "The tunnel ahead leads to Oreburgh\n"
	.string "CITY.$"
