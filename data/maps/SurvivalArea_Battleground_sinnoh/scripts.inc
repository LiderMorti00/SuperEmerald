SurvivalArea_Battleground_sinnoh_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, SurvivalArea_Battleground_OnTransitionSN
	map_script MAP_SCRIPT_ON_FRAME_TABLE, SurvivalArea_Battleground_OnFrameSN
	.byte 0

@ Super Emerald: daily visitors of the Battleground (from the Sinnoh repo)
SurvivalArea_Battleground_OnTransitionSN::
	setflag FLAG_SN_VISITED_BATTLEGROUND
	clearflag FLAG_SN_HIDE_BG_ROARK
	clearflag FLAG_SN_HIDE_BG_GARDENIA
	clearflag FLAG_SN_HIDE_BG_FANTINA
	clearflag FLAG_SN_HIDE_BG_MAYLENE
	clearflag FLAG_SN_HIDE_BG_WAKE
	clearflag FLAG_SN_HIDE_BG_BYRON
	clearflag FLAG_SN_HIDE_BG_CANDICE
	clearflag FLAG_SN_HIDE_BG_VOLKNER
	clearflag FLAG_SN_HIDE_BG_BUCK
	clearflag FLAG_SN_HIDE_BG_CHERYL
	clearflag FLAG_SN_HIDE_BG_RILEY
	clearflag FLAG_SN_HIDE_BG_MARLEY
	clearflag FLAG_SN_HIDE_BG_MIRA
	special SinnohBattlegroundSelect
	special SinnohBattlegroundMsgSet
	setflag FLAG_SN_HIDE_BG_BUCK_INTRO
	goto_if_set FLAG_SN_BG_BUCK_LEFT, SurvivalArea_Battleground_OnTransitionSN_Welcome
	clearflag FLAG_SN_HIDE_BG_BUCK_INTRO
SurvivalArea_Battleground_OnTransitionSN_Welcome::
	setvar VAR_TEMP_3, 0
	goto_if_set FLAG_SN_BG_WELCOMED, SurvivalArea_Battleground_OnTransitionSN_End
	setvar VAR_TEMP_3, 1
SurvivalArea_Battleground_OnTransitionSN_End::
	end

SurvivalArea_Battleground_OnFrameSN::
	map_script_2 VAR_TEMP_3, 1, SurvivalArea_Battleground_EventScript_SNWelcome
	.2byte 0

SurvivalArea_Battleground_EventScript_SNWelcome::
	lockall
	setvar VAR_TEMP_3, 0
	setflag FLAG_SN_BG_WELCOMED
	applymovement LOCALID_BG_EXPERT, Common_Movement_ExclamationMark
	waitmovement 0
	sn_walktoplayer LOCALID_BG_EXPERT, SN_SPEED_NORMAL, 0, 0
	waitmovement LOCALID_BG_EXPERT
	sn_playerface LOCALID_BG_EXPERT, 1
	waitmovement OBJ_EVENT_ID_PLAYER
	msgbox SurvivalArea_Battleground_Text_SNWelcome, MSGBOX_DEFAULT
	closemessage
	sn_walkto LOCALID_BG_EXPERT, 9, 3, SN_SPEED_NORMAL, DIR_SOUTH, 0, 0
	waitmovement LOCALID_BG_EXPERT
	releaseall
	end

SurvivalArea_Battleground_Text_SNWelcome::
	.string "Oh? You must be the champion from\n"
	.string "Hoenn! The gym leaders have told me\l"
	.string "all about you.\p"
	.string "Well, my young friend, you're always\n"
	.string "welcome here from now on!\p"
	.string "This is a private club where the best\n"
	.string "seek to better themselves.\p"
	.string "Famous trainers come from far-off\n"
	.string "regions just to battle here.\p"
	.string "Welcome to the Battleground!$"


SurvivalArea_Battleground_EventScript_PtNpc1::
	lock
	faceplayer
	goto_if_set FLAG_SN_BATTLED_STARK_MOUNTAIN_ROOM_3_HEATRAN, SurvivalArea_Battleground_EventScript_PtNpc1_MakeYourselfAtHome
	msgbox SurvivalArea_Battleground_Text_PtNpc1_0, MSGBOX_DEFAULT
	release
	end

SurvivalArea_Battleground_Text_PtNpc1_0::
	.string "What should we talk about today? …Ah,\n"
	.string "I know.\p"
	.string "Let me tell you about the volcano\n"
	.string "named Stark Mountain.\p"
	.string "That volcano dates to when Sinnoh was\n"
	.string "made by the melding of time and space.\p"
	.string "Fiery lava spilled out and pooled, and\n"
	.string "then it became a Pokémon.\p"
	.string "It's said the Magma Stone was used to\n"
	.string "keep the Pokémon pinned down.\p"
	.string "It kept the Pokémon from rampaging\n"
	.string "and the volcano from erupting.$"

SurvivalArea_Battleground_EventScript_PtNpc1_MakeYourselfAtHome::
	msgbox SurvivalArea_Battleground_Text_PtNpc1_1, MSGBOX_DEFAULT
	release
	end

SurvivalArea_Battleground_Text_PtNpc1_1::
	.string "Welcome to the Battleground! Make\n"
	.string "yourself at home like always.$"

@ Super Emerald: famous trainers from far-off regions visit the Battleground (three a day).
@ The Gym Leaders of Sinnoh are now rematched through Match Call, in their Gyms.
SurvivalArea_Battleground_EventScript_SNLeon::
	lock
	faceplayer
	goto_if_set FLAG_DAILY_SN_BG_ROARK, SurvivalArea_Battleground_EventScript_SNLeon_Done
	msgbox SurvivalArea_Battleground_Text_SNLeon_Ask, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SurvivalArea_Battleground_EventScript_SNLeon_No
	msgbox SurvivalArea_Battleground_Text_SNLeon_Intro, MSGBOX_DEFAULT
	closemessage
	cleartrainerflag TRAINER_BG_GUEST_LEON
	trainerbattle_no_intro TRAINER_BG_GUEST_LEON, SurvivalArea_Battleground_Text_SNLeon_Defeat
	setflag FLAG_DAILY_SN_BG_ROARK
SurvivalArea_Battleground_EventScript_SNLeon_Done::
	msgbox SurvivalArea_Battleground_Text_SNLeon_Done, MSGBOX_DEFAULT
	release
	end

SurvivalArea_Battleground_EventScript_SNLeon_No::
	msgbox SurvivalArea_Battleground_Text_SNLeon_No, MSGBOX_DEFAULT
	release
	end

SurvivalArea_Battleground_Text_SNLeon_Ask:
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Leon:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Hey there! I'm Leon, former\n"
	.string "Champion of the Galar region.\p"
	.string "I heard Sinnoh's Battleground is\n"
	.string "where the strongest meet.\p"
	.string "How about a champion time battle?$"

