# Player120 progression

**Reported frontier** - the player bought supplies and got through the Deku Tree.
Continue toward the castle in [ordinary play](PLAYTHROUGH.md). Keep personal saves
separate. Do not import debug equipment, jump scenes or use a fixture save.

For each leg, record the build, last reachable milestone, whether movement
and short presses worked, and any switch to Original20. Check that the next
area is playable. If a workaround is needed, retain the blocker until the
same action succeeds at Player120. Test reload at natural breaks. The order
below is a route, not a requirement to prevent other valid dungeon orders.

|Leg|Normal progression checkpoints|Normal status|
|---|---|---|
|R01|Leave home, get Kokiri Sword, buy and equip Deku Shield, pass Mido, clear Deku Tree, receive Emerald and Fairy Ocarina, reach field|User reached dungeon completion. Bridge exit and reload unconfirmed|
|R02|Castle courtyard and letter, Saria's Song, Goron City, Bomb Bag, King Dodongo, Ruby and mountain exit|Pending|
|R03|Bottle and letter, King Zora, fish entry, carry Ruto, boomerang, Barinade, Sapphire, Ocarina of Time and adult transition|Pending|
|R04|Adult equipment, graveyard race and Hookshot, meadow access, twisted rooms, Poe puzzle, Phantom Ganon and return|Pending|
|R05|Goron Tunic, crater crossing, prisoners, Hammer, Volvagia and return|Pending|
|R06|Blue Fire, Iron Boots, underwater access, water levels, Dark Link, Longshot, Morpha and return|Pending|
|R07|Windmill song and child well, Lens, Shadow entry, boat, Bongo Bongo and return|Pending|
|R08|Fortress prisoners and card, desert crossing, child and adult Spirit sections, gauntlets, Mirror Shield, Twinrova and return|Pending|
|R09|Light Arrows, bridge, trials, tower, Ganondorf, escape, Ganon and ending|Pending|
|R10|At appropriate ages check Epona, archery, trade, fishing, shops, masks, upgrades and optional items|Early purchases confirmed by player. Other optional routes pending|

## Checking a saved milestone

After saving, run `python -B scripts/native-simulation/route_save.py` from
the repository root for build/playthrough/Save/file1.sav. Pass a specific
slot path as the final argument for a different file. This reads standard
base-v4 saves without starting the game or writing to the slot. It prints
a digest, scene number and selected inventory and event markers by leg.
A missing slot is an error. Empty lists mean no listed markers were found.
Upgrades and trades can replace earlier items. Keep saves local.

Record the observed leg and build here only with independent confirmation
of ordinary play and selected rate. A saved flag alone cannot demonstrate
how it was obtained, whether the reload worked or whether control returned.
The development slot inspected on 2026-12-15 had no listed markers and
the ordinary runtime had no numbered slot. The reported frontier stands.

## Connected replay starting slot

R01 new-game-opening-120 passed from normal new-file inventory through
the opening and a house save. It bypasses the file naming menu. No
placement, debug equipment or earned flags were supplied. Use the verified
run directory below as --progress-run for the next child continuation.

    build/new-opening-1217b/new-game-opening-120/run-001

The slot is disposable and local. Regenerate with TESTING.md if needed.
forest-greeting-120 loaded a private copy, exited the house, completed
Saria's greeting and walked outside. The resulting slot retained the greeting
after reload. Continue from build/forest-greeting-1217c/forest-greeting-120/run-001.
Child reload returned to the house. The greeting did not repeat. Link
descended the ladder, crossed the training fences, crawled through the tunnel,
followed the boulder loop and obtained the Kokiri Sword. Continue from
build/forest-sword-1217c/forest-sword-chest-120/run-001. The sword and chest
flag survived reload. The player progressed further. Keep this
automated route separate from the player's report through the Deku Tree.

## Isolated evidence

These are direct starts or replay checks. Never advance the normal frontier
from them. Fixture names refer to scripts/native-simulation/fixtures/player-world.

### Save and reload across R02, R04 and R10

