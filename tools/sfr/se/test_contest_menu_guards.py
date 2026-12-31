#!/usr/bin/env python3
"""Compile menu guards extracted from the game with minimal host C stubs.

Usage: python tools/sfr/se/test_contest_menu_guards.py
Requires Python 3 and a host C compiler (`cc`); no ROM or GBA toolchain.
This tests the real function branches, not menu rendering or GBA execution.
"""

import subprocess
import tempfile
from pathlib import Path

repo = Path(__file__).resolve().parents[3]
def function(path, signature):
    s=(repo/path).read_text(); start=s.index(signature+'\n{'); end=s.index('\n}',start)+2
    return s[start:end]
pc = function('src/field_specials.c','void SE_CanUsePortablePC(void)')
party = function('src/party_menu.c','static void SetPartyMonFieldSelectionActions(struct Pokemon *mons, u8 slotId)')
bag = function('src/item_menu.c','static void ItemMenu_Give(u8 taskId)')
code=r'''
#include <assert.h>
#include <stdio.h>
typedef unsigned u32; typedef unsigned char u8;
#define TRUE 1
#define FALSE 0
#define FONT_NORMAL 0
#define MAPSEC_BATTLE_FRONTIER 1
#define MAPSEC_TRAINER_HILL 2
#define MON_DATA_SPECIES 1
#define MON_DATA_HELD_ITEM 2
#define SPECIES_NONE 0
#define MENU_SUMMARY 1
#define MENU_HM_LIST 2
#define MENU_SWITCH 3
#define MENU_ITEM 4
#define MENU_MAIL 5
#define MENU_CANCEL1 6
struct {u32 regionMapSectionId;} gMapHeader;
int gSpecialVar_Result, facility, contest, gSpecialVar_ItemId;
#define InBattlePyramid() (facility == 1)
#define InBattlePike() (facility == 2)
#define InTrainerHill() (facility == 3)
#define GetSafariZoneFlag() (facility == 4)
#define InUnionRoom() (facility == 5)
#define InSlateportBattleTent() (facility == 6)
#define InBattleFactory() (facility == 7)
#define GetBugContestFlag() (contest)
struct Pokemon {int species, heldItem;};
struct {u8 actions[8], numActions;} menu,*sPartyMenuInternal=&menu;
u32 CountPartyMonFieldMoves(struct Pokemon *mon, u8 *unused){return 1;}
void AppendToList(u8 *list,u8 *count,u8 action){list[(*count)++]=action;}
int GetMonData(struct Pokemon *mon,int field){return field == MON_DATA_SPECIES ? mon->species : mon->heldItem;}
int ItemIsMail(int item){return item == 99;}
int removed, error, opened;
const char *gText_CantUseHere="Cant use here", *gText_CantWriteMail="Cant write mail";
void RemoveContextWindow(void){removed++;}
void HandleErrorMessage(void){}
void DisplayItemMessage(u8 task,int font,const char *msg,void(*callback)(void)){error++;assert(msg==gText_CantUseHere);}
int IsWritingMailAllowed(int item){return 1;}
int GetItemImportance(int item){return 0;}
int CalculatePlayerPartyCount(void){return 1;}
void PrintThereIsNoPokemon(u8 task){assert(0);}
void PrintItemCantBeHeld(u8 task){assert(0);}
void CB2_ChooseMonToGiveItem(void){}
struct {void(*newScreenCallback)(void);} bagMenu,*gBagMenu=&bagMenu;
void Task_FadeAndCloseBagMenu(u8 task){opened++;}
'''+pc+'\n'+party+'\n'+bag+r'''
int main(void){
    struct Pokemon p[2]={{1,1},{2,2}};
    for(int f=0;f<=7;f++) for(int m=0;m<=2;m++) for(int c=0;c<=1;c++){
        facility=f;gMapHeader.regionMapSectionId=m;contest=c;
        SE_CanUsePortablePC();assert(gSpecialVar_Result == (!f && !m && !c));
    }
    facility=0;
    contest=0; SetPartyMonFieldSelectionActions(p,0);
    assert(menu.numActions==5);
    assert(menu.actions[0]==MENU_SUMMARY && menu.actions[1]==MENU_HM_LIST && menu.actions[2]==MENU_SWITCH && menu.actions[3]==MENU_ITEM && menu.actions[4]==MENU_CANCEL1);
    ItemMenu_Give(0);assert(removed==1 && opened==1 && error==0);
    contest=1;
    for(int i=0;i<2;i++) {SetPartyMonFieldSelectionActions(p,i);assert(menu.numActions==3);assert(menu.actions[0]==MENU_SUMMARY && menu.actions[1]==MENU_HM_LIST && menu.actions[2]==MENU_CANCEL1);}
    ItemMenu_Give(0);assert(removed==2 && opened==1 && error==1);
    puts("48 Portable PC combinations, contest and normal menus passed");return 0;
}
'''
with tempfile.TemporaryDirectory() as td:
    src=Path(td)/'test.c'; exe=Path(td)/'test';src.write_text(code)
    subprocess.run(['cc','-std=c99','-Wall','-Werror',str(src),'-o',str(exe)],check=True)
    subprocess.run([str(exe)],check=True)
text=(repo/'data/maps/Gate_NationalPark_hns/scripts.inc').read_text()
assert 'At the end, choose one to enter in' in text and 'last one caught will be the only' not in text
assert 'special ChoosePartyMon' in (repo/'data/scripts/bug_contest.inc').read_text()
print('Contest dialogue matches judging script')
