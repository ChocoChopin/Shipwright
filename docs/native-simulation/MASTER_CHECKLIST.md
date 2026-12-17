# Shipwright 120 Hz master checklist

[Filter the live checklist](MASTER_CHECKLIST.csv) by phase, ID, dimension or source.
Use this file for progress reports. The [48-area review](COMPATIBILITY_REVIEW.md),
[replay index](CHECKLIST_EVIDENCE.md), [terrain notes](SURFACE_CHECKLIST.md)
and [test log](TESTING.md) retain the detailed evidence.

## Active queue

- **Player cleared the Deku Tree.** Continue toward the castle. Skip shopping,
  Mido, individual dialogue pages and the cleared dungeon unless a new defect
  or relevant code change warrants investigation.
- Fix reported blockers first. Then check required mechanics that can strand
  Link, lose input, bypass collision or prevent damage. Prioritize castle stealth
  and capture recovery, cavern puzzles and Ruto's switch and platform handoffs.
- Use one representative per shared mechanic unless a different code path
  or defect needs coverage. Defer optional diversions and enemy retiming.

## Current coverage

Counts index evidence. Empty actor rows do not create test assignments.
Use the ten route rows for playthrough progress.

<!-- counts -->
|Workstream|Rows|Started|Test evidence|Verified|
|---|---:|---:|---:|---:|
|1. Shared interactions|21|21|21|0|
|2. Enemies|94|9|9|0|
|4. Terrain and mechanisms|199|66|66|0|
|5. Items and projectiles|32|26|26|0|
|6. World interactions|195|38|38|0|
|7. Rendering|9|9|9|0|
|3. Boss encounters|29|2|2|0|
|8. Playthrough|10|1|1|0|
|Actor IDs|430|62|62|0|
|Compatibility areas|48|48|48|0|
|Surface behaviors|33|33|33|0|
|Actors registering dynamic collision|124|20|20|0|
|Boss fights|10|1|1|0|
|Named variants|47|16|16|0|

|Actor dimension|Partial|World 20 Hz|Verified|Inapplicable|Unassessed|
|---|---:|---:|---:|---:|---:|
|Movement|18|0|0|0|412|
|Animation|3|0|0|0|427|
|Contact|42|0|0|0|388|
|Response|16|10|0|0|404|
|Timing|42|0|0|0|388|
|Tests|62|0|0|0|368|
<!-- counts -->

The first eight lines partition the ledger. The lines below them are overlapping
views. A boss actor, its encounter and an action tested against it measure different
things. Never add them together to estimate percent complete.

December 15 baseline at cf122429a. All 48 compatibility areas have at least one
example or observation. The 33 surface families have prior work, ranging from
source changes to measured rides. Only 40 of 430 actor IDs have directly credited
work so far (9.3%). This measures documented reach. It gives the same weight to
Link and a single prop and cannot estimate development effort remaining.
Player120 and the Stalfos experiment are substantial partial implementations.
Most world responses still run at 20 Hz. The stricter full-row signoff starts at
zero. Existing bounded passes remain valid for their recorded builds and cases.

## Work order

**The release goal is a playable game with responsive Link controls.**
Phase numbers are stable catalog IDs. The route is the work queue.
Existing evidence counts. Do not rerun a matrix to fill columns.

1. **Follow [R01 through R10](ROUTE_PROGRESS.md)** from the reported frontier. Track the furthest confirmed progression point, blockers, workarounds
   and unplayed sections. Use direct boots for isolated checks. Preserve normal
   save progression as a separate result. Report any need to switch to 20 Hz.
2. **Protect Player120 throughout.** Check movement, aiming, targeting,
   guard, item starts and short A presses on the first eligible Player step.
   Preserve original animation durations and intentional action locks.
3. **Fix gameplay defects in route order.** Prioritize softlocks, missing or
   duplicate hits, wrong damage, collision, traversal, doors, pickups, puzzles,
   dialogue, minigames, transitions, save/load and broken camera or frame pacing.
   Fix shared causes where demonstrated, then move forward. A boss must be
   beatable with intended mechanics. Use reachable age and equipment.
4. **Optional final polish only.** Keep ordinary enemies, bosses and object
   responses at world20 if gameplay works. The measured 0–5q sign wait is
   acceptable. Keep Stalfos as a successful isolated experiment. Defer broader
   simulation conversion, individual response sweeps and cosmetic refinement
   until a full playthrough shows they would be worth doing.

Progress reports lead with route coverage, playability blockers and Link
responsiveness. The dimension totals above describe engineering coverage.
A W response can be correct for playability. Universal 120 Hz response and
full actor signoff are not release requirements.

## Updating a row

Each row has movement, animation, contact, response, timing and tests columns.
Use one code per column.

- **-** No evidence credited yet. This includes work awaiting classification.
- **P** Partial coverage or implementation. Read evidence for its exact scope.
  In tests this includes bounded observations, human reports and historical runs.
- **W** World-owned 20 Hz behavior. Accept it for ordinary world reactions
  unless it causes a gameplay defect or delays Link’s control.
- **V** Verified for the stated reachable scope with evidence. In response,
  require a measured first-eligible-step reaction. In timing, verify original
  duration, recovery, invulnerability and intended world ownership as applicable.
- **N** Inapplicable, with reason in evidence. Never use it for an untested path.

Started counts P, W or V. Test evidence counts P or V under tests. Verified
requires V for tests and V or justified N for every other column. Test evidence
can establish correct behavior at 20 Hz without establishing 120 Hz response.
A receipt for one actor never automatically promotes a sibling or parent.

For latency, record input acquisition, first eligible action, first overlap,
accepted contact, authoritative response and first changed render separately in
120 Hz quanta. One quantum is 8.33 ms. Check phase offsets when ownership
crosses the 50 ms world boundary. Keep authored wind-up and invulnerability.
A render submission cannot establish physical input-to-photon latency.

For each change put a short build or commit, scenario, result and limitation in
evidence or link a detailed TESTING entry. Set next to the first untested action.
For a closed row use “monitor”. Keep a compact receipt on success and preserve
failures. Report changed IDs, newly verified dimensions, regressions, pending
manual checks and the next group. Compare with the previous Git checkpoint.

## Inventory rules

ACTOR_ rows cover populated actor_table.h slots plus optional Ivan. The area
column records the initial engine category, which can differ from the workstream.
Source signals flag direct collision registrations and parameter references.
They are search leads. Indirect callbacks, runtime category changes and shared
code require review. Unused slots are excluded. V- rows split known variants.
Add stable child rows whenever parameters or phases change behavior. The variant
list is a starting inventory, not every possible placement or parameter value.
For new registry entries add the corresponding source row before publishing.

Edit MASTER_CHECKLIST.csv, then run from the repository root:

```powershell
python -B scripts/native-simulation/master_checklist.py --update
python -B scripts/native-simulation/master_checklist.py
```

The first command updates only this summary. The second checks source mapping,
row IDs, progress codes and summary freshness. Neither launches the game nor
infers passing behavior from source. Commit the ledger and summary together.
