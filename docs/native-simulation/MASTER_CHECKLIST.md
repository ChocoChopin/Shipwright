# Shipwright 120 Hz master checklist

[Filter the live checklist](MASTER_CHECKLIST.csv) by phase, ID, dimension or source.
Use this file for progress reports. The [48-area review](COMPATIBILITY_REVIEW.md),
[replay index](CHECKLIST_EVIDENCE.md), [terrain notes](SURFACE_CHECKLIST.md)
and [test log](TESTING.md) retain the detailed evidence.

## Current coverage

<!-- counts -->
|Workstream|Rows|Started|Test evidence|Verified|
|---|---:|---:|---:|---:|
|1. Shared interactions|21|21|21|0|
|2. Enemies|94|9|9|0|
|4. Terrain and mechanisms|199|54|54|0|
|5. Items and projectiles|32|26|26|0|
|6. World interactions|195|28|28|0|
|7. Rendering|9|9|9|0|
|3. Boss encounters|29|2|2|0|
|8. Playthrough|10|0|0|0|
|Actor IDs|430|40|40|0|
|Compatibility areas|48|48|48|0|
|Surface behaviors|33|33|33|0|
|Actors registering dynamic collision|124|10|10|0|
|Boss fights|10|1|1|0|
|Named variants|47|16|16|0|

|Actor dimension|Partial|World 20 Hz|Verified|Inapplicable|Unassessed|
|---|---:|---:|---:|---:|---:|
|Movement|11|0|0|0|419|
|Animation|3|0|0|0|427|
|Contact|27|0|0|0|403|
|Response|2|3|0|0|425|
|Timing|27|0|0|0|403|
|Tests|40|0|0|0|390|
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

Phase numbers keep the original plan stable. Work in the displayed order.
Move any ordinary progression blocker or newly lost control response to the front.

1. **Shared interactions (X01–X10).** Instrument first eligible steps, especially
   collision, damage, shield and A-button handoffs. A common fix comes before
   per-actor work. Preserve Original20, normal duration and one logical effect.
2. **Enemies.** Start with Stalfos, Lizalfos, Dinolfos and Wolfos, then common
   contact enemies, defensive and projectile enemies, heavy fighters, grabs,
   flying and burrowing enemies, aquatic enemies, multipart encounters and Dark
   Link. Test ordinary melee, vulnerability, interruption and recovery where
   reachable. Keep decision frequency separate from movement and contact.
3. **Surfaces and mechanisms.** Cover S01–S33 alongside every relevant dynamic
   registration. Prioritize support drift, blocking, crushing, landing, water,
   hazard response and release. Repeat across rooms only for different behavior.
4. **Items and projectiles.** Follow equip, draw, attachment, release, flight,
   contact and cleanup. Test ammunition and magic debit once per action.
5. **World interactions.** Prioritize doors, chests, pickups, offers, save/load,
   mounts, minigames and scripts. Check a short press and a held press separately.
6. **Rendering.** Use motion checks for camera, shadows, attached models, HUD,
   effect continuity and warm pacing. Keep vanilla fixes separable.
7. **Bosses.** Run B01–B10 in normal progression. Prioritize reachable entry,
   signature mechanic, damage window and exit. A single phase never clears a fight.
   The staged child eye hit counts toward Gohma. Adult Gohma tests only exercise
   shared combat logic. Exclude impossible age, item and phase combinations.
8. **Playthrough.** Follow R01–R10 using a normal save. The
   [22 debug starts](PLAYTEST_ITINERARY.md) isolate regressions. They cannot prove
   normal progression or save continuity.

## Updating a row

Each row has movement, animation, contact, response, timing and tests columns.
Use one code per column.

- **-** No evidence credited yet. This includes work awaiting classification.
- **P** Partial coverage or implementation. Read evidence for its exact scope.
  In tests this includes bounded observations, human reports and historical runs.
- **W** World-owned 20 Hz behavior observed or established in source. Review
  whether this delay is appropriate. This code does not pass a responsiveness gate.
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
