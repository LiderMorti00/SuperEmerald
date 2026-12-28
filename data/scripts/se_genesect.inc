@ Super Emerald: Genesect in the Cinnabar Pokémon Lab (Experiment Room). It appears after the
@ Kanto League rematch; once caught, the lab's scientist gives the four Drives.

SE_EventScript_Leg_GENESECT::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_GENESECT, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	setvar VAR_0x8004, SPECIES_GENESECT
	setwildbattle SPECIES_GENESECT, 70
	setflag FLAG_SYS_CTRL_OBJ_DELETE
	special BattleSetup_StartLegendaryBattle
	clearflag FLAG_SYS_CTRL_OBJ_DELETE
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_ne VAR_RESULT, B_OUTCOME_CAUGHT, SE_EventScript_LegendFled
	setflag FLAG_SE_LEG_GENESECT
	goto Common_EventScript_RemoveStaticPokemon
	end

SE_EventScript_GenesectScientist::
	lock
	faceplayer
	goto_if_set FLAG_SE_RECEIVED_GENESECT_DRIVES, SE_EventScript_GenesectScientistDone
	goto_if_set FLAG_SE_LEG_GENESECT, SE_EventScript_GenesectScientistDrives
	goto_if_set FLAG_SE_KANTO_CHAMPION, SE_EventScript_GenesectScientistAwake
	msgbox SE_Text_GenesectScientistSealed, MSGBOX_DEFAULT
	release
	end

SE_EventScript_GenesectScientistAwake::
	msgbox SE_Text_GenesectScientistAwake, MSGBOX_DEFAULT
	release
	end

SE_EventScript_GenesectScientistDrives::
	msgbox SE_Text_GenesectScientistThanks, MSGBOX_DEFAULT
	specialvar VAR_RESULT, SE_CanReceiveGenesectDrives
	goto_if_eq VAR_RESULT, FALSE, SE_EventScript_GenesectScientistNoRoom
	giveitem ITEM_DOUSE_DRIVE
	giveitem ITEM_SHOCK_DRIVE
	giveitem ITEM_BURN_DRIVE
	giveitem ITEM_CHILL_DRIVE
	setflag FLAG_SE_RECEIVED_GENESECT_DRIVES
	msgbox SE_Text_GenesectScientistDrives, MSGBOX_DEFAULT
	release
	end

SE_EventScript_GenesectScientistNoRoom::
	msgbox gText_TooBadBagIsFull, MSGBOX_DEFAULT
	release
	end

SE_EventScript_GenesectScientistDone::
	msgbox SE_Text_GenesectScientistDone, MSGBOX_DEFAULT
	release
	end

SE_Text_GenesectScientistSealed:
	.string "We revived an ancient Bug-type\n"
	.string "fossil, 300 million years old.\p"
	.string "But an old research team gave it\n"
	.string "armor and a cannon on its back…\p"
	.string "It's sealed in that capsule for now.\n"
	.string "Only a true Champion could calm\l"
	.string "it down.$"

SE_Text_GenesectScientistAwake:
	.string "The Champion of Kanto! Perfect\n"
	.string "timing!\p"
	.string "Genesect has woken up, and it won't\n"
	.string "let anyone near the equipment.\p"
	.string "Please, calm it down before it\n"
	.string "fires that cannon!$"

SE_Text_GenesectScientistThanks:
	.string "You caught Genesect! The lab is\n"
	.string "safe again, thank you!\p"
	.string "Please take these. They're the\n"
	.string "Drives the old team made for it.$"

SE_Text_GenesectScientistDrives:
	.string "Let Genesect hold a Drive, and\n"
	.string "its Techno Blast changes type.\p"
	.string "Its cannon changes color too!$"

SE_Text_GenesectScientistDone:
	.string "Genesect is a living fossil with\n"
	.string "modern armor. Science is amazing,\l"
	.string "and a little scary too!$"
