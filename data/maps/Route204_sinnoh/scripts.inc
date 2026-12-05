Route204_sinnoh_MapScripts::
	.byte 0


Route204_EventScript_Sarah::
	trainerbattle_single TRAINER_MARCEL_SINNOH, Route204_Text_SarahIntro, Route204_Text_SarahDefeat
	msgbox Route204_Text_SarahPost, MSGBOX_AUTOCLOSE
	end

Route204_Text_SarahPost::
	.string "Oh, you're so mean! I just started\n"
	.string "training Pokémon!$"

Route204_Text_SarahDefeat::
	.string "Aww… I should have said no.$"

Route204_Text_SarahIntro::
	.string "Oh, a weak-looking trainer… Do you\n"
	.string "want to have a go?$"

Route204_EventScript_Samantha::
	trainerbattle_single TRAINER_ALBERTO_SINNOH, Route204_Text_SamanthaIntro, Route204_Text_SamanthaDefeat
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route204_EventScript_Samantha_Rematch
	msgbox Route204_Text_SamanthaPost, MSGBOX_AUTOCLOSE
	end

Route204_Text_SamanthaPost::
	.string "Maybe I could have won if my Pokémon\n"
	.string "was holding a Berry…$"

Route204_EventScript_Samantha_Rematch::
	trainerbattle_rematch TRAINER_ALBERTO_SINNOH, Route204_Text_SamanthaIntro, Route204_Text_SamanthaDefeat
	msgbox Route204_Text_SamanthaPost, MSGBOX_AUTOCLOSE
	end

Route204_Text_SamanthaDefeat::
	.string "Oh… You're so strong…$"

Route204_Text_SamanthaIntro::
	.string "May I please trouble you for a battle?$"

Route204_EventScript_Tyler::
	trainerbattle_single TRAINER_ED_SINNOH, Route204_Text_TylerIntro, Route204_Text_TylerDefeat
	msgbox Route204_Text_TylerPost, MSGBOX_AUTOCLOSE
	end

Route204_Text_TylerPost::
	.string "Who gave you your first Pokémon?\p"
	.string "Your first Pokémon is the one with the\n"
	.string "most fond memories, I think.$"

Route204_Text_TylerDefeat::
	.string "But they're Pokémon I got from my\n"
	.string "dad…$"

Route204_Text_TylerIntro::
	.string "I'll beat you with the Magikarp my dad\n"
	.string "gave me!$"

Route204_EventScript_Brandon::
	trainerbattle_single TRAINER_DECLAN_SINNOH, Route204_Text_BrandonIntro, Route204_Text_BrandonDefeat
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route204_EventScript_Brandon_Rematch
	msgbox Route204_Text_BrandonPost, MSGBOX_AUTOCLOSE
	end

Route204_Text_BrandonPost::
	.string "Bug Pokémon grow quickly, and they do\n"
	.string "stuff like poison and paralyze, and\l"
	.string "they're cute and yet cool.\p"
	.string "You gotta believe me. They're good!$"

Route204_EventScript_Brandon_Rematch::
	trainerbattle_rematch TRAINER_DECLAN_SINNOH, Route204_Text_BrandonIntro, Route204_Text_BrandonDefeat
	msgbox Route204_Text_BrandonPost, MSGBOX_AUTOCLOSE
	end

Route204_Text_BrandonDefeat::
	.string "I'm not going to be able to explain the\n"
	.string "charms of bug Pokémon this way!$"

Route204_Text_BrandonIntro::
	.string "Hey, hey, let me show off my bug\n"
	.string "Pokémon!$"

Route204_EventScript_Taylor::
	trainerbattle_single TRAINER_FREDRICK_SINNOH, Route204_Text_TaylorIntro, Route204_Text_TaylorDefeat
	msgbox Route204_Text_TaylorPost, MSGBOX_AUTOCLOSE
	end

Route204_Text_TaylorPost::
	.string "Have you seen the clowns in Jubilife?\n"
	.string "They quiz trainers for the PokéNav\l"
	.string "Company.$"

