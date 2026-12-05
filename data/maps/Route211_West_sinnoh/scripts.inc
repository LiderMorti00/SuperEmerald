Route211_West_sinnoh_MapScripts::
	.byte 0


Route211_West_EventScript_Alexandra::
	trainerbattle_single TRAINER_KOICHI_SINNOH, Route211_West_Text_AlexandraIntro, Route211_West_Text_AlexandraDefeat
	msgbox Route211_West_Text_AlexandraPost, MSGBOX_AUTOCLOSE
	end

Route211_West_Text_AlexandraPost::
	.string "There's a bird Pokémon that can learn\n"
	.string "human speech! Did you know that?$"

Route211_West_Text_AlexandraDefeat::
	.string "Oh, you! I'm going to peck you for\n"
	.string "that!$"

Route211_West_Text_AlexandraIntro::
	.string "Look at these beautiful wings!$"

Route211_West_EventScript_Louis::
	trainerbattle_single TRAINER_YUJI_SINNOH, Route211_West_Text_LouisIntro, Route211_West_Text_LouisDefeat
	msgbox Route211_West_Text_LouisPost, MSGBOX_AUTOCLOSE
	end

Route211_West_Text_LouisPost::
	.string "Mt. Coronet has long been known as an\n"
	.string "ancient and mysterious mountain.$"

Route211_West_Text_LouisDefeat::
	.string "You loom before me as a giant\n"
	.string "presence!$"

Route211_West_Text_LouisIntro::
	.string "See how Mt. Coronet towers above us. I\n"
	.string "want to be big like that one day!$"

Route211_West_EventScript_Zach::
	trainerbattle_single TRAINER_DAISUKE_SINNOH, Route211_West_Text_ZachIntro, Route211_West_Text_ZachDefeat
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route211_West_EventScript_Zach_Rematch
	msgbox Route211_West_Text_ZachPost, MSGBOX_AUTOCLOSE
	end

Route211_West_Text_ZachPost::
	.string "Sowing confusion among the foe is one\n"
	.string "way a ninja battles.\p"
	.string "A Pokémon can't overcome its\n"
	.string "confusion unless it switches out.$"

Route211_West_EventScript_Zach_Rematch::
	trainerbattle_rematch TRAINER_DAISUKE_SINNOH, Route211_West_Text_ZachIntro, Route211_West_Text_ZachDefeat
	msgbox Route211_West_Text_ZachPost, MSGBOX_AUTOCLOSE
	end

Route211_West_Text_ZachDefeat::
	.string "Oh! My Zubat tristars…$"

Route211_West_Text_ZachIntro::
	.string "Zubat! Doesn't that sound like a ninja\n"
	.string "bursting from cover?$"

Route211_West_EventScript_PtSign1::
	msgbox Route211_West_Text_PtSign1, MSGBOX_SIGN
	end

Route211_West_Text_PtSign1::
	.string "Rt. 211 Mt. Coronet$"

Route211_West_EventScript_PtSign2::
	msgbox Route211_West_Text_PtSign2, MSGBOX_SIGN
	end

Route211_West_Text_PtSign2::
	.string "Rt. 211 Eterna City$"
