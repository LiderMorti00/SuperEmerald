#!/usr/bin/env python3
"""Regression for Route 218's old temporary crossing over water and rocks."""
import struct
import unittest
from collections import deque
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]
MAP = ROOT / "data/layouts/Route218_sinnoh/map.bin"
W, H = 64, 32


def connected(cells, start, end, predicate):
    if not predicate(cells[start[1] * W + start[0]]):
        return False
    seen = {start}
    queue = deque([start])
    while queue:
        x, y = queue.popleft()
        if (x, y) == end:
            return True
        for nx, ny in ((x - 1, y), (x + 1, y), (x, y - 1), (x, y + 1)):
            if (0 <= nx < W and 0 <= ny < H and (nx, ny) not in seen
                    and predicate(cells[ny * W + nx])):
                seen.add((nx, ny))
                queue.append((nx, ny))
    return False


def walkable(tile):
    return not (tile & 0xC00) and (tile >> 12) != 1


def surfable(tile):
    return not (tile & 0xC00) and (tile >> 12) == 1


class TestRoute218Surf(unittest.TestCase):
    def setUp(self):
        self.cells = struct.unpack(f"<{W * H}H", MAP.read_bytes())

    def test_temporary_crossing_removed_without_changing_metatiles(self):
        expected = [0x16C, 0x159, 0x150, 0x151, 0x158,
                    0x159, 0x150, 0x151, 0x158, 0x16D]
        for x, graphic in enumerate(expected, 28):
            with self.subTest(x=x):
                self.assertEqual(self.cells[20 * W + x], graphic | 0x400)
                # Players who saved on the temporary path can Surf away.
                self.assertTrue(any(surfable(self.cells[y * W + x])
                                    for y in (19, 21)))
        self.assertFalse(connected(self.cells, (5, 20), (38, 20), walkable))

    def test_surf_crossing_and_bridge_remain_available(self):
        self.assertTrue(connected(self.cells, (14, 10), (39, 12), surfable))
        self.assertTrue(walkable(self.cells[10 * W + 13]))
        self.assertTrue(walkable(self.cells[13 * W + 39]))
        self.assertTrue(connected(self.cells, (39, 13), (58, 24), walkable))


if __name__ == "__main__":
    unittest.main()