SurvivalArea_Battleground_Text_SNLeon_Intro:
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Leon:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Brilliant! Let's have a\n"
	.string "champion time!$"

SurvivalArea_Battleground_Text_SNLeon_Defeat:
	.string "What a battle! That was the\n"
	.string "best kind of champion time!$"

SurvivalArea_Battleground_Text_SNLeon_Done:
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Leon:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} I got a bit lost on my way here…\n"
	.string "But it was worth it!\p"
	.string "Let's battle again another day!$"

SurvivalArea_Battleground_Text_SNLeon_No:
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Leon:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} No? Well, I'll be right here\n"
	.string "if you change your mind!$"

SurvivalArea_Battleground_EventScript_SNDiantha::
	lock
	faceplayer
	goto_if_set FLAG_DAILY_SN_BG_GARDENIA, SurvivalArea_Battleground_EventScript_SNDiantha_Done
	msgbox SurvivalArea_Battleground_Text_SNDiantha_Ask, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SurvivalArea_Battleground_EventScript_SNDiantha_No
	msgbox SurvivalArea_Battleground_Text_SNDiantha_Intro, MSGBOX_DEFAULT
	closemessage
	cleartrainerflag TRAINER_BG_GUEST_DIANTHA
	trainerbattle_no_intro TRAINER_BG_GUEST_DIANTHA, SurvivalArea_Battleground_Text_SNDiantha_Defeat
	setflag FLAG_DAILY_SN_BG_GARDENIA
SurvivalArea_Battleground_EventScript_SNDiantha_Done::
	msgbox SurvivalArea_Battleground_Text_SNDiantha_Done, MSGBOX_DEFAULT
	release
	end

SurvivalArea_Battleground_EventScript_SNDiantha_No::
	msgbox SurvivalArea_Battleground_Text_SNDiantha_No, MSGBOX_DEFAULT
	release
	end

SurvivalArea_Battleground_Text_SNDiantha_Ask:
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Diantha:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Bonjour! I'm Diantha, Champion\n"
	.string "of the Kalos region.\p"
	.string "Between my films, I love a good\n"
	.string "battle. Will you be my co-star?$"

SurvivalArea_Battleground_Text_SNDiantha_Intro:
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Diantha:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Wonderful! Let the cameras\n"
	.string "roll!$"

SurvivalArea_Battleground_Text_SNDiantha_Defeat:
	.string "Magnifique! You were the star\n"
	.string "of this scene.$"

SurvivalArea_Battleground_Text_SNDiantha_Done:
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Diantha:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Thank you for the battle.\n"
	.string "It was truly beautiful.\p"
	.string "Come back tomorrow for another\n"
	.string "take!$"

SurvivalArea_Battleground_Text_SNDiantha_No:
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Diantha:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Oh, what a pity…\n"
	.string "Maybe next time, then.$"

SurvivalArea_Battleground_EventScript_SNIris::
	lock
	faceplayer
	goto_if_set FLAG_DAILY_SN_BG_FANTINA, SurvivalArea_Battleground_EventScript_SNIris_Done
	msgbox SurvivalArea_Battleground_Text_SNIris_Ask, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SurvivalArea_Battleground_EventScript_SNIris_No
	msgbox SurvivalArea_Battleground_Text_SNIris_Intro, MSGBOX_DEFAULT
	closemessage
	cleartrainerflag TRAINER_BG_GUEST_IRIS
	trainerbattle_no_intro TRAINER_BG_GUEST_IRIS, SurvivalArea_Battleground_Text_SNIris_Defeat
	setflag FLAG_DAILY_SN_BG_FANTINA
SurvivalArea_Battleground_EventScript_SNIris_Done::
	msgbox SurvivalArea_Battleground_Text_SNIris_Done, MSGBOX_DEFAULT
	release
	end

SurvivalArea_Battleground_EventScript_SNIris_No::
	msgbox SurvivalArea_Battleground_Text_SNIris_No, MSGBOX_DEFAULT
	release
	end

SurvivalArea_Battleground_Text_SNIris_Ask:
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Iris:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Hi! I'm Iris, Champion of\n"
	.string "the Unova region!\p"
	.string "My Dragon-type friends want\n"
	.string "to battle you! OK?$"

SurvivalArea_Battleground_Text_SNIris_Intro:
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Iris:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Yay! Let's go, everyone!$"

SurvivalArea_Battleground_Text_SNIris_Defeat:
	.string "Wow! You and your Pokémon\n"
	.string "are really in sync!$"

SurvivalArea_Battleground_Text_SNIris_Done:
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Iris:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} That was so much fun!\n"
	.string "My dragons had a blast!\p"
	.string "Let's play again tomorrow!$"

SurvivalArea_Battleground_Text_SNIris_No:
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Iris:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Aww… Come back when you're\n"
	.string "ready, OK?$"

SurvivalArea_Battleground_EventScript_SNMarnie::
	lock
	faceplayer
	goto_if_set FLAG_DAILY_SN_BG_MAYLENE, SurvivalArea_Battleground_EventScript_SNMarnie_Done
	msgbox SurvivalArea_Battleground_Text_SNMarnie_Ask, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SurvivalArea_Battleground_EventScript_SNMarnie_No
	msgbox SurvivalArea_Battleground_Text_SNMarnie_Intro, MSGBOX_DEFAULT
	closemessage
	cleartrainerflag TRAINER_BG_GUEST_MARNIE
	trainerbattle_no_intro TRAINER_BG_GUEST_MARNIE, SurvivalArea_Battleground_Text_SNMarnie_Defeat
	setflag FLAG_DAILY_SN_BG_MAYLENE
SurvivalArea_Battleground_EventScript_SNMarnie_Done::
	msgbox SurvivalArea_Battleground_Text_SNMarnie_Done, MSGBOX_DEFAULT
	release
	end

SurvivalArea_Battleground_EventScript_SNMarnie_No::
	msgbox SurvivalArea_Battleground_Text_SNMarnie_No, MSGBOX_DEFAULT
	release
	end

SurvivalArea_Battleground_Text_SNMarnie_Ask:
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Marnie:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} …Hey. I'm Marnie, Gym Leader\n"
	.string "of Spikemuth, in Galar.\p"
	.string "Heard you're tough.\n"
	.string "Wanna battle?$"

SurvivalArea_Battleground_Text_SNMarnie_Intro:
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Marnie:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Good. Don't hold back.$"

SurvivalArea_Battleground_Text_SNMarnie_Defeat:
	.string "…You're good. Really good.$"

SurvivalArea_Battleground_Text_SNMarnie_Done:
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Marnie:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} That was a proper battle.\n"
	.string "Thanks.\p"
	.string "Come back tomorrow if you\n"
	.string "want another.$"