Player120 restored the Kakariko guard acceptance, Minuet lesson and
Cojiro trade in three separate disposable slots. Each check ran after
the interaction and used the game save manager, cleared the live file
state and reloaded from disk before exit. Other inventory was staged.
A second process opened the lesson slot via Sram_OpenSave, spawned in
the Temple of Time and used the saved C-right Fairy Ocarina to warp to
the Meadow. Player120 movement resumed. Still check normal file select,
the gate on return and trade delivery after restart. The read-only checker
lists all six warp songs and the current adult trade item.

### First blue portal rewards in R01, R02 and R04

Player120 walked into each spawned portal with the room clear and its
reward absent. The Emerald carried into Kokiri Forest, the Ruby into
Death Mountain Trail and the Forest Medallion into the Chamber of Sages.
These checks stop during arrival. Boss defeats, completing the full
epilogues and subsequent control recovery need separate evidence.

### R01

The player cleared this dungeon and confirmed purchases. The opening fixtures
remain regression tools. The parked Mido replay timed out and establishes no
gameplay defect. Do not replay the opening to catch up with the player.
Record the forest exit and next natural reload when available. Proceed to R02.

### R02

- Daytime courtyard detection and recovery passed in courtyard-capture-20
  and -120 after fixing floor camera selection. Link starts beside a patrol.
  Passing undetected and reaching Zelda remain normal route checks.
- cavern-stairs-120 passed with child Link and a staged bracelet in room 2.
  Carried the loose Bomb Flower to the gap, triggered full stair descent
  and recovered control. Check ascent and the skull bridge during play.

- kakariko-letter-20 and -120 passed from a closed gate with the letter staged.
  Both opened the shutter at tick 513 and set the flag at 1460. The first
  free state came at 1463 / 1461. Check passage and reload on the route.

- trail-flower-20 and trail-flower-120 passed the isolated pickup and release
  with a staged bracelet. The lift and release occur two world ticks earlier
  at 120. Both hold for 32 world ticks. trail-cavern-20/120 added a running throw
  with the same steering target. Both opened the cavern and recovered.
  A longer approach toward a different point opened it only at 20. Retain
  that difference. Both launched at speed 8 from different positions.
  Only Original20 rebounded on the first free update. Check entry and reload on route. No normal-save R02 progress inferred.
- Prioritize castle stealth and the letter exchange at the Kakariko guard,
  then the song and bracelet handoff, cavern entrance, stair ascent, bomb puzzles,
  dungeon completion and return. Do not treat isolated Bomb Bag or switch
  replays as a completed route.

### R03

- ruto-switch-120 passed on a staged room 7 return visit. Link lifted
  Ruto, put her on the blue plate, left it weighted and crossed into room
  10. All three walks responded on the first input step. Still check
  getting her there from the basement and throwing her onto the platform.

- jabu-entry-20/120 passed. Staged a bottled fish at the fountain.
  C-left at q61 started pouring at q66 / q61. One fish dropped and
  the empty bottle remained equipped. Both entered the dungeon on
  tick 480. Idle returned at 621 / 620. Verify King Zora, actual fish
  acquisition, reentry, carrying Ruto and dungeon completion on route.

- ruto-carry-20/120 passed both basement conversations, approach,
  pickup after shock recovery, set-down and second pickup. The prior
  meeting was staged. The first hold lasted 49 world ticks at both rates.
  The extended check carried the same Ruto through the east shutter from
  room 3 to 14 and unloaded room 3 at both rates. Water, switches and
  the platform throw remain open.

- jabu-boss-exit-120 passed from a cleared Barinade arena. Ruto created
  the first portal, spoke to Link and departed with him. The game awarded
  the Sapphire and loaded Zora's Fountain. The fight, fountain scene
  completion and onward travel to the castle remain open.

### Warp access across R04 through R09

