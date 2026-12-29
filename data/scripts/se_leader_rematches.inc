@ Super Emerald: Match Call rematches of the Gym Leaders of Kanto, Johto and Sinnoh and of the
@ Trial Captains and the Kahuna of the Sevii Islands (see tools/sfr/se/gen_se_leader_rematches.py).
@ Their scripts jump here when SE_TrainerWantsRematch says they want a rematch.

SE_EventScript_LeaderRematch_BROCK::
	trainerbattle_rematch TRAINER_LEADER_BROCK, SE_Text_LeaderRematchIntro_BROCK, SE_Text_LeaderRematchDefeat_BROCK
	release
	end

SE_Text_LeaderRematchIntro_BROCK:
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Brock:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} {PLAYER}! You came back!\p"
	.string "My rock-hard Pokémon have trained\n"
	.string "harder than ever.\p"
	.string "Let's test them!$"

SE_Text_LeaderRematchDefeat_BROCK:
	.string "My defense crumbled…\n"
	.string "You're as solid as ever!$"

SE_EventScript_LeaderRematch_MISTY::
	trainerbattle_rematch TRAINER_LEADER_MISTY, SE_Text_LeaderRematchIntro_MISTY, SE_Text_LeaderRematchDefeat_MISTY
	release
	end

SE_Text_LeaderRematchIntro_MISTY:
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Misty:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Oh, it's you! Perfect timing!\p"
	.string "I've been training Water Pokémon\n"
	.string "from all over the world.\p"
	.string "Get ready to make a splash!$"

SE_Text_LeaderRematchDefeat_MISTY:
	.string "You're still way too strong!$"

SE_EventScript_LeaderRematch_LT_SURGE::
	trainerbattle_rematch TRAINER_LEADER_LT_SURGE, SE_Text_LeaderRematchIntro_LT_SURGE, SE_Text_LeaderRematchDefeat_LT_SURGE
	release
	end

SE_Text_LeaderRematchIntro_LT_SURGE:
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Lt. Surge:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Hey, Champion!\n"
	.string "Ready for another round?\p"
	.string "My Electric troops are charged up\n"
	.string "like never before! Let's rumble!$"

SE_Text_LeaderRematchDefeat_LT_SURGE:
	.string "Whoa! You zapped us good!$"

SE_EventScript_LeaderRematch_ERIKA::
	trainerbattle_rematch TRAINER_LEADER_ERIKA, SE_Text_LeaderRematchIntro_ERIKA, SE_Text_LeaderRematchDefeat_ERIKA
	release
	end

SE_Text_LeaderRematchIntro_ERIKA:
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Erika:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Oh, welcome back…\p"
	.string "My garden has grown with flowers\n"
	.string "from many lands.\p"
	.string "Please, let me show you.$"

SE_Text_LeaderRematchDefeat_ERIKA:
	.string "Oh my… Splendid, as always.$"

SE_EventScript_LeaderRematch_KOGA::
	trainerbattle_rematch TRAINER_LEADER_KOGA, SE_Text_LeaderRematchIntro_KOGA, SE_Text_LeaderRematchDefeat_KOGA
	release
	end

SE_Text_LeaderRematchIntro_KOGA:
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Janine:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Fufufu… The Champion has\n"
	.string "come back!\p"
	.string "My father trained me even harder.\n"
	.string "Face my new techniques!$"

SE_Text_LeaderRematchDefeat_KOGA:
	.string "Hmph… I still have a long\n"
	.string "way to go!$"

SE_EventScript_LeaderRematch_SABRINA::
	trainerbattle_rematch TRAINER_LEADER_SABRINA, SE_Text_LeaderRematchIntro_SABRINA, SE_Text_LeaderRematchDefeat_SABRINA
	release
	end

SE_Text_LeaderRematchIntro_SABRINA:
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Sabrina:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} I foresaw your return.\p"
	.string "My psychic powers have grown\n"
	.string "stronger still. Let us battle.$"

SE_Text_LeaderRematchDefeat_SABRINA:
	.string "Even my visions could not\n"
	.string "foresee this outcome…$"

SE_EventScript_LeaderRematch_BLAINE::
	trainerbattle_rematch TRAINER_LEADER_BLAINE, SE_Text_LeaderRematchIntro_BLAINE, SE_Text_LeaderRematchDefeat_BLAINE
	release
	end

SE_Text_LeaderRematchIntro_BLAINE:
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Blaine:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Hah! The Champion is back!\p"
	.string "My fiery Pokémon burn hotter than\n"
	.string "any volcano!\p"
	.string "Get ready to be scorched!$"

SE_Text_LeaderRematchDefeat_BLAINE:
	.string "I've burned out!\n"
	.string "You're a true flame, kid!$"

