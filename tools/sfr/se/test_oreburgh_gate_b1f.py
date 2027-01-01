#!/usr/bin/env python3
"""The Strength boulder must not be blocked by the TM it guards."""
import json
import struct
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]
MAP = ROOT / "data/maps/OreburghGate_B1F_sinnoh/map.json"
LAYOUT = ROOT / "data/layouts/OreburghGate_B1F_sinnoh/map.bin"


class TestOreburghGateB1F(unittest.TestCase):
    def test_tm01_does_not_block_strength_boulder(self):
        objects = json.loads(MAP.read_text())["object_events"]
        tm = next(o for o in objects
                  if o.get("flag") == "FLAG_ITEM_OREBURGHGATE_B1F_TM01")
        self.assertEqual((tm["x"], tm["y"]), (4, 9))
        self.assertEqual(tm["trainer_sight_or_berry_tree_id"], "ITEM_TM01")
        self.assertEqual(tm["script"], "Common_EventScript_FindItem")
        boulder = next(o for o in objects if (o["x"], o["y"]) == (5, 12))
        self.assertEqual(boulder["script"], "EventScript_StrengthBoulder")
        # From (5,13), push three times to (5,9), then step left.
        cells = struct.unpack("<1800H", LAYOUT.read_bytes())
        for x, y in ((5, 13), (5, 12), (5, 11), (5, 10), (5, 9),
                     (4, 10), (4, 9)):
            self.assertEqual(cells[y * 60 + x] & 0xC00, 0)
        occupied = {(o["x"], o["y"]) for o in objects if o is not boulder}
        for p in ((5, 11), (5, 10), (5, 9), (4, 10)):
            self.assertNotIn(p, occupied)


if __name__ == "__main__":
    unittest.main()
