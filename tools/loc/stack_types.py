#!/usr/bin/env python3
"""Rebuild localization/graphics/<lang>/graphics/types/move_types.png.

The English build makes move_types.4bpp by concatenating the 26 type icons
(graphics_file_rules.mk).  An override directory cannot override those inputs
one by one, so a language that translates type icons ships the whole stacked
sheet instead.  Run this after changing any translated type icon:

    python3 tools/loc/stack_types.py es

Icons with a translation in localization/graphics/<lang>/graphics/types/ are
taken from there, the rest from graphics/types/.  Only the low nibble of each
pixel is kept, like the .4bpp conversion does.
"""
import os
import re
import sys

from PIL import Image

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))


def icon_names():
    rules = open(os.path.join(ROOT, 'graphics_file_rules.mk')).read()
    types = re.search(r'^types := (.*)$', rules, re.M).group(1).split()
    contest = re.search(r'^contest_types := (.*)$', rules, re.M).group(1).split()
    return types + ['contest_' + c for c in contest]


def main():
    lang = sys.argv[1] if len(sys.argv) > 1 else 'es'
    over = os.path.join(ROOT, 'localization', 'graphics', lang, 'graphics', 'types')
    icons = []
    for name in icon_names():
        path = os.path.join(over, name + '.png')
        if not os.path.exists(path):
            path = os.path.join(ROOT, 'graphics', 'types', name + '.png')
        icons.append(Image.open(path))
    width = icons[0].width
    sheet = Image.new('P', (width, sum(i.height for i in icons)))
    sheet.putpalette(icons[0].getpalette())
    y = 0
    for icon in icons:
        px = [p & 0xF for p in icon.getdata()]
        part = Image.new('P', icon.size)
        part.putdata(px)
        sheet.paste(part, (0, y))
        y += icon.height
    out = os.path.join(over, 'move_types.png')
    sheet.save(out)
    print(out, sheet.size)


if __name__ == '__main__':
    main()
