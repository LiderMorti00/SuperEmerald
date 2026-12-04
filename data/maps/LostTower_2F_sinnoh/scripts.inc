LostTower_2F_sinnoh_MapScripts::
	.byte 0


LostTower_2F_EventScript_Oliver::
	trainerbattle_single TRAINER_TIMOTHY_1_SINNOH, LostTower_2F_Text_OliverIntro, LostTower_2F_Text_OliverDefeat
	msgbox LostTower_2F_Text_OliverPost, MSGBOX_AUTOCLOSE
	end

LostTower_2F_Text_OliverPost::
	.string "I had to come to the Lost Tower on a\n"
	.string "dare…\p"
	.string "I have to go to the top and use DEFOG\n"
	.string "there…$"

LostTower_2F_Text_OliverDefeat::
	.string "Hey… You're no ghost…$"

LostTower_2F_Text_OliverIntro::
	.string "Waah! Ghost! Get away! Eek! Help me,\n"
	.string "team!$"

@ Super Emerald: these stairs are plain cave floor in the Sinnoh tileset, so their warps never
@ fired (the upper floors could not be reached by them). A trigger on the stairs warps instead.
LostTower_2F_EventScript_SEStairs2::
	warp MAP_LOST_TOWER_3F_SINNOH, 4
	waitstate
	end

LostTower_2F_EventScript_SEStairs3::
	warp MAP_LOST_TOWER_3F_SINNOH, 5
	waitstate
	end
