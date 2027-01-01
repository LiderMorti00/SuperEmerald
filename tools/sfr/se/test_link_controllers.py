#!/usr/bin/env python3
"""Exercise the actual controller initializer with host stubs.

This tests the battle-ID/position permutation for live link singles,
doubles and the Battle Tower partner case; it is not a cable transport test.
"""
from pathlib import Path
import subprocess
import tempfile
import sys

ROOT = Path(__file__).resolve().parents[3] if len(sys.argv) == 1 else Path(sys.argv[1])
# Accept a checkout or an isolated directory containing the exact source files.
def read_source(name):
    for candidate in (ROOT / 'src' / name, ROOT / 'include' / name, ROOT / name):
        if candidate.exists():
            return candidate.read_text()
    raise FileNotFoundError(name)

def function(source, signature):
    start = source.index(signature + '\n{')
    return source[start:source.index('\n}', start) + 2]

source = read_source('battle_controllers.c')
util = read_source('battle_util.c')
header = read_source('battle.h')
code = r'''
#include <assert.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
typedef int32_t s32;
typedef uint8_t u8;
typedef uint32_t bool32;
#define TRUE 1
#define FALSE 0
#define TESTING 0
#define assertf(cond,...) assert(cond)
enum BattlerPosition { B_POSITION_PLAYER_LEFT, B_POSITION_OPPONENT_LEFT,
 B_POSITION_PLAYER_RIGHT, B_POSITION_OPPONENT_RIGHT, MAX_POSITION_COUNT, B_POSITION_ABSENT=255 };
enum BattlerId { B_BATTLER_0, B_BATTLER_1, B_BATTLER_2, B_BATTLER_3, MAX_BATTLERS_COUNT };
enum {BATTLE_TYPE_LINK=1, BATTLE_TYPE_DOUBLE=2, BATTLE_TYPE_IS_MASTER=4,
 BATTLE_TYPE_RECORDED=8, BATTLE_TYPE_RECORDED_IS_MASTER=16, BATTLE_TYPE_RECORDED_LINK=32,
 BATTLE_TYPE_MULTI=64, BATTLE_TYPE_INGAME_PARTNER=128, BATTLE_TYPE_BATTLE_TOWER=256,
 BATTLE_TYPE_SAFARI=512, BATTLE_TYPE_CATCH_TUTORIAL=1024, BATTLE_TYPE_FIRST_BATTLE=2048};
enum {BATTLE_CONTROLLER_PLAYER=1,BATTLE_CONTROLLER_LINK_PARTNER,BATTLE_CONTROLLER_LINK_OPPONENT,BATTLE_CONTROLLER_OPPONENT};
enum {PARTY_SLOT_0,PARTY_SLOT_1,B_SIDE_PLAYER=0,B_SIDE_OPPONENT=1,BIT_FLANK=2,MAX_LINK_PLAYERS=4};
typedef void (*BattleControllerFunc)(enum BattlerId);
static BattleControllerFunc gBattlerControllerFuncs[4], activated[4];
static u8 gBattlersCount, gBattlerPositions[4], gBattlerBattleController[4], gBattlerPartyIndexes[4];
static u8 gRecordedBattleMultiplayerId, multiplayerId;
static struct {u8 id;} gLinkPlayers[4];
static unsigned flags;
static void (*gBattleMainFunc)(void);
static void BeginBattleIntro(void) {}
static bool32 HasAnyBattleFlags(unsigned flag) {return (flags & flag) != 0;}
static bool32 IsDoubleBattle(void) {return HasAnyBattleFlags(BATTLE_TYPE_DOUBLE);}
static bool32 IsAiVsAiBattle(void) {return FALSE;}
static bool32 IsInKanto(void) {return FALSE;}
static bool32 BattleSideHasTwoTrainers(unsigned side) {(void)side;return HasAnyBattleFlags(BATTLE_TYPE_MULTI);}
static u8 GetMultiplayerId(void) {return multiplayerId;}
static void BufferBattlePartyCurrentOrderBySide(unsigned battler,unsigned flank) {(void)battler;(void)flank;}
#define CONTROLLER(name) static void name(enum BattlerId b) {activated[b]=name;}
CONTROLLER(SetControllerToPlayer)
CONTROLLER(SetControllerToLinkPartner)
CONTROLLER(SetControllerToLinkOpponent)
CONTROLLER(SetControllerToOpponent)
CONTROLLER(SetControllerToRecordedPlayer)
CONTROLLER(SetControllerToRecordedOpponent)
CONTROLLER(SetControllerToRecordedPartner)
CONTROLLER(SetControllerToSafari)
CONTROLLER(SetControllerToOakOrOldMan)
CONTROLLER(SetControllerToWally)
CONTROLLER(SetControllerToPlayerPartner)
''' + function(header, 'static inline enum BattlerPosition GetBattlerPosition(enum BattlerId battler)') + '\n' + function(util, 'enum BattlerId GetBattlerAtPosition(enum BattlerPosition position)') + '\n' + function(source, 'static void SetBattlerControllerFunc(enum BattlerPosition position, BattleControllerFunc func)') + '\n' + function(source, 'static void InitBtlControllersInternal(void)') + r'''
static void init(unsigned battleFlags, unsigned id)
{
    flags=battleFlags;
    multiplayerId=id;
    memset(gBattlerControllerFuncs,0,sizeof gBattlerControllerFuncs);
    memset(activated,0,sizeof activated);
    memset(gBattlerPositions,B_POSITION_ABSENT,sizeof gBattlerPositions);
    memset(gBattlerBattleController,0,sizeof gBattlerBattleController);
    for (unsigned i=0;i<4;i++) gLinkPlayers[i].id=i;
    InitBtlControllersInternal();
}
static void check(enum BattlerPosition pos, BattleControllerFunc want)
{
    enum BattlerId id=GetBattlerAtPosition(pos);
    if (gBattlerControllerFuncs[id] != want)
        fprintf(stderr,"controller mismatch: flags=%u position=%u id=%u\n",flags,pos,id);
    assert(gBattlerControllerFuncs[id] == want);
}
int main(void)
{
    for (int dbl=0;dbl<2;dbl++)
        for (int master=0;master<2;master++)
        {
            init(BATTLE_TYPE_LINK | (dbl?BATTLE_TYPE_DOUBLE:0) | (master?BATTLE_TYPE_IS_MASTER:0), master?0:1);
            assert(gBattlersCount == (dbl?4:2));
            assert(GetBattlerAtPosition(B_POSITION_PLAYER_LEFT) == (master?B_BATTLER_0:B_BATTLER_1));
            check(B_POSITION_PLAYER_LEFT, SetControllerToPlayer);
            check(B_POSITION_OPPONENT_LEFT, SetControllerToLinkOpponent);
            if (dbl)
            {
                assert(GetBattlerAtPosition(B_POSITION_PLAYER_RIGHT) == (master?B_BATTLER_2:B_BATTLER_3));
                check(B_POSITION_PLAYER_RIGHT, SetControllerToPlayer);
                check(B_POSITION_OPPONENT_RIGHT, SetControllerToLinkOpponent);
            }
            else
                assert(gBattlerControllerFuncs[2] == NULL && gBattlerControllerFuncs[3] == NULL);
        }
    // Battle Tower two-player multi (both clients assign the same positions, with
    // master and partner controllers selected by the pre-existing branch).
    for (unsigned master=0;master<2;master++)
    {
        init(BATTLE_TYPE_LINK|BATTLE_TYPE_DOUBLE|BATTLE_TYPE_MULTI|BATTLE_TYPE_BATTLE_TOWER|(master?BATTLE_TYPE_IS_MASTER:0),master?0:1);
        check(B_POSITION_PLAYER_LEFT,master?SetControllerToPlayer:SetControllerToLinkPartner);
        check(B_POSITION_PLAYER_RIGHT,master?SetControllerToLinkPartner:SetControllerToPlayer);
        check(B_POSITION_OPPONENT_LEFT,master?SetControllerToOpponent:SetControllerToLinkOpponent);
        check(B_POSITION_OPPONENT_RIGHT,master?SetControllerToOpponent:SetControllerToLinkOpponent);
    }
    // Ordinary four-player link multi uses the distinct direct-initializer path.
    for (unsigned id=0;id<4;id++)
    {
        init(BATTLE_TYPE_LINK|BATTLE_TYPE_DOUBLE|BATTLE_TYPE_MULTI|(id==0?BATTLE_TYPE_IS_MASTER:0),id);
        for (unsigned b=0;b<4;b++)
        {
            BattleControllerFunc want=b==id?SetControllerToPlayer:((b&1)==(id&1)?SetControllerToLinkPartner:SetControllerToLinkOpponent);
            assert(activated[b]==want);
        }
    }
    // Non-link battles are unchanged.
    init(BATTLE_TYPE_DOUBLE,0);
    check(B_POSITION_PLAYER_LEFT,SetControllerToPlayer);
    check(B_POSITION_PLAYER_RIGHT,SetControllerToPlayer);
    check(B_POSITION_OPPONENT_LEFT,SetControllerToOpponent);
    check(B_POSITION_OPPONENT_RIGHT,SetControllerToOpponent);
    puts("Link controller matrix passed: 1v1, doubles, master/non-master, Tower and four-player multi");
    return 0;
}
'''
with tempfile.TemporaryDirectory() as tmp:
    src=Path(tmp)/'test.c'
    exe=Path(tmp)/'test'
    src.write_text(code)
    subprocess.run(['cc','-std=c99','-Wall','-Werror','-O2',str(src),'-o',str(exe)],check=True)
    subprocess.run([str(exe)],check=True)
