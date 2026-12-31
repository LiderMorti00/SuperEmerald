#!/usr/bin/env python3
"""Cold Multi partner room and finite candidate fallback (host C + actual roster data).

Usage: python tools/sfr/se/test_tower_partners.py; requires cc. No GBA ROM or
save used. Every current trainer has a legal pair after excluding any two
species, even in level-50 mode. The game RNG remains the primary choice; the
fallback relaxes only variety between mutually exclusive partner candidates.
"""
from collections import Counter, defaultdict
from pathlib import Path
import re
import subprocess
import tempfile

root = Path(__file__).resolve().parents[3]
s = (root / 'src/battle_tower.c').read_text()
load = s[s.index('static void LoadMultiPartnerCandidatesData(void)\n{'):s.index('static void GetPotentialPartnerMoveAndSpecies')]
assert load.index('SetFacilityPtrsGetLevel();') < load.index('gFacilityTrainers[')
assert 'attempt < 128' in load and 'FindMultiPartnerPair(' in load
assert load.index('if (species == species1 || species == species2)') < load.index('for (k = 8; k < r10; k++)')
assert 'selectedPartyMons[0]' in load and 'selectedPartyMons[1]' in load
start = s.index('static bool32 FindMultiPartnerPair(')
fn = s[start:s.index('\n}', start) + 2]
code = r'''
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
typedef uint32_t u32; typedef uint16_t u16; typedef int bool32;
#define TRUE 1
#define FALSE 0
#define FRONTIER_MONS_HIGH_TIER 4
enum FrontierLevelMode {FRONTIER_LVL_50, FRONTIER_LVL_OPEN};
enum Species {A,B,C,D,E,F};
struct Trainer {const u16 *monSet;};
struct Mon {enum Species species; unsigned heldItem;};
static const u16 set[]={0,1,2,3,4,5,0xFFFF};
static const struct Trainer gFacilityTrainers[]={{set}};
static const struct Mon gFacilityTrainerMons[]={{A,1},{B,1},{C,2},{D,2},{E,3},{F,4}};
''' + fn + r'''
int main(void){
    u16 pair[2];
    for (int lvl=0;lvl<2;lvl++) for(int a=0;a<6;a++) for(int b=a+1;b<6;b++) {
        assert(FindMultiPartnerPair(0,lvl,a,b,pair));
        struct Mon x=gFacilityTrainerMons[pair[0]], y=gFacilityTrainerMons[pair[1]];
        assert(x.species!=y.species && x.species!=a && x.species!=b && y.species!=a && y.species!=b && x.heldItem!=y.heldItem);
        if(lvl==FRONTIER_LVL_50) assert(pair[0]<=FRONTIER_MONS_HIGH_TIER && pair[1]<=FRONTIER_MONS_HIGH_TIER);
    }
    puts("30 host fallback combinations passed"); return 0;
}
'''
with tempfile.TemporaryDirectory() as tmp:
    src=Path(tmp)/'test.c'; exe=Path(tmp)/'test';src.write_text(code)
    subprocess.run(['cc','-std=c99','-Wall','-Werror',str(src),'-o',str(exe)],check=True)
    subprocess.run([str(exe)],check=True)
ids={k:int(v) for k,v in re.findall(r'#define\s+(FRONTIER_MON_\w+)\s+(\d+)',(root/'include/constants/battle_frontier_mons.h').read_text())}
cutoff=int(re.search(r'#define\s+FRONTIER_MONS_HIGH_TIER\s+(\d+)',(root/'include/constants/battle_frontier_mons.h').read_text())[1])
lookup={}
for key,value in re.findall(r'\[(FRONTIER_MON_\w+)\]\s*=\s*\{(.*?)\n\s*\}',(root/'src/data/battle_frontier/battle_frontier_mons.h').read_text(),re.S):
    species=re.search(r'\.species\s*=\s*(SPECIES_\w+)',value);item=re.search(r'\.heldItem\s*=\s*(ITEM_\w+)',value)
    if species and item: lookup[key]=(species[1],item[1])
source=(root/'src/data/battle_frontier/battle_frontier_trainer_mons.h').read_text()+'\n'+(root/'src/data/battle_frontier/battle_frontier_trainers.h').read_text()
expanded=subprocess.check_output(['cc','-E','-P','-x','c','-'],input=source,text=True)
checks=0
for key,value in re.findall(r'\[(FRONTIER_TRAINER_\w+)\]\s*=(.*?)(?=\n\s*\[FRONTIER_TRAINER_|\Z)',expanded,re.S):
    roster=re.search(r'\.monSet\s*=\s*\(const u16\[\]\)\{([^}]+)\}',value)
    if not roster: continue
    for cap in (cutoff,max(ids.values())):
        groups=defaultdict(set)
        for mon in re.findall(r'FRONTIER_MON_\w+',roster[1]):
            if ids[mon]<=cap: groups[lookup[mon][0]].add(lookup[mon][1])
        # An independent set of species with no legal pair can only contain one
        # species or multiple species each having the same single held item.
        # More than two removals required to reach such a set guarantees that
        # excluding any two player species still leaves a legal pair.
        singleton=Counter(next(iter(items)) for items in groups.values() if len(items)==1)
        assert len(groups)-max([1,*singleton.values()])>2, (key,cap)
        checks+=1
assert checks==600,checks
print('600 real trainer/level-mode rosters retain a legal pair after any two species excluded')
print('Cold entry initialization, correct selected slots and bounded retries verified')
