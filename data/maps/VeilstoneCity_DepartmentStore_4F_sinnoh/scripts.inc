VeilstoneCity_DepartmentStore_4F_sinnoh_MapScripts::
	.byte 0


VeilstoneCity_DepartmentStore_4F_EventScript_PtNpc1::
	lock
	faceplayer
	msgbox VeilstoneCity_DepartmentStore_4F_Text_PtNpc1_0, MSGBOX_DEFAULT
	release
	end

VeilstoneCity_DepartmentStore_4F_Text_PtNpc1_0::
	.string "If you encounter a wild Pokémon, chuck\n"
	.string "a QUICK BALL right off the bat!\p"
	.string "If it's taking a long time to catch, the\n"
	.string "situation calls for a TIMER BALL!$"

VeilstoneCity_DepartmentStore_4F_EventScript_PtNpc2::
	lock
	faceplayer
	msgbox VeilstoneCity_DepartmentStore_4F_Text_PtNpc2_0, MSGBOX_DEFAULT
	release
	end

VeilstoneCity_DepartmentStore_4F_Text_PtNpc2_0::
	.string "That boy doesn't have any Pokémon, but\n"
	.string "he says he's training his image!$"

VeilstoneCity_DepartmentStore_4F_EventScript_PtNpc3::
	msgbox VeilstoneCity_DepartmentStore_4F_Text_PtNpc3, MSGBOX_NPC
	end

VeilstoneCity_DepartmentStore_4F_Text_PtNpc3::
	.string "Welcome to the Veilstone Department\n"
	.string "Store! Please enjoy your shopping.$"

VeilstoneCity_DepartmentStore_4F_EventScript_PtNpc4::
	lock
	faceplayer
	msgbox VeilstoneCity_DepartmentStore_4F_Text_PtNpc4_0, MSGBOX_DEFAULT
	release
	end

VeilstoneCity_DepartmentStore_4F_Text_PtNpc4_0::
	.string "We need another copy of the game so I\n"
	.string "can challenge my papa!$"

VeilstoneCity_DepartmentStore_4F_EventScript_SNDecor0::
	lock
	faceplayer
	message gText_HowMayIServeYou
	waitmessage
	pokemartdecoration2 LilycoveCity_DepartmentStore_5F_Pokemart_Dolls
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	release
	end

VeilstoneCity_DepartmentStore_4F_EventScript_SNDecor1::
	lock
	faceplayer
	message gText_HowMayIServeYou
	waitmessage
	pokemartdecoration2 LilycoveCity_DepartmentStore_5F_Pokemart_Cushions
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	release
	end

VeilstoneCity_DepartmentStore_4F_EventScript_SNDecor2::
	lock
	faceplayer
	message gText_HowMayIServeYou
	waitmessage
	pokemartdecoration2 LilycoveCity_DepartmentStore_5F_Pokemart_Posters
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	release
	end

VeilstoneCity_DepartmentStore_4F_EventScript_PtSign1::
	msgbox VeilstoneCity_DepartmentStore_4F_Text_PtSign1, MSGBOX_SIGN
	end

VeilstoneCity_DepartmentStore_4F_Text_PtSign1::
	.string "1F: TRAINERS' Zone\p"
	.string "2F: Battle Collection\p"
	.string "3F: TM Corner\p"
	.string "4F: Poké Dolls & Goods\p"
	.string "5F: Rest Area\p"
	.string "ROOFTOP: Vending Machines$"