SE_EventScript_LeaderRematch_GIOVANNI::
	trainerbattle_rematch TRAINER_LEADER_GIOVANNI, SE_Text_LeaderRematchIntro_GIOVANNI, SE_Text_LeaderRematchDefeat_GIOVANNI
	release
	end

SE_Text_LeaderRematchIntro_GIOVANNI:
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Blue:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} So you came back, huh?\p"
	.string "Heh. I've been training too.\n"
	.string "Let's see who's stronger now!$"

SE_Text_LeaderRematchDefeat_GIOVANNI:
	.string "…Tch. Still can't beat you.\n"
	.string "Next time, for sure!$"

SE_EventScript_LeaderRematch_FALKNER::
	trainerbattle_rematch TRAINER_SE_LEADER_FALKNER, SE_Text_LeaderRematchIntro_FALKNER, SE_Text_LeaderRematchDefeat_FALKNER
	release
	end

SE_Text_LeaderRematchIntro_FALKNER:
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Falkner:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} My birds and I have\n"
	.string "been soaring higher than ever!\p"
	.string "Take on my new team!$"

SE_Text_LeaderRematchDefeat_FALKNER:
	.string "My birds… still not enough.$"

SE_EventScript_LeaderRematch_BUGSY::
	trainerbattle_rematch TRAINER_SE_LEADER_BUGSY, SE_Text_LeaderRematchIntro_BUGSY, SE_Text_LeaderRematchDefeat_BUGSY
	release
	end

SE_Text_LeaderRematchIntro_BUGSY:
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Bugsy:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} I've studied Bug Pokémon\n"
	.string "even more since our battle.\p"
	.string "Let me show you my research!$"

SE_Text_LeaderRematchDefeat_BUGSY:
	.string "Your team is amazing!\n"
	.string "I have to study more.$"

SE_EventScript_LeaderRematch_WHITNEY::
	trainerbattle_rematch TRAINER_SE_LEADER_WHITNEY, SE_Text_LeaderRematchIntro_WHITNEY, SE_Text_LeaderRematchDefeat_WHITNEY
	release
	end

SE_Text_LeaderRematchIntro_WHITNEY:
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Whitney:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} I'm not gonna cry\n"
	.string "this time!\p"
	.string "My team's way tougher now!\n"
	.string "Let's battle!$"

SE_Text_LeaderRematchDefeat_WHITNEY:
	.string "Waaah! …No, no, I'm not crying!\n"
	.string "That was fun!$"

SE_EventScript_LeaderRematch_MORTY::
	trainerbattle_rematch TRAINER_SE_LEADER_MORTY, SE_Text_LeaderRematchIntro_MORTY, SE_Text_LeaderRematchDefeat_MORTY
	release
	end

SE_Text_LeaderRematchIntro_MORTY:
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Morty:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} I have seen a new future\n"
	.string "in my training.\p"
	.string "Let us battle once more.$"

SE_Text_LeaderRematchDefeat_MORTY:
	.string "I still couldn't see past you.$"

SE_EventScript_LeaderRematch_CHUCK::
	trainerbattle_rematch TRAINER_SE_LEADER_CHUCK, SE_Text_LeaderRematchIntro_CHUCK, SE_Text_LeaderRematchDefeat_CHUCK
	release
	end

SE_Text_LeaderRematchIntro_CHUCK:
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Chuck:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Wahahah! I've been\n"
	.string "training under the waterfall\l"
	.string "day and night!\p"
	.string "Fight me again!$"

SE_Text_LeaderRematchDefeat_CHUCK:
	.string "Hoo! You're stronger than a\n"
	.string "waterfall!$"

SE_EventScript_LeaderRematch_JASMINE::
	trainerbattle_rematch TRAINER_SE_LEADER_JASMINE, SE_Text_LeaderRematchIntro_JASMINE, SE_Text_LeaderRematchDefeat_JASMINE
	release
	end

SE_Text_LeaderRematchIntro_JASMINE:
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Jasmine:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} I… I've grown stronger\n"
	.string "too, like steel.\p"
	.string "Please, battle me again.$"

SE_Text_LeaderRematchDefeat_JASMINE:
	.string "You are truly strong…$"

SE_EventScript_LeaderRematch_PRYCE::
	trainerbattle_rematch TRAINER_SE_LEADER_PRYCE, SE_Text_LeaderRematchIntro_PRYCE, SE_Text_LeaderRematchDefeat_PRYCE
	release
	end

SE_Text_LeaderRematchIntro_PRYCE:
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Pryce:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Even an old man keeps\n"
	.string "learning. My ice is colder now.\p"
	.string "Show me your fire once more!$"

SE_Text_LeaderRematchDefeat_PRYCE:
	.string "Your fire melted my ice again.$"

SE_EventScript_LeaderRematch_CLAIR::
	trainerbattle_rematch TRAINER_SE_LEADER_CLAIR, SE_Text_LeaderRematchIntro_CLAIR, SE_Text_LeaderRematchDefeat_CLAIR
	release
	end

