#!/usr/bin/env python3
"""Exercise quest reward and arrival event-script branches on a host.

Usage: python tools/sfr/se/test_quest_rewards.py
No GBA compiler or ROM required. This interprets only tested script opcodes
and fails if an unsupported opcode is encountered.
"""

import re
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]
SOURCE = (ROOT / 'data/scripts/se_quests3.inc').read_text()
EVOLUTIONS = ('VAPOREON', 'JOLTEON', 'FLAREON', 'ESPEON', 'UMBREON', 'LEAFEON', 'GLACEON', 'SYLVEON')
FLAGS = {f'FLAG_SE_EEVEE_FAN_{species}' for species in EVOLUTIONS}
DONE = 'FLAG_SE_EEVEE_FAN_DONE'
LABELS, CODE = {}, []
for line in SOURCE[:SOURCE.index('SE_Text_EeveeFanIntro:')].splitlines():
    line = line.split('@', 1)[0].strip()
    if not line:
        continue
    if re.fullmatch(r'\w+::?', line):
        LABELS[line.rstrip(':')] = len(CODE)
    else:
        CODE.append(line)


def visit(flags, species=(), bag_space=100):
    """Returns flags, granted rewards and message labels for one conversation."""
    flags = set(flags)
    party = {f'SPECIES_{name}' for name in species}
    vars_ = {'VAR_0x8008': 0, 'VAR_RESULT': False}
    messages, rewards = [], []
    pc = LABELS['SE_EventScript_EeveeFan']
    for _ in range(500):
        op, _, arg = CODE[pc].partition(' ')
        args = [x.strip() for x in arg.split(',')]
        pc += 1
        if op in ('lock', 'faceplayer', 'release', 'bufferspeciesname'):
            continue
        if op == 'end':
            return flags, rewards, messages
        if op == 'goto_if_set' and args[0] in flags:
            pc = LABELS[args[1]]
        elif op == 'goto_if_unset' and args[0] not in flags:
            pc = LABELS[args[1]]
        elif op == 'goto_if_eq':
            rhs = {'FALSE': False, 'TRUE': True}[args[1]] if args[1] in ('FALSE', 'TRUE') else int(args[1], 0)
            if vars_[args[0]] == rhs:
                pc = LABELS[args[2]]
        elif op == 'checkspecies':
            vars_['VAR_RESULT'] = args[0] in party
        elif op == 'setflag':
            flags.add(args[0])
        elif op == 'setvar':
            vars_[args[0]] = int(args[1])
        elif op == 'addvar':
            vars_[args[0]] += int(args[1])
        elif op == 'msgbox':
            messages.append(args[0])
        elif op == 'giveitem':
            vars_['VAR_RESULT'] = bag_space > 0
            if bag_space > 0:
                bag_space -= 1
                rewards.append(args[0])
        elif op not in ('goto_if_set', 'goto_if_unset'):
            raise AssertionError(f'Unsupported instruction: {CODE[pc - 1]}')
    raise AssertionError('Quest did not terminate')


# Every old-save combination: no newly shown Pokémon, only the all-eight state
# earns the final prize, and a completed quest cannot repeat it.
for mask in range(256):
    old = {f'FLAG_SE_EEVEE_FAN_{s}' for i, s in enumerate(EVOLUTIONS) if mask & (1 << i)}
    after, prizes, text = visit(old)
    if old == FLAGS:
        assert prizes == ['ITEM_ABILITY_PATCH'] and DONE in after
        assert visit(after)[1] == []
    else:
        assert prizes == [] and DONE not in after
        assert 'SE_Text_EeveeFanNothing' in text

