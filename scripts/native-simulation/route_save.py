"""Read saved route milestones without loading the game or modifying a slot."""
import argparse
import hashlib
import json
from pathlib import Path

# z64item.h quest bits / item IDs and z64save.h packed event and infTable flags.
# An absent item may have been traded or upgraded. Never infer a route clear.
ROUTES = {
    "R01": {"info": {0: "Saria greeting"}, "owned": {0: "Kokiri Sword owned", 4: "Deku Shield owned"},
            "quest": {18: "Emerald"}, "item": {6: "Slingshot", 7: "Fairy Ocarina"}},
    "R02": {"event": {0x40: "Zelda's Letter", 0x23: "cavern opened"}, "info": {0x76: "guard accepted letter"},
            "quest": {14: "Saria's Song", 19: "Ruby"}, "item": {2: "Bombs"}},
    "R03": {"info": {0x141: "met Ruto", 0x142: "basement conversation", 0x143: "Ruto seated"},
            "event": {0x33: "King Zora moved", 0x3A: "Jabu fed", 0x45: "Master Sword pulled"},
            "item": {14: "Boomerang", 8: "Ocarina of Time"}, "quest": {20: "Sapphire", 16: "Song of Time"}},
    "R04": {"item": {10: "Hookshot", 3: "Bow"}, "quest": {6: "Minuet", 0: "Forest Medallion", 11: "Prelude"}},
    "R05": {"item": {17: "Hammer"}, "quest": {7: "Bolero", 1: "Fire Medallion"}},
    "R06": {"item": {11: "Longshot"}, "quest": {8: "Serenade", 2: "Water Medallion"}},
    "R07": {"quest": {17: "Song of Storms", 10: "Nocturne", 4: "Shadow Medallion"}, "item": {15: "Lens"}},
    "R08": {"quest": {22: "Gerudo Card", 9: "Requiem", 3: "Spirit Medallion"}},
    "R09": {"item": {18: "Light Arrows"}, "event": {
        0x4D: "rainbow bridge", 0xAD: "Spirit trial", 0xBB: "Forest trial", 0xBC: "Water trial",
        0xBD: "Shadow trial", 0xBE: "Fire trial", 0xBF: "Light trial", 0xC3: "tower barrier dispelled"}},
    "R10": {"event": {0x18: "Epona obtained"}, "quest": {13: "Epona's Song", 21: "Stone of Agony"},
            "item": {0x2D: "Pocket Egg", 0x2E: "Pocket Cucco", 0x2F: "Cojiro", 0x30: "Odd Mushroom",
                     0x31: "Odd Potion", 0x32: "Poacher's Saw", 0x33: "Broken Goron's Sword",
                     0x34: "Prescription", 0x35: "Eyeball Frog", 0x36: "Eye Drops", 0x37: "Claim Check"}},
}


def words(values, length, limit):
    if not isinstance(values, list) or len(values) != length or any(
            type(v) is not int or not 0 <= v <= limit for v in values):
        raise ValueError("Invalid save array")
    return values


def report(path):
    raw = path.read_bytes()
    save = json.loads(raw)
    base = save["sections"]["base"]
    if save["fileType"] != 0 or save["version"] != 1 or base["version"] != 4:
        raise ValueError("Requires a standard Shipwright save with base version 4")
    data = base["data"]
    inv = data["inventory"]
    items = words(inv["items"], 24, 255)
    owned = words([inv["equipment"]], 1, 65535)[0]
    quest = words([inv["questItems"]], 1, 0xFFFFFFFF)[0]
    events = words(data["eventChkInf"], 14, 65535)
    info = words(data["infTable"], 30, 65535)
    checks = {
        "item": lambda n: n in items,
        "owned": lambda n: owned & (1 << n),
        "quest": lambda n: quest & (1 << n),
        "event": lambda n: events[n >> 4] & (1 << (n & 15)),
        "info": lambda n: info[n >> 4] & (1 << (n & 15)),
    }
    return {"sha256": hashlib.sha256(raw).hexdigest(), "saved_scene": data["savedSceneNum"],
            "evidence": "Saved flags and inventory only. Route, rate, inputs and reload unverified.",
            "observed": {leg: [label for kind, entries in groups.items()
                               for n, label in entries.items() if checks[kind](n)]
                         for leg, groups in ROUTES.items()}}


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("save", type=Path, nargs="?",
                        default=Path(__file__).resolve().parents[2] / "build/playthrough/Save/file1.sav")
    args = parser.parse_args()
    try:
        print(json.dumps(report(args.save), indent=2))
    except (OSError, ValueError, TypeError, KeyError) as error:
        parser.error(f"Cannot read route evidence from {args.save}: {error}")