SurvivalArea_Battleground_Text_SNMarnie_No:
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Marnie:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} …Fine. Your loss.$"

SurvivalArea_Battleground_EventScript_SNRaihan::
	lock
	faceplayer
	goto_if_set FLAG_DAILY_SN_BG_WAKE, SurvivalArea_Battleground_EventScript_SNRaihan_Done
	msgbox SurvivalArea_Battleground_Text_SNRaihan_Ask, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SurvivalArea_Battleground_EventScript_SNRaihan_No
	msgbox SurvivalArea_Battleground_Text_SNRaihan_Intro, MSGBOX_DEFAULT
	closemessage
	cleartrainerflag TRAINER_BG_GUEST_RAIHAN
	trainerbattle_no_intro TRAINER_BG_GUEST_RAIHAN, SurvivalArea_Battleground_Text_SNRaihan_Defeat
	setflag FLAG_DAILY_SN_BG_WAKE
SurvivalArea_Battleground_EventScript_SNRaihan_Done::
	msgbox SurvivalArea_Battleground_Text_SNRaihan_Done, MSGBOX_DEFAULT
	release
	end

SurvivalArea_Battleground_EventScript_SNRaihan_No::
	msgbox SurvivalArea_Battleground_Text_SNRaihan_No, MSGBOX_DEFAULT
	release
	end

SurvivalArea_Battleground_Text_SNRaihan_Ask:
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Raihan:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Yo! The name's Raihan, Gym\n"
	.string "Leader of Hammerlocke, in Galar.\p"
	.string "I came to find strong trainers.\n"
	.string "Let's battle and grab a selfie!$"

SurvivalArea_Battleground_Text_SNRaihan_Intro:
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Raihan:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Yeah! Let the storm roll in!$"

SurvivalArea_Battleground_Text_SNRaihan_Defeat:
	.string "Ha! What a battle!\n"
	.string "That one's going in my feed!$"

SurvivalArea_Battleground_Text_SNRaihan_Done:
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Raihan:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Next time, the weather's gonna\n"
	.string "be on my side!\p"
	.string "Come back tomorrow, rival!$"

SurvivalArea_Battleground_Text_SNRaihan_No:
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Raihan:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Huh? No battle? Well, I'll\n"
	.string "just take a selfie, then.$"

SurvivalArea_Battleground_EventScript_SNAlder::
	lock
	faceplayer
	goto_if_set FLAG_DAILY_SN_BG_BYRON, SurvivalArea_Battleground_EventScript_SNAlder_Done
	msgbox SurvivalArea_Battleground_Text_SNAlder_Ask, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SurvivalArea_Battleground_EventScript_SNAlder_No
	msgbox SurvivalArea_Battleground_Text_SNAlder_Intro, MSGBOX_DEFAULT
	closemessage
	cleartrainerflag TRAINER_BG_GUEST_ALDER
	trainerbattle_no_intro TRAINER_BG_GUEST_ALDER, SurvivalArea_Battleground_Text_SNAlder_Defeat
	setflag FLAG_DAILY_SN_BG_BYRON
SurvivalArea_Battleground_EventScript_SNAlder_Done::
	msgbox SurvivalArea_Battleground_Text_SNAlder_Done, MSGBOX_DEFAULT
	release
	end

SurvivalArea_Battleground_EventScript_SNAlder_No::
	msgbox SurvivalArea_Battleground_Text_SNAlder_No, MSGBOX_DEFAULT
	release
	end

SurvivalArea_Battleground_Text_SNAlder_Ask:
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Alder:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Hah! I'm Alder, once Champion\n"
	.string "of the Unova region.\p"
	.string "I travel the world to meet\n"
	.string "trainers. Shall we battle?$"

SurvivalArea_Battleground_Text_SNAlder_Intro:
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Alder:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Splendid! Show me the bond with\n"
	.string "your Pokémon!$"

SurvivalArea_Battleground_Text_SNAlder_Defeat:
	.string "Bwahahaha! I knew it!\n"
	.string "Your Pokémon trust you!$"

SurvivalArea_Battleground_Text_SNAlder_Done:
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Alder:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Battling you was a joy!\n"
	.string "Come back tomorrow, my friend!$"

SurvivalArea_Battleground_Text_SNAlder_No:
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Alder:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Ho ho! Another time, then.$"

SurvivalArea_Battleground_EventScript_SNIono::
	lock
	faceplayer
	goto_if_set FLAG_DAILY_SN_BG_CANDICE, SurvivalArea_Battleground_EventScript_SNIono_Done
	msgbox SurvivalArea_Battleground_Text_SNIono_Ask, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SurvivalArea_Battleground_EventScript_SNIono_No
	msgbox SurvivalArea_Battleground_Text_SNIono_Intro, MSGBOX_DEFAULT
	closemessage
	cleartrainerflag TRAINER_BG_GUEST_IONO
	trainerbattle_no_intro TRAINER_BG_GUEST_IONO, SurvivalArea_Battleground_Text_SNIono_Defeat
	setflag FLAG_DAILY_SN_BG_CANDICE
SurvivalArea_Battleground_EventScript_SNIono_Done::
	msgbox SurvivalArea_Battleground_Text_SNIono_Done, MSGBOX_DEFAULT
	release
	end

SurvivalArea_Battleground_EventScript_SNIono_No::
	msgbox SurvivalArea_Battleground_Text_SNIono_No, MSGBOX_DEFAULT
	release
	end

SurvivalArea_Battleground_Text_SNIono_Ask:
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Iono:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Hey hey hey! It's Iono, Gym\n"
	.string "Leader of Levincia, in Paldea!\p"
	.string "My stream needs a battle! Will\n"
	.string "you be my special guest?$"

SurvivalArea_Battleground_Text_SNIono_Intro:
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Iono:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Yay! We're going live!$"

SurvivalArea_Battleground_Text_SNIono_Defeat:
	.string "Wow! The chat is going wild!$"

SurvivalArea_Battleground_Text_SNIono_Done:
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Iono:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} That stream was a hit!\n"
	.string "Thanks for being my guest!\p"
	.string "Come back tomorrow for another\n"
	.string "episode!$"

SurvivalArea_Battleground_Text_SNIono_No:
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Iono:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Aww, no stream today?\n"
	.string "Boo…$"

SurvivalArea_Battleground_EventScript_SNLarry::
	lock
	faceplayer
	goto_if_set FLAG_DAILY_SN_BG_VOLKNER, SurvivalArea_Battleground_EventScript_SNLarry_Done
	msgbox SurvivalArea_Battleground_Text_SNLarry_Ask, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SurvivalArea_Battleground_EventScript_SNLarry_No
	msgbox SurvivalArea_Battleground_Text_SNLarry_Intro, MSGBOX_DEFAULT
	closemessage
	cleartrainerflag TRAINER_BG_GUEST_LARRY
	trainerbattle_no_intro TRAINER_BG_GUEST_LARRY, SurvivalArea_Battleground_Text_SNLarry_Defeat
	setflag FLAG_DAILY_SN_BG_VOLKNER