All six Player120 song inputs, confirmations, scene changes and walks after
arrival passed. Minuet reached the Meadow, Bolero the crater, Serenade the
lake, Nocturne the graveyard and Prelude the Temple of Time as adult Link.
Child Link used Requiem to reach the Colossus. The inventory and learned
flags were staged. Check acquisition and retention across age changes
during normal play, especially Requiem before the child Spirit section.

### Repeat time travel for R04, R07 and R08

Both pedestal directions passed at Player120 from separate staged Temple
visits. The sword, B and C-left assignments changed with age and Link moved
on the first input step. This checks neither the initial story sequence
nor retention of personally earned gear across a connected round trip.

### R04 and R05

- Fire Temple room 0 hammer totem and room 1 bombable wall passed at
  Player120. Link entered the statue footprint and crossed the wall.
  These use staged equipment and do not establish Hammer acquisition.

- Forest Temple room 2 to 8 passed at both rates. Starting near the
  solid block, play Song of Time, run through the cleared space and
  open the door once. The room unloaded and control returned. No key,
  item acquisition or full Forest Temple clear inferred.

- Existing checks cover forest-temple-key-shutter-120 and
  fire-temple-hookshot-torch-120. Continue from the graveyard race and
  crater approach respectively. Neither check establishes item acquisition.

- R05 and R08 paired Song of Time blocks passed in Fire rooms 1 and 11
  and Spirit room 13. Player120 moved on the first input step following
  each swap. Both collision endpoints were probed. Reaching the blocks,
  climbing onto them and returning on a later visit remain open.

### R06 and R07

- shadow-lens-120 passed in room 2. Both one-step Lens presses and the
  walk responded immediately. Link crossed the false wall with one unit
  of magic spent in five seconds. Acquisition and visual reveal remain open.

- ice-blue-fire-120 passed with a staged full bottle in Ice Cavern room 3.
  Link emptied the bottle and walked through the west red ice wall as
  it melted. Collecting Blue Fire and thawing King Zora remain separate.

- Water Temple room 0, staged Iron Boots and Zora Tunic. Submerged Longshot
  at Original20 and Player120 latched on tick 43 and returned on 48 and 47
  respectively. Both ended grounded and idle within one unit of each other
  in distance from the torch. All three
  Lullaby panels also passed at Player120 in separate staged rooms.
  All eight linked surfaces changed together. Fresh movement input was
  consumed on the first due step after each change. Still verify access
  between panels, key use and revisiting drained rooms in one playthrough.
- Shadow Temple Player120 Longshot reached the torch and returned to grounded
  idle. The Well, Lens acquisition and invisible platforms remain separate.

### R08 and R09

- spirit-child-key-return-120 (1 to 4), spirit-adult-key-return-120
  (0 to 15) and castle-trial-key-return-120 (9 to 8) passed.
  Each starts near a real locked shutter, checks refusal and stages a
  Small Key. One key spent, switch set, old room unloaded. Link responded
  on the first due step to a fresh stick input after crossing.
  Verify key acquisition, actual approaches and persistence in normal play.

- R09 castle-approach-120 passed with prerequisites staged outside the castle.
  Link triggered construction on foot, regained control, crossed on the live
  bridge collider and entered the castle. A fresh process loaded the resulting
  save at the dungeon entrance with the bridge flag and prerequisites intact.
  Link responded on the first stick step in castle-restart-120.
  Earning Light Arrows, clearing trials and finishing the ending remain open.

- R09 castle-hall-120, castle-trial-entry-120 and castle-west-trial-120
  each continued a private copy of that bridge save. Link walked from room
  0 through the entrance shutter to hub 1. Separate branches reached rooms
  5 and 17 with unchanged health and first-step movement after the doors.
  These checks end inside the trials before puzzle completion.

### First blue portal rewards in R05 through R08

Player120 crossed the Fire, Water, Shadow and Spirit portals on foot. Each
awarded the corresponding medallion and completion flag before scene change.
Fire reached Kakariko and the others reached the Chamber of the Sages.
These start from cleared rooms. Boss kills, follow-on cutscenes and persistence
still need route coverage. R03 uses a separate Ruto sequence.
