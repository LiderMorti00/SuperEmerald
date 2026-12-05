PokemonLeague_ChampionsRoom_Frlg_MapScripts::
	map_script MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE, PokemonLeague_ChampionsRoom_OnWarp
	map_script MAP_SCRIPT_ON_RESUME, PokemonLeague_ChampionsRoom_OnResume
	map_script MAP_SCRIPT_ON_FRAME_TABLE, PokemonLeague_ChampionsRoom_OnFrame
	.byte 0

PokemonLeague_ChampionsRoom_OnResume::
	setvar VAR_0x8004, 4
	call PokemonLeague_EventScript_DoLightingEffect
	call_if_eq VAR_STARTER_MON, 2, PokemonLeague_ChampionsRoom_EventScript_CheckStopTriggerSquirtle
	call_if_eq VAR_STARTER_MON, 1, PokemonLeague_ChampionsRoom_EventScript_CheckStopTriggerBulbasaur
	call_if_eq VAR_STARTER_MON, 0, PokemonLeague_ChampionsRoom_EventScript_CheckStopTriggerCharmander
	end

PokemonLeague_ChampionsRoom_EventScript_CheckStopTriggerSquirtle::
	goto_if_defeated TRAINER_CHAMPION_FIRST_SQUIRTLE, PokemonLeague_ChampionsRoom_EventScript_StopSceneTrigger
	goto_if_defeated TRAINER_CHAMPION_REMATCH_SQUIRTLE, PokemonLeague_ChampionsRoom_EventScript_StopSceneTrigger
	return

PokemonLeague_ChampionsRoom_EventScript_CheckStopTriggerBulbasaur::
	goto_if_defeated TRAINER_CHAMPION_FIRST_BULBASAUR, PokemonLeague_ChampionsRoom_EventScript_StopSceneTrigger
	goto_if_defeated TRAINER_CHAMPION_REMATCH_BULBASAUR, PokemonLeague_ChampionsRoom_EventScript_StopSceneTrigger
	return

PokemonLeague_ChampionsRoom_EventScript_CheckStopTriggerCharmander::
	goto_if_defeated TRAINER_CHAMPION_FIRST_CHARMANDER, PokemonLeague_ChampionsRoom_EventScript_StopSceneTrigger
	goto_if_defeated TRAINER_CHAMPION_REMATCH_CHARMANDER, PokemonLeague_ChampionsRoom_EventScript_StopSceneTrigger
	return

PokemonLeague_ChampionsRoom_EventScript_StopSceneTrigger::
	setvar VAR_TEMP_1, 1
	return

PokemonLeague_ChampionsRoom_OnWarp::
	map_script_2 VAR_TEMP_1, 0, PokemonLeague_ChampionsRoom_EventScript_TurnPlayerNorth
	.2byte 0

PokemonLeague_ChampionsRoom_EventScript_TurnPlayerNorth::
	turnobject LOCALID_PLAYER, DIR_NORTH
	end

PokemonLeague_ChampionsRoom_OnFrame::
	map_script_2 VAR_TEMP_1, 0, PokemonLeague_ChampionsRoom_EventScript_EnterRoom
	.2byte 0

PokemonLeague_ChampionsRoom_EventScript_EnterRoom::
	lockall
	textcolor NPC_TEXT_COLOR_MALE
	setflag FLAG_TEMP_2
	applymovement LOCALID_PLAYER, PokemonLeague_ChampionsRoom_Movement_PlayerEnter
	waitmovement 0
	delay 20
	call_if_unset FLAG_SE_KANTO_COMPLETE, PokemonLeague_ChampionsRoom_EventScript_Intro
	call_if_set FLAG_SE_KANTO_COMPLETE, PokemonLeague_ChampionsRoom_EventScript_RematchIntro
	setflag FLAG_TEMP_3
	setflag FLAG_TEMP_5
	savebgm MUS_VICTORY_GYM_LEADER
	call_if_unset FLAG_SE_KANTO_COMPLETE, PokemonLeague_ChampionsRoom_EventScript_Battle
	call_if_set FLAG_SE_KANTO_COMPLETE, PokemonLeague_ChampionsRoom_EventScript_Rematch
	setflag FLAG_TEMP_4
	clearflag FLAG_TEMP_5
	setflag FLAG_DEFEATED_CHAMP
	setflag FLAG_TEMP_4
	msgbox PokemonLeague_ChampionsRoom_Text_PostBattle
	closemessage
	applymovement LOCALID_KANTO_CHAMPIONS_ROOM_RIVAL, PokemonLeague_ChampionsRoom_Movement_LanceExit
	applymovement LOCALID_PLAYER, PokemonLeague_ChampionsRoom_Movement_PlayerExit
	waitmovement 0
	setvar VAR_TEMP_1, 1
	warp MAP_POKEMON_LEAGUE_HALL_OF_FAME, 5, 12
	waitstate
	releaseall
	end

