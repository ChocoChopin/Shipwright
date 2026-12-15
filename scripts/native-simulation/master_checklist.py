"""Check the live actor registry and print the Player120 progress report."""
import argparse
import csv
import re
from pathlib import Path

from inventory import ROOT, actors

DOC = ROOT / "docs/native-simulation"
LEDGER = DOC / "MASTER_CHECKLIST.csv"
DIMS = "movement animation contact response timing tests".split()
FIELDS = ["id", "phase", "area", "name", "source", "signals", *DIMS, "evidence", "next"]
PHASES = ["Shared interactions", "Enemies", "Boss encounters", "Terrain and mechanisms",
          "Items and projectiles", "World interactions", "Rendering", "Playthrough"]
# Scheduling categories are not a bestiary. Include combatants filed under other categories.
COMBAT = set("En_Torch2 En_Ik En_Reeba En_Sw En_Dekunuts En_Wf En_GeldB En_Zf En_Dha En_Dh En_Bigokuta En_Fd En_Fw En_Am".split())
BOSS = set("En_fHG En_Fhg_Fire En_Bdfire En_Vb_Ball En_Ganon_Organ En_Ganon_Mant Bg_Vb_Sima Bg_Ganon_Otyuka".split())
ITEMS = set("En_Arrow Arms_Hook En_Boom En_Bom En_Bom_Chu En_Nutsball En_M_Fire1 En_M_Thunder En_Elf En_Fish En_Item00".split())


def registry():
    paths = sorted((ROOT / "soh/src").rglob("*.c"))
    entries, extra = actors(paths, {})
    table = (ROOT / "soh/include/tables/actor_table.h").read_text()
    if len(entries) != len(re.findall(r"(?m)^/\*.*?\*/\s*DEFINE_ACTOR(?:_INTERNAL)?\(", table)):
        raise ValueError("unparsed actor definition")
    partner = "soh/src/overlays/actors/ovl_En_Partner/z_en_partner.c"
    if [row["source"] for row in extra] != [partner]:
        raise ValueError(f"review unregistered actor sources {extra}")
    ivan = "soh/soh/Enhancements/ExtraModes/IvanCoop.cpp"
    if "ACTOR_EN_PARTNER" not in (ROOT / ivan).read_text():
        raise ValueError("review optional actor registration")
    entries.append(dict(enum="ACTOR_EN_PARTNER", name="En_Partner", description="Ivan (optional co-op)",
                        sources=partner, actor_id="optional"))
    for a in entries:
        name = a["name"]
        src = a["sources"]
        text = "\n".join((ROOT / path).read_text(errors="replace") for path in src.split(";"))
        if name == "Player":
            cat = "PLAYER"
        elif name == "En_Partner":
            cat = "ITEMACTION"
        else:
            cat = re.search(r"ActorInit\s+" + name + r"_InitVars\s*=\s*\{[^}]*?ACTORCAT_(\w+)", text)[1]
        flags = [label for label, token in (("dynamic", "DynaPoly_SetBgActor"), ("attack", "CollisionCheck_SetAT"),
                 ("receive", "CollisionCheck_SetAC"), ("overlap", "CollisionCheck_SetOC"),
                 ("params", ".params")) if token in text]
        if name == "Player":
            phase = 1
        elif name in BOSS or name.startswith("Boss_"):
            phase = 3
        elif name in COMBAT or cat == "ENEMY":
            phase = 2
        elif name in ITEMS or cat == "EXPLOSIVE" or name.startswith("Arrow_"):
            phase = 5
        elif cat in ("BG", "SWITCH") or ("dynamic" in flags and cat not in ("DOOR", "CHEST")):
            phase = 4
        else:
            phase = 6
        yield a["enum"], str(phase), cat, a["description"], src, " ".join([a["actor_id"], *flags])