SurvivalArea_Battleground_EventScript_SNLarry_Done::
	msgbox SurvivalArea_Battleground_Text_SNLarry_Done, MSGBOX_DEFAULT
	release
	end

SurvivalArea_Battleground_EventScript_SNLarry_No::
	msgbox SurvivalArea_Battleground_Text_SNLarry_No, MSGBOX_DEFAULT
	release
	end

SurvivalArea_Battleground_Text_SNLarry_Ask:
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Larry:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} …I'm Larry. Elite Four and Gym\n"
	.string "Leader in Paldea. Also, office\l"
	.string "worker.\p"
	.string "My boss sent me here. Let's just\n"
	.string "get this battle over with, OK?$"

SurvivalArea_Battleground_Text_SNLarry_Intro:
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Larry:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} All right. Let's keep it simple.$"

SurvivalArea_Battleground_Text_SNLarry_Defeat:
	.string "Hmm… That was more work than I\n"
	.string "expected.$"

SurvivalArea_Battleground_Text_SNLarry_Done:
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Larry:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Now I can file my report.\n"
	.string "Come back tomorrow, I guess.$"

SurvivalArea_Battleground_Text_SNLarry_No:
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Larry:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Oh. That's fine with me.\n"
	.string "Less overtime.$"

SurvivalArea_Battleground_EventScript_SNBuck::
	lock
	faceplayer
	goto_if_set FLAG_DAILY_SN_BG_BUCK, SurvivalArea_Battleground_EventScript_SNBuck_Done
	call SurvivalArea_Battleground_EventScript_SNBuck_Ask
	goto_if_eq VAR_RESULT, NO, SurvivalArea_Battleground_EventScript_SNBuck_No
	call_if_eq VAR_TEMP_4, 0, SurvivalArea_Battleground_EventScript_SNBuck_Intro1
	call_if_eq VAR_TEMP_4, 1, SurvivalArea_Battleground_EventScript_SNBuck_Intro2
	closemessage
	trainerbattle_no_intro TRAINER_GRUNT_MAGMA_HIDEOUT_7_SINNOH, SurvivalArea_Battleground_EventScript_SNBuck_Lose
	setflag FLAG_DAILY_SN_BG_BUCK
	goto SurvivalArea_Battleground_EventScript_SNBuck_Done
	end

SurvivalArea_Battleground_EventScript_SNBuck_Done::
	goto_if_eq VAR_TEMP_4, 1, SurvivalArea_Battleground_EventScript_SNBuck_Done2
	msgbox SurvivalArea_Battleground_EventScript_SNBuck_Text_Defeat, MSGBOX_DEFAULT
	release
	end

SurvivalArea_Battleground_EventScript_SNBuck_Text_Defeat::
	.string "{TEXT_COLORS GREEN LIGHT_GREEN WHITE}Buck:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Fweh! Too much!\p"
	.string "I guess I'll better my team at the\n"
	.string "Battle Tower.$"

SurvivalArea_Battleground_EventScript_SNBuck_Done2::
	msgbox SurvivalArea_Battleground_EventScript_SNBuck_Text_Defeat2, MSGBOX_DEFAULT
	release
	end

SurvivalArea_Battleground_EventScript_SNBuck_Text_Defeat2::
	.string "{TEXT_COLORS GREEN LIGHT_GREEN WHITE}Buck:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Fweh! Too much!\p"
	.string "I guess I'll better my team on STARK\n"
	.string "MOUNTAIN!$"

SurvivalArea_Battleground_EventScript_SNBuck_Lose::
	.string "Buck: Well done! That was a great\n"
	.string "battle!$"

SurvivalArea_Battleground_EventScript_SNBuck_Intro2::
	msgbox SurvivalArea_Battleground_EventScript_SNBuck_Text_Intro2, MSGBOX_DEFAULT
	return

SurvivalArea_Battleground_EventScript_SNBuck_Text_Intro2::
	.string "{TEXT_COLORS GREEN LIGHT_GREEN WHITE}Buck:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} I can feel my Pokémon shivering\n"
	.string "inside their Poké Balls!\p"
	.string "It's out of anticipation, not fear!$"

SurvivalArea_Battleground_EventScript_SNBuck_Intro1::
	msgbox SurvivalArea_Battleground_EventScript_SNBuck_Text_Intro, MSGBOX_DEFAULT
	return

SurvivalArea_Battleground_EventScript_SNBuck_Text_Intro::
	.string "{TEXT_COLORS GREEN LIGHT_GREEN WHITE}Buck:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} …I'm telling you right now. I'm\n"
	.string "seriously tough. Act surprised!$"

SurvivalArea_Battleground_EventScript_SNBuck_No::
	setflag FLAG_TEMP_19
	goto_if_eq VAR_TEMP_4, 1, SurvivalArea_Battleground_EventScript_SNBuck_No2
	msgbox SurvivalArea_Battleground_EventScript_SNBuck_Text_DeclinedBattle, MSGBOX_DEFAULT
	release
	end

SurvivalArea_Battleground_EventScript_SNBuck_Text_DeclinedBattle::
	.string "{TEXT_COLORS GREEN LIGHT_GREEN WHITE}Buck:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Huh, what? That takes the wind\n"
	.string "out of my sails.\p"
	.string "Well, since you're here, kick back, make\n"
	.string "yourself at home, and all that.$"

SurvivalArea_Battleground_EventScript_SNBuck_No2::
	msgbox SurvivalArea_Battleground_EventScript_SNBuck_Text_DeclinedBattle2, MSGBOX_DEFAULT
	release
	end

SurvivalArea_Battleground_EventScript_SNBuck_Text_DeclinedBattle2::
	.string "{TEXT_COLORS GREEN LIGHT_GREEN WHITE}Buck:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Hey! This place! It's named the\n"
	.string "Battleground for a reason!$"

SurvivalArea_Battleground_EventScript_SNBuck_Ask::
	goto_if_eq VAR_TEMP_4, 1, SurvivalArea_Battleground_EventScript_SNBuck_Ask2
	goto_if_set FLAG_TEMP_19, SurvivalArea_Battleground_EventScript_SNBuck_AskAgain1
	msgbox SurvivalArea_Battleground_EventScript_SNBuck_Text_AskBattle, MSGBOX_YESNO
	return

SurvivalArea_Battleground_EventScript_SNBuck_Text_AskBattle::
	.string "{TEXT_COLORS GREEN LIGHT_GREEN WHITE}Buck:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Ehehehe! You're here at last!\n"
	.string "Let's not waste time! Let's do this!$"