PokemonLeague_ChampionsRoom_EventScript_QuestLogEnd::
	call PokemonLeague_ChampionsRoom_EventScript_StopSceneTrigger
	releaseall
	end

PokemonLeague_ChampionsRoom_EventScript_Battle::
	call_if_eq VAR_STARTER_MON, 2, PokemonLeague_ChampionsRoom_EventScript_BattleSquirtle
	call_if_eq VAR_STARTER_MON, 1, PokemonLeague_ChampionsRoom_EventScript_BattleBulbasaur
	call_if_eq VAR_STARTER_MON, 0, PokemonLeague_ChampionsRoom_EventScript_BattleCharmander
	return

PokemonLeague_ChampionsRoom_EventScript_Rematch::
	call_if_eq VAR_STARTER_MON, 2, PokemonLeague_ChampionsRoom_EventScript_RematchSquirtle
	call_if_eq VAR_STARTER_MON, 1, PokemonLeague_ChampionsRoom_EventScript_RematchBulbasaur
	call_if_eq VAR_STARTER_MON, 0, PokemonLeague_ChampionsRoom_EventScript_RematchCharmander
	return

PokemonLeague_ChampionsRoom_EventScript_Intro::
	msgbox PokemonLeague_ChampionsRoom_Text_Intro
	return

PokemonLeague_ChampionsRoom_EventScript_RematchIntro::
	goto_if_set FLAG_SE_SINNOH_LEAGUE_CLEARED, PokemonLeague_ChampionsRoom_EventScript_RematchIntroFour @ Super Emerald
	msgbox PokemonLeague_ChampionsRoom_Text_RematchIntro
	return

PokemonLeague_ChampionsRoom_EventScript_BattleSquirtle::
	trainerbattle_no_intro TRAINER_CHAMPION_FIRST_SQUIRTLE, PokemonLeague_ChampionsRoom_Text_Defeat
	return

PokemonLeague_ChampionsRoom_EventScript_BattleBulbasaur::
	trainerbattle_no_intro TRAINER_CHAMPION_FIRST_BULBASAUR, PokemonLeague_ChampionsRoom_Text_Defeat
	return

PokemonLeague_ChampionsRoom_EventScript_BattleCharmander::
	trainerbattle_no_intro TRAINER_CHAMPION_FIRST_CHARMANDER, PokemonLeague_ChampionsRoom_Text_Defeat
	return

PokemonLeague_ChampionsRoom_EventScript_RematchSquirtle::
	trainerbattle_no_intro TRAINER_CHAMPION_REMATCH_SQUIRTLE, PokemonLeague_ChampionsRoom_Text_Defeat
	return

PokemonLeague_ChampionsRoom_EventScript_RematchBulbasaur::
	trainerbattle_no_intro TRAINER_CHAMPION_REMATCH_BULBASAUR, PokemonLeague_ChampionsRoom_Text_Defeat
	return

PokemonLeague_ChampionsRoom_EventScript_RematchCharmander::
	trainerbattle_no_intro TRAINER_CHAMPION_REMATCH_CHARMANDER, PokemonLeague_ChampionsRoom_Text_Defeat
	return

PokemonLeague_ChampionsRoom_Movement_PlayerEnter::
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

PokemonLeague_ChampionsRoom_Movement_LanceExit::
	walk_left
	walk_up
	walk_up
	walk_right
	walk_up
	walk_up
	walk_up
	walk_up
	delay_8
	set_invisible
	step_end

PokemonLeague_ChampionsRoom_Movement_PlayerExit::
	delay_16
	walk_left
	walk_up
	walk_up
	walk_up
	walk_right
	walk_up
	walk_up
	walk_up
	walk_up
	delay_8
	set_invisible
	step_end

PokemonLeague_ChampionsRoom_Movement_PlayerWatchOakEnter::
	delay_8
	walk_in_place_faster_down
	delay_16
	delay_16
	delay_16
	delay_16
	delay_16
	delay_16
	delay_16
	walk_in_place_faster_left
	step_end

PokemonLeague_ChampionsRoom_Movement_OakEnter::
	delay_16
	delay_16
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_left
	walk_up
	walk_up
	walk_in_place_faster_down
	delay_16
	step_end