Route204_Text_TaylorDefeat::
	.string "It was a strong trainer who was drawn\n"
	.string "here by the scent of flowers!$"

Route204_Text_TaylorIntro::
	.string "What kind of person are you, to be\n"
	.string "drawn here by the scent of flowers?$"

Route204_EventScript_Twins::
	trainerbattle_double TRAINER_ZANDER_SINNOH, Route204_Text_TwinsIntro, Route204_Text_TwinsDefeat, Route204_Text_TwinsNotEnough
	msgbox Route204_Text_TwinsPost, MSGBOX_AUTOCLOSE
	end

Route204_Text_TwinsPost::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Liv:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} This trainer…will brag about\n"
	.string "beating us, Liz.$"

Route204_Text_TwinsNotEnough::
	.string "We battle as a team! Come back\n"
	.string "with two Pokémon!$"

Route204_Text_TwinsDefeat::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Liv:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} Oh, oh, oh?$"

Route204_Text_TwinsIntro::
	.string "{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Liv:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} We can one-shot this trainer,\n"
	.string "can't we, Liz?$"

Route204_EventScript_PtNpc1::
	msgbox Route204_Text_PtNpc1, MSGBOX_NPC
	end

Route204_Text_PtNpc1::
	.string "There are boulders blocking the way\n"
	.string "inside the cavern…\p"
	.string "I think a Pokémon's hidden move will be\n"
	.string "able to smash those boulders, though.$"

Route204_EventScript_PtNpc2::
	msgbox Route204_Text_PtNpc2, MSGBOX_NPC
	end

Route204_Text_PtNpc2::
	.string "I love this route. The flowers\n"
	.string "smell so nice as you head north!$"

Route204_EventScript_PtNpcN1::
	msgbox Route204_Text_PtNpcN1, MSGBOX_NPC
	end

Route204_Text_PtNpcN1::
	.string "Are you raising different kinds of\n"
	.string "Pokémon?\p"
	.string "If you only have the same type of\n"
	.string "Pokémon, you'll have a hard time\l"
	.string "against types it's weak to.$"

Route204_EventScript_PtNpcN2::
	msgbox Route204_Text_PtNpcN2, MSGBOX_NPC
	end

Route204_Text_PtNpcN2::
	.string "I climbed these stairs a hundred\n"
	.string "times today. My legs hurt!$"

Route204_EventScript_PtNpcN3::
	msgbox Route204_Text_PtNpcN3, MSGBOX_NPC
	end

Route204_Text_PtNpcN3::
	.string "Some trainers battle in pairs.\n"
	.string "Make sure you have two Pokémon\l"
	.string "ready!$"

Route204_EventScript_LivLiz::
	trainerbattle_double TRAINER_SHELBY_2_SINNOH, Route204_Text_LivLizIntro, Route204_Text_LivLizDefeat, Route204_Text_LivLizNotEnough
	msgbox Route204_Text_LivLizPost, MSGBOX_AUTOCLOSE
	end

Route204_Text_LivLizPost::
	.string "That was a good battle.$"

Route204_Text_LivLizNotEnough::
	.string "You need two Pokémon to battle us!$"

Route204_Text_LivLizDefeat::
	.string "I lost!$"

Route204_Text_LivLizIntro::
	.string "Let's battle!$"

Route204_EventScript_Sign3::
	msgbox Route204_Text_Sign3, MSGBOX_SIGN
	end

Route204_Text_Sign3::
	.string "Route 204$"

Route204_EventScript_Sign1::
	msgbox Route204_Text_Sign1, MSGBOX_SIGN
	end

Route204_Text_Sign1::
	.string "Route 204\p"
	.string "Jubilife City / Floaroma Town$"

Route204_EventScript_Sign2::
	msgbox Route204_Text_Sign2, MSGBOX_SIGN
	end

Route204_Text_Sign2::
	.string "Route 204\p"
	.string "Jubilife City / Floaroma Town$"

Route204_EventScript_Sign4::
	msgbox Route204_Text_Sign4, MSGBOX_SIGN
	end

Route204_Text_Sign4::
	.string "Route 204\p"
	.string "Jubilife City / Floaroma Town$"