SurvivalArea_Battleground_EventScript_SNBuck_AskAgain1::
	msgbox SurvivalArea_Battleground_EventScript_SNBuck_Text_AskBattleAgain, MSGBOX_YESNO
	return

SurvivalArea_Battleground_EventScript_SNBuck_Text_AskBattleAgain::
	.string "{TEXT_COLORS GREEN LIGHT_GREEN WHITE}Buck:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} What? What?! So we are going to\n"
	.string "battle?$"

SurvivalArea_Battleground_EventScript_SNBuck_Ask2::
	goto_if_set FLAG_TEMP_19, SurvivalArea_Battleground_EventScript_SNBuck_AskAgain2
	msgbox SurvivalArea_Battleground_EventScript_SNBuck_Text_AskBattle2, MSGBOX_YESNO
	return

SurvivalArea_Battleground_EventScript_SNBuck_Text_AskBattle2::
	.string "{TEXT_COLORS GREEN LIGHT_GREEN WHITE}Buck:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} One, there's no shortcuts in the\n"
	.string "way of Pokémon!\p"
	.string "Two… Never mind that, let's do this!$"

SurvivalArea_Battleground_EventScript_SNBuck_AskAgain2::
	msgbox SurvivalArea_Battleground_EventScript_SNBuck_Text_AskBattleAgain2, MSGBOX_YESNO
	return

SurvivalArea_Battleground_EventScript_SNBuck_Text_AskBattleAgain2::
	.string "{TEXT_COLORS GREEN LIGHT_GREEN WHITE}Buck:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} So? Do you feel like battling\n"
	.string "now?$"

SurvivalArea_Battleground_EventScript_SNCheryl::
	lock
	faceplayer
	goto_if_set FLAG_DAILY_SN_BG_CHERYL, SurvivalArea_Battleground_EventScript_SNCheryl_Done
	call SurvivalArea_Battleground_EventScript_SNCheryl_Ask
	goto_if_eq VAR_RESULT, NO, SurvivalArea_Battleground_EventScript_SNCheryl_No
	call_if_eq VAR_TEMP_4, 0, SurvivalArea_Battleground_EventScript_SNCheryl_Intro1
	call_if_eq VAR_TEMP_4, 1, SurvivalArea_Battleground_EventScript_SNCheryl_Intro2
	closemessage
	trainerbattle_no_intro TRAINER_GRUNT_MAGMA_HIDEOUT_8_SINNOH, SurvivalArea_Battleground_EventScript_SNCheryl_Lose
	setflag FLAG_DAILY_SN_BG_CHERYL
	goto SurvivalArea_Battleground_EventScript_SNCheryl_Done
	end

SurvivalArea_Battleground_EventScript_SNCheryl_Done::
	goto_if_eq VAR_TEMP_4, 1, SurvivalArea_Battleground_EventScript_SNCheryl_Done2
	msgbox SurvivalArea_Battleground_EventScript_SNCheryl_Text_Defeat, MSGBOX_DEFAULT
	release
	end

SurvivalArea_Battleground_EventScript_SNCheryl_Text_Defeat::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Cheryl:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Thank you, {PLAYER}!\p"
	.string "Thanks to you, my adorable Pokémon\n"
	.string "became a little tougher.$"

SurvivalArea_Battleground_EventScript_SNCheryl_Done2::
	msgbox SurvivalArea_Battleground_EventScript_SNCheryl_Text_Defeat2, MSGBOX_DEFAULT
	release
	end

SurvivalArea_Battleground_EventScript_SNCheryl_Text_Defeat2::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Cheryl:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Being a trainer isn't easy.\p"
	.string "The more you battle, the more you\n"
	.string "discover.\p"
	.string "But, you know? I love Pokémon for that,\n"
	.string "too!$"

SurvivalArea_Battleground_EventScript_SNCheryl_Lose::
	.string "Cheryl: Well done! That was a great\n"
	.string "battle!$"

SurvivalArea_Battleground_EventScript_SNCheryl_Intro2::
	msgbox SurvivalArea_Battleground_EventScript_SNCheryl_Text_Intro2, MSGBOX_DEFAULT
	return

SurvivalArea_Battleground_EventScript_SNCheryl_Text_Intro2::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Cheryl:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} I should warn you, my Pokémon\n"
	.string "can be quite rambunctious.$"

SurvivalArea_Battleground_EventScript_SNCheryl_Intro1::
	msgbox SurvivalArea_Battleground_EventScript_SNCheryl_Text_Intro, MSGBOX_DEFAULT
	return

SurvivalArea_Battleground_EventScript_SNCheryl_Text_Intro::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Cheryl:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} My Pokémon have been itching\n"
	.string "for a battle.$"

SurvivalArea_Battleground_EventScript_SNCheryl_No::
	setflag FLAG_TEMP_1A
	goto_if_eq VAR_TEMP_4, 1, SurvivalArea_Battleground_EventScript_SNCheryl_No2
	msgbox SurvivalArea_Battleground_EventScript_SNCheryl_Text_DeclinedBattle, MSGBOX_DEFAULT
	release
	end

SurvivalArea_Battleground_EventScript_SNCheryl_Text_DeclinedBattle::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Cheryl:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Oh, but my Pokémon were itching\n"
	.string "for a battle…$"

SurvivalArea_Battleground_EventScript_SNCheryl_No2::
	msgbox SurvivalArea_Battleground_EventScript_SNCheryl_Text_DeclinedBattle2, MSGBOX_DEFAULT
	release
	end

SurvivalArea_Battleground_EventScript_SNCheryl_Text_DeclinedBattle2::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Cheryl:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Giggle…\p"
	.string "Pokémon would get worn out if we\n"
	.string "battled all the time, wouldn't they?$"

SurvivalArea_Battleground_EventScript_SNCheryl_Ask::
	goto_if_eq VAR_TEMP_4, 1, SurvivalArea_Battleground_EventScript_SNCheryl_Ask2
	goto_if_set FLAG_TEMP_1A, SurvivalArea_Battleground_EventScript_SNCheryl_AskAgain1
	msgbox SurvivalArea_Battleground_EventScript_SNCheryl_Text_AskBattle, MSGBOX_YESNO
	return

SurvivalArea_Battleground_EventScript_SNCheryl_Text_AskBattle::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Cheryl:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Oh, hello. You must be the\n"
	.string "champion everyone talks about.\p"
	.string "Would you be my opponent of the day?$"

SurvivalArea_Battleground_EventScript_SNCheryl_AskAgain1::
	msgbox SurvivalArea_Battleground_EventScript_SNCheryl_Text_AskBattleAgain, MSGBOX_YESNO
	return

SurvivalArea_Battleground_EventScript_SNCheryl_Text_AskBattleAgain::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Cheryl:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} {PLAYER}, may I ask you for a\n"
	.string "battle?$"

