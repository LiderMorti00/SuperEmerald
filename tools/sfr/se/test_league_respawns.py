#!/usr/bin/env python3
"""Static guard for Johto/Kanto League respawns and the Oak welcome.
The real door movement/cold-load behavior is also tested in mGBA.
"""
import json
import struct
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]
heal = json.loads((ROOT / "src/data/heal_locations.json").read_text())["heal_locations"]
by_id = {entry["id"]: entry for entry in heal}
assert len(by_id) == len(heal)
# Preserve Fly and existing respawn indexes/coordinates; league-only entries are appended.
assert (by_id["HEAL_LOCATION_PALLET_TOWN"]["x"], by_id["HEAL_LOCATION_PALLET_TOWN"]["y"]) == (6, 8)
assert (by_id["HEAL_LOCATION_NEW_BARK_TOWN_HNS"]["x"], by_id["HEAL_LOCATION_NEW_BARK_TOWN_HNS"]["y"]) == (20, 12)
assert [entry["id"] for entry in heal[-2:]] == ["HEAL_LOCATION_PALLET_TOWN_LAB", "HEAL_LOCATION_NEW_BARK_TOWN_LAB_HNS"]
layouts = {row["id"]: row for row in json.loads((ROOT / "data/layouts/layouts.json").read_text())["layouts"]}
for ident, name, lab_map, x, y in (
    ("HEAL_LOCATION_PALLET_TOWN_LAB", "PalletTown_Frlg", "MAP_PALLET_TOWN_PROFESSOR_OAKS_LAB", 16, 15),
    ("HEAL_LOCATION_NEW_BARK_TOWN_LAB_HNS", "NewBarkTown_hns", "MAP_NEW_BARK_TOWN_LAB_HNS", 10, 11),
):
    entry = by_id[ident]
    assert (entry["x"], entry["y"]) == (x, y)
    assert entry["respawn_npc"] == "LOCALID_NONE"
    mapdata = json.loads((ROOT / "data/maps" / name / "map.json").read_text())
    assert entry["map"] == mapdata["id"]
    assert any((w["x"], w["y"], w["dest_map"]) == (x, y - 2, lab_map) for w in mapdata["warp_events"])
    layout = layouts[mapdata["layout"]]
    blockdata = (ROOT / layout["blockdata_filepath"]).read_bytes()
    for pos_y in (y - 1, y):
        block = struct.unpack_from("<H", blockdata, 2 * (pos_y * layout["width"] + x))[0]
        assert not (block & 0xC00), (name, x, pos_y, hex(block))
        assert not any((o["x"], o["y"]) == (x, pos_y) for o in mapdata["object_events"])
johto = (ROOT / "data/scripts/se_johto.inc").read_text()
assert "call_if_unset FLAG_SE_KANTO_CHAMPION, SE_EventScript_PrepareOakChampionWelcome\n\tsetflag FLAG_SE_KANTO_CHAMPION" in johto
assert "setrespawn HEAL_LOCATION_PALLET_TOWN_LAB" in johto
assert "setrespawn HEAL_LOCATION_NEW_BARK_TOWN_LAB_HNS" in johto
pallet = (ROOT / "data/maps/PalletTown_Frlg/scripts.inc").read_text()
scene = pallet.split("PalletTown_EventScript_OakChampionWelcome::", 1)[1].split("PalletTown_Movement_OakLeaveLab::", 1)[0]
assert scene.count("opendoor 16, 13") == scene.count("closedoor 16, 13") == 2
assert "goto_if_ne VAR_TEMP_0, 16, PalletTown_EventScript_OakWelcomeDone" in scene
assert "goto_if_ne VAR_TEMP_1, 15, PalletTown_EventScript_OakWelcomeDone" in scene
assert "removeobject LOCALID_PALLET_PROF_OAK" in scene
assert "setvar VAR_MAP_SCENE_PALLET_TOWN_OAK, 3\n\treleaseall\n\tend" in scene
common = (ROOT / "data/scripts/hall_of_fame_frlg.inc").read_text()
assert "EventScript_SetReadyTryGiveNationalDexScene" not in common
print("League-only lab respawns, clear entrance tiles and first-visit Oak welcome verified")
