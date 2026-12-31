#!/usr/bin/env python3
"""Audit field dialogue labels referenced by msgbox/message against real font widths.

This is a static candidate finder, not a proof of correct layout. The field
engine moves inline coloured speaker names into a name box; known player/rival
placeholders are modelled by a 7-letter wide name. Unknown variables or control
codes and non-Latin text are tracked separately for runtime inspection. Debug
font specimens are deliberately excluded. No game assets are modified.

Usage: python tools/sfr/se/audit_dialogue_width.py [--charmap PATH] [--json PATH]
"""
import argparse
import json
from pathlib import Path
import re

ROOT = Path(__file__).resolve().parents[3]
LABEL = re.compile(r'^([A-Za-z_]\w*)::?\s*(?:@.*)?$')
STRING = re.compile(r'^\s*\.string\s+"((?:\\.|[^"\\])*)"')
MSG = re.compile(r'^\s*(?:msgbox|message)\s+(\w+)', re.M)
SPEAKER = re.compile(r'^\{TEXT_COLORS [^}]*\}(?:[^:{\\]{1,24}|\{RIVAL\}|\{PLAYER\}):\{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE\} ?')
SPELLING = re.compile(r'\b(POKéMON|POKEMON|POKéDEX|POKéNAVS|POKéNAV)\b')
SPELLINGS = {'POKéMON': 'Pokémon', 'POKEMON': 'Pokémon', 'POKéDEX': 'Pokédex', 'POKéNAV': 'PokéNav', 'POKéNAVS': 'PokéNavs'}


def audit(charmap):
    body = (ROOT / 'src/fonts.c').read_text()
    block = re.search(r'gFontNormalLatinGlyphWidths\[\] = \{(.*?)\};', body, re.S)[1]
    widths = list(map(int, re.findall(r'\d+', block)))
    char_width = {}
    for line in charmap.read_text().split('@ Hiragana')[0].splitlines():
        match = re.match(r"^'(.*)'\s*=\s*([0-9A-F]{2})(?:\s|$)", line)
        if match:
            char_width[match[1].replace("\\'", "'")] = widths[int(match[2], 16)]
    files = sorted([*ROOT.glob('data/maps/*/scripts.inc'), *ROOT.glob('data/scripts/*.inc')])
    refs, strings = set(), {}
    for path in files:
        source = path.read_text(errors='replace')
        refs.update(MSG.findall(source))
        label, parts = None, []
        for number, line in enumerate(source.splitlines(), 1):
            match = LABEL.match(line)
            if match:
                if label and parts:
                    strings[label] = (path, start, ''.join(parts))
                label, start, parts = match[1], number, []
            match = STRING.match(line)
            if match and label:
                parts.append(match[1])
        if label and parts:
            strings[label] = (path, start, ''.join(parts))

    report = dict(files=len(files), referenced_labels=len(refs), resolved_labels=len(refs & strings.keys()), lines=0,
                  modelled_lines=0, dynamic_or_control_lines=0, unmodelled_glyph_lines=0, overflows=[], dynamic_candidates=[])
    for label in sorted(refs & strings.keys()):
        path, start, source = strings[label]
        if path.name == 'debug.inc':
            continue
        for index, raw in enumerate(re.split(r'\\[npl]|\$', source), 1):
            if not raw:
                continue
            report['lines'] += 1
            plain = SPEAKER.sub('', raw)
            plain = re.sub(r'\{TEXT_COLORS [^}]*\}', '', plain)
            plain = re.sub(r'\{(?:PLAYER|RIVAL)\}', 'MMMMMMM', plain)
            # Both English KUN/CHAN placeholders expand to an empty string.
            plain = plain.replace('{KUN}', '')
            plain = SPELLING.sub(lambda match: SPELLINGS[match[1]], plain)
            plain = plain.replace(r'\"', '”').replace(r"\'", "'")
            dynamic = bool(re.search(r'\{[^}]*\}', plain))
            known = re.sub(r'\{[^}]*\}', '', plain)
            if any(char not in char_width for char in known):
                report['unmodelled_glyph_lines'] += 1
                continue
            px = sum(char_width[char] for char in known)
            result = dict(file=str(path.relative_to(ROOT)), label=label, source_line=start, text_line=index, pixels=px, text=raw)
            if dynamic:
                report['dynamic_or_control_lines'] += 1
                if px >= 160:
                    report['dynamic_candidates'].append(result)
            else:
                report['modelled_lines'] += 1
                if px > 216:  # 27 tiles, 8 px each, x=0, letter spacing=0
                    report['overflows'].append(result)
    return report


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--charmap', type=Path, default=ROOT / 'charmap.txt')
    parser.add_argument('--json', type=Path)
    args = parser.parse_args()
    report = audit(args.charmap)
    for key, value in report.items():
        print(f'{key}: {len(value) if isinstance(value, list) else value}')
    for item in report['overflows']:
        print(f"[width] {item['file']}:{item['source_line']} {item['label']} {item['pixels']} px")
    if args.json:
        args.json.write_text(json.dumps(report, indent=2, ensure_ascii=False) + '\n')