SurvivalArea_Battleground_EventScript_SNCheryl_Ask2::
	goto_if_set FLAG_TEMP_1A, SurvivalArea_Battleground_EventScript_SNCheryl_AskAgain2
	msgbox SurvivalArea_Battleground_EventScript_SNCheryl_Text_AskBattle2, MSGBOX_YESNO
	return

SurvivalArea_Battleground_EventScript_SNCheryl_Text_AskBattle2::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Cheryl:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} It's been a long time… Hasn't\n"
	.string "it?\p"
	.string "Would you care to have a battle with\n"
	.string "me?$"

SurvivalArea_Battleground_EventScript_SNCheryl_AskAgain2::
	msgbox SurvivalArea_Battleground_EventScript_SNCheryl_Text_AskBattleAgain2, MSGBOX_YESNO
	return

SurvivalArea_Battleground_EventScript_SNCheryl_Text_AskBattleAgain2::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Cheryl:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} …Yes? Would you like to battle\n"
	.string "after all?$"

SurvivalArea_Battleground_EventScript_SNRiley::
	lock
	faceplayer
	goto_if_set FLAG_DAILY_SN_BG_RILEY, SurvivalArea_Battleground_EventScript_SNRiley_Done
	call SurvivalArea_Battleground_EventScript_SNRiley_Ask
	goto_if_eq VAR_RESULT, NO, SurvivalArea_Battleground_EventScript_SNRiley_No
	call_if_eq VAR_TEMP_4, 0, SurvivalArea_Battleground_EventScript_SNRiley_Intro1
	call_if_eq VAR_TEMP_4, 1, SurvivalArea_Battleground_EventScript_SNRiley_Intro2
	closemessage
	trainerbattle_no_intro TRAINER_GRUNT_MAGMA_HIDEOUT_9_SINNOH, SurvivalArea_Battleground_EventScript_SNRiley_Lose
	setflag FLAG_DAILY_SN_BG_RILEY
	goto SurvivalArea_Battleground_EventScript_SNRiley_Done
	end

SurvivalArea_Battleground_EventScript_SNRiley_Done::
	goto_if_eq VAR_TEMP_4, 1, SurvivalArea_Battleground_EventScript_SNRiley_Done2
	msgbox SurvivalArea_Battleground_EventScript_SNRiley_Text_Defeat, MSGBOX_DEFAULT
	release
	end

SurvivalArea_Battleground_EventScript_SNRiley_Text_Defeat::
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Riley:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Know your enemy.\p"
	.string "If you know your opponent's Pokémon\n"
	.string "and what moves they use…\p"
	.string "If you have intelligence like that,\n"
	.string "your chances of winning are much\l"
	.string "improved.$"

SurvivalArea_Battleground_EventScript_SNRiley_Done2::
	msgbox SurvivalArea_Battleground_EventScript_SNRiley_Text_Defeat2, MSGBOX_DEFAULT
	release
	end

SurvivalArea_Battleground_EventScript_SNRiley_Text_Defeat2::
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Riley:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} If I weren't on Iron Island\n"
	.string "then…\p"
	.string "If you hadn't arrived on Iron Island\n"
	.string "then…\p"
	.string "Perhaps we would have never met. Or,\n"
	.string "would we have met elsewhere?$"

SurvivalArea_Battleground_EventScript_SNRiley_Lose::
	.string "Riley: Well done! That was a great\n"
	.string "battle!$"

SurvivalArea_Battleground_EventScript_SNRiley_Intro2::
	msgbox SurvivalArea_Battleground_EventScript_SNRiley_Text_Intro2, MSGBOX_DEFAULT
	return

SurvivalArea_Battleground_EventScript_SNRiley_Text_Intro2::
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Riley:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} We're pulling out all the stops to\n"
	.string "put your Pokémon down.$"

SurvivalArea_Battleground_EventScript_SNRiley_Intro1::
	msgbox SurvivalArea_Battleground_EventScript_SNRiley_Text_Intro, MSGBOX_DEFAULT
	return

SurvivalArea_Battleground_EventScript_SNRiley_Text_Intro::
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Riley:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Battling is our way of greeting!$"

SurvivalArea_Battleground_EventScript_SNRiley_No::
	setflag FLAG_TEMP_1B
	goto_if_eq VAR_TEMP_4, 1, SurvivalArea_Battleground_EventScript_SNRiley_No2
	msgbox SurvivalArea_Battleground_EventScript_SNRiley_Text_DeclinedBattle, MSGBOX_DEFAULT
	release
	end

SurvivalArea_Battleground_EventScript_SNRiley_Text_DeclinedBattle::
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Riley:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} All right, then. So, what've you\n"
	.string "got to tell me?$"

SurvivalArea_Battleground_EventScript_SNRiley_No2::
	msgbox SurvivalArea_Battleground_EventScript_SNRiley_Text_DeclinedBattle2, MSGBOX_DEFAULT
	release
	end

SurvivalArea_Battleground_EventScript_SNRiley_Text_DeclinedBattle2::
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Riley:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Oh, all right. Then we'll wait till\n"
	.string "you're ready.$"

SurvivalArea_Battleground_EventScript_SNRiley_Ask::
	goto_if_eq VAR_TEMP_4, 1, SurvivalArea_Battleground_EventScript_SNRiley_Ask2
	goto_if_set FLAG_TEMP_1B, SurvivalArea_Battleground_EventScript_SNRiley_AskAgain1
	msgbox SurvivalArea_Battleground_EventScript_SNRiley_Text_AskBattle, MSGBOX_YESNO
	return

SurvivalArea_Battleground_EventScript_SNRiley_Text_AskBattle::
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Riley:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} You and I, we're both trainers.\p"
	.string "Let's forego the small talk and\n"
	.string "proceed right to battle.\p"
	.string "That's my style!$"

SurvivalArea_Battleground_EventScript_SNRiley_AskAgain1::
	msgbox SurvivalArea_Battleground_EventScript_SNRiley_Text_AskBattleAgain, MSGBOX_YESNO
	return

SurvivalArea_Battleground_EventScript_SNRiley_Text_AskBattleAgain::
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Riley:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} See? It just doesn't feel right\n"
	.string "if we don't battle, does it?$"

SurvivalArea_Battleground_EventScript_SNRiley_Ask2::
	goto_if_set FLAG_TEMP_1B, SurvivalArea_Battleground_EventScript_SNRiley_AskAgain2
	msgbox SurvivalArea_Battleground_EventScript_SNRiley_Text_AskBattle2, MSGBOX_YESNO
	return

SurvivalArea_Battleground_EventScript_SNRiley_Text_AskBattle2::
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Riley:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Hi. Long time, no see.\p"
	.string "If it's all right with you, I'd like to\n"
	.string "challenge you to a battle right now.$"

SurvivalArea_Battleground_EventScript_SNRiley_AskAgain2::
	msgbox SurvivalArea_Battleground_EventScript_SNRiley_Text_AskBattleAgain2, MSGBOX_YESNO
	return