SE_Text_LeaderRematchIntro_CLAIR:
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Clair:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} I won't lose to you\n"
	.string "again!\p"
	.string "My dragons have grown even\n"
	.string "mightier! Accept my challenge!$"

SE_Text_LeaderRematchDefeat_CLAIR:
	.string "…I admit it. You're the\n"
	.string "stronger trainer.$"

SE_EventScript_LeaderRematch_ROARK::
	trainerbattle_rematch TRAINER_SE_LEADER_ROARK, SE_Text_LeaderRematchIntro_ROARK, SE_Text_LeaderRematchDefeat_ROARK
	release
	end

SE_Text_LeaderRematchIntro_ROARK:
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Roark:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Here goes! These are my\n"
	.string "rocking Pokémon, my pride and joy!$"

SE_Text_LeaderRematchDefeat_ROARK:
	.string "…We lost control there.\n"
	.string "You're as tough as bedrock!$"

SE_EventScript_LeaderRematch_GARDENIA::
	trainerbattle_rematch TRAINER_SE_LEADER_GARDENIA, SE_Text_LeaderRematchIntro_GARDENIA, SE_Text_LeaderRematchDefeat_GARDENIA
	release
	end

SE_Text_LeaderRematchIntro_GARDENIA:
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Gardenia:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Yes, that's right!\p"
	.string "A battle will tell you if someone\n"
	.string "you haven't seen's been keeping\l"
	.string "well!$"

SE_Text_LeaderRematchDefeat_GARDENIA:
	.string "Aww… My Grass Pokémon wilted.\n"
	.string "You're still amazing!$"

SE_EventScript_LeaderRematch_MAYLENE::
	trainerbattle_rematch TRAINER_SE_LEADER_MAYLENE, SE_Text_LeaderRematchIntro_MAYLENE, SE_Text_LeaderRematchDefeat_MAYLENE
	release
	end

SE_Text_LeaderRematchIntro_MAYLENE:
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Maylene:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} OK! Rei! Oh, that's my\n"
	.string "bow before a match.\p"
	.string "{PLAYER}, I'm throwing everything\n"
	.string "I have at you!$"

SE_Text_LeaderRematchDefeat_MAYLENE:
	.string "I gave it everything…\n"
	.string "Thank you for the match!$"

SE_EventScript_LeaderRematch_WAKE::
	trainerbattle_rematch TRAINER_SE_LEADER_WAKE, SE_Text_LeaderRematchIntro_WAKE, SE_Text_LeaderRematchDefeat_WAKE
	release
	end

SE_Text_LeaderRematchIntro_WAKE:
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Wake:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} My Pokémon have new\n"
	.string "Water-type moves under their belts!\p"
	.string "Let's see how you bear up\n"
	.string "under them!$"

SE_Text_LeaderRematchDefeat_WAKE:
	.string "Gwahahaha! You swept me away\n"
	.string "again!$"

SE_EventScript_LeaderRematch_FANTINA::
	trainerbattle_rematch TRAINER_SE_LEADER_FANTINA, SE_Text_LeaderRematchIntro_FANTINA, SE_Text_LeaderRematchDefeat_FANTINA
	release
	end

SE_Text_LeaderRematchIntro_FANTINA:
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Fantina:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Ohohoho! You come to\n"
	.string "see me again!\p"
	.string "My Pokémon and I, we 'ave been\n"
	.string "practicing. Now, we dance!$"

SE_Text_LeaderRematchDefeat_FANTINA:
	.string "Non! You are still too strong!$"

SE_EventScript_LeaderRematch_BYRON::
	trainerbattle_rematch TRAINER_SE_LEADER_BYRON, SE_Text_LeaderRematchIntro_BYRON, SE_Text_LeaderRematchDefeat_BYRON
	release
	end

SE_Text_LeaderRematchIntro_BYRON:
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Byron:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} We are tempered and\n"
	.string "honed by battling the strong.\p"
	.string "Here's to our showdown!$"

SE_Text_LeaderRematchDefeat_BYRON:
	.string "Bwahahaha! Splendid!\n"
	.string "You've tempered yourself well!$"

SE_EventScript_LeaderRematch_CANDICE::
	trainerbattle_rematch TRAINER_SE_LEADER_CANDICE, SE_Text_LeaderRematchIntro_CANDICE, SE_Text_LeaderRematchDefeat_CANDICE
	release
	end

SE_Text_LeaderRematchIntro_CANDICE:
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Candice:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} This time, Candice is\n"
	.string "going to push through on willpower!$"

SE_Text_LeaderRematchDefeat_CANDICE:
	.string "Wow! My willpower wasn't\n"
	.string "enough!$"

