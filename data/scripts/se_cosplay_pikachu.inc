@ Super Emerald: Cosplay Pikachu, as in ORAS. A fan in the Lilycove Contest Lobby gives it once
@ and then changes its costume whenever the player likes. Each costume knows its own move.

SE_EventScript_CosplayFan::
	lock
	faceplayer
	goto_if_set FLAG_SE_RECEIVED_COSPLAY_PIKACHU, SE_EventScript_CosplayFanCostume
	msgbox SE_Text_CosplayFanIntro, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SE_EventScript_CosplayFanDecline
	givemon SPECIES_PIKACHU_COSPLAY, 20, move1=MOVE_THUNDER_SHOCK, move2=MOVE_QUICK_ATTACK, move3=MOVE_THUNDER_WAVE, move4=MOVE_NONE
	goto_if_eq VAR_RESULT, MON_CANT_GIVE, SE_EventScript_CosplayFanNoRoom
	bufferspeciesname STR_VAR_1, SPECIES_PIKACHU
	playfanfare MUS_OBTAIN_ITEM
	message SE_Text_CosplayFanReceived
	waitmessage
	waitfanfare
	call_if_eq VAR_RESULT, MON_GIVEN_TO_PC, Common_EventScript_TransferredToPC
	setflag FLAG_SE_RECEIVED_COSPLAY_PIKACHU
	msgbox SE_Text_CosplayFanAfterGift, MSGBOX_DEFAULT
	release
	end

SE_EventScript_CosplayFanDecline::
	msgbox SE_Text_CosplayFanDecline, MSGBOX_DEFAULT
	release
	end

SE_EventScript_CosplayFanNoRoom::
	msgbox SE_Text_CosplayFanNoRoom, MSGBOX_DEFAULT
	release
	end

SE_EventScript_CosplayFanCostume::
	msgbox SE_Text_CosplayFanAskCostume, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SE_EventScript_CosplayFanDecline
	msgbox SE_Text_CosplayFanChoosePikachu, MSGBOX_DEFAULT
	special ChoosePartyMon
	goto_if_ge VAR_0x8004, PARTY_SIZE, SE_EventScript_CosplayFanDecline
	specialvar VAR_RESULT, SE_IsCosplayPikachu
	goto_if_eq VAR_RESULT, FALSE, SE_EventScript_CosplayFanNotPikachu
	msgbox SE_Text_CosplayFanWhichCostume, MSGBOX_DEFAULT
	dynmultipush SE_Text_CostumeCosplay, 0
	dynmultipush SE_Text_CostumeRockStar, 1
	dynmultipush SE_Text_CostumeBelle, 2
	dynmultipush SE_Text_CostumePopStar, 3
	dynmultipush SE_Text_CostumePhD, 4
	dynmultipush SE_Text_CostumeLibre, 5
	dynmultipush SE_Text_CostumeCancel, 6
	dynmultistack 0, 0, FALSE, 4, FALSE, 0, DYN_MULTICHOICE_CB_NONE
	goto_if_ge VAR_RESULT, 6, SE_EventScript_CosplayFanDecline
	copyvar VAR_0x8005, VAR_RESULT
	specialvar VAR_RESULT, SE_ChangePikachuCostume
	goto_if_eq VAR_RESULT, 0, SE_EventScript_CosplayFanNotPikachu
	closemessage
	fadescreen FADE_TO_BLACK
	playse SE_EXP_MAX
	waitse
	fadescreen FADE_FROM_BLACK
	goto_if_eq VAR_RESULT, 2, SE_EventScript_CosplayFanNoMove
	goto_if_eq VAR_0x8005, 0, SE_EventScript_CosplayFanPlain
	msgbox SE_Text_CosplayFanChangedMove, MSGBOX_DEFAULT
	release
	end

SE_EventScript_CosplayFanPlain::
	msgbox SE_Text_CosplayFanChangedPlain, MSGBOX_DEFAULT
	release
	end

SE_EventScript_CosplayFanNoMove::
	msgbox SE_Text_CosplayFanChangedNoMove, MSGBOX_DEFAULT
	release
	end

SE_EventScript_CosplayFanNotPikachu::
	msgbox SE_Text_CosplayFanNotPikachu, MSGBOX_DEFAULT
	release
	end

SE_Text_CosplayFanIntro:
	.string "Oh! You look like a great Trainer!\p"
	.string "I raised this Pikachu to dazzle\n"
	.string "the crowds at Contests, but I'm so\l"
	.string "busy making costumes that I can't\l"
	.string "take it on stage anymore.\p"
	.string "Would you like to take Cosplay\n"
	.string "Pikachu with you?$"

SE_Text_CosplayFanReceived:
	.string "{PLAYER} received Cosplay {STR_VAR_1}!$"

SE_Text_CosplayFanAfterGift:
	.string "Come back anytime, and I'll change\n"
	.string "its costume for you!\p"
	.string "Each costume comes with its own\n"
	.string "special move, too!$"

SE_Text_CosplayFanDecline:
	.string "Come back anytime!$"

SE_Text_CosplayFanNoRoom:
	.string "Oh, you don't have room for it.\n"
	.string "Make some space and come back!$"

SE_Text_CosplayFanAskCostume:
	.string "Would you like me to change\n"
	.string "Cosplay Pikachu's costume?$"

SE_Text_CosplayFanChoosePikachu:
	.string "Which one is your Cosplay Pikachu?$"

SE_Text_CosplayFanNotPikachu:
	.string "Hmm… That's not a Cosplay Pikachu.\n"
	.string "My costumes are made just for it!$"

SE_Text_CosplayFanWhichCostume:
	.string "Which costume should it wear?$"

SE_Text_CosplayFanChangedMove:
	.string "Ta-da! {STR_VAR_1} looks amazing!\p"
	.string "And now it knows {STR_VAR_2}!$"

SE_Text_CosplayFanChangedPlain:
	.string "Ta-da! {STR_VAR_1} is back to its\n"
	.string "classic look!$"

SE_Text_CosplayFanChangedNoMove:
	.string "Ta-da! {STR_VAR_1} looks amazing!\p"
	.string "It wanted to learn {STR_VAR_2},\n"
	.string "but it already knows four moves.\l"
	.string "Make room and change again!$"

SE_Text_CostumeCosplay:
	.string "Cosplay$"

SE_Text_CostumeRockStar:
	.string "Rock Star$"

SE_Text_CostumeBelle:
	.string "Belle$"

SE_Text_CostumePopStar:
	.string "Pop Star$"

SE_Text_CostumePhD:
	.string "Ph. D.$"

SE_Text_CostumeLibre:
	.string "Libre$"

SE_Text_CostumeCancel:
	.string "Cancel$"
