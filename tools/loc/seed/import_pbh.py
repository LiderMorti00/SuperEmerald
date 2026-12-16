#!/usr/bin/env python3
"""Seed localization/text/**.csv (es column) from Pokeemerald Base Hispana.

A Super Emerald string gets PBH's Spanish when its English matches the
English of pokeemerald-expansion 1.15.0 (PBH's base) for the same file and
key, or, failing that, a unique English text anywhere in 1.15.0.
  exact     the English is identical
  adapted   the same text apart from capitals, line breaks or a speaker name
Everything else is left empty for translation. Reads the three trees as data.

usage: import_pbh.py SE_ROOT EXP115_ROOT PBH_ROOT REPORT_DIR
"""
import csv, glob, json, os, re, sys
from collections import defaultdict
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import asmunits, cunits, textfix

SE, EXP, PBH, OUT = sys.argv[1:5]
os.makedirs(OUT, exist_ok=True)


def tree_units(root):
    d = defaultdict(list)
    for f in glob.glob(os.path.join(root, 'data/**/*.inc'), recursive=True) + \
             glob.glob(os.path.join(root, 'data/**/*.s'), recursive=True):
        rel = os.path.relpath(f, root)
        for k, t in asmunits.units(f):
            d[(rel, k)].append(t)
    for f in glob.glob(os.path.join(root, 'src/**/*.[ch]'), recursive=True) + \
             glob.glob(os.path.join(root, 'src/data/**/*.party'), recursive=True):
        rel = os.path.relpath(f, root)
        try:
            text = open(f, encoding='utf-8').read()
        except UnicodeDecodeError:
            continue
        for k, t in cunits.units(text):
            d[(rel, k)].append(t)
    return d


exp = tree_units(EXP)
pbh = tree_units(PBH)

# Global index: normalized English -> set of Spanish (only where PBH translated).
glob_idx = defaultdict(set)
for k, ens in exp.items():
    ess = pbh.get(k)
    if not ess or len(ess) != len(ens):
        continue
    for en, es in zip(ens, ess):
        if en != es:
            glob_idx[textfix.norm(en)].add(es)

stats = defaultdict(int)
review = []
for path in sorted(glob.glob(os.path.join(SE, 'localization/text/**/*.csv'), recursive=True)):
    file = os.path.relpath(path, os.path.join(SE, 'localization/text'))[:-4]
    rows = list(csv.DictReader(open(path, encoding='utf-8', newline='')))
    if not rows:
        continue
    fields = list(rows[0].keys())
    changed = False
    for r in rows:
        if r['es'] or 'obsolete' in r['status']:
            continue
        stats['units'] += 1
        en = r['en']
        key = r['key'].split('@')[0].split('~')[0]
        cand = None
        how = None
        ens, ess = exp.get((file, key)), pbh.get((file, key))
        if ens and ess and len(ens) == len(ess):
            for e1, s1 in zip(ens, ess):
                if e1 == en and e1 != s1:
                    cand, how = s1, 'exact'
                    break
            if cand is None:
                for e1, s1 in zip(ens, ess):
                    if textfix.norm(e1) == textfix.norm(en) and e1 != s1:
                        cand, how = s1, 'adapted'
                        break
        if cand is None:
            opts = glob_idx.get(textfix.norm(en))
            if opts and len(opts) == 1:
                cand, how = next(iter(opts)), 'moved'
        if cand is None:
            stats['none'] += 1
            continue
        es, problems = textfix.adapt(cand, en, file)
        if problems:
            stats['review'] += 1
            review.append(dict(file=file, key=r['key'], en=en, pbh=cand, es=es, problems=problems))
            continue
        r['es'] = es
        r['notes'] = 'PBH' if how == 'exact' and es == cand else 'PBH adapted'
        stats[how] += 1
        changed = True
    if changed:
        with open(path, 'w', encoding='utf-8', newline='') as f:
            w = csv.DictWriter(f, fieldnames=fields, lineterminator='\n')
            w.writeheader()
            w.writerows(rows)
json.dump(review, open(os.path.join(OUT, 'pbh_review.json'), 'w', encoding='utf-8'), ensure_ascii=False, indent=0)
print(dict(stats))
