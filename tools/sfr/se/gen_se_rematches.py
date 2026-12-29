#!/usr/bin/env python3
"""Super Emerald: rematches outside Hoenn (Kanto, Sevii, Johto, Sinnoh).

Run from anywhere:  python3 tools/sfr/se/gen_se_rematches.py

* Kanto and Sevii: FireRed already has rematch teams (TRAINER_X_2.._4) and the trainer
  scripts already branch to trainerbattle_rematch; they only get an entry here.
* Johto and Sinnoh: the trainers whose scripts branch to trainerbattle_rematch get two
  rematch teams, generated from their first team (+4 and +8 levels, evolving by level).
  Their ids go at the end of the Super Emerald trainer ids of each region
  (opponents_johto.h / opponents_sinnoh.h) and their parties at the end of
  trainers_se_johto.party / trainers_se_sinnoh.party.

Writes include/constants/se_rematches.h and src/data/se_rematches.h. The generated
blocks are replaced on every run, so the script can be run again after changes.
"""
import glob, json, os, re, sys

ROOT = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', '..')
os.chdir(ROOT)

LEVEL_STEPS = (4, 8)
MAX_TIERS = 5  # REMATCHES_COUNT

# ---------------------------------------------------------------- maps
script_to_map = {}
map_folder_id = {}
for mj in glob.glob('data/maps/*/map.json'):
    d = json.load(open(mj))
    folder = os.path.basename(os.path.dirname(mj))
    map_folder_id[folder] = d['id']
    for o in d.get('object_events', []):
        if o.get('script'):
            script_to_map.setdefault(o['script'], d['id'])

def labels_of(text):
    """(label, start, end) for each global label block."""
    out = []
    ms = list(re.finditer(r'^([A-Za-z0-9_]+)::\s*$', text, re.M))
    for i, m in enumerate(ms):
        end = ms[i + 1].start() if i + 1 < len(ms) else len(text)
        out.append((m.group(1), m.start(), end))
    return out

def find_rematch_trainers(paths):
    """base trainer -> map id, for trainers whose script branches to trainerbattle_rematch."""
    found = {}
    for p in paths:
        text = open(p).read()
        rematch = set(re.findall(r'trainerbattle_rematch (TRAINER_[A-Z0-9_]+)\b', text))
        for label, s, e in labels_of(text):
            m = re.search(r'trainerbattle_single (TRAINER_[A-Z0-9_]+)\b', text[s:e])
            if m and m.group(1) in rematch and m.group(1) not in found:
                mapid = script_to_map.get(label)
                if mapid is None:
                    folder = os.path.basename(os.path.dirname(p))
                    mapid = map_folder_id.get(folder)
                if mapid:
                    found[m.group(1)] = mapid
    return found

# ---------------------------------------------------------------- species evolutions
evo = {}
for f in glob.glob('src/data/pokemon/species_info/*.h'):
    text = open(f).read()
    for m in re.finditer(r'\[(SPECIES_[A-Z0-9_]+)\]\s*=\s*\{(.*?)\n    \},', text, re.S):
        e = re.search(r'\.evolutions = EVOLUTION\(\{EVO_LEVEL, (\d+), (SPECIES_[A-Z0-9_]+)', m.group(2))
        if e:
            evo[m.group(1)] = (int(e.group(1)), e.group(2))

def evolve(species, level):
    for _ in range(3):
        if species in evo and evo[species][0] <= level:
            species = evo[species][1]
        else:
            break
    return species

# ---------------------------------------------------------------- parties
def party_blocks(path):
    text = open(path).read()
    parts = re.split(r'^=== (TRAINER_[A-Z0-9_]+) ===\n', text, flags=re.M)
    return {parts[i]: parts[i + 1] for i in range(1, len(parts), 2)}, text

def make_tier(body, step):
    head, _, mons = body.partition('\n\n')
    out = []
    for chunk in mons.strip('\n').split('\n\n'):
        lines = chunk.split('\n')
        lv = 1
        for i, l in enumerate(lines):
            m = re.match(r'Level: (\d+)', l)
            if m:
                lv = min(100, int(m.group(1)) + step)
                lines[i] = 'Level: %d' % lv
        m = re.match(r'(SPECIES_[A-Z0-9_]+)(.*)$', lines[0])
        if m:
            lines[0] = evolve(m.group(1), lv) + m.group(2)
        out.append('\n'.join(lines))
    return head + '\n\n' + '\n\n'.join(out) + '\n'

def regenerate_region(region, base_party, se_party, opp_header, count_macro, start_check, trainers):
    blocks, _ = party_blocks(base_party)
    se_text = open(se_party).read()
    # drop the tiers of an earlier run
    se_text = re.sub(r'\n?=== TRAINER_[A-Z0-9_]+_%s_[23] ===\n.*?(?=\n=== |\Z)' % region, '', se_text, flags=re.S)
    se_text = se_text.rstrip('\n') + '\n'
    hdr = open(opp_header).read()
    hdr = re.sub(r'// Super Emerald: rematch teams \(generated.*?// end of rematch teams\n', '', hdr, flags=re.S)
    ids = [int(x) for x in re.findall(r'#define TRAINER_SE_[A-Z0-9_]+\s+(\d+)', hdr)]
    next_id = max(ids) + 1
    count = int(re.search(r'#define %s (\d+)' % count_macro, hdr).group(1))
    # the earlier run's tiers were counted too
    old = len(re.findall(r'#define TRAINER_[A-Z0-9_]+_%s_[23] ' % region, open(opp_header).read()))
    count -= old
    defines, tiers = [], {}
    for base in sorted(trainers):
        if base not in blocks:
            print('no party for', base, file=sys.stderr)
            continue
        names = []
        for n, step in zip((2, 3), LEVEL_STEPS):
            name = '%s_%d' % (base, n)
            defines.append('#define %s %d' % (name, next_id))
            next_id += 1
            count += 1
            se_text += '\n=== %s ===\n' % name + make_tier(blocks[base], step)
            names.append(name)
        tiers[base] = names
    hdr = hdr.replace('#define %s' % count_macro,
                      '// Super Emerald: rematch teams (generated by tools/sfr/se/gen_se_rematches.py)\n'
                      + '\n'.join(defines) + '\n// end of rematch teams\n#define %s' % count_macro, 1)
    hdr = re.sub(r'#define %s \d+' % count_macro, '#define %s %d' % (count_macro, count), hdr)
    open(opp_header, 'w').write(hdr)
    open(se_party, 'w').write(se_text)
    return tiers