SurvivalArea_Battleground_EventScript_SNRiley_Text_AskBattleAgain2::
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Riley:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} That look you have… I take it\n"
	.string "you're ready for our battle?$"

SurvivalArea_Battleground_EventScript_SNMarley::
	lock
	faceplayer
	goto_if_set FLAG_DAILY_SN_BG_MARLEY, SurvivalArea_Battleground_EventScript_SNMarley_Done
	call SurvivalArea_Battleground_EventScript_SNMarley_Ask
	goto_if_eq VAR_RESULT, NO, SurvivalArea_Battleground_EventScript_SNMarley_No
	call_if_eq VAR_TEMP_4, 0, SurvivalArea_Battleground_EventScript_SNMarley_Intro1
	call_if_eq VAR_TEMP_4, 1, SurvivalArea_Battleground_EventScript_SNMarley_Intro2
	closemessage
	trainerbattle_no_intro TRAINER_GRUNT_MAGMA_HIDEOUT_10_SINNOH, SurvivalArea_Battleground_EventScript_SNMarley_Lose
	setflag FLAG_DAILY_SN_BG_MARLEY
	goto SurvivalArea_Battleground_EventScript_SNMarley_Done
	end

SurvivalArea_Battleground_EventScript_SNMarley_Done::
	goto_if_eq VAR_TEMP_4, 1, SurvivalArea_Battleground_EventScript_SNMarley_Done2
	msgbox SurvivalArea_Battleground_EventScript_SNMarley_Text_Defeat, MSGBOX_DEFAULT
	release
	end

SurvivalArea_Battleground_EventScript_SNMarley_Text_Defeat::
	.string "{TEXT_COLORS GREEN LIGHT_GREEN WHITE}Marley:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} …You're so strong. It makes me\n"
	.string "feel happy.\p"
	.string "…I don't know why. This is a strange\n"
	.string "feeling…$"

SurvivalArea_Battleground_EventScript_SNMarley_Done2::
	msgbox SurvivalArea_Battleground_EventScript_SNMarley_Text_Defeat2, MSGBOX_DEFAULT
	release
	end

SurvivalArea_Battleground_EventScript_SNMarley_Text_Defeat2::
	.string "{TEXT_COLORS GREEN LIGHT_GREEN WHITE}Marley:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} …I might like battling with you.\p"
	.string "…Just a little. Only a little tiny bit.$"

SurvivalArea_Battleground_EventScript_SNMarley_Lose::
	.string "Marley: Well done! That was a great\n"
	.string "battle!$"

SurvivalArea_Battleground_EventScript_SNMarley_Intro2::
	msgbox SurvivalArea_Battleground_EventScript_SNMarley_Text_Intro2, MSGBOX_DEFAULT
	return

SurvivalArea_Battleground_EventScript_SNMarley_Text_Intro2::
	.string "{TEXT_COLORS GREEN LIGHT_GREEN WHITE}Marley:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} …OK. I…won't lose…!$"

SurvivalArea_Battleground_EventScript_SNMarley_Intro1::
	msgbox SurvivalArea_Battleground_EventScript_SNMarley_Text_Intro, MSGBOX_DEFAULT
	return

SurvivalArea_Battleground_EventScript_SNMarley_Text_Intro::
	.string "{TEXT_COLORS GREEN LIGHT_GREEN WHITE}Marley:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} …OK. I'll do my best.$"

SurvivalArea_Battleground_EventScript_SNMarley_No::
	setflag FLAG_TEMP_1C
	goto_if_eq VAR_TEMP_4, 1, SurvivalArea_Battleground_EventScript_SNMarley_No2
	msgbox SurvivalArea_Battleground_EventScript_SNMarley_Text_DeclinedBattle, MSGBOX_DEFAULT
	release
	end

SurvivalArea_Battleground_EventScript_SNMarley_Text_DeclinedBattle::
	.string "{TEXT_COLORS GREEN LIGHT_GREEN WHITE}Marley:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} …Oh? …You can be that mean?$"

SurvivalArea_Battleground_EventScript_SNMarley_No2::
	msgbox SurvivalArea_Battleground_EventScript_SNMarley_Text_DeclinedBattle2, MSGBOX_DEFAULT
	release
	end

SurvivalArea_Battleground_EventScript_SNMarley_Text_DeclinedBattle2::
	.string "{TEXT_COLORS GREEN LIGHT_GREEN WHITE}Marley:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} …Oh, you. I'm getting to dislike\n"
	.string "you a little.$"

SurvivalArea_Battleground_EventScript_SNMarley_Ask::
	goto_if_eq VAR_TEMP_4, 1, SurvivalArea_Battleground_EventScript_SNMarley_Ask2
	goto_if_set FLAG_TEMP_1C, SurvivalArea_Battleground_EventScript_SNMarley_AskAgain1
	msgbox SurvivalArea_Battleground_EventScript_SNMarley_Text_AskBattle, MSGBOX_YESNO
	return

SurvivalArea_Battleground_EventScript_SNMarley_Text_AskBattle::
	.string "{TEXT_COLORS GREEN LIGHT_GREEN WHITE}Marley:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} I… Is it OK to battle?$"

SurvivalArea_Battleground_EventScript_SNMarley_AskAgain1::
	msgbox SurvivalArea_Battleground_EventScript_SNMarley_Text_AskBattleAgain, MSGBOX_YESNO
	return

SurvivalArea_Battleground_EventScript_SNMarley_Text_AskBattleAgain::
	.string "{TEXT_COLORS GREEN LIGHT_GREEN WHITE}Marley:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} …So? Are we battling?$"

SurvivalArea_Battleground_EventScript_SNMarley_Ask2::
	goto_if_set FLAG_TEMP_1C, SurvivalArea_Battleground_EventScript_SNMarley_AskAgain2
	msgbox SurvivalArea_Battleground_EventScript_SNMarley_Text_AskBattle2, MSGBOX_YESNO
	return

SurvivalArea_Battleground_EventScript_SNMarley_Text_AskBattle2::
	.string "{TEXT_COLORS GREEN LIGHT_GREEN WHITE}Marley:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} …Oh? A battle? With me?$"

SurvivalArea_Battleground_EventScript_SNMarley_AskAgain2::
	msgbox SurvivalArea_Battleground_EventScript_SNMarley_Text_AskBattleAgain2, MSGBOX_YESNO
	return

SurvivalArea_Battleground_EventScript_SNMarley_Text_AskBattleAgain2::
	.string "{TEXT_COLORS GREEN LIGHT_GREEN WHITE}Marley:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} …If you won't battle, I might\n"
	.string "not come back…$"