PokemonLeague_ChampionsRoom_Movement_OakExit::
	walk_up
	walk_up
	walk_right
	walk_up
	walk_up
	walk_up
	walk_up
	delay_8
	set_invisible
	step_end

PokemonLeague_ChampionsRoom_Movement_RivalWatchOakEnter::
	delay_16
	delay_16
	delay_16
	delay_16
	delay_16
	delay_16
	delay_16
	delay_16
	delay_16
	walk_in_place_faster_left
	step_end

PokemonLeague_ChampionsRoom_Text_Intro::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Lance:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} I've been waiting for you,\n"
	.string "{PLAYER}!\p"
	.string "I knew that you, with your skills,\n"
	.string "would eventually reach me here.\p"
	.string "There's no need for words now.\p"
	.string "We will battle to determine who is\n"
	.string "the stronger of the two of us.\p"
	.string "As the most powerful trainer and\n"
	.string "as the Pokémon League champion…\p"
	.string "I, Lance the dragon master,\n"
	.string "accept your challenge!{PLAY_BGM}{MUS_RG_ENCOUNTER_GYM_LEADER}$"

PokemonLeague_ChampionsRoom_Text_RematchIntro::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Lance:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} {PLAYER}!\n"
	.string "So you've conquered Kanto too.\p"
	.string "My dragons have grown stronger\n"
	.string "while you were away.\p"
	.string "Come! Show me the power of a\n"
	.string "trainer who has seen three regions!{PLAY_BGM}{MUS_RG_ENCOUNTER_GYM_LEADER}$"

PokemonLeague_ChampionsRoom_EventScript_RematchIntroFour::
	msgbox PokemonLeague_ChampionsRoom_Text_RematchIntroFour
	return

PokemonLeague_ChampionsRoom_Text_RematchIntroFour::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Lance:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} {PLAYER}!\n"
	.string "So you've conquered Kanto too.\p"
	.string "My dragons have grown stronger\n"
	.string "while you were away.\p"
	.string "Come! Show me the power of a\n"
	.string "trainer who has seen four regions!{PLAY_BGM}{MUS_RG_ENCOUNTER_GYM_LEADER}$"

PokemonLeague_ChampionsRoom_Text_Defeat::
	.string "…It's over.\p"
	.string "But it's an odd feeling. I'm not\n"
	.string "angry that I lost. In fact, I feel\l"
	.string "happy.$"

PokemonLeague_ChampionsRoom_Text_Victory::
	.string "はーはッ！\n"
	.string "かった！　かった！　かった！\p"
	.string "{PLAYER}に　まける　ような\n"
	.string "おれさま　では　なーい！\p"
	.string "ま！　ポケモンの\n"
	.string "てんさい　{RIVAL}さま　あいてに\l"
	.string "ここまで　よく　がんばった！\p"
	.string "ほめて　つかわす！\n"
	.string "はーッ！　はーはッはッ！$"

PokemonLeague_ChampionsRoom_Text_PostBattle::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Lance:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} …Whew.\p"
	.string "You have become truly powerful,\n"
	.string "{PLAYER}.\p"
	.string "Your Pokémon have responded to\n"
	.string "your strong and upstanding nature.\p"
	.string "As a trainer, you will continue to\n"
	.string "grow strong with your Pokémon.\p"
	.string "{PLAYER}, come with me.\n"
	.string "There's something I want to show you.$"

PokemonLeague_ChampionsRoom_Text_OakPlayer::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Oak:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} {PLAYER}!$"

PokemonLeague_ChampionsRoom_Text_OakCongratulations::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Oak:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} So, you've won!\n"
	.string "Sincerely, congratulations!\p"
	.string "You've beaten Red, the strongest\n"
	.string "trainer I have ever known.\p"
	.string "The champion of Hoenn is now the\n"
	.string "champion of Kanto too!$"

PokemonLeague_ChampionsRoom_Text_OakImDisappointedRival::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Oak:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Red…\n"
	.string "You must be glad, aren't you?\p"
	.string "You've finally found a trainer who\n"
	.string "can stand up to you.\p"
	.string "…\p"
	.string "Hohoho! As quiet as ever.$"

PokemonLeague_ChampionsRoom_Text_OakPlayerComeWithMe::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Oak:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} {PLAYER}.\p"
	.string "You understand that your victory\n"
	.string "was not just your own doing.\p"
	.string "The bond you share with your\n"
	.string "Pokémon is marvelous.\p"
	.string "{PLAYER}!\n"
	.string "Come with me!$"