def check(rows):
    ids = {r["id"]: r for r in rows}
    if len(rows) != len(ids):
        raise ValueError("duplicate ID")
    expected = set()
    for key, phase, area, name, src, flags in registry():
        expected.add(key)
        if any(ids[key][field] != value for field, value in
               zip(("area", "name", "source", "signals"), (area, name, src, flags))):
            raise ValueError(f"review registry change for {key}")
    if expected != {k for k in ids if k.startswith("ACTOR_")}:
        raise ValueError("obsolete actor entry")
    for filename, prefix, pattern in [("COMPATIBILITY_REVIEW.md", "C", r"^\|(\d\d)\|"),
                                      ("SURFACE_CHECKLIST.md", "", r"^\|\s*(S\d\d)\s*\|")]:
        keys = [prefix + n for n in re.findall(pattern, (DOC / filename).read_text(encoding="utf8"), re.M)]
        if not keys or set(keys) != {k for k in ids if re.fullmatch((prefix or "S") + r"\d+", k)}:
            raise ValueError("check IDs against " + filename)
    for row in rows:
        states = [row[d] for d in DIMS]
        if (None in row or row["phase"] not in list("12345678") or not row["next"] or
                set(states) - set("-PWVN") or (set(states) != {"-"} and not row["evidence"]) or
                row["tests"] not in ("-", "P", "V") or not row["source"] or
                (row["source"].startswith("ACTOR_") and row["source"] not in expected)):
            raise ValueError("invalid progress or missing evidence for " + row["id"])
    for prefix, count in (("X", 11), ("B", 10), ("R", 10)):
        for n in range(1, count + 1):
            if f"{prefix}{n:02}" not in ids:
                raise ValueError(f"missing {prefix}{n:02}")


def report(rows):
    lines = ["|Workstream|Rows|Started|Test evidence|Verified|",
             "|---|---:|---:|---:|---:|"]
    def add(label, group):
        started = sum(any(r[d] in "PWV" for d in DIMS) for r in group)
        tests = sum(r["tests"] in "PV" for r in group)
        done = sum(r["tests"] == "V" and all(r[d] in "VN" for d in DIMS) for r in group)
        lines.append(f"|{label}|{len(group)}|{started}|{tests}|{done}|")
    for i in (1, 2, 4, 5, 6, 7, 3, 8):
        title = PHASES[i - 1]
        add(f"{i}. {title}", [r for r in rows if r["phase"] == str(i)])
    for title, prefix in [("Actor IDs", "ACTOR_"), ("Compatibility areas", "C"), ("Surface behaviors", "S")]:
        add(title, [r for r in rows if r["id"].startswith(prefix)])
    add("Actors registering dynamic collision", [r for r in rows if "dynamic" in r["signals"].split()])
    add("Boss fights", [r for r in rows if r["area"] == "Encounter"])
    add("Named variants", [r for r in rows if r["area"] == "Variant"])
    lines.extend(["", "|Actor dimension|Partial|World 20 Hz|Verified|Inapplicable|Unassessed|",
                  "|---|---:|---:|---:|---:|---:|"])
    for field in DIMS:
        values = [r[field] for r in rows if r["id"].startswith("ACTOR_")]
        lines.append("|" + field.title() + "|" + "|".join(str(values.count(c)) for c in "PWVN-") + "|")
    return "\n".join(lines)


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--update", action="store_true", help="refresh the summary in MASTER_CHECKLIST.md")
    args = parser.parse_args()
    with LEDGER.open(encoding="utf-8-sig", newline="") as f:
        reader = csv.DictReader(f)
        if reader.fieldnames != FIELDS:
            raise ValueError("unexpected ledger columns")
        rows = list(reader)
    check(rows)
    table = report(rows)
    print(table)
    doc = DOC / "MASTER_CHECKLIST.md"
    text = doc.read_text(encoding="utf8")
    head, old, tail = text.split("<!-- counts -->")
    if old.strip() != table:
        if not args.update:
            raise SystemExit("summary stale, run with --update")
        doc.write_bytes((head + "<!-- counts -->\n" + table + "\n<!-- counts -->" + tail).encode())
