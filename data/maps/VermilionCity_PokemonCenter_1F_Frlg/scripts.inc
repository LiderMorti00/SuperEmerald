VermilionCity_PokemonCenter_1F_Frlg_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, VermilionCity_PokemonCenter_1F_OnTransition
	map_script MAP_SCRIPT_ON_RESUME, CableClub_OnResume
	.byte 0

VermilionCity_PokemonCenter_1F_OnTransition::
	setrespawn HEAL_LOCATION_VERMILION_CITY
	end

VermilionCity_PokemonCenter_1F_EventScript_Nurse::
	lock
	faceplayer
	call EventScript_PkmnCenterNurse_Frlg
	release
	end

VermilionCity_PokemonCenter_1F_EventScript_Man::
	msgbox VermilionCity_PokemonCenter_1F_Text_PoisonedMonFaintedWhileWalking, MSGBOX_NPC
	end

VermilionCity_PokemonCenter_1F_EventScript_Hiker::
	msgbox VermilionCity_PokemonCenter_1F_Text_TrainerMonsStrongerThanWild, MSGBOX_NPC
	end

VermilionCity_PokemonCenter_1F_EventScript_Youngster::
	msgbox VermilionCity_PokemonCenter_1F_Text_AllMonWeakToSpecificTypes, MSGBOX_NPC
	end

VermilionCity_PokemonCenter_1F_EventScript_VSSeekerWoman::
	lock
	faceplayer
	@ Super Emerald: the Vs. Seeker doesn't work in this game (its feature would turn off Match
	@ Call), so she no longer gives it out and takes back the one from older saves.
	checkitem ITEM_VS_SEEKER
	goto_if_eq VAR_RESULT, TRUE, VermilionCity_PokemonCenter_1F_EventScript_TakeBackVSSeeker
	msgbox VermilionCity_PokemonCenter_1F_Text_RematchAdvice, MSGBOX_DEFAULT
	release
	end

VermilionCity_PokemonCenter_1F_EventScript_TakeBackVSSeeker::
	msgbox VermilionCity_PokemonCenter_1F_Text_VSSeekerBroken, MSGBOX_DEFAULT
	removeitem ITEM_VS_SEEKER
	msgbox VermilionCity_PokemonCenter_1F_Text_RematchAdvice, MSGBOX_DEFAULT
	release
	end

VermilionCity_PokemonCenter_1F_Text_TrainerMonsStrongerThanWild::
	.string "Even if they are the same level,\n"
	.string "Pokémon can have very different\l"
	.string "stats and abilities.\p"
	.string "A Pokémon raised by a trainer is\n"
	.string "stronger than one in the wild.$"

VermilionCity_PokemonCenter_1F_Text_PoisonedMonFaintedWhileWalking::
	.string "My Pokémon was poisoned!\n"
	.string "It fainted while we were walking!$"

VermilionCity_PokemonCenter_1F_Text_AllMonWeakToSpecificTypes::
	.string "It is true that a higher-level\n"
	.string "Pokémon will be more powerful…\p"
	.string "But, all Pokémon will have weak\n"
	.string "points against specific types.\p"
	.string "So, there appears to be no\n"
	.string "universally strong Pokémon.$"

VermilionCity_PokemonCenter_1F_Text_RematchAdvice::
	.string "The urge to battle with someone\n"
	.string "you've tangled with before…\p"
	.string "In Hoenn, trainers call you on your\n"
	.string "PokéNav when they want a rematch.\p"
	.string "Gym Leaders call you too, once\n"
	.string "you've beaten their region's League.\l"
	.string "Then they wait for you in their Gyms!$"

VermilionCity_PokemonCenter_1F_Text_VSSeekerBroken:
	.string "Oh, that Vs. Seeker I gave you…\n"
	.string "It turns out the whole batch was\l"
	.string "broken. I'm so sorry!\p"
	.string "I'll take it back.$"