# ---------------------------------------------------------------- Kanto and Sevii (FireRed)
frlg_ids = dict(re.findall(r'#define (TRAINER_[A-Z0-9_]+)\s+(\d+)', open('include/constants/opponents_frlg.h').read()))
frlg_rematch = find_rematch_trainers(['data/scripts/trainers_frlg.inc'])
kanto = {}
for base, mapid in frlg_rematch.items():
    tiers = []
    for n in range(2, 10):
        if '%s_%d' % (base, n) in frlg_ids:
            tiers.append('%s_%d' % (base, n))
        else:
            break
    if tiers:
        kanto[base] = (mapid, tiers[:MAX_TIERS - 1])

# ---------------------------------------------------------------- Johto and Sinnoh
johto_rm = find_rematch_trainers(glob.glob('data/maps/*_hns/scripts.inc'))
sinnoh_rm = find_rematch_trainers(glob.glob('data/maps/*_sinnoh/scripts.inc'))
johto_tiers = regenerate_region('HNS', 'src/data/trainers_johto.party', 'src/data/trainers_se_johto.party',
                                'include/constants/opponents_johto.h', 'SE_JOHTO_TRAINERS_COUNT', None, johto_rm)
sinnoh_tiers = regenerate_region('SINNOH', 'src/data/trainers_sinnoh.party', 'src/data/trainers_se_sinnoh.party',
                                 'include/constants/opponents_sinnoh.h', 'SE_SINNOH_TRAINERS_COUNT', None, sinnoh_rm)

entries = []
for base in sorted(kanto, key=lambda b: int(frlg_ids[b])):
    entries.append((base, kanto[base][1], kanto[base][0], 'KANTO'))
for base in sorted(johto_tiers):
    entries.append((base, johto_tiers[base], johto_rm[base], 'JOHTO'))
for base in sorted(sinnoh_tiers):
    entries.append((base, sinnoh_tiers[base], sinnoh_rm[base], 'SINNOH'))
normal_count = len(entries)

# Gym Leaders, Trial Captains and Kahuna (tools/sfr/se/gen_se_leader_rematches.py), after the others
# so the rematch indexes (and "wants a rematch" flags) of the trainers above do not move
gates = ['0'] * len(entries)
for e in json.load(open('tools/sfr/se/leader_rematches.json')):
    entries.append((e['first'], e['tiers'], e['map'], e['region'] + ' LEADER'))
    gates.append(e['gate'])

with open('include/constants/se_rematches.h', 'w') as f:
    f.write('#ifndef GUARD_CONSTANTS_SE_REMATCHES_H\n#define GUARD_CONSTANTS_SE_REMATCHES_H\n\n')
    f.write('// Super Emerald: rematch trainers outside Hoenn. Generated by tools/sfr/se/gen_se_rematches.py\n')
    f.write('// Their rematch index is REMATCH_TABLE_ENTRIES + their position in gSeRematchTable.\n')
    f.write('#define SE_REMATCH_COUNT %d\n' % len(entries))
    f.write('// From here on: Gym Leaders, Trial Captains and Kahuna (gen_se_leader_rematches.py)\n')
    f.write('#define SE_REMATCH_LEADERS_START %d\n' % normal_count)
    f.write('// One flag per trainer: wants a rematch. In the unused end of the Sinnoh trainer flags.\n')
    f.write('#define SE_REMATCH_WANT_FLAGS_START 0x3100\n\n#endif // GUARD_CONSTANTS_SE_REMATCHES_H\n')

with open('src/data/se_rematches.h', 'w') as f:
    f.write('// Super Emerald: rematch trainers outside Hoenn. Generated by tools/sfr/se/gen_se_rematches.py\n')
    f.write('const struct RematchTrainer gSeRematchTable[] =\n{\n')
    for base, tiers, mapid, region in entries:
        ids = [base] + tiers + ['0'] * (MAX_TIERS - 1 - len(tiers))
        f.write('    { .trainerIds = {%s}, .mapGroup = MAP_GROUP(%s), .mapNum = MAP_NUM(%s) }, // %s\n'
                % (', '.join(ids), mapid, mapid, region))
    f.write('};\n\n')
    f.write('// Flag that must be set before the trainer can want a rematch (0: none), e.g. the League of its region\n')
    f.write('const u16 gSeRematchGateFlags[] =\n{\n')
    for g in gates:
        f.write('    %s,\n' % g)
    f.write('};\n')

print('Kanto/Sevii %d, Johto %d, Sinnoh %d, leaders %d, total %d'
      % (len(kanto), len(johto_tiers), len(sinnoh_tiers), len(entries) - normal_count, len(entries)))