SurvivalArea_Battleground_EventScript_SNMira::
	lock
	faceplayer
	goto_if_set FLAG_DAILY_SN_BG_MIRA, SurvivalArea_Battleground_EventScript_SNMira_Done
	call SurvivalArea_Battleground_EventScript_SNMira_Ask
	goto_if_eq VAR_RESULT, NO, SurvivalArea_Battleground_EventScript_SNMira_No
	call_if_eq VAR_TEMP_4, 0, SurvivalArea_Battleground_EventScript_SNMira_Intro1
	call_if_eq VAR_TEMP_4, 1, SurvivalArea_Battleground_EventScript_SNMira_Intro2
	closemessage
	trainerbattle_no_intro TRAINER_GRUNT_MAGMA_HIDEOUT_11_SINNOH, SurvivalArea_Battleground_EventScript_SNMira_Lose
	setflag FLAG_DAILY_SN_BG_MIRA
	goto SurvivalArea_Battleground_EventScript_SNMira_Done
	end

SurvivalArea_Battleground_EventScript_SNMira_Done::
	goto_if_eq VAR_TEMP_4, 1, SurvivalArea_Battleground_EventScript_SNMira_Done2
	msgbox SurvivalArea_Battleground_EventScript_SNMira_Text_Defeat, MSGBOX_DEFAULT
	release
	end

SurvivalArea_Battleground_EventScript_SNMira_Text_Defeat::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Mira:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} {PLAYER}, please teach Mira about\n"
	.string "Pokémon again!\p"
	.string "Mira wants to get a lot, lot stronger,\n"
	.string "like {PLAYER}!$"

SurvivalArea_Battleground_EventScript_SNMira_Done2::
	msgbox SurvivalArea_Battleground_EventScript_SNMira_Text_Defeat2, MSGBOX_DEFAULT
	release
	end

SurvivalArea_Battleground_EventScript_SNMira_Text_Defeat2::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Mira:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} {PLAYER}, you are always with your\n"
	.string "Pokémon.\p"
	.string "That's how you got to be so strong.\n"
	.string "Mira is beginning to understand!$"

SurvivalArea_Battleground_EventScript_SNMira_Lose::
	.string "Mira: Well done! That was a great\n"
	.string "battle!$"

SurvivalArea_Battleground_EventScript_SNMira_Intro2::
	msgbox SurvivalArea_Battleground_EventScript_SNMira_Text_Intro2, MSGBOX_DEFAULT
	return

SurvivalArea_Battleground_EventScript_SNMira_Text_Intro2::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Mira:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} {PLAYER} will be shocked by Mira!$"

SurvivalArea_Battleground_EventScript_SNMira_Intro1::
	msgbox SurvivalArea_Battleground_EventScript_SNMira_Text_Intro, MSGBOX_DEFAULT
	return

SurvivalArea_Battleground_EventScript_SNMira_Text_Intro::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Mira:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} {PLAYER}!\p"
	.string "Mira will show you that Mira doesn't get\n"
	.string "lost anymore, {PLAYER}!$"

SurvivalArea_Battleground_EventScript_SNMira_No::
	setflag FLAG_TEMP_1D
	goto_if_eq VAR_TEMP_4, 1, SurvivalArea_Battleground_EventScript_SNMira_No2
	msgbox SurvivalArea_Battleground_EventScript_SNMira_Text_DeclinedBattle, MSGBOX_DEFAULT
	release
	end

SurvivalArea_Battleground_EventScript_SNMira_Text_DeclinedBattle::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Mira:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Mira is a little sad… Mira's\n"
	.string "Pokémon are stronger now.$"

SurvivalArea_Battleground_EventScript_SNMira_No2::
	msgbox SurvivalArea_Battleground_EventScript_SNMira_Text_DeclinedBattle2, MSGBOX_DEFAULT
	release
	end

SurvivalArea_Battleground_EventScript_SNMira_Text_DeclinedBattle2::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Mira:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Mira really did get stronger. Mira\n"
	.string "wanted {PLAYER} to see.$"

SurvivalArea_Battleground_EventScript_SNMira_Ask::
	goto_if_eq VAR_TEMP_4, 1, SurvivalArea_Battleground_EventScript_SNMira_Ask2
	goto_if_set FLAG_TEMP_1D, SurvivalArea_Battleground_EventScript_SNMira_AskAgain1
	msgbox SurvivalArea_Battleground_EventScript_SNMira_Text_AskBattle, MSGBOX_YESNO
	return

SurvivalArea_Battleground_EventScript_SNMira_Text_AskBattle::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Mira:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} You're the champion! Mira heard\n"
	.string "about you!\p"
	.string "Please teach Mira about Pokémon!$"

SurvivalArea_Battleground_EventScript_SNMira_AskAgain1::
	msgbox SurvivalArea_Battleground_EventScript_SNMira_Text_AskBattleAgain, MSGBOX_YESNO
	return

SurvivalArea_Battleground_EventScript_SNMira_Text_AskBattleAgain::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Mira:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} {PLAYER}, please? Please teach\n"
	.string "Mira about Pokémon!$"

SurvivalArea_Battleground_EventScript_SNMira_Ask2::
	goto_if_set FLAG_TEMP_1D, SurvivalArea_Battleground_EventScript_SNMira_AskAgain2
	msgbox SurvivalArea_Battleground_EventScript_SNMira_Text_AskBattle2, MSGBOX_YESNO
	return

SurvivalArea_Battleground_EventScript_SNMira_Text_AskBattle2::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Mira:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} {PLAYER}! Mira is stronger now!\p"
	.string "Please! Battle with Mira!$"

SurvivalArea_Battleground_EventScript_SNMira_AskAgain2::
	msgbox SurvivalArea_Battleground_EventScript_SNMira_Text_AskBattleAgain2, MSGBOX_YESNO
	return

SurvivalArea_Battleground_EventScript_SNMira_Text_AskBattleAgain2::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Mira:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} You will battle Mira?$"

SurvivalArea_Battleground_EventScript_SNBuckIntro::
	lock
	faceplayer
	msgbox SurvivalArea_Battleground_Text_SNBuckIntro, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_SN_BG_BUCK_LEFT
	sn_walkto VAR_LAST_TALKED, 7, 8, SN_SPEED_NORMAL, 0, 0, 0
	waitmovement 0
	playse SE_EXIT
	removeobject VAR_LAST_TALKED
	setflag FLAG_SN_HIDE_BG_BUCK_INTRO
	release
	end

SurvivalArea_Battleground_Text_SNBuckIntro::
	.string "{TEXT_COLORS GREEN LIGHT_GREEN WHITE}Buck:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} My place is open only to the\n"
	.string "toughest trainers--I'm serious.\p"
	.string "You're supposed to be introduced by a\n"
	.string "gym leader, but you're special.\p"
	.string "Well, I'm off to the Battle Frontier.\p"
	.string "I feel like seeing how far I can go up\n"
	.string "the Tower.$"
