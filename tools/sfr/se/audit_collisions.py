#!/usr/bin/env python3
"""Find unusual permissions for identical metatiles across all layouts.
Run at repo root: python tools/sfr/se/audit_collisions.py [--json]
This is a candidate generator, NOT a map fixer. Bridges, ledges, scripted
obstacles, warp approaches and decorative foregrounds can be intentional.
Review the tile art, behavior, elevation, events and access before editing.
"""
import argparse
from collections import Counter, defaultdict
import json
from pathlib import Path
import struct

parser = argparse.ArgumentParser(description=__doc__)
parser.add_argument("--json", action="store_true", help="print JSON candidates")
parser.add_argument("--consensus", type=float, default=.94)
parser.add_argument("--min-samples", type=int, default=7)
parser.add_argument("--max-outliers", type=int, default=15)
args = parser.parse_args()
layouts = json.loads(Path("data/layouts/layouts.json").read_text())["layouts"]
maps = defaultdict(list)
for path in Path("data/maps").glob("*/map.json"):
    map_data = json.loads(path.read_text())
    maps[map_data["layout"]].append(map_data)

counts = defaultdict(Counter)
occurrences = defaultdict(list)
seen = set()
for layout in layouts:
    path = layout.get("blockdata_filepath")
    if not path or path in seen:
        continue
    seen.add(path)
    w, h = layout["width"], layout["height"]
    data = Path(path).read_bytes()
    if len(data) != 2 * w * h:
        continue  # check_project reports malformed binaries separately
    values = struct.unpack(f"<{w*h}H", data)
    aliases = maps[layout["id"]]
    if not aliases:
        continue
    events = {(e["x"], e["y"]) for m in aliases
              for kind in ("warp_events", "object_events", "bg_events", "coord_events")
              for e in m.get(kind) or [] if "x" in e and "y" in e}
    frlg = layout.get("layout_version") == "frlg"
    boundary = 640 if frlg else 512
    for i, v in enumerate(values):
        mt, blocked, elevation = v & 1023, bool(v & 0xC00), v >> 12
        key = (layout["primary_tileset"] if mt < boundary else layout["secondary_tileset"], frlg, mt)
        counts[key][blocked] += 1
        x, y = i % w, i // w
        if not (1 <= x < w-1 and 1 <= y < h-1) or (x, y) in events:
            continue
        if elevation not in (0, 2, 3):
            continue  # water/bridge elevations need separate movement analysis
        neighbors = [values[i-1], values[i+1], values[i-w], values[i+w]]
        adjacent = [not (n & 0xC00) and (not elevation or n >> 12 in (0, elevation, 15))
                    for n in neighbors]
        # An isolated blocker is interesting only if it interrupts an apparent
        # horizontal or vertical passage; a passable obstacle needs an approach.
        if (not blocked and any(adjacent)) or (blocked and
                (adjacent[0] and adjacent[1] or adjacent[2] and adjacent[3])):
            occurrences[key].append(dict(maps=[m["name"] for m in aliases],
                                         x=x, y=y, blocked=blocked, elevation=elevation))
findings = []
for key, rows in occurrences.items():
    count = counts[key]
    total = sum(count.values())
    if total < args.min_samples:
        continue
    for blocked in (False, True):
        if count[not blocked] / total < args.consensus or count[blocked] > args.max_outliers:
            continue
        candidates = [r for r in rows if r["blocked"] == blocked]
        if candidates:
            findings.append(dict(tileset=key[0], frlg=key[1], metatile=key[2],
                                 blocked=count[True], passable=count[False], candidates=candidates))
findings.sort(key=lambda f: (f["candidates"][0]["blocked"], f["tileset"], f["metatile"]))
if args.json:
    print(json.dumps(findings, indent=2))
else:
    for finding in findings:
        for c in finding["candidates"]:
            print(f"{','.join(c['maps'])} ({c['x']},{c['y']}) "
                  f"tile={finding['metatile']:03x} elevation={c['elevation']} "
                  f"{'blocked' if c['blocked'] else 'passable'} "
                  f"[{finding['blocked']} blocked/{finding['passable']} passable]")
    print(f"{len(seen)} layouts, {sum(map(len,maps.values()))} map headers; "
          f"{sum(len(f['candidates']) for f in findings)} candidates (manual review required)")