SE_EventScript_LeaderRematch_VOLKNER::
	trainerbattle_rematch TRAINER_SE_LEADER_VOLKNER, SE_Text_LeaderRematchIntro_VOLKNER, SE_Text_LeaderRematchDefeat_VOLKNER
	release
	end

SE_Text_LeaderRematchIntro_VOLKNER:
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Volkner:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Yeah! It's electric, this\n"
	.string "feeling of anticipation!\p"
	.string "Let's do it! We're going to make\n"
	.string "some sparks fly!$"

SE_Text_LeaderRematchDefeat_VOLKNER:
	.string "…Heh. That's what I call a\n"
	.string "battle!$"

SE_EventScript_LeaderRematch_MALLOW::
	trainerbattle_rematch TRAINER_CAPTAIN_MALLOW, SE_Text_LeaderRematchIntro_MALLOW, SE_Text_LeaderRematchDefeat_MALLOW
	release
	end

SE_Text_LeaderRematchIntro_MALLOW:
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Mallow:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Alola again, {PLAYER}!\p"
	.string "I've cooked up a brand-new team\n"
	.string "just for you! Dig in!$"

SE_Text_LeaderRematchDefeat_MALLOW:
	.string "That was one spicy battle!$"

SE_EventScript_LeaderRematch_LANA::
	trainerbattle_rematch TRAINER_CAPTAIN_LANA, SE_Text_LeaderRematchIntro_LANA, SE_Text_LeaderRematchDefeat_LANA
	release
	end

SE_Text_LeaderRematchIntro_LANA:
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Lana:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Oh, {PLAYER}. Hello…\p"
	.string "I fished up some new strategies.\n"
	.string "Let's battle!$"

SE_Text_LeaderRematchDefeat_LANA:
	.string "You reeled me in again…$"

SE_EventScript_LeaderRematch_OLIVIA::
	trainerbattle_rematch TRAINER_KAHUNA_OLIVIA, SE_Text_LeaderRematchIntro_OLIVIA, SE_Text_LeaderRematchDefeat_OLIVIA
	release
	end

SE_Text_LeaderRematchIntro_OLIVIA:
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Olivia:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Back on the islands, are\n"
	.string "you? Good!\p"
	.string "My rock-solid team is ready.\n"
	.string "Let's rumble!$"

SE_Text_LeaderRematchDefeat_OLIVIA:
	.string "Ha! Rock-hard and still not\n"
	.string "enough!$"

SE_EventScript_LeaderRematch_MINA::
	trainerbattle_rematch TRAINER_CAPTAIN_MINA, SE_Text_LeaderRematchIntro_MINA, SE_Text_LeaderRematchDefeat_MINA
	release
	end

SE_Text_LeaderRematchIntro_MINA:
	.string "{TEXT_COLORS RED LIGHT_RED WHITE}Mina:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Oh, you again. Good timing.\p"
	.string "My Fairy team needs a model.\n"
	.string "Let's battle while I sketch!$"

SE_Text_LeaderRematchDefeat_MINA:
	.string "Nice colors…\n"
	.string "I'll paint this battle.$"

SE_EventScript_LeaderRematch_SOPHOCLES::
	trainerbattle_rematch TRAINER_CAPTAIN_SOPHOCLES, SE_Text_LeaderRematchIntro_SOPHOCLES, SE_Text_LeaderRematchDefeat_SOPHOCLES
	release
	end

SE_Text_LeaderRematchIntro_SOPHOCLES:
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Sophocles:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} I upgraded my whole\n"
	.string "team since our last battle!\p"
	.string "Time to run a new test!$"

SE_Text_LeaderRematchDefeat_SOPHOCLES:
	.string "Error, error!\n"
	.string "Back to the lab…$"

SE_EventScript_LeaderRematch_ILIMA::
	trainerbattle_rematch TRAINER_CAPTAIN_ILIMA, SE_Text_LeaderRematchIntro_ILIMA, SE_Text_LeaderRematchDefeat_ILIMA
	release
	end

SE_Text_LeaderRematchIntro_ILIMA:
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Ilima:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Ah, {PLAYER}! Splendid!\p"
	.string "My Normal types have become\n"
	.string "anything but normal. Let's begin!$"

SE_Text_LeaderRematchDefeat_ILIMA:
	.string "Splendid… Truly splendid!$"

SE_EventScript_LeaderRematch_KIAWE::
	trainerbattle_rematch TRAINER_CAPTAIN_KIAWE, SE_Text_LeaderRematchIntro_KIAWE, SE_Text_LeaderRematchDefeat_KIAWE
	release
	end

SE_Text_LeaderRematchIntro_KIAWE:
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Kiawe:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} The fire in my heart\n"
	.string "burns brighter than ever!\p"
	.string "Let's battle, {PLAYER}!$"

SE_Text_LeaderRematchDefeat_KIAWE:
	.string "Your fire outshines mine…$"