# Last Rare Candy fits, but not the final prize. Retry with no qualifying
# Pokémon present; reward must remain available, without another candy.
old = FLAGS - {'FLAG_SE_EEVEE_FAN_SYLVEON'}
after, prizes, _ = visit(old, ['SYLVEON'], bag_space=1)
assert prizes == ['ITEM_RARE_CANDY'] and FLAGS <= after and DONE not in after
assert visit(after, bag_space=0)[1] == []
claimed, prizes, _ = visit(after, bag_space=1)
assert prizes == ['ITEM_ABILITY_PATCH'] and DONE in claimed
assert visit(claimed)[1] == []
print('Eevee fan reward: 256 flag combinations, failed final prize, retry and no duplication passed')

# First arrival by ship triggers Oak's scene every frame while state == 1.
# If both party and PC are full, exercise the failure path, its actual call
# target, and the waiting Oak helper. On success, the existing gift script
# must still consume the arrival state exactly once.
postgame = (ROOT / 'data/scripts/se_postgame.inc').read_text()


def block(label):
    body = postgame.split(label + '::\n', 1)[1]
    result = []
    for line in body.splitlines():
        if re.fullmatch(r'\w+::?', line):
            break
        line = line.split('@', 1)[0].strip()
        if line:
            result.append(line)
    return result


def failed_oak_gift(initial):
    state, locked, visible, location = initial, True, True, (23, 33) if initial == 1 else (25, 30)
    def run(label, code=None):
        nonlocal state, locked, visible, location
        if code is None:
            code = block(label)
        for statement in code:
            op, _, arg = statement.partition(' ')
            args = [x.strip() for x in arg.split(',')]
            if op in ('msgbox', 'closemessage', 'setobjectmovementtype'):
                continue
            if op == 'call_if_eq':
                assert args[0] == 'VAR_SE_KANTO_ARRIVAL'
                if state == int(args[1]):
                    run(args[2])
            elif op == 'call':
                run(args[0])
            elif op == 'removeobject':
                assert args[0] == 'LOCALID_VERMILION_SE_OAK'
                visible = False
            elif op == 'setvar':
                assert args[0] == 'VAR_SE_KANTO_ARRIVAL'
                state = int(args[1])
            elif op == 'clearflag':
                assert args[0] == 'FLAG_SE_HIDE_VERMILION_OAK'
            elif op == 'setobjectxyperm':
                assert args[0] == 'LOCALID_VERMILION_SE_OAK'
                location = int(args[1]), int(args[2])
            elif op == 'addobject':
                assert args[0] == 'LOCALID_VERMILION_SE_OAK'
                visible = True
            elif op == 'releaseall':
                locked = False
            elif op in ('return', 'end'):
                return
            else:
                raise AssertionError(f'Unsupported instruction: {statement}')
        raise AssertionError('Oak script did not terminate')

    code = block('SE_EventScript_OakConfirmKantoStarter')
    failure = code.index('msgbox gText_NoMoreRoomForPokemon, MSGBOX_DEFAULT')
    assert code[failure - 2:failure] == [
        'goto_if_eq VAR_RESULT, MON_GIVEN_TO_PARTY, SE_EventScript_OakKantoStarterParty',
        'goto_if_eq VAR_RESULT, MON_GIVEN_TO_PC, SE_EventScript_OakKantoStarterPC',
    ]
    run('SE_EventScript_OakConfirmKantoStarter', code[failure:])
    assert (state, locked, visible, location) == (3, False, True, (25, 30))


for initial in (1, 3):
    failed_oak_gift(initial)
assert 'call SE_EventScript_OakReceivedKantoStarter' in block('SE_EventScript_OakKantoStarterParty')
assert 'call SE_EventScript_OakReceivedKantoStarter' in block('SE_EventScript_OakKantoStarterPC')
assert 'setvar VAR_SE_KANTO_ARRIVAL, 2' in block('SE_EventScript_OakReceivedKantoStarter')
assert 'map_script_2 VAR_SE_KANTO_ARRIVAL, 1, SE_EventScript_VermilionOakArrivalCheck' in (ROOT / 'data/maps/VermilionCity_Frlg/scripts.inc').read_text()
print('Vermilion Oak: full party and PC fallback from ferry and waiting state passed')
