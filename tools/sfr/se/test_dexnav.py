#!/usr/bin/env python3
"""Host regression for DexNav detector and empty Egg Move lists (requires cc).

Tests the actual C helper functions, with separate day/night fallbacks and
zero-entry RNG assertions, and the 12 corrected aquatic hidden habitats.
Does not execute the full ROM or emulate menus/overworld.
"""
import json
from pathlib import Path
import subprocess
import tempfile

ROOT = Path(__file__).resolve().parents[3]
source = (ROOT / 'src/dexnav.c').read_text()


def function(signature):
    start = source.index(signature + '\n{')
    return source[start:source.index('\n}', start) + 2]


code = r'''
#include <assert.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
typedef uint32_t u32;
typedef uint16_t u16;
enum Species { SPECIES_NONE, LAND_A, LAND_B, WATER_A, WATER_B, EGGLESS, EGG_ONE, EGG_TWO };
enum EncounterType { ENCOUNTER_TYPE_LAND, ENCOUNTER_TYPE_WATER, ENCOUNTER_TYPE_HIDDEN };
enum TimeOfDay { DAY, NIGHT };
enum Area { WILD_AREA_LAND, WILD_AREA_WATER };
enum Move { MOVE_NONE, MOVE_TEST1, MOVE_TEST2, MOVE_UNAVAILABLE=65535 };
enum { RNG_DEXNAV_RANDOM_EGG_MOVE };
struct WildPokemon { enum Species species; };
struct WildPokemonInfo { const struct WildPokemon *wildPokemon; };
struct WildEncounterTypes { const struct WildPokemonInfo *landMonsInfo, *waterMonsInfo; };
struct WildPokemonHeader { struct WildEncounterTypes encounterTypes[2]; };
static const struct WildPokemon land[] = {{LAND_A}, {LAND_B}}, water[] = {{WATER_A}, {WATER_B}};
static const struct WildPokemonInfo landInfo = {land}, waterInfo = {water};
static struct WildPokemonHeader gWildMonHeaders[2];
static enum TimeOfDay landTime = DAY, waterTime = NIGHT;
static unsigned chooseCalls, eggRngCalls, randomIndex;
static enum TimeOfDay GetTimeOfDayForEncounters(u32 id, enum Area area)
{
    assert(id < 2);
    return area == WILD_AREA_LAND ? landTime : waterTime;
}
static unsigned ChooseWildMonIndex_Land(void) { ++chooseCalls; return 1; }
static unsigned ChooseWildMonIndex_Water(void) { ++chooseCalls; return 1; }
static const u16 eggs0[] = {MOVE_UNAVAILABLE}, eggs1[] = {MOVE_TEST1, MOVE_UNAVAILABLE}, eggs2[] = {MOVE_TEST1, MOVE_TEST2, MOVE_UNAVAILABLE};
static const u16 *GetSpeciesEggMoves(enum Species species)
{
    return species == EGGLESS ? eggs0 : species == EGG_ONE ? eggs1 : eggs2;
}
static const void *RandomElementArray(unsigned tag, const void *array, size_t size, size_t count)
{
    assert(tag == RNG_DEXNAV_RANDOM_EGG_MOVE && count > 0);
    ++eggRngCalls;
    return (const unsigned char *)array + size * (randomIndex % count);
}
''' + function('static enum Species GetDetectorOrdinarySpecies(u32 headerId, enum EncounterType environment)') + '\n' + function('static enum Move GetRandomEggMove(enum Species species)') + r'''
int main(void)
{
    // Daytime land and nighttime water exist; other slot absent.
    gWildMonHeaders[0].encounterTypes[DAY].landMonsInfo = &landInfo;
    gWildMonHeaders[0].encounterTypes[NIGHT].waterMonsInfo = &waterInfo;
    assert(GetDetectorOrdinarySpecies(0, ENCOUNTER_TYPE_LAND) == LAND_B);
    assert(GetDetectorOrdinarySpecies(0, ENCOUNTER_TYPE_WATER) == WATER_B);
    assert(chooseCalls == 2);
    // A sea header has no land table (prior detector code crashed here).
    gWildMonHeaders[1].encounterTypes[NIGHT].waterMonsInfo = &waterInfo;
    assert(GetDetectorOrdinarySpecies(1, ENCOUNTER_TYPE_LAND) == SPECIES_NONE);
    assert(GetDetectorOrdinarySpecies(1, ENCOUNTER_TYPE_WATER) == WATER_B);
    // Independent time fallback still handles missing habitat safely.
    waterTime = DAY; landTime = NIGHT;
    assert(GetDetectorOrdinarySpecies(0, ENCOUNTER_TYPE_WATER) == SPECIES_NONE);
    assert(GetDetectorOrdinarySpecies(0, ENCOUNTER_TYPE_LAND) == SPECIES_NONE);
    assert(GetDetectorOrdinarySpecies(0, ENCOUNTER_TYPE_HIDDEN) == SPECIES_NONE);
    assert(chooseCalls == 3);
    // Empty learnset must neither invoke a zero-count RNG nor overwrite a move.
    assert(GetRandomEggMove(EGGLESS) == MOVE_NONE);
    assert(eggRngCalls == 0);
    assert(GetRandomEggMove(EGG_ONE) == MOVE_TEST1);
    randomIndex = 0;
    assert(GetRandomEggMove(EGG_TWO) == MOVE_TEST1);
    randomIndex = 1;
    assert(GetRandomEggMove(EGG_TWO) == MOVE_TEST2 && eggRngCalls == 3);
    puts("Detector fallback / Egg Move selection regression passed");
    return 0;
}
'''
with tempfile.TemporaryDirectory() as tmp:
    src = Path(tmp) / 'test.c'
    exe = Path(tmp) / 'test'
    src.write_text(code)
    subprocess.run(['cc', '-std=c99', '-Wall', '-Werror', '-O2', str(src), '-o', str(exe)], check=True)
    subprocess.run([str(exe)], check=True)

encounters = json.loads((ROOT / 'src/data/wild_encounters.json').read_text())['wild_encounter_groups'][0]['encounters']
sea = {'MAP_ROUTE' + str(route) for route in [122, *range(124, 135)]}
assert len(sea) == 12
seen = set()
for row in encounters:
    if row['map'] in sea and 'hidden_mons' in row:
        seen.add(row['map'])
        assert row['hidden_mons']['encounter_rate'] == 1, row['map']
        assert 'water_mons' in row, row['map']
        assert {mon['species'] for mon in row['hidden_mons']['mons']} <= {'SPECIES_FRILLISH', 'SPECIES_FINNEON', 'SPECIES_ALOMOMOLA', 'SPECIES_SEEL'}, row['map']
    elif 'hidden_mons' in row:
        habitat = row['hidden_mons']['encounter_rate']
        assert ('land_mons' if habitat == 0 else 'water_mons') in row, row['map']
assert seen == sea
assert 'if (eggMove != MOVE_NONE)\n            moveDst[0] = eggMove;' in source
assert 'gObjectEvents[gPlayerAvatar.spriteId]' not in source
assert source.count('species = GetDetectorOrdinarySpecies(headerId, environment);') == 2
print('12 ocean hidden habitats, remaining habitat tables and source call-site guards passed')
