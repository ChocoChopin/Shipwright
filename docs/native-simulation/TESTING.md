# Deterministic simulation testing contract and design

## Full surface review and dynamic supports (2026-12-09)

Base `835951d9a` with unchanged dependencies and resource archives. Final
Release SHA256 `799319f76ed84612aeeb73c5e64cd0eaa235d5aea3033d0237015c33f3798c48`. The
[surface checklist](SURFACE_CHECKLIST.md) tracks 33 interactions and their
remaining variants. The receipts and retained failures are under
`build/surface-coverage-20261209-*`. Across the review, 44 distinct replay
fixtures passed. Successful runs kept compact receipts.

- On the authored Windmill gear, stepping through an unchanged DynaPoly
  rotation originally moved Link despite zero horizontal input. Once
  carry was limited to the world opportunity, both Player20 and Player120
  passed 46 rotating world ticks with radial drift below 0.005 units.
  The complete renderer applied 230 grounded rider corrections at
  Player120.
- The authored Deku Tree platform shook, fell for 13 world updates,
  broke, and released the rider at both rates. Player120 applied 165
  display corrections during the ride, and the Fire Temple lift applied
  320 while rising 272 units with zero support-height drift.
- Authored seams and hazards covered ice to stone, sand to stone, both
  alternate boots on sand, Goron Tunic lava delay, and Spirit Temple
  wall damage. The wall caused two hits with the authored invulnerability
  interval. The Goron Tunic's first hit came on world update 60.
- Link sank for 29 Player steps and walked for 158 Player steps below the
  Lake Hylia waterline in Iron Boots. The reverse crawl and reverse ladder
  tests returned Link to their starting sides. The static-wall fixture now
  starts farther from the house wall and steers toward it, exercising
  both free movement and actual contact.
- The authored Dodongo's Cavern pressure switch held its temporary flag
  at 80 world boundaries and cleared it after Link stepped off. The
  verifier now limits its held-target assertion to Player-controlled
  targeting. The switch cutscene deliberately transfers focus to a
  different actor.

Earlier fixture attempts failed on an incorrect position or input pulse
for the house wall, ice seam and damaging wall. The first gear-presentation
attempt produced zero corrections and was replaced by transform capture
before the DynaPoly history commit. These failures are retained. The pass
kept about 18 MiB of diagnostics and receipts, excluding linked assets. All
44 Python launcher and replay-tooling tests passed. The final build started
the title scene and closed cleanly. The Windmill and Collapsing Platform
launchers prepared successfully with that executable. No native crash or
interactive playtest occurred.

## Player surface cadence (2026-12-09)

Base `21967cd89` with unchanged dependencies and assets. Final Release SHA256
`d17ed9d23f18601a58ce21396aff1a8c27494864afe1d59670ad9417e871dc56`. The compact receipts
live under `build/surface-audit-20261209-*`. The initial Player120 audit passed
eight cases covering steep sliding, slope voids, swimming and water entry,
Kokiri ladder, Kakariko ledge, Fire Temple lift and push/pull coupling.

- Stationary Desert Colossus sand reached the same depth at Player20 and
  Player120 after 15 world updates. The Player120 depth held across 75
  intervening steps. Haunted Wasteland quicksand reached depth 3000 after ten
  world steps and held across 50 intervening Player steps.
- On authored geometry, the Ice Cavern release from a moving state exercised
  69 braking steps. The Jabu-Jabu conveyor exercised 84 push-speed checks.
  Fire Temple lava inflicted damage at Player120.
- The swim replay checked 600 intervening steps for unchanged ripple
  accumulation and still completed entry, reversal and surfacing.
  Fatal-flame RNG was reviewed at the source call site.
- The Deku Tree web fixture broke the authored floor web and Link fell
  through to the lower floor at Player120. The scenario launcher and replay
  tooling passed 44 Python tests.
- On the final build, the lift repeated the original 272-unit rise and zero
  support drift over 384 grounded samples. The compact whole-state comparison
  diverged at tick 1. Substituting the prior substep waist sample for the new
  world-tick ripple sample reproduced the reference hash exactly at that first
  divergence. The reference and the original mismatch are retained.

Retained setup failures cover the initial Desert Colossus intro, initial
ice speed being replaced before the first floor sample, and an attempted
standalone downward-look fixture. The authored downward-look floors are
exit triggers, so the exit-camera path was kept as authored. No goldens were
replaced. Rotating and falling platform presentation, sustained sinking with
alternate boots and visual contact transitions still require playtesting.
The scenario launcher includes a direct Haunted Wasteland quicksand start.
Normal startup initialized the title scene and closed cleanly in the
22-second smoke test. The initial ten-second window ended during startup.
The quicksand launcher prepared successfully with the final executable.
No native crash or interactive playtest occurred.

## First-person look and shutter look-back (2026-12-03)

The Player120 `c-up-look-120` replay verifies the prepared camera responds
to the first due stick sample at one heart. Settled C-Up uses focus geometry
and keeps floor state with the world camera. The bow aim replay also passes.
Entry transitions and camera effects keep their existing world ownership.
The Fire Temple lift probe uses a camera setting that rejects C-Up, so it
does not qualify first-person look on moving platforms.

The Dodongo's Cavern shutter played `gPlayerAnim_link_demo_goma_furimuki`
at authored speed 1.0 at both rates. Animation start to idle took 186
quanta at Player20 and 191 at Player120, about 1.55 and 1.59 seconds.
Receipts are in `build/c-up-qa/final/` and `build/c-up-qa/doors/`.

## Checklist item 28, Like Like theft (2026-12-03)

Base `89cd29267`, unchanged dependencies. Release executable SHA256
`19db9889a0956452371fcfc8df15b01951e067a12c4641f64252f09b933bec1d`.
The two `kokiri-like-like-grab` replays stage one real Like Like on ordinary
Kokiri ground through Shipwright's actor spawn path. Adult Link starts with
a Hylian Shield and Goron Tunic. Both rates attach on world tick 12 and eject
Link on 112 after the original 100-update hold. Both confirm loss of the
two equipped items, restoration of the default tunic, the joint theft
message, one half-heart of ejection damage, and movement on tick 186.
Player120 committed 1,170 poses across 195 world transactions.

`build/like-like-grab-20261203/spawn/` contains the two passing receipts.
The earlier fixture setup failure is retained. There was no native crash or
human playtest. Equipment drops and retrieval after defeating the Like Like
remain checks.

## Checklist item 28, stick-only ReDead escape (2026-12-03)

Base `434e6bbab`, unchanged dependencies. Release executable SHA256
`4d9e09d8a30b13cf0b53952cdc7e4793d768332f960c1663c57682cd9faec95a`.
Receipts are in `build/redead-analog-20261203/`. Both `market-redead-analog`
fixtures reuse their rate-specific approach and then alternate left/right
stick on the same world boundaries. Each records 25 scoring updates before
release, identical score-sequence signatures in `common-score-receipt.json`, an escape score of 98 just
before release, and release at q870. No A/B presses contribute. Player120
also checks 255 intermediate opportunities with no score change.

Both replays took three damage pulses at the original intervals and moved
afterward. The adjacent Player120 button replay still escapes on the 21st
press. The pair and adjacent replay passed once each. There was no native
crash or human playtest. Wallmaster, Like Like and visual alignment remain
checks.

## Checklist item 28, ReDead grab (2026-12-03)

Base `1259f75ad`, unchanged dependencies. Current Release SHA256
`1fc219d0520ba96e4d3ae51561b8b6f68b3389d90b54d53c115ab965d5f3b088`.
The Player20 control used
`110c3d3425fe3068504f6acd0853dacbf86a036d24c0dbef4bf97a638a6eda68`
before the final high-rate camera assertion fix. Receipts are in
`build/redead-grab-20261203/`. The test spawns one ordinary ReDead behind
adult Link in Market Ruins. The approach stick timing is calibrated for each
rate. The same sequenced A inputs give five points per press and break the
grab on the 21st press. The ReDead handles the grab, health loss and release
through its ordinary actor update.

| Rate | Grab | First damage | Last damage | Pulses | Escape quantum | Intermediate escape presses | Movement |
| --- | --- | --- | --- | --- | --- | --- | --- |
| 20 Hz | 95 | 104 | 143 | 3 | 966 | 0 | 172 |
| 120 Hz | 94 | 103 | 142 | 3 | 961 | 21 | 170 |

Damage intervals were 19 then 20 world updates, following the original
first-tick countdown. The 120 Hz approach responds at q520. The ruin's
prerender pivot uses the world camera path, so the approach checks fresh
input and movement without requiring intermediate camera changes. The gaze
suspension renews the previous high-rate pose sample. Initial fixture failures
cover the double age offset, the pose sample across gaze suspension, the
camera expectation, and an approach that missed the scheduled button window.

The passing control and Player120 runs are `control/` and `prerender/`.
The placement probe used one measured frame and its redundant detailed output
is listed in `cleanup.json`. No native crash or human playtest occurred.
Analog escape from a real grab, Wallmaster and Like Like handoffs, and visual
alignment remain checks.

## Checklist item 29, Bombchu release (2026-12-03)

Base `662434f17`, unchanged dependencies. Release executable SHA256
`6106bc38487742d2b478b60973ff1cffe9121022be4ee7d82e4fa985560f1a14`.
Build and replay receipts are in `build/bombchu-20261203/`. The two
`kokiri-bombchu` fixtures use C-Left to draw a Bombchu on known static ground,
A to release it, and B to exit first person. Both use one ammo and take no
damage. Both check 24 flat steps of 12 units, the world-clock countdown, and
an explosion produced one update after detonation.

| Player rate | Spawn | Release | First person | Camera return | Detonation | Explosion |
| --- | --- | --- | --- | --- | --- | --- |
| 20 Hz | 4 | 25 | 34 | 42 | 91 | 92 |
| 120 Hz | 3 | 24 | 31 | 41 | 90 | 91 |

The release-to-detonation interval is 66 world updates in both cases. This
route detonates before fuse expiry, with 33/34 counts remaining on the last
live sample. The precise early detonation trigger was not classified. The
retained initial assertion expected the speed field of eight to equal world
displacement. `Actor_UpdatePos` multiplies it by 1.5 at world cadence.

Both cases passed once on the final build. The 40 replay/storage tests passed.
There was no native crash or human playtest. The replay covers the camera mode
handoff. Visual continuity, named wall/ceiling transitions, and full Bombchu
fuse expiry remain checks.

## Checklist item 29, stationary bomb drop (2026-12-03)

Base `43411ae54`, unchanged dependencies. Release executable SHA256
`3b86029af3509e54dc2125845966942a38552a981d8b4d41a83db334e810291e`.
Receipts are in `build/bomb-drop-20261203/`. The new `kokiri-bomb-drop-20`
and `-120` cases draw a bomb with C-Left and drop it with A while the stick
stays neutral. Both confirm one spent bomb, zero launch speed, the 70-update
fuse, one half-heart hit and a 20-world-update protection countdown.

| Player rate | First bomb observation | Remaining fuse | Drop | Blast | Player hit |
| --- | --- | --- | --- | --- | --- |
| 20 Hz | 4 | 69 | 25 | 73 | 75 |
| 120 Hz | 3 | 70 | 23 | 73 | 75 |

Both cases passed once. The adjacent Player120 running throw passed on the
same build and retained its positive launch speed. No native crash or human
playtest occurred. Bombchus and other blast reactions remain checks.

## Checklist item 29, thrown bomb (2026-12-03)

Base `d37518486`, unchanged dependencies. Release executable SHA256
`68709213c55210a1fe997fcfb4cf1d7a239ec041f0d7fa26aac2bd8762a56b2a`.
The build and replays are in `build/bomb-throw-20261203/`. Link draws an
ordinary bag bomb with C-Left and presses A while moving to throw it. The
fixture steers toward the detached bomb with stick input. The replay checks
one ammo use, a positive launch velocity, one world decrement per fuse
update, one half-heart loss and exactly 20 world ticks of invulnerability.

| Player rate | First bomb observation | Remaining fuse | Throw | Blast | Player hit |
| --- | --- | --- | --- | --- | --- |
| 20 Hz | 4 | 69 | 24 | 73 | 75 |
| 120 Hz | 3 | 70 | 23 | 73 | 75 |

The 20 Hz bomb first appears in the replay after its first decrement. The
120 Hz input arrives between world updates, so the first observation sees the
full fuse. Both rates reach the same blast and hit updates. Earlier assertion
failures preserve the incorrect expectation of knockback or an extra running
reaction timer. Original20 showed the same health loss and invulnerability
as Player120 in this route. Both final cases passed once. The 40 focused
replay/storage tests passed. No native crash or human playtest occurred.
Dropped bombs, bombchus and other explosive reactions remain checks.

## Checklist item 30, game-over restart (2026-12-03)

Base `b798b227b`, unchanged dependencies. Release executable SHA256
`b044724a884a2debccbf49038dc35d1746102a13159c0280713c13c1bc71689d`.
Build and replay receipts are in `build/game-over-20261203/`.
`kokiri-game-over-20` and `-120` start with one heart and no fairy, then use
the controlled 900-unit landing. The replay uses stick and A input to choose
No at Save and Yes at Continue. It checks one death count, a restart to
entrance 238 with three hearts, one scene reload and movement after recovery.
The high-rate step counter holds between death and reload.

| Player rate | Death observed | Save prompt | Continue prompt | Restart request | Reload | Movement |
| --- | --- | --- | --- | --- | --- | --- |
| 20 Hz | 41 | 200 | 202 | 230 | 253 | 302 |
| 120 Hz | 40 | 200 | 202 | 230 | 253 | 301 |

Indices count update/draw transactions, including the menu. The replay accepts
the existing pause cadence only inside this observed game-over flow. Both
cases passed once, and the adjacent fairy revival passed at Player120. Saving,
returning to the title screen and other restart entrances remain checks. No
native crash or human playtest occurred.

## Checklist item 30, fairy revival (2026-12-03)

Base `369937ecd`, unchanged dependencies. Release executable SHA256
`8eaab55f5faed69a7ba5c4375a68dd4f58f8efdca56e90a0e25056969cfa1abd`.
Build logs and full provenance are in `build/fairy-revival-20261203/`.
`kokiri-fairy-revival-20` and `-120` reuse the controlled 900-unit drop to the
static Kokiri floor. Link starts with one heart and one bottled fairy. The game
applies lethal damage, empties the bottle and restores health to capacity.

| Player rate | Death observed | Revival complete | Movement after forward input | Resumed rate |
| --- | --- | --- | --- | --- |
| 20 Hz | 41 | 245 | 302 | 20 Hz |
| 120 Hz | 40 | 245 | 301 | 120 Hz |

The 120 Hz case committed 240 high-rate steps by the first death observation
and held that count through revival. It completed 840 checked high-rate poses
over the full run. The first run reached recovery but failed the harness pose
comparison across the gap in high-rate samples. Legacy draws had advanced the
global pose counter during the gap. The harness now renews its prior sample at
the observed death boundary and preserves the suspended-step assertion.

Both cases passed once on the final build, along with the adjacent nonfatal
900-unit landing at Player120 and 40 replay/storage tests. Successful runs
used compact receipts. The earlier assertion failure is retained. There was
no native crash or human playtest. Death without a fairy, menu/restart and
visual review remain open.

## Checklist items 43 and 44, Sheik’s first Minuet lesson (2026-12-03)

Base `841d6368e`. Dependencies `libultraship` `5ad2ca80a` and `torch`
`2ab12fe96`. The current executable SHA256 is
`78c6ca1b0b2cec596539203830c1cd15391643f5a3425a33013296842ce45072`.
The Player20 control used
`e67a2294e1110776689600b5f0790e80dde23c491694a355cf34683c24c3e67e`,
before the final high-rate-only oracle corrections. See
`build/minuet-lesson-20261203/` for the incremental Release build logs and
source, binary and asset provenance in each corpus receipt.

Both cases start adult Link in the Meadow before Sheik’s event with Minuet
absent from inventory. Ordinary walking triggers the scene. The fixture feeds
A at text prompts and six controller notes during the repeat-back prompt.
It checks the song and learned event stay in agreement, the game accepts the
playback, the authored cutscene reaches frame 1612, and forward input moves
Link after the game restores control. Each case measures 2,070 world updates.

| Player rate | Song and scene start | Repeat-back accepted | Control ready | Forward movement | Resumed rate |
| --- | --- | --- | --- | --- | --- |
| 20 Hz | 9 | 1109 | 1799 | 2027 | 20 Hz |
| 120 Hz | 8 | 1108 | 1797 | 2025 | 120 Hz |

Player120 checked 12,420 pose commits, 11,868 animation phases, 9,868 horizontal
movement steps and 16 exact scripted placements on intermediate steps. The
oracle distinguishes a newly published cue from the cue Link consumed. Scripted
walks sample the locomotion channel while the base frame holds. Exit dispatch
can hold the final frame across several steps until action 7 is cleared.
The retained `full`, `cue-placement`, `cue-hold`, `consumed-cue`, `exit`, and
`exit-dispatch` failures record the earlier incorrect movement and base-frame
expectations. They exited through the test harness with diagnostics.

`control/` and `exit-wait/` hold the passing lesson receipts. The adjacent
`ocarina-minuet-arrival-120` passed on the final build with the lesson input
driver off. The 40 replay/storage, 22 semantic-oracle, one temporal-inventory
and four scenario-config tests passed. Both launchers prepared the current
binary. `cleanup.json` records four redundant successful event logs. There
was no native crash. Standalone scenario startup and human camera review remain
open. The `minuet-lesson` direct-boot scenario is for visual review with a maxed
temporary save. The inventory-grant evidence comes from the engine fixtures.

## Checklist items 43 and 44, Minuet arrival (2026-12-03)

Base `1399f1261`, unchanged dependencies. Executable SHA256
`8e76f5f50f27f5cc09ef975b79f8c66c0c5305cc169e8135557842aae9a737cb`.
Receipts are in `build/minuet-arrival-20261203/`. Both fixtures play the
authored song input, confirm departure and load the Sacred Forest Meadow
pad. Their save setup grants the song and sets its learned event. This
represents a return visit after Sheik’s lesson. The observer accepts one
observed Minuet transition and renews the Player sample at the scene boundary.

| Rate | Departure trigger | Load | Hidden wait updates | Visible and grounded | Idle action quantum | Resumed rate |
| --- | --- | --- | --- | --- | --- | --- |
| 20 Hz | 294 | 317 | 40 | 357 | 2532 | 20 Hz |
| 120 Hz | 294 | 317 | 40 | 357 | 2522 | 120 Hz |

Both runs recover at `(10, 500, -2610)`, then respond to the forward input
at q2700. The 120 Hz handoff holds the prior pose when it requests the exit
action. The oracle now checks that hold before the next Player step returns
to idle. `recovery-receipt.json` records the action changes and hashes.
Initial failures retain the missing learned event and the incorrect
animation-advance assumption. The final pair and earlier Farore120 route
passed. All 40 focused replay/storage tests passed. The cleanup manifest
records the redundant successful event logs. No native crash or human
playtest occurred. The visible camera transition remains a separate check.

## Checklist items 38 and 44, Farore’s Wind return (2026-12-03)

Base `6b931b409`, unchanged dependencies. Executable SHA256
`21a17b4b9a4933c34409c3f107d4223a181d37030a65f3fd0e521408176765b2`.
Build invocations and replay receipts are in `build/farore-return-20261203/`.
Adult Link sets Farore’s Wind, walks, reopens the actual three-choice dialog
and selects Return with A. The fixture observes its one reload, landing and
forward movement afterward. It uses the game's saved Fire Temple point at
`(5, 0, 983)` in room 0. Setting and returning cost 12 magic in total, and the
return consumes the point. The observer permits just the observed Farore
reload and resets its previous-Player sample for the new scene generation.

| Rate | Choice ready | Depart | Reload | Hidden updates | Reveal | Grounded at point | Resumed rate |
| --- | --- | --- | --- | --- | --- | --- | --- |
| 20 Hz | 315 | 364 | 374 | 21 | 395 | 411 | 20 Hz |
| 120 Hz | 315 | 363 | 373 | 21 | 394 | 409 | 120 Hz |

The retained probes cover A before the choices were ready, a camera-motion
coverage assumption during departure, and an incorrect expectation that the
point remained set after use. The final cases use shared-boundary movement
inputs and require the actual post-return scheduler rate. Both full cases
and the existing Minuet120 departure passed. All 40 replay/storage tests
passed. The `spells` launcher verified the current executable in preparation
mode. The cleanup manifest removes redundant success event logs. No native
crash or human playtest occurred. Cancel, Dispel, Fast Farore, cross-room
return and visual presentation remain checks.

## Checklist item 38, Nayru’s Love cast and expiry (2026-12-03)

Base `5f03979fb`, unchanged dependencies. Executable SHA256
`fc98512c1b927181fb5d57e63ec74b26f73c315a7045744c55e61155a6a859b7`.
Receipts are in `build/nayru-20261203/`. Adult Link uses Nayru’s Love once
from C-left in Fire Temple. Both rates spawn one spell, consume 24 magic,
execute ten casting hold increments and clear invulnerability exactly 1,200
world updates after the first protected update. The fixture does not inject
a shield timer, damage event or spell actor.

| Player rate | First protected tick | Expiry tick | Protection updates | Intermediate holds |
| --- | --- | --- | --- | --- |
| 20 Hz | 94 | 1294 | 1200 | 0 |
| 120 Hz | 93 | 1293 | 1200 | 6000 |

The cast ends at quantum 870/844. A second pair runs only the first 160 ticks
with action-change observations to account for the 26-quantum difference.
Each of three one-shot animations matches its authored endpoint and completes
on the following opportunity. The loop still holds for ten world increments.
`cast-timing-receipt.json` records those boundaries and their hashes. The
full protection interval was run once per rate. The existing Din120 case
also passed, all 40 replay/storage tests passed, and the spells launcher
verified the executable in preparation mode. `cleanup-final.json` records
the compacted logs. Damage examples, interruption, room changes and visual
alignment remain open. No native crash or human playtest occurred.

## Checklist item 33, full boomerang flight (2026-12-02)

Base `d17a7d30e`. Reused executable SHA256
`91e890a8104c0002eaf0114732bdd97a351367baf087512ba0be0166e34c4c54`.
Child Link throws toward the Kokiri clearing and moves forward while the
boomerang returns. The existing in-engine observer counts one projectile and
one increment per active world update. The runner checks that return starts on
exactly update 20 using the compact `boomerang.json` receipt.

| Player rate | Return update | Return tick | Catch tick | Total flight updates | Speed at catch |
| --- | --- | --- | --- | --- | --- |
| 20 Hz | 20 | 48 | 67 | 39 | 4.256 |
| 120 Hz | 20 | 48 | 66 | 38 | 4.256 |

The initial placement turned on update 19 at both rates. Moving the starting
point 60 units back reached the full timer on the next pair. The expected
return update was added to the committed fixtures after the runs, so the
runner check was applied to both measured receipts and both earlier returns.
`build/boomerang-full-flight-20261202/full-flight-attestation.json` records the
fixture and receipt hashes. All 40 focused replay and storage tests
passed, including the early-return control. The one-tick catch difference is
observed for this moving route. Targeting, item pickup, enemy hits and held-model
alignment remain open. No engine rebuild, native crash or human playtest.

## Checklist item 33, Kokiri boomerang return (2026-12-02)

Base `8f4095fd1`, dependencies unchanged. Executable SHA256
`91e890a8104c0002eaf0114732bdd97a351367baf087512ba0be0166e34c4c54`.
Build invocation, compact receipts and the original failure are in
`build/boomerang-20261202/`. The incremental build reused 96.8% of the linker
codegen from the relocated B: cache. `build-environment.json` records the
process-local `/LTCGOUT` override.

Child Link holds and releases C-left once, then holds forward. Each fixture
requires one real `EnBoom` spawn, one active timer increment per world tick,
the return handoff, a positive Player movement speed at catch, and the equipped
item afterward. The engine checks 90 world ticks and stable health and scene.

| Player rate | Spawns | Flight updates | First return update | Catch tick | Speed at catch |
| --- | --- | --- | --- | --- | --- |
| 20 Hz | 1 | 10 | 6 | 38 | 0.039 |
| 120 Hz | 1 | 10 | 6 | 38 | 2.018 |

The route turns before the normal 20-update flight timer runs out. The
starting speed at catch differs, and both rates continue forward afterward.
At 120 Hz, the stick input at quantum 207 affects that same quantum and all
540 Player steps complete. The follow-up above covers the full timer. Targeted
return, collecting items, enemy hits and held-model presentation remain checks.

The first 120 Hz run exposed a harness assumption about `skelAnime.curFrame`
during the running pose blend. The verifier now checks that the base frame
holds while the run pose uses the separate gait phase. Both boomerang runs and
the Kakariko autojump regression passed on the rebuilt harness. The latter
matched 66 prior checkpoints exactly. All 39 focused replay/storage tests
passed, and `child-items --prepare-only` attested the executable. No native
crash or human playtest occurred. `cleanup.json` records the two redundant
event logs and preserves the failed run.

## Checklist item 13, Kakariko autojump height diagnosis (2026-12-02)

Base `18b2f5a9a`. Used the existing executable and the same two fixtures in
`--diagnostic-snapshots` mode to check the launch velocity and position. The
engine completed both runs and all 66 checkpoint hashes per rate matched the
prior compact runs. The reduced receipt is
`build/autojump-height-20261202/arc-receipt.json`.

| Rate | Ground Y | Ground vertical velocity | Launch Y | Launch vertical velocity | Rise from launch |
| --- | --- | --- | --- | --- | --- |
| 20 Hz | 160 | -4 | 152.5 | 7.5 | 36.75 |
| 120 Hz | 160 | -4 | 158.85417 | 7.5 | 36.75 |

With gravity -1 and step fraction `s = 20 / player_hz`, the existing motion
map predicts edge-leave displacement `1.5 * (-4*s - s*(s+1)/2)`. Both observed
launch heights match within 0.0001 units. The first eight 50 ms boundaries
after launch match the same integration relative to launch at both rates.
The peak offset is therefore set before the launch impulse. The approximate
16 MB full diagnostic output was reduced to a compact receipt with the exact
cleanup manifest retained. No rebuild, runtime edit, crash or human playtest.

## Checklist item 13, running autojump and landing roll (2026-12-02)

Source baseline `bbe89aa87`, unchanged dependencies and executable
`9280309f6581bdf4a9770ae2bd5dc79a1c003be7008f0f4f5e426083d35a3f59`.
Receipts are in `build/autojump-20261202/`. Starting from solid ground in
Kakariko, forward stick input alone takes Link over the 160-unit ledge. The
online assertions require a jumping flag, a rise above the starting ledge,
descent and ground contact on the lower floor, and unchanged health.

Both rates enter `run_jump`, then `landing`, then `landing_roll_free` exactly
once, before returning to idle. Quantum values below are relative to the start
of the measured route. Each quantum is 1/120 second.

| Rate | Launch | Landing roll | Roll exits to idle | Observed peak Y | Final Y change |
| --- | --- | --- | --- | --- | --- |
| 20 Hz | 66 | 204 | 270 | 189.25 | -160 |
| 120 Hz | 59 | 198 | 262 | 195.6042 | -160 |

The original pass measured position and health. One additional event-only run
per rate identified the landing action and produced the same semantic hash as
the first run. `action-receipt.json` records both ordered action sequences and
hashes. `cleanup.json` lists the discarded event JSONL after summarization.
The 120 Hz case executed all 390 Player steps. The follow-up above explains the
6.35-unit peak difference. All 39 replay runner and storage tooling tests passed.
No rebuild, gameplay edit, crash or human playtest occurred.

## Checklist item 13, hard landing damage and stun (2026-12-02)

Base `278719952`, unchanged dependencies. Build and run receipts are in
`build/hard-landing-20261202/`. Executable SHA256
`9280309f6581bdf4a9770ae2bd5dc79a1c003be7008f0f4f5e426083d35a3f59`.

One run per rate and damage band sets the initial airborne position and fall
origin over static Kokiri ground. Normal engine gravity, collision, damage,
animation and recovery handle the rest. Forward input begins after contact
and remains held through the stun. The observer asserts one damage event, no
movement while stunned, exact world decrements and movement after recovery.

| Drop | Impact tick at 20/120 | Health units lost | Stun decrements | First decrement at 20/120 | Recovery at 20/120 |
| --- | --- | --- | --- | --- | --- |
| 550 | 28 / 28 | 8 | 10 | 35 / 35 | 44 / 44 |
| 900 | 40 / 40 | 16 | 20 | 47 / 46 | 66 / 65 |

The first decrement follows the landing animation’s completion. The longer
drop’s recovery boundary differs by one world tick. During 76 and 122
intermediate 120 Hz steps respectively, the active stun counter holds. The
cases cover neutral dry contact and recovery. Landing rolls, targeting and
special surfaces remain separate checks. Gameplay code is unchanged.

The first corpus stopped at the free-space preflight before launching. Four
generated incremental-link cache files were relocated with verified hashes.
The relocation manifest records 883,134,595 bytes. Both runnable builds,
assets, saves and existing evidence were retained. The measured corpus then
passed all four cases. All 160 tooling tests passed and the inventory reported
429 actor entries. The playthrough launcher verified the executable and assets
with `--prepare-only`. `cleanup.json` lists zero redundant success traces.
No native crash or human playtest occurred.

## Checklist item 13, river fall-to-swim (2026-12-02)

Base `f5ed69519`. Reused executable SHA256
`ef489e01aa24f3a20835582bed386efdeecca0f5261886353377a796e8120818`.
Run provenance and receipts are in `build/water-entry-20261202/`.

One run per rate places child Link above the exposed upper pool in Zora’s River.
The engine handles the fall, water entry, surfacing, sustained swim stroke,
waterfall and lower-pool entry. Both runs span 392.5 vertical units, make over
510 units of downstream progress and finish swimming with unchanged health.
The 120 Hz run stays admitted throughout the 110 world transactions.

With the earlier shorter stick hold, the 120 Hz stroke reached its propulsion
phase before release. The 20 Hz stroke was still winding up. At the end of
that probe the 120 Hz run was falling over the waterfall and the 20 Hz run
was still upstream. Bounded diagnostic samples retain both paths. The final
hold spans the propulsion phase at both rates and exercises the downstream
handoff. No gameplay code or timing changed. Earlier failures also retain the
out-of-range placement frame and the dry landing over the Hyrule bridge.
All 160 tooling tests passed. The `river-entry` scenario passed preparation.
No rebuild, native crash or human playtest occurred. Other water entry
trajectories and visual camera alignment remain separate checks.

## Checklist items 13, 15 and 16, ledge release and ladder top (2026-12-02)

Base `99c513c12`. Reused its executable SHA256
`ef489e01aa24f3a20835582bed386efdeecca0f5261886353377a796e8120818`.
Run provenance and compact receipts are in `build/ledge-ladder-20261202/`.

- Kakariko: walk off the tested ledge, hang, then drop with A. The 120 Hz
  input event starts the falling action at quantum 241. Both rates land 160
  units below the start and finish with their original ground flags and health.
- Kokiri: approach the authored ladder from below, hold up and dismount at
  the top. Both rates clear the ladder state and finish grounded 180 units
  above the start. All 690 Player steps remain admitted in the 120 Hz run.

There is one passing run per case. Earlier exit-2 probes retain the missing
pose-observation option and the incorrect assumption that the ladder mesh top
was the standing-floor height. Existing engine assertions cover the final
height and ground state directly. All 160 tooling tests passed. The
`kokiri-ladder` scenario passed preparation with the current build and assets.
No rebuild, runtime edits, crash or human playtest occurred. Camera and feet
still need visual checks. Ladder descent, interruptions and larger fall
variants remain open. The cleanup manifest records the removed success JSONL.

## Checklist item 16, ledge climb input (2026-12-02)

Base `3c423c2bb`, unchanged dependencies. Build commands and receipts are in
`build/ledge-traversal-20261202/`. Executable SHA256
`ef489e01aa24f3a20835582bed386efdeecca0f5261886353377a796e8120818`.

Child Link walks slowly off Kakariko’s static ledge polygon 525, hangs with the
stick released, then pushes firmly to climb. The fixture sets the starting
position after the entrance sequence and lets the real collision and animation
handlers drive the route. Both rates return to the same standing position and
health after a steady hang. Input at quantum 241 starts the climb on that
Player120 step. Original20 samples that input at quantum 246 as usual. The
20 Hz run matches all 96 semantic checkpoints against the pre-fix build. The
final executable passes the 120 Hz climb and non-magical spin boundary case.

Retained exit-2 probes cover early placement before the entrance finishes,
an insufficient stick push, the original missed intermediate climb and the
generic camera coverage assertion. The final test requires the climb action
itself on the first due step, then checks real displacement and return to idle.
All 160 tooling tests passed. The inventory reported 429 actors. The four
scenario-config tests passed with the new `ledge` entry, and the launcher
verified the prepared build and local assets. Cleanup removed redundant success
JSONL. No native crash or human playtest occurred. Drop and moving ledges
remain separate checks.

## Checklist item 46, Kokiri Shop purchase (2026-12-02)

Base `80944117c`, unchanged dependencies. Build commands and receipts are in
`build/shop-purchase-20261202/`. Executable SHA256
`2d49226c9f76658c1bbd68dda84e0d13f481abda1dc4023037d0b026564b6038`.

Child Link starts at the actual Kokiri counter with 50 rupees and two Deku Nuts.
One run per rate uses normal A, B and stick inputs to read the greeting, select
the five-nut pack from the right shelf, confirm once, dismiss the receipt and
leave browsing. The shopkeeper’s purchase update at world tick 362 grants five
nuts and charges 15 rupees in both runs. Both end with seven nuts, 35 rupees,
an empty rupee accumulator and controls restored following exit at tick 449.
Player120 remains admitted for all 470 world transactions. The pose verifier
expects no world skeleton traversal across the 444 steps with the shop’s
draw-suppression flag. Existing visible-world pose requirements still apply.

This checks a refill with room in the bag. First-acquisition fanfare, insufficient
funds and full stock remain separate paths. All 160 tooling tests passed, the
inventory reported 429 actor entries, and launcher preparation verified the build
and assets. Redundant success JSONL was pruned through `cleanup.json`. No native
crash or human playtest occurred.

## Checklist items 31 and 46, bow and eye switch (2026-12-02)

Base `0289d68e5`, unchanged dependencies. Build commands and receipts are in
`build/arrow-switch-20261202/`. Executable SHA256
`a0ec836ff27de25e4f1abf57116a5a390621a3c2dba9acdaa6de84b80dd19d8b`.

One run per rate presses and releases C-left with the normal bow. The fixture
places a real `ObjSwitch` eye on a fixed part of the Dodongo’s Cavern ledge.
Both runs spend one arrow. The detached arrow first updates at world tick 32.
The eye receives one normal-arrow hit at tick 34 and sets its flag in that
actor update. It closes and stays latched through tick 90. The switch updates
90 times in both runs, while the high-rate run commits 540 Player steps.

The engine owns all projectile and switch behavior. This case covers normal
arrows and the latching eye. Elemental hits, slingshot contact, other switch
types and existing dungeon links remain separate checks. All 160 tooling tests
passed, the inventory reported 429 actors, and launcher preparation verified
the executable and local assets. The cleanup manifest records one redundant
success JSONL removal. No native crash or human playtest occurred.

## Checklist item 46, pickup and floor switch (2026-12-02)

Base `196d18aa7`, unchanged dependencies. Build commands, source and asset hashes,
and run receipts are in `build/pickup-switch-20261202/`. Executable SHA256
`843e8586a103c18dc1b999e1f3fc59933e6e2f495edf728f13eb8bdca44fdb95`.

One run per rate walks adult Link past a real green rupee placed on the
upper ledge and onto the authored flag-10 floor switch in Dodongo’s Cavern.
Player20 credits one rupee at world tick 6 and sets the latch at tick 12.
Player120 credits it at tick 5 and sets the latch at tick 10. The real rupee
actor sets the collectible flag with the credit. The latch remains on for all
24 and 25 boundaries after Link clears the switch, respectively. Across all
740 intermediate Player120 steps the wallet total and both flags are unchanged.
The earlier world ticks reflect earlier physical contact. The world actor
and HUD continue to apply their results once per world transaction.

The first compile exposed an integer/bool warning in the test. Two earlier
20 Hz exit-2 receipts show the reward and latch with Link still on the plate.
The final input leaves the camera sequence time to finish before walking off.
Failure evidence is retained. The passing runs emit compact receipts and no
JSONL, as recorded in `cleanup.json`. All 160 tooling tests passed. The actor
inventory found 429 entries. The four scenario-config tests and prepare-only
check passed with the new `floor-switch` menu entry. No native crash or human
playtest occurred. Shop payment, other switch types and revisit persistence
remain open.

## Checklist items 42–44, large chest and Minuet departure (2026-12-02)

Base `f040d732a`, unchanged dependencies. Build commands, source and asset hashes,
and compact native receipts are in `build/chest-warp-20261202/`. Final executable
SHA256 `1cc2f3a0a6afa71e9a252bcacd61bbce80205612810e1ddcee8e89ac9241fed3`.

- Large EnBox chest, 20 and 120 Hz: opening accepted at q24 and q19 respectively.
  The positive opening trigger selects the long animation. The item model is
  selected, the treasure flag sets, and the first Bomb Bag grants 20 bombs.
  Ordinary A dismisses the item message and control returns to Link.
- Minuet of Forest, 20 and 120 Hz: regular notes produce the confirmation prompt
  at world tick 212. A stages Sacred Forest Meadow at ticks 223 and 222
  respectively. Exactly one departure actor is live. Link becomes hidden at
  tick 243 and the engine requests the transition at tick 294 at both rates.
  The warp actor first updates at tick 223 at both rates. The 120 Hz run records
  1,452 traversals over 1,453 high-rate steps, with the sole omission on the
  committed world step that hides Link.

Earlier exit-2 probes capture incomplete text reveal, confirmation before the
choice was ready, the deliberately absent Player pose, and the differing
destination-staging tick. Those failures are retained. No runtime gameplay
paths changed. This fixture stops in Hyrule Field after the transition request.
Destination arrival, visual item alignment, other songs and locked/boss shutters
remain separate checks.

The final build reruns both Minuet cases and the large chest at 120 Hz to cover
the changed pose assertion. The earlier passing large chest at 20 Hz remains
the reference. All 160 Python tests passed and the inventory found all 429
actor entries. Launcher preparation verified the executable and local assets.
Redundant successful JSONL was pruned with `cleanup.json`. No native crash or
human playtest occurred in this pass.

## Checklist items 42–43, dungeon progression and ocarina (2026-11-29)

Base `84526afa4`, unchanged dependencies. The final executable SHA256 is
`b9768b88fb8f667ed974ac66933a97a3c0322c125a0733d5953a92975301362f`.
Build and run provenance is in `build/dungeon-progression-20261129/`.

Seven focused cases passed across the incremental builds:

- Small EnBox red-rupee chest at 20 and 120 Hz. The offer settles first. The
  same A pulse starts opening at q24 and q19 respectively. Each case uses the
  short opening animation, sets its treasure flag, credits 20 rupees, closes
  the textbox and exits the item action.
- Authored Dodongo’s Cavern shutter at 20 and 120 Hz. A is accepted at q24 and
  q19. The shutter rises 200 units, Link crosses from room 0 into room 5, the
  previous room unloads, and Link regains control.
- Fairy Ocarina free play and B cancel at 20 and 120 Hz. Both enter free play,
  cancel, and resume movement using normal input. A separate 120 Hz case plays
  the Sun’s Song and observes a 16,620-unit world clock span and return to idle.

Earlier exit-2 receipts preserve the initial unsettled chest offer, unsuitable
shutter placements, and animation-verifier failures. The verifier now checks
the stored frame hold only during the moving shutter blend and the handoff into
its closing cutscene. Stationary exit animation still advances normally. The
final binary reruns the affected 120 Hz shutter case. The production gameplay
paths were exercised as written. No native crash occurred. All 160 Python tests
passed and the final inventory accounts for all 429 actor entries. Visible
item/camera alignment, large or locked variants and warp songs remain open.

## Heart container progression (2026-11-29)

Base `144f79611` with unchanged dependencies. Build, inventory and run receipts
are in `build/heart-reward-20261129/`. The executable SHA256 is
`edb21d8c946a200e945577eff656ef54853d7f0149eb9442445674d11e5bd224`.

The two fixtures spawn a real `Item_B_Heart` over settled Link. The original
offer, collection, textbox, and exit paths run in the engine. One run each at
20 and 120 Hz confirmed 19 world decrements, one 16-unit capacity gain, the
collectible flag, and exit from the get-item action after dismissing the textbox.
The 120 Hz run observed 93 intervening Player steps with the timer held.

The first reference probe ended while the item text was still typing and exited
with an assertion. Its boundary samples are retained. The successful fixture
waits for natural text reveal before dismissing it with ordinary A inputs. All
160 Python tooling tests passed, the inventory found all 429 actor entries, and
the normal playthrough launcher verified the build and assets in prepare-only
mode. No native crash occurred. Chest variants remain separate coverage.

## Locked-on strafe reversal (2026-11-29)

Base `7495c5449` with unchanged dependencies. Build and run provenance is in
`build/targeted-strafe-20261129/`. The executable SHA256 is
`9ed2f98cb152aeba4b8d9ed5e14291d0cef645094f76c9b52f67b201b557e70e`.

The first probe exited with an assertion because its post-block strafe lacked a
hostile lock. The final reversal fixtures acquire a real Stalfos at 180 units and
reverse the stick while locked on. They passed at 20 and 120 Hz with 14 and 87
consecutive strafe observations respectively. The largest one-step changes in
speed were 2/3 (acceleration/brake) at 20 Hz and 0.3333/0.5 at 120 Hz. The largest
pose blend changes were 0.30 and 0.05. The test checks these limits in the engine.

The existing block-release fixtures also passed at both rates. The 20 Hz run's
61-checkpoint sequence hash exactly matched the retained `7495c5449` receipt.
All 160 Python tests passed. The refreshed source inventory found all 429 actor
entries with no missing sources. The duel launcher verified the executable and
prepared its assets. This pass has no attended motion check. The initial failed
probe and its asset hardlinks are retained. No new native crash occurred.

## Targeted block-and-release control recovery (2026-10-31)

Basefa693a469; dependencies unchanged. Evidence `build/block-release-20261031/`.
Final executable SHA256:
`c260840347f3686e251d589a23fe5d1dc95364695a8d3541428e028d5d943b59`.
The initial q55-release probe was too early at120 and took damage. Its20 run
also exposed an inappropriate high-rate block-counter requirement in the fixture.
Both normal exit2 failures are retained; neither was a native crash.

The corrected q67-release sequence reproduced the bug: original20 left recoil
at q78, while120 stayed in Player_Action_808435C4 from q660 through the remaining
run, despite strafe input from q690. The old damage-only block gate passed that
frozen run. New online checks require recoil entry, bounded exit, sustained
movement and unchanged health, emitting a compact block-release.json receipt.

After one build, block-release120, block-release20 and held-block120 each passed
once. Both release cases spent three world observations in recoil, then recorded
45 and43 moving observations respectively; health stayed208. No broad campaign,
new detailed trace, or capture was needed. About79MB apparent evidence includes
two retained failed-run asset hardlinks; successful receipts remain small.
The updated visible duel is the remaining human check of this exact release case.

## Roll option, slash recovery and attached death limbs (2026-10-31)

Base1554e29e2; unchanged dependencies. `build/recovery-20261031/` contains compact
event receipts and retained failures (about42MB apparent, mostly hardlinked assets
in the failed run). Build02 SHA256:
`1118f93656fc849535b843259d1ee6f04be13031956204406492cc5745f7b95c`.
Final build03 adds recovery-state invalidation on scope/lifetime reset; SHA256
`2a4b767e3d99a28cb72d25ddeb44f652abdab45ddab35cad9fccfab02ef2f082`.
One affected native-braking recovery smoke passed on that final binary.

Diagnostic01 passed four cases (roll20/120 and two initial slash probes). The
slash probes did not acquire a hostile target and used different attacks; they
are not the slash acceptance reference. Slash02 stopped normally with exit2:
the nearby enemy blocked the attack, producing recoil and failing scene coverage.
No native crash. The corrected controlled target is180 units away.

Corpus01 passed six cases: two-roll20, smooth two-roll120, original-braking
two-roll120, hostile horizontal slash20/120, death/restart120. It established the
roll speeds and premature slash recovery. Corpus02, after the slash correction,
passed slash120, death/restart120 and shield-block120. Recovery is78 quanta in both
reference20 and corrected120, with five intermediate final-handoff packet samples.
Death recorded41 Euler corrections, two arena rounds and zero temporal violations;
the block test retains one successful block without health loss. The animation
queue/nearest-Euler unit gate exited0. `check_recovery.py` compared the compact
action events and passed two roll recoveries per setting plus the slash interval.

Fixtures: roll-chain-20, roll-chain-smooth-120, roll-chain-native-120,
slash-recovery-20/120 and existing stalfos-outdoor-loop/block120. No broad matrix,
capture campaign, or repeated already-passing roll run after the slash-only edit.
Human confirmation of slash smoothness and elimination of the attached-leg flash
remains pending. Spawn presentation was accepted by the user before this pass.

## Shield/Stalfos follow-up (2026-10-31)

Base667bddb32, dependencies unchanged. Evidence: `build/shield-stalfos-20261031/`
(41 MB including retained failure). Build03 executable SHA256
`ea17923d4297f0445d658cd53e9049839a26caa21979133db197e80416e9b039`.
Build01 had a missing declaration (compile failure); build02 passed. First fixture
validation rejected setup_ticks60; setup100 satisfies the existing drawn-sword
requirement. No native crash occurred.

Corpus01: shield20, shield120 and targeted shield120 passed once each, with0/5/10
blended packet samples respectively. Strafe stopped gracefully on an obsolete
all-targets-world20 assertion. Build03 preserves target identity checks and static
world20 target checks, exempting only the actively converted Stalfos' position.
Corpus02: strafe120 (960 steps, zero invalid), outdoor death/restart120 (two rounds,
120 breakup-matrix refreshes), and shield-block120 (one block, no health loss)
passed once each. No broad matrix or repeated successful shield runs; final source
change after build02 was confined to the target verifier. Rendered motion acceptance
for intermittent jitter and shield blend remains human-pending.

## Arena restart, bumper toggle and roll recovery (2026-10-31)

Base b89be3338; dependencies unchanged. Evidence `build/arena-roll-20261031/`
is under2MB. Build04 SHA256:
`11de46ee5f08e442cc28406ccceb9db9fed5d6297840809545c69897f8b48d82`.
Build02 (5bfda01b8b2188ff19e9af4b6a6af541da13d90c600bd9b6ca48279b9cb08cee)
passed four focused cases once: roll-recovery20, roll-recovery120,
next-frame-motion120, stalfos-outdoor-loop120. Strict canonical comparison
matches all31 roll checkpoints to build01. High recovery is still present at
tick11 and completed at12, matching the original handoff interval without
delaying action/input. The arena case retains real enemy death/replacement and
directly verifies normal scene-reload requests for zero health and a Ranch scene
escape. It does not simulate an entire second scene boot inside schema1.

Build03 changes only the physical bumper shortcut to update the arena enemy
opt-in as well, including a launch initially configured at20. The native cases
disable physical shortcuts, so those results are reused. Build04 additionally
clears pending recovery when the actor returns to canonical cadence, preventing
a later toggle from reviving an old pose. Physical-button and
visual roll feel remain for attended acceptance. No broad matrix, repeated
successful determinism runs or new native crash. The initial compare command
omitted the process-local Git ownership override; rerunning with it passed.
Prior build01 observations showing early recovery remain as compact JSON receipts.

## Repeating outdoor Stalfos (2026-10-31)

Base `11163ce1fe4f6a186f9ecc124d90647f78cfdad9`; dependencies unchanged.
Build04 executable SHA256:
`a464940151f15680e34ffac0a9a49b173b50d5ad30a202a8ba484f19f4877603`.
Receipts: `build/stalfos-outdoor-20261031/`.

Corpus04 passed outdoor-loop20 and outdoor-loop120 once each,160 measured world
ticks each: actual death/body breakup/destruction,40-world-update wait and a
second fresh actor. Both report2 rounds,1 destruction and0 spawn failures.
First slash common-boundary frames remain1..11 with exit11. High run reports
119 world decisions,709 fine steps,708 prepared poses and0 invalid observations;
the destruction step correctly skips drawing the killed actor. Four launcher
configuration tests and diff whitespace check pass. No native crash.

Retained corpus01–03 failures were graceful verifier exits, not crashes: the
initial100-unit spawn-height cutoff rejected valid nearby field floor by0.64
units. Matching EnTest_WaitGround's150-unit activation range fixes this without
removing static-ground, slope or hazard checks. Corpus02 initially also hit a
missing process-local Git ownership override; that infrastructure error was
corrected without application changes. Eight bounded candidate-floor readings
and aggregate counters explain failures without per-step traces.

No broad matrix, extra combat repetitions or performance campaign. Prior combat,
canonical slope and CLI results below are reused; this change concerns the
opt-in venue, lifetime and real-ground variant. Human outdoor combat acceptance
is pending; the earlier Forest duel was reported as seeming good but difficult
to test. The original first enemy's home-height clamp explains its pit walking.

## Slope/void resolution and Stalfos prototype (2026-10-31)

Base `da4f927f0e4a2234da0b8294273627699c65565a`. Evidence and build receipts:
`build/stalfos-sprint-20261031/`. Final build10 executable SHA256:
`5ba08c68565cb18de17ccb17750731f99b6b22fec90aafde08583dc67d7b1d70`.
libultraship remains `5ad2ca80a138df8bcded4edde0b674fd39663a34`; torch remains
`2ab12fe9660aec04e02ee89fe81baed304a1a1d6`. No dependency change.

| Focused check | Result and scope |
| --- | --- |
| slope-void120, build02/corpus01 |43 ticks pass; static polygon390/property5, grounded gap4.689819 at tick41; exactly one world-owned void transition. High admission required until that event, not during respawn. No shared collision math changed. |
| Stalfos arena20/120, build05/corpus02 |220 world updates each. First slash has the same11 common-boundary frames1..11 and exit tick11. High run:1,320 motion/pose opportunities,220 decisions, no intermediate RNG or action/timer mutation. This does not assert identical free-combat trajectories. |
| Shield block120, build08/corpus05 |60 world updates,360 motion/pose steps, one block, Player health208 unchanged. Actual source-defined upper-body recoil is covered. |
| Counter120, build09/corpus07 |One Player sword contact, enemy health10 to8; real enemy damage consumer and reaction.60 world updates,360 motion/pose steps,139 horizontal-motion steps; no invalid counter. |
| Culled enemy120, build10/corpus08 |Real culling bounds reject the selected actor for60 world updates; all360 motion/pose opportunities still execute, all360 poses counted outside its culling volume. First slash still exits at tick11. Other actor culling is unchanged. |
| Canonical slope20, build09/corpus07 |All51 semantic checkpoints match the retained slope-followup reference. |
| Next-frame movement120, build09/corpus07 |Fresh-input movement, turn, attack, pose and submission assertions pass. |
| Tooling and CLI |160 Python tests;48 native CLI validation checks pass. Existing temporal249 mathematical checks are reused; core helper sources unchanged. |
| Ordinary startup, build09 |12 seconds, one window, one scene initialization, normal exit0. Game closed afterward. |

The8 focused successful fixture cases above use compact receipts and online
checks. No broad matrix, success determinism repetitions, sustained-performance
campaign or new human gameplay acceptance. Earlier passing paths are reused
when later changes only add counters/verifier cases or fix the previously
unreachable Player-to-Stalfos hit branch. The final selected-actor culling repair
has its own focused case; the ordinary startup and CLI results above are reused
from build09, whose executable SHA256 was `66a33199a3c40a5aaa39de227e89e628194b636c3e9a807bdd8d93041b78e27c`. The opt-in14th scenario is prepared
with `play_scenario.py stalfos --prepare-only`; no human playtest was launched.
Human motion/combat feel and unusual weapons/damage/variants remain unqualified.

Retained failures: build01 declarations and build04 anonymous Collider typedef
were compile failures; one patch-script assertion was also corrected. Corpus01
stopped on the old blanket high-rate-contact verifier. Corpus03/04 exposed the
guard blend and standing shield-recoil base-pose holds missing from the generic
animation verifier; source semantics were added, with exact held-frame checks.
Corpus05/06 counterattack failure was real integration: the new contact path
incorrectly required a legacy AT-list entry, which high-rate Player swords
deliberately bypass. Build09 uses the bridge's produced-sweep admission, preserving
warm-up and per-attack deduplication. The approach input was retained in the
counter fixture. Missing process-local Git overrides in tooling/inventory were
infrastructure errors, repaired without application changes. All failure rings
and logs remain local. No new native crash occurred. No reference output replaced.

The long artificial slope still has a different fine-step trajectory; the old
continuous-admission failure is now classified by the real void-surface evidence,
not presented as terrain equivalence. See KNOWN_DIVERGENCES.md and STALFOS120.md.

## Air control follow-up (2026-10-30)

Base da1e302e4; production change is three elapsed-step adapters in
func_8083DFE0. Final build03 SHA256:
`0e5326056905cb6e313ff3e3ad5c3fae92f75b7b1521b1c7fa12646abdb57d45`.
Receipts/source diffs: `build/slope-followup-20261030/`.

- Ordinary-ground air-control20/120 pass:15/91 airborne samples, then landing/idle.
  Maximum neutral braking0.0999999/0.0166669 and yaw step300/50. The original
  jump-speed clamp and immediate zero-speed reversal remain unchanged; this
  scene fixture directly covers neutral steering/braking, not every air action.
- Next-frame movement120 and ordinary12-second startup pass; one window/scene,
  exit0. No new human gameplay acceptance. Temporal249/tooling160 from the
  preceding checkpoint remain applicable; those sources did not change.
- Canonical50-tick slope matches all51 saved hashes. Reused from build02;
  build03 adds the ordinary-ground fixture/verifier, not another production edit.
- Fresh inventory:2,454 source files,429 actor entries, no missing actor source.
  The heuristic inventory is not proof of complete conversion.

The old slope failure and three bounded diagnostic rings exposed raw air braking/
steering. The rings used a graceful comparator mismatch in copies of reference
hashes; originals were untouched. No native fault was induced. After repair,
the exploratory long120 slope still reaches a void at tick42 (previously41),
so its strict all-steps-at120 condition still fails. That terrain interaction
remains unqualified. The original35-tick action fixture remains; it is not
represented as passing50 ticks. Ground-contact hysteresis and artificial
placement on the large DMT face are source leads, not a proven second cause.
No shared collision tolerance changed. Build01 failed on a missing verifier
helper declaration; repaired without a gameplay edit. All failures are retained;
no new native crash. Successful runs use compact receipts; no broad matrix.

## Traversal and analog escape checkpoint (2026-10-30)

Base211f1ef06; source diffs/build receipts in `build/traversal-20261030/build03`
through build06. Dependency pins unchanged. Final executable SHA256:
`6c20f2bea961c50b3db31b1cd736363facf9daf2220bb9cd8f048674e2a58a5b`.

| Check | Result / boundary |
| --- | --- |
| Uphill20/120, build03/corpus03b |1/14 actual uphill-force samples match elapsed-step arithmetic before changing to sliding;20 ticks on real DMT geometry. Not sustained-ascent or trajectory equivalence. |
| Analog freeze20, build04/corpus04;120, build06/corpus06 |35 analog points,61 passive world opportunities,10 damage pulses and ice break at q372 (3.10s) at both rates. The one A edge arrives at q36/q31. Recovery animation finishes at q468/q463, consistent with the finer completion opportunity. |
| Button-only freeze120, build06/corpus06 |Original96 passive opportunities,19 damage pulses and exactly one fresh A bonus at q31 remain intact;475 intermediate holds. |
| Next-frame motion120, build06/corpus06 |Existing input, movement, pose and submission assertions pass. |
| Temporal helper / Python tooling |249 native helper checks;160 Python tests pass. The new gesture checks show24 original awards versus zero when each fine sample is independently truncated; wrap/reset/slow-gesture truncation are covered. |
| Ordinary startup, build06 |12 seconds, one window and scene initialization, normal exit0. No human gameplay acceptance of this batch. |

Ledge-hang yaw now uses the already-tested angular adapter. No independent ledge
engine fixture or human acceptance is claimed. Original20 gameplay expressions
remain intact; the20 cases above are focused checks, not a new full canonical
hash corpus. Previously passing paths are reused when later builds changed only
unrelated code or the high-rate verifier. No broad matrix or success repetitions.

Retained graceful failures: uphill initially required five samples even though
the real20 approach enters sliding after one; the force assertion was unchanged,
and the declared coverage is now that actual operation (not sustained ascent).
The first analog120 checks incorrectly demanded ordinary movement while frozen,
then demanded it again in aggregate coverage. The verifier now always requires
fresh input, but asks for movement only when the observed state permits it;
escape has its separate exact-score/release check. Production behavior did not
change to satisfy those failures. One bad fixture pathname and one missing
process-local Git override were infrastructure errors. No new native crash.
The longer slope/void trajectory divergence from the prior batch remains open.

## Motion, effect and void batch (2026-10-30)

Base0ef336e69; final build06 and exact source diff in
`build/motion-effects-20261030/`. Dependencies unchanged. Executable SHA256:
`54f23ace408c9ad9e72a74a8a4e8d28bb019f24689a92fbab2a3f2ffd783a845`.
`focused-results.json` identifies12 mechanic cases plus next-frame motion.

| Case | Bounded result |
| --- | --- |
| Swim20/120, build02/corpus06 |20 entry-wait opportunities each;20/120 turnaround samples;10/63 surfacing pitch samples within the elapsed-time bound. |
| Scoop20/120, build02/corpus07 |One water-scoop sound each through real C-item input at a real shallow shoreline. Catch eligibility is unchanged. |
| Bunny20/120, build02/corpus07 |47/48 worn world observations;244 intermediate checks have zero gameplay RNG calls. One earlier equip opportunity is expected from finer input sampling. |
| Lift20/120, build03/corpus09 |Real grass pickup/settle completes;8/48 held-alignment samples respect the original angular speed. |
| Void20/120, build03/corpus09 |Real void entry; ten world increments trigger transition,50 intermediate holds at120. This checks transition initiation, not loading the next scene. |
| Slope20/120, build06/corpus13 |35 world ticks on actual DMT geometry.12/123 active slope samples; maximum speed change1.5/0.25000048 per Player step. |
| Final build06 |Next-frame motion120, ordinary12-second startup and native CLI48/48 pass. Python tooling160/160 passes including four scenario-config tests. |

Reuse is deliberate: later builds changed slope setup and the opt-in manual
scenario boot, not the previously passing paths. No broad matrix, repeated
success campaign or new full per-step success traces. Diagnostics about9MB,
including failures; no new native crash. No human gameplay acceptance of this batch.

Retained failures: early scoop placement was swimming rather than wading;
swim initially missed surfacing and its first bound omitted the original1.5
R_UPDATE_RATE gain. Slope setup initially encountered the DMT introduction, then
selected a void surface. It now uses the already-visited flag and excludes exits/
void surfaces. The50-tick120 candidate later reached a neighboring void at tick41;
its trajectory differs from20 and remains an **unresolved terrain divergence**.
The35-tick check qualifies the repaired action clocks only, not cross-rate path
identity or all slope/void behavior. Uphill slowdown remains open. All partial
outputs remain. Initial Python errors were Git safe-directory configuration;
the existing process-local override fixes them without source/security changes.

Canonical20 source branches preserve their original operations; these are bounded
20-rate assertions, not a new full-corpus hash comparison. Historical canonical
results remain separate. The prepared human scenarios are documented in
PLAYTEST_ITINERARY.md with startup versus gameplay status.

## Action-clock repair completed (2026-10-30)

The user authorized investigating the saved crash with "just try again". The
stack points to heavy pickup frame41 in Player_Action_80846120. The fixture
omitted CARRYING_ACTOR, set by both original grab callers; Player_UpdateCommon
therefore cleared interactRangeActor before pickup. Corrected the test handoff
and added graceful precondition checks. No production null guard or changed
pickup semantics. The saved crash, binary/PDB and partial output remain intact.

Source: WIP checkpoint fd6503176 plus build04's recorded diff; dependency pins
unchanged. Final executable SHA256:
`b7b85f58b051d0c49ff9a16a74fd79a4d9d45fb2a8f226682c51f1ddeea9fdc1`.
Evidence: `build/action-clocks-20261030/focused-results.json` and named subfolders.

| Case | Result |
| --- | --- |
| Heavy lift20/120, build04/corpus06 | Real block pickup/throw completes.21 remaining recovery increments at each rate;105 intermediate holds at120. Canonical251 boundary hashes match build03/corpus04 exactly. |
| Failed lift20/120, build04/corpus06 |15 world decrements;73 intermediate holds at120. |
| Gallery20/120, build03/corpus05 | Real entry helper, controlled owner closing notification; two world increments, five intermediate holds at120. |
| Fishing20/120, build03/corpus05 | Actual pond interface/rod and B cast; controlled lure-direction handoff;54/336 manual animation samples pass elapsed-frame assertions. |
| Next-frame motion120, build04/corpus06 | Existing fresh-input/pose/submission assertions pass. |
| Ordinary startup, final build04 |12 seconds, one window/scene, normal exit0. No human gameplay of this batch. |

Build04 only adds the heavy recovery world-opportunity guard. Gallery/fishing
results are reused because their source and test paths did not change. Heavy120
initially exited normally2 at tick167, exposing the raw recovery increment after
the cutscene released its halt. That failure is retained. Build02 also retains
the test-only C++ initializer/prototype compile errors, fixed in build03. Earlier
gallery/fishing setup failures and the original native crash remain below.
No new native crash occurred after repair. Eight bounded mechanic cases plus one
input case; no matrices/repetitions, full successful traces or unrelated suite
reruns. Diagnostics total207,388,675 bytes excluding shared hardlinked assets,
mostly the preserved crash executable/PDB. Full minigame progression and other
heavy block variants remain manual checks.

## Action-clock continuation interrupted (2026-10-30)

Base `90801ce0f3eb3e2640f86574234d19b0a030b44d`, build01 in
`build/action-clocks-20261030/`. The gallery closing, manual fishing blend clock
and failed-lift wait have source changes, but this batch is NOT qualified.
The failed-lift20/120 checks pass:15 world decrements at each rate, with73 held
intermediate checks at120. Gallery/fishing fixtures failed gracefully before
reaching the intended action; their setup handoffs still need correction.

The new heavy-lift20 fixture exited with a native access violation,0xC0000005.
The campaign stopped; heavy120 did not run, and no reproduction or crash debugging
was attempted. AGENTS.md requires user direction before that work. Heavy-lift
gameplay source itself has not been changed; the cause is not established.
`crash01/receipt.json` records the exact executable/PDB hashes, saved source patch,
fixtures and log paths. Both binaries were copied and hash-verified (202,836,992
bytes). All partial outputs and earlier verifier failures remain. Last validated
and pushed checkpoint remains90801ce0f; the newly rebuilt executable is pending.

## Dyna coupling (2026-10-30)

Source base `0920a8b5001884271a9db7c8c597b145e199cf17` plus recorded build04
diff; dependency pins unchanged. Executable SHA256:
`843ff7d0746b0a1a44b03a635a7868dc4fe39ea6a91b9ba838aed6b09b0fad6b`.
Evidence: `build/dyna-coupling-20261030/`.

| Case | Result |
| --- | --- |
| Real Armos push/pull20/120 |125 world updates,35 push and50 pull opportunities each; maximum intent2 and actor displacement1.5.625 intermediate ownership checks at120. Canonical case is corpus02/build03;120 is corpus04/build04. |
| Real Fire Temple elevator20/120 |70 world updates, rise272, maximum step4;64/384 grounded rider checks with zero relative-height drift;350 intermediate ownership checks. Both in corpus03/build03. |
| Next-frame motion120 |Existing fresh input/pose/submission assertions pass on final build04 (`controls`). |
| Ordinary startup |One12-second run, one window/scene, normal exit0. No human gameplay claim. |

Final build04 changes only the generic free-motion verifier's grabbed-Dyna
classification; previously passing canonical and lift cases are reused. Their
source paths and verifier applicability are unchanged. No platform motion patch,
new reference build, full traces, repetition matrix, or repeated unrelated
Python/native CLI suite. Existing tooling was not modified. Actor setup uses
ordinary resource-backed Actor_Spawn, not synthetic actions, force or lift timers.
Canonical20 retains the original producer arithmetic; no pre-patch golden exists
for these new fixtures, so exact pre/post snapshot equality is not claimed.

Retained failures: build01 missing test-support prototype (compile failure);
corpus01 object-bank setup guard; corpus02 Player120 free-motion assertion on
grab alignment. All runtime failures were graceful exits2, not native crashes.
Detailed state is retained only for failures; successful cases use compact
receipts and hashes. No broad collision/rendering qualification is implied.

## Hookshot, incapacitation and spell waits (2026-10-30)

Source base `8cc60965a1e9d0104e09eda391fd67036b0b0974`, recorded build04 diff;
dependency pins unchanged. Executable SHA256:
`a8bad7f202a3d2c5185d6bae7a9751eb662a493fd58e4a680f48dd54e45c84f5`.
Evidence: `build/compatibility-repairs-20261030/`, including build receipts,
focused-results.json, corpus results, native-cli and startup receipts.

| Case | Result and scope |
| --- | --- |
| Electric20/120 (build01/corpus02) | Real damage entry, one initial4-unit hit;20 recovery opportunities, both exitq126;95 held intermediate checks. Subsequent edits affect observers and spells, not this path. |
| Freeze20 (build02/corpus03),120 (build04/corpus08) | Real frozen damage entry;96 passive opportunities plus one5-point A bonus;19 periodic damage pulses; both releaseq582. A is consumedq36/q31. Recovery animation exitsq678/q673.475 intermediate holds at120. |
| Hookshot20/120 (build02/corpus04) | C input equips actual hook; fixture authors its latch handoff, then real ArmsHook owns velocity/release. Maximum pull displacement30/5 units per step;11/60 pull samples; both detach and reacquire held hook. This is not an actual target hit or moving-target test. |
| Din20/120 (build04/corpus08) | Actual C-item cast; one spell actor,12 magic consumed,10 world hold increments; exitsq780/q769. |
| Farore20/120 (build03/corpus07) | Actual C-item cast; one spell,12 magic, nine respawn-wait increments and70 hold increments; actual warp point written; exitsq1140/q1129. Build04 changes only observer edge/cost handling. Return warp is not exercised. |
| Next-frame motion120 (build02/corpus04) | Existing input/pose/submission check passes; later changes do not touch ordinary movement. No physical input-to-display measurement. |
| Ordinary startup | Final build,12 seconds, one game window/scene, graceful exit0. No human gameplay of this batch. |
| Tooling/parser |156 Python tests pass; final native CLI48/48 passes. |

Ten mechanic cases plus one input regression, no rate/presentation cross-product.
Canonical hookshot's86 boundary receipts match build01 vs02 after relocating the
observer. Success output is compact. Retained normal assertion failures: corpus01
expected frozen damage during invulnerability; corpus02 compared hook pull with
queued root motion included only at120; corpus03 assumed frozen animation advances;
corpus05 treated a retained input observation as a new edge; corpus06 expected the
wrong Din magic cost. These were verifier defects, not native crashes or reasons
to change intended gameplay. Their bounded rings/logs are retained. No native crash.

Hook arrival can occur at an earlier Player boundary, and fractional animation
completion shortens final release quantization; the timer counts above remain
canonical. Hook checked travel329.99995/299.99989 and releaseq252/q241 are recorded,
not claimed identical. The world hook samples a freshly advanced attachment pose.
Nayru/Fast Farore, analog struggle, actual enemy hits and hookable targets remain
human/next-fixture work. No broad regression, repeated pacing run or full traces.

Disk preflight found less than1 GiB free. cleanup.json records deletion of only
1,687 completed vanilla compiler .obj/.pch files (5,182,187,613 bytes), after
verifying the preserved reference executable hash. Source, executables/PDBs and
failure evidence remain. No disk reserve was waived.

## Action waits and early offers (2026-10-30)

Source base `8dbb8a1d988a526132e87f769b733fbaccb94a92` plus the recorded build02
diff; libultraship/torch pins unchanged. Incremental build passed. Executable
SHA256: `91c1d2b7b2688ad967753081bd14ddc83c59c505cbea775192da1da997bcc077`.
Evidence: `build/action-waits-20261030/` (build invocations, corpus results,
focused-comparison.json, startup/smoke.json, retention and handoff receipts).

| Case | Result and boundary |
| --- | --- |
| Small knockback20/120, corpus01 |Public actor knockback request enters the real damage/action path; one4-health-unit loss, four grounded countdowns atq78/84/90/96, release96.65/390 Player samples;70 held intermediate samples at120. Tested on build01; final offer patch does not change this idle/no-offer path. |
| Bean20/120, corpus03 |Real Zora River soil; one C-item press consumes one bean and sets the planted switch. Entryq66/q61;80 decrements, exitsq546/q540;110/660 Player samples;399 held intermediate samples at120. |
| Canonical bean comparison |All111 common-boundary hashes match corpus01 vs03 exactly. Comparison used existing compact receipts, not another native run. |
| NPC, dialogue-close, horse-mount120, corpus03 |All three existing focused interaction checks pass after the offer change. |
| Next-frame-motion120, corpus03 |Existing input/pose/render-submission assertions pass; physical controller-to-display latency is not measured. |
| Ordinary startup |One12-second default-startup smoke passed and closed normally, exit0, one game window and one scene initialization. No native replay arguments; no human gameplay claim. |
| Tooling |156 Python tests pass. Fresh inventory:2,454 source files,429 actor entries, zero missing actor sources. Inventory is a heuristic index, not a complete semantic review. |

The first bean120 candidate failed through a normal assertion (no action entry,
no bean consumed); bounded failure rings and logs are retained. Its20 counterpart
passed. That failure justified the offer/dispatch fix and the focused final runs.
Corpus02 stopped before launch at the1-GiB free-space guard. The cleanup manifest
records removal of only a completed vanilla build's regenerable157,413,318-byte
link library; reference executable identity was checked and its executable/PDB,
sources and all failures remain. No reserve was waived, no new native crash.

No broad matrix, repetitions for their own sake, full successful substep traces,
new reference binary, or sustained pacing rerun. No enemy encounter is claimed
by the public-knockback request. No human playthrough of this build was performed.
The compatibility source review and focused human itinerary are separate from
these executed engine checks; see COMPATIBILITY_REVIEW.md and PLAYTEST_ITINERARY.md.

## Item/door continuation (2026-10-29)

Source base `eba28abca` plus the recorded build04 diff; dependency pins unchanged.
Incremental build passed without C compiler warnings. Final executable SHA256:
`a5ad032eac9405c8f08403120cfe5708fcd3e37d6a7920de96ea7a8ffddfd0fd`.
Receipts, build identities and retained failures: `build/playthrough-items-20261029/`.

| Focused case | Result |
| --- | --- |
| Hover20 /120 (`corpus-04`) |19 world decrements, expiry tick20, landing refresh19; idle-run-idle observed;18/108 sustained-height samples have zero drift;19/109 speed-cap checks pass |
| Locked handle door20 /120 (`corpus-04`) |A accepted q12/q7; both Player and real EnDoor unlock q72;10 decrements each; exactly1 key consumed and switch set;90 intermediate checks at120 |
| Next-frame-motion120 (`corpus-04`) |All4 input edges atq7/67/91/211 consumed, pose changed and rendered on the due Player step |
| Burning stick20 /120 (`corpus-01`, unchanged relevant path) |210 world decrements; expiry tick229; exactly1 ammo consumed, item removed;20 post-expiry world checks;1250 intermediate invariance checks at120 |

Canonical hover/door snapshots match the pre-friction/pre-fence build03 exactly:
61+19 common-boundary hashes. This uses existing receipts, not another engine run.
The hover fixture equips real boots, lifts the settled Player80 units at tick2,
then uses ordinary floor/movement/action code with one stick pulse q61..91.
It checks the sustained hold and actual velocity cap, not exact cross-rate paths.
Stick ignition seeds the original210 timer after real C-item equip; a real torch
encounter is not claimed. Door setup uses the scene's actual Fire Temple room0
locked EnDoor, debug-save keys and ordinary A acceptance. Late setup placement
at frame80 avoids entrance movement overriding the requested position/yaw.
No actor action or door timer/key/switch is forced by that fixture.

Retained failures: `corpus-01` exposes hover ascent and an invalid early door
placement; `corpus-02` catches one lost hover constraint on an action transition;
`door-setup-02` records the wrong settled yaw; `corpus-03` catches the observer
using a newly extended animation endpoint on the release step. The last failure
also exposes the one-world-early Player wait. The observer now checks the exact
hold-release transition as frame0 and resumes normal phase checks afterward;
the independent lock synchronization assertion remains. All stopped normally
through fixture assertions; no native crash occurred. Repeats were tied to these
specific failures/source changes, not a matrix or determinism campaign.

Final tooling suite:152 passes. Inventory regenerated into the ignored pass
folder:2,454 source files,429 actors, no missing actor sources. No full successful
substep/snapshot streams were produced. Failure rings and failed runtimes remain;
`retention.json` records size and the empty deletion manifest. No new binaries or
reference builds were archived. Startup and final source/push identity are in
the local `handoff.json` receipt.

Not run: Player60 matrix, ice-specific scene, DoorShutter-specific scene, fake
doors, real torch contact, fishing, whole-game combat, sustained pacing reruns,
or a human playthrough of these changes. The corrected shared code is not proof
of those scenarios. Next-frame receipts prove software submission, not physical
controller-to-display latency.

## Playthrough sprint validation (2026-10-29)

Incremental `baseline.py build --jobs 4` passed. Build invocation and log are
preserved in `build/playthrough-sprint-20261029/`. Source base `e15213331` plus
the recorded diff implements the timer/input fix; no dependency pin changed.
Executable `x64/Release/soh.exe` SHA256:
`68454f5f7d55ad53ea15ef0829b1006ad20ef0f0ef6f8d66015ddb5f1e7f0d52`.
libultraship remains `5ad2ca80a138df8bcded4edde0b674fd39663a34`, torch remains
`2ab12fe9660aec04e02ee89fe81baed304a1a1d6`. Asset hashes and source diff identity
are recorded by the corpus/build receipts; proprietary assets remain local.

One run each in `build/playthrough-sprint-20261029/corpus-01`:

| Case | Result |
| --- | --- |
| status-cadence20 |80 world checks;40 shock decrements/expiry;20 burn decrements/expiry;3 damage pulses; extinguish event consumed without another effect/damage |
| status-cadence120 |Same world results;400 intermediate state/effect invariance checks; injected intermediate FOOTSTEP retained until world73 |
| next-frame-motion120 |All4 input edges consumed, pose changed and rendered on the due Player step (q7/67/91/211) |

The status fixture seeds two burning episodes and one shock episode in a real
idle scene; it observes actual Player updates online. The FOOTSTEP injection
tests event retention, not a complete running/rolling animation. It does not
claim a real enemy encounter, shield loss, stick expiry, fishing, Hover Boots,
door traversal or cutscene gameplay test. Those other small source corrections
received focused review. No new native crash or semantic test failure occurred.
The next-frame check proves software submission, not physical display latency.

All152 Python tooling tests pass after the changes. The source inventory was
regenerated into the ignored sprint folder (2,454 source files,429 actors, no
missing actor sources); historical tracked inventories were not overwritten.
Launcher preparation checks covered exact binary identity, hardlinked assets,
config/save preservation and invalid destination refusal. Normal startup through
`play.py` was visibly verified at the ordinary title screen, then left open for
the user. No human playthrough of this new build was performed by the agent.

Evidence totals approximately6.2 MB, including the inventory. No full successful
per-step JSON trace/snapshot output or duplicated asset/binary copy was produced;
the tiny event log and common-boundary hash receipts are retained. No broad
matrix, repeated native runs, sustained pacing requalification, or extra actor
campaign was run. Earlier failures and accepted reference evidence are untouched.

The first build attempt stopped before compilation because Git rejected the
existing vcpkg checkout ownership. Its log is retained as an environment failure;
four exact repository paths were trusted only in the build process environment.
No global Git/security/ownership settings changed. This command-local environment
is recorded in the sprint handoff receipt. CUA startup inspection initially
needed a window ID and foreground activation; the final title screen was observed.

## Horse skin presentation (2026-10-16)

`build/epona-skin-01` passed one mounted run each at Player20 and Player120,
both rendering120. All62 common-boundary snapshots matched the unchanged
`horse-carrot-05` references; each retained exactly one carrot/A edge.
Both produced330 interpolated limb emissions, with123,383/123,398 vertex
positions distinct from both endpoint poses. The new asset-free
`--native-sim-skin-interpolation-test` exited0 (14 checks: endpoints, midpoint,
immutable source, metadata, repeatability, absent/resource-changed/freed history,
and output retirement). Build and diff checks passed. No broad campaign ran.
The corpus occupies443,130 bytes, with compact receipts/checkpoints and no full
success traces. Runtime asset links were released by the runner. Human mounted
motion review opened in `build/human-epona-smooth-01`; acceptance is pending.
Executable SHA-256:
`ea1748d51180b1ebba06e00c051bb41f3b60f0ad3cd86fa20191116d355b8246`.

## Mounted carrot input (2026-10-15)

`fixtures/player-high-rate/horse-carrot-{20,120}.json` now starts adult Link
mounted in Hyrule Field through the original horse initializer. The120 case presses
A between world boundaries; both require exactly one delivered world edge and one
carrot consumed. Both passed once in `build/horse-carrot-05`;53 native input/animation
checks also passed. No broader corpus or matrix ran. Earlier graceful setup/observer
failures remain in `build/horse-carrot-01` through04 and `horse-carrot-canonical-01`.
The direct human startup is `gDeveloperTools.NativeHorseRideStart=1` with debug
scene-select boot; it consumes the setting, creates a temporary adult save and
unlocks/mounts Epona. Horse simulation remains20. See WORLD_INTERACTIONS.md for
binary identity and remaining gameplay scope.

## Letterbox and crawl-camera presentation follow-up

Build08 succeeds, executable SHA-256
`bb83dd5652bac34f7bf66ed5f30010ee5f0caac957b952a14d193e3db44a650b`.
The focused native command check compiles production `shrink_window.c` with the
real Gfx encoding and stubbed settings/debug registers. Its 57 checks cover
six render positions, aligned clipping, unchanged world sizes, exact endpoints,
zero-size removal, explicit cuts, scene reset and released command references.
Receipt and local check sources: `build/mechanics-08/letterbox-check`.
This does not substitute for visual acceptance of motion.

One Player20/render120 crawl replay passes and matches all 261 saved semantic
boundaries: `build/mechanics-08/crawl-comparison.json`. The initial reference-root
invocation stopped before launching because that historical multi-case corpus
also contains a failure; the accepted individual crawl result was instead
compared read-only after the one new run. No reference was replaced.
No broad campaign, repeated native run, bomb retest or new native crash.
`human-mechanics-03` records ordinary Kokiri startup. The user reported the flash
still present. The retained 60-second desktop recording in
`build/human-mechanics-03/crawl-capture-01` shows the view crossing Link and briefly
squeezing at 36.608-36.658 seconds: the start of the exit shot, not its end.
Capture averaged about 76 FPS, so it does not contain every 120-Hz presentation.
The failed binary and source patches are retained. `Camera_Finish` was the wrong
reset location; the correction resets at `Camera_Demo9` case0 for9601/9602.

Build09 succeeds, SHA-256
`bf2a52d4d6219f291dd6daeecc87467ffa875b7d97e1b16132abff87997810ae`.
One Player20/render120 crawl again matches all261 saved boundaries:
`build/mechanics-09/crawl-comparison.json`. A second run was solely a retry of
failed video capture, not a determinism repetition. Desktop capture missed the
game after Windows refused focus; window capture returned black. Both game runs
exited normally, but neither recording proves the corrected visual result.
Receipts retain those capture-infrastructure limitations. Per the user, stop
capture attempts and use attended motion review in `human-mechanics-04`.
The user subsequently confirmed the crawl-exit flash is fixed. A separate black
wedge inside the tunnel also appears at20FPS and is deferred by user request;
it is not evidence that the camera-cut correction failed. No Epona changes or
tests have started at the requested pause checkpoint.

The build also contains the in-progress world mechanics described in
WORLD_INTERACTIONS.md; this is not full qualification of those changes. No broad
campaign or new native crash occurred.

## Ordinary world interaction checks

`fixtures/player-world/` covers real Kokiri talk/body contact, real grass cutting,
and native geometry/response checks using private colliders. Receipts are
`world-interaction.json` and `world-contact-checks.json`; successful steps are not
serialized. Talk records Player acceptance separately from textbox opening and
counts later message-owned edges. World contact checks cover all four shapes,
damage masks, nearest-contact arbitration, duplicates, lifetime invalidation,
reciprocal OC, incoming damage and shield bounce. Native collider checks do not
claim a human combat playtest or every enemy's action-specific damage response.
See WORLD_INTERACTIONS.md for results, selective reruns and retained failures.

## Pass 4C focused validation

The contact fixtures use online reservation/cut/cooldown and world-opportunity assertions. Target-loss deliberately permits canonical fallback; purity packet totals are high Player steps plus canonical world transactions, rather than assuming an uninterrupted requested rate. Detailed state is still failure-only. Six contact cases, four canonical Player cases, representative original/HUD, direct purity, world guards, core/online/CLI controls and ordinary startup pass. PASS4C.md records exact totals and source reuse. Compact canonical phase/contact digests compare against a projection of the retained reference trace; normal runs produce no new full trace.

## Current lean execution and retention policy

### Sustained Player120 performance measurement

Live foreground PresentMon captures additionally measure displayed intervals and
GPU completion deadlines; submission FPS alone cannot prove tear-free pacing.
Current findings and retained failures are in [PLAYER_PACING.md](PLAYER_PACING.md).
Record actual foreground-window ownership during live captures. Independent-flip
presentation alone does not prove the game had focus. Separate background and
focus-transition measurements from foreground qualification. For intermittent
hitches, retain one bounded event-triggered scheduling/sample trace instead of
rerunning a broad fixture campaign; keep the existing compact runtime counters.
`validate_controller_event_queue.py --output build/<fresh-directory>` uses a
process-local SDL virtual controller to verify bounded native-window notification
draining, hotplug/other-event retention and unchanged freshly polled input state.

`run_performance.py --output build/<fresh-directory>` runs one visible60-second
Kokiri session with copied current graphics settings, ordinary device/worker audio,
and scripted full-stick motion/turn/attack at20s and40s. Personal saves and settings
are not modified. `performance_only:1` is explicitly distinct from semantic replay:
it rejects supplied semantic assertions, reference hashes, purity checks and full
traces, skips snapshot/hash work, and never produces a semantic-pass receipt.
Ordinary replay retains every existing assertion and hash. Player/world cadence
guards and the first-due-submission response checks remain active.

Online timing uses constant-size50-microsecond histogram buckets and a64-interval
tail dumped only on failure. The receipt reports average submission FPS, p50/p95/
p99, maximum interval, worst120-frame window, and dropped/current-pose counts.
The steady-state performance gate requires119.5FPS minimum, p99 at most9.5ms, every complete
120-frame window at most1010ms, no interval above12.5ms, and no dropped/reused
Player submissions. These are measured software-presentation criteria, not a
claim about physical controller or panel scanout latency. Full pass/fail evidence
is retained in compact receipts. Per the user's correction, directly measured
first-use shader compilation is reported separately from sustained performance:
exclude the compilation interval and its single recovery interval from steady
statistics, and restart the120-frame window. Keep all raw statistics alongside
the steady statistics. Never classify an unmeasured stall as compilation. At
least6000 ordinary intervals are required. `--shader-cache` can stage an existing
compiled-bytecode cache into a fresh isolated session; it does not reuse saves.
The DX11 cache is capped at16MiB, stores compiler output only, and accepts entries
only when source/options and payload checks match. A miss compiles normally.

The user's latest policy supersedes historical matrix/repetition requirements in
this document: one run per case by default, repeats only for a specific determinism
or flakiness question. Both runners default to one. Normal engine runs evaluate
fixture assertions, fixed-world counters and high-rate motion/animation/pose/
sword/held-target invariants in process. `checkpoints.json` contains one typed
SHA-256 per common 50-ms boundary, and compact receipts report assertion metrics.
No successful full snapshots or Player-substep JSONL are produced by default.

`NativeSimulationValidation.hpp` hashes the complete existing semantic tree
without serializing JSON text: tagged null/bool/integer/float/string/array/object,
big-endian lengths/numbers, exact binary64 floats, sorted UTF-8 object keys. The
format is `semantic-sha256-v1`; nonnegative signed/unsigned JSON storage is unified.
Every existing semantic field, including binary32 bit strings and readable values,
remains in the hash. `semantic_checkpoints.py` migrates retained historical JSONL
once; its cached checkpoint receipt retains the original snapshot-file hash.
The runner passes reference hashes to the engine for immediate online comparison.
Python normally reads only compact receipts, not the semantic state series.

Detailed state is bounded to four world snapshots and a typed 32-substep ring
(106,768 bytes for the latter in the current build). Semantic failure dumps those
rings plus the normal failure receipt. No gameplay state is restored to hide a
failure. The `changes` assertion retains only enough distinct hashes to prove its
threshold, explicitly reporting saturation; pass/fail semantics are unchanged.
Full diagnostic history is explicit `--trace`, `--observe-temporal`/QA, or the
native `--diagnostic-snapshots` flag. Previously executed steps cannot be recovered
from the ring after eviction; do not claim a default failure dump is full history.
Native crashes retain existing logs/partial outputs and still trigger the stop
policy; no crash reproduction or new fault handler is part of this change.

`check_online_validation.py` checks the actual native hash codec, all ten assertion
kinds against the existing Python evaluator (passing and failing examples), and
ring overwrite order without starting the game. `check_compact_failure.py` changes
one hash in a private reference copy and requires normal exit 2 plus exactly the
bounded failure records. It never induces a native fault.

After validation retain receipts, hashes and summary metrics. Keep full failures,
crashes and unexplained divergences, plus only representative success data needed
for debugging. `prune_evidence.py --root <corpus-or-pass> --keep <representative>
--manifest <fresh-build-path>` records successful JSONL paths, sizes and hashes;
review then use `--manifest <path> --apply`. It does not recursively delete or
remove receipts and rejects changed files/receipts and paths outside build.
Retained evidence may therefore be receipt-only: an old passing receipt does not
promise that its raw streams still exist. Cleanup manifests identify every removed
stream. Cap pass diagnostics at 1 GB, target well below 500 MB, and retain one
current and one canonical reference build, with crash artifacts preserved.
These storage choices do not relax exact comparisons or gameplay assertions.

## Pass 4B focused checkpoints

The current engine coverage includes idle, B-edge/no-target slash, moving/turning
slash, static wall and held-world friendly targeting at both Player rates.
World counters assert one actor/collision/blink/script/environment/HUD/message/
audio opportunity per six quanta. Mixed-rate fallback cases require the rejected
edge to remain pending and arrive once at the next canonical boundary.
The native online validator checks float32 motion/animation equations, input/camera
response, one pose per interval, sword warm-up/history and absence of legacy
Player registration; `analyze_player_rates.py` verifies the compact receipt or
reads explicitly requested historical detailed streams. Its target fixture uses a real distant sign with an explicit
fixture-only attention range; it must acquire through real input/candidate logic.
No target contact or damage is claimed.

Player QA commands address `(tick, player_offset_q)`: `step_player`, `next_world`,
`pause`, `run`. The high-rate stream must match continuous execution exactly.
A shared-boundary grant includes the due world transaction; intermediate grants
do not. Final evidence/totals and selective source reuse are recorded in PASS4B.md;
the earlier checkpoint paragraphs below remain historical receipts.

`build/pass4b-17/high-idle` and `build/pass4b-18/edge-slash` each pass three
120-Hz repetitions. The latter emits 210 measured Player intervals per run and
begins attack at quantum 7 from the quantum-7 B edge, before world quantum 12.
The fixture uses ordinary setup B input to draw the sword, followed by a release
and settling period. No action/equipment/animation state is assigned to force
attack entry. Per-step receipts and direct presentation purity are mandatory.
Those were partial engine checkpoints; final evidence is separated in PASS4B.md.
The final primitive gate has 226 checks and the Python suite has 151 tests.
The online-harness native parity gate has 22 assertion cases and 66 typed hashes;
see PASS4B.md for exact executable identities and focused case totals.

The temporal validator also compiles the actual motion and fixed-clock headers.
`build/pass4b-06/temporal-unit` records 170 passing checks: fixed scheduling,
anchored six-quanta opportunities, affine motion endpoints, once-only world
correction, terminal hold/rejection, signed angles and fractional accumulation.
These asset-free results do not substitute for high-rate engine fixtures. Keep
focused canonical checkpoint observers explicitly labeled as subsets; the final
ten-fixture strict phase/contact gate remains unchanged.

`build/pass4b-10/temporal-unit` expands this to 220 checks, including bounded
camera gain/angle/timer continuations, Player proportional angles and retained
input delivery across same-Player scope changes. These checks reject invalid
domains without native faults. Python tooling remains 139 passing tests.

`python -B scripts/native-simulation/validate_player_animation.py --output <fresh-path>`
runs `soh.exe --native-sim-animation-queue-test` before game/resource initialization.
The actual engine queue executes against private actor/skeleton/frame tables.
The 23 checks cover pending-world rejection, nested/wrong-scope rejection, ordered
copy/interpolation/filter operations, disabled queues, single root displacement,
restored world flags, duplicate-drain rejection and graceful bounded overflow.
This gate does not prove the high-rate engine dependency closure or animation
resource loading. Preserve ordinary canonical reference comparisons separately.

The expanded engine gate has 35 checks in `build/pass4b-10/animation-input`.
Its twelve input cases exercise the actual port-zero consumer: peek, one-shot
press/release, held state, other-port preservation, unsupported input rejection
without partial writes, and null/alias rejection. It does not initialize devices
or validate live Player-cadence acquisition. The regular replay provider keeps
its canonical semantics; high-rate replay has a separate explicit-time entry.

## Pass 4A temporal and QA gate

Use `validate_player_temporal.py --output <fresh-path>` for the actual native
header: rate/quanta, long-run drift, durations/remainders/wrap, markers, duplicate
opportunities, generations, attacks, input delivery and world/QA guards. The
bounded unit inventory is checked by ordinary Python discovery.

`run_corpus.py run --observe-temporal` adds a separate exact diagnostic stream.
`--single-step` additionally drives the whole canonical transaction gate. Compare
against a same-executable observed canonical corpus to require exact temporal
bytes as well as original snapshots/full traces. `presentation_matrix.py
--observe-temporal --fail-fast` applies that same check across selected rendering
FPS and trace-off cases. Never substitute metadata equality for gameplay equality.

Pass 4A acceptance uses all ten Player fixtures three times with full traces and
direct purity, focused original/HUD cases, native/CLI/tooling/control/startup gates,
and focused step/presentation equivalence. Exact totals, omissions and retained
failures belong in PASS4A.md. Historical large matrices remain omitted unless a
specific changed dependency justifies them. No new native crash may be reproduced.

Accepted totals: reviewed build 30 Player + 15 original/HUD + six stepped +
15 rendering/trace-off runs; 104 native core checks, 139 Python tests, 45 CLI
checks, direct Player/HUD/message purity, graceful controls and startup pass.
After the isolated lifetime ownership fix, six fresh canonical/purity runs,
three stepped-sign runs and startup pass on the final binary. The earlier broader
gates are retained with source-verified reuse. See PASS4A.md for exact counting,
failure history and omissions; `build/pass4a-03/final-acceptance.json` binds receipts.

## Pass 3D extraction gate

Player corpus runs use `--verify-presentation-purity` as well as `--trace` and the
retained Pass 3C canonical reference. The runner now requires one extracted CPU
helper invocation per measured Player tick; matching references through fallback
does not pass extraction. `purity.json` records exact admission rejection reasons,
20 bounded negative cases, packet bytes and two independent extra emissions.
Negative copied profiles must first prove baseline admission. The Player control
uses `validate_purity_control.py --fixture
scripts/native-simulation/fixtures/player/player-idle.json --output <fresh-path>`;
it changes the combo field after a scratch call and must exit gracefully with a
Player purity failure. No native fault is injected. This control passes with
normal exit 2 and `player: live state mutated`. PASS3D.md records accepted totals:
30 final Player canonical runs, 45 focused presentation runs (39 source-verified
reuse plus six final-build runs), 24 broad regression runs, 131 Python tests and
43 CLI checks. HUD/message direct purity and ordinary startup also pass.
`build/pass3d-08/final-acceptance.json` binds the retained local receipts.

## Pass 3C Player reference gate

The optional `observe_player_state` recipe records body/joint/attachment state,
sword and shield geometry, collider flags and registration indices, combo state,
camera/input state and actual collision/actor/pose phase records. Its pose/contact
counters have fresh-process lifetime and include setup; scene identity is recorded
separately. No authoritative phase, RNG/event fingerprint or existing snapshot
schema changes when the option is absent. `spawn_cuttable_sign` requires this
observer and the scene's loaded Kanban object bank; it spawns a real EnKanban,
whose ordinary collision, update, cut-piece, sound and cooldown code runs intact.

Run all ten `fixtures/player/*.json` through `run_corpus.py run --fixture <path>`
(repeat the selector for each file), `--repeats 3 --trace`, and a fresh ignored
output directory. Then run:

```powershell
python -B scripts/native-simulation/analyze_player_state.py --corpus <player-corpus>
```

The analyzer requires every fixture, three completed repetitions, exact phase
order, prior-draw weapon/body ownership, one pose generation, late quad registration
without duplicates, real AT-slot contacts and later target consumption. Combo
coverage requires two ordinary attacks followed by the third-attack animation
and its draw-owned counter mutation. The full matrix can repeat all ten at 60/120
**presentation FPS** and with tracing disabled using `presentation_matrix.py`
and explicit fixture and trace-disabled selectors. The accepted subset for this
pass is recorded below. Every simulation here remains 20 Hz.

PASS3C.md records completed, user-approved reduced acceptance. The repaired
executable passed 90 canonical replays and strict analyses, the 21-run original
matrix, the 72-run HUD/message matrix, and 42 Player matrix runs. Player coverage
is all ten fixtures at 60 presentation FPS and combo/idle/movement/shield at 120,
three repetitions each. The user explicitly omitted the other 48 Player variants
and 39 startup-stress runs. Those omissions are not inferred successes.

The final controls passed: 43 CLI checks, copied-output comparator mismatch,
normal-exit purity control and ordinary startup/graceful close. Retained 129
Python, 24 texture-copy, 31 TLUT and 20 coverage-counter checks have unchanged
source bindings. The final audit rechecks inventory, old failure hashes and
source/build/asset identities; see `build/pass3c-resume-03/final-acceptance.json`.
All simulation remains 20 Hz. Shield posture does not prove incoming-attack
blocking; the sign does not admit general enemy damage semantics.

The original HUD native crash/timeout remains in its stopped campaign. The
separate repaired-build 120-second presentation timeout retains 75 exact
snapshots and continuing trace output without a native exception marker. The
fresh continuation used `--timeout 300` and had no further timeout. This changes
only host allowance. Original failed and user-stopped receipts are preserved.

### Validation proportional to a change

Start with checks tied to the changed behavior and its immediate dependencies.
Reuse source-identical successful receipts with explicit bindings. Broaden to
distinct semantic cases when a shared path changes, a mismatch appears, or a
milestone specifically needs the coverage. Three fresh processes are useful for
determinism evidence; a full fixture/rate/trace cross-product is not an automatic
requirement after every edit. Stop repeating green gates without a new reason.
Record reduced or deferred coverage explicitly; never call unrun tests passing.
The Pass 3C user-directed reduction above supersedes its original full-matrix
schedule. A future authority extraction needs its own justified canonical and
direct-helper purity gate because it changes behavior ownership.

The new synthetic native resource-row gate is:

```powershell
python -B scripts/native-simulation/validate_texture_bounds.py --output build/fresh-texture-bounds
```

It passes 24 checks, including the captured 64-byte resource / 128-byte I4 request,
strided and partial rows, source offsets, destination guards and arithmetic
rejection. `validate_tlut_bounds.py` still passes all 31 checks and binds the
shared `TextureCopy.h` input as well as its TLUT wrapper. These are bounded copy
tests, separate from engine/GPU validation. Crash-only engine receipts are under
`build/pass3c-crashfix-01`: six HUD/message runs, three gravity runs and nine
presentation/tracing variants of `hud-zero-input`. All use helper purity; every
measured canonical snapshot remains exact. The twelve traced HUD runs also pass
the existing phase/input/paint checks. The full draw-corpus gate is not replaced.

## Replay storage lifetime

Before each replay, the runner requires 1 GiB free for evidence; copy fallback
also budgets the complete asset size before copying. Successful runs release
only their staged asset links/copies after validation against the preserved
originals. All logs, snapshots, traces and receipts remain. Engine/fixture
validation failures retain staged inputs; later cross-run mismatches retain
outputs and the canonical original assets. No original asset, save, source or
prior output is removed.
Invocation receipts list `released_staged_assets`. The controller-only storage
tests cover space refusal before launch, copied/linked input release, original
preservation, changed-input retention and failed-process retention.

The first reviewed-build startup campaign stopped before process 96 because
disk space was exhausted: 95 successful starts, one prelaunch infrastructure
failure, 84 unattempted entries. Its original receipt remains incomplete and is
never overwritten. Complete only the outstanding per-cohort counts in fresh
campaigns, retain the failed attempt separately, and bind each continuation to
the same executable, assets and fixture as its prior successful reference.

## Pass 3B direct helper gate (accepted)

The first helper coverage record must be initialized as a JSON object before
value() reads its counters. Run the native regression against the production
routine with `python -B scripts/native-simulation/validate_purity_coverage.py
--output <fresh-ignored-path>`. It uses the baseline Windows compiler, the installed
nlohmann header and repository-local temp/output directories, and returns normal
failure codes. Twenty checks and six focused repaired engine runs pass; see
PASS3B.md for the retained crash-only receipt and the complete final acceptance.

`run_corpus.py run --verify-presentation-purity` forwards the native option before
asset extraction. It requires native test mode. Each admitted packet is emitted
normally and twice more into independent command/paint buffers; extra lists are
never submitted to the renderer or interpolation recorder. Every call is checked
against live PlayState, SaveContext, registers, segments, controller, HUD/static
and message/static storage, DoAction aliases, complete semantic state, draw
observations and logical event sequence. Same-process bytes/pointers never enter
portable hashes. Ordered Gfx words and private paint emissions must match.

The adapter also compares every initialized packet byte after each call, including
fields that do not affect current visible paint. These same-process bytes never
enter portable hashes. `purity.json` attests `packet_bytes_checked`; the launcher
hashes the completed receipt in `invocation.json`, and the analyzer verifies it.

`purity.json` records two extra calls, setup/measured and visible/invisible
coverage, admission negative counts, fixture and first failure. The runner binds
source/executable identities. `analyze_purity.py --corpus <path> --require-both`
requires both helpers across the HUD/message corpus and rejects admitted message
calls in 0x305F. Canonical comparison remains a separate acceptance gate.

`validate_purity_control.py --output <fresh-ignored-path>` enables the explicit
test-only mutation control. It changes one message timer after a scratch call
and requires detection plus normal exit with failure code 2. It does not cause
or reproduce a native crash. Unexpected native exceptions still invoke the
crash-stop policy. The control requires native test plus purity mode. The final
control passes with normal exit 2. All 120 final canonical and 93 presentation-matrix
runs pass, with 192 successful startup/gravity runs and one separately retained
prelaunch disk-full failure. The 121 Python, 40 native CLI, 31 TLUT and 20 coverage
counter checks also pass. PASS3B.md lists exact receipts and source identities.

Strict draw analysis binds the exact invocation to the corpus purity declaration;
missing/extra flags remain errors. Both modes retain every existing phase, input,
state and paint check. Invisible messages retain legacy setup commands. All
matrices enable purity; trace-off cases still compare live state and packet bytes.

Historical Pass 2 status: Pass 2's bounded Phase 1 implementation and validation are complete,
2026-10-03. The native replay harness passes the 36-run canonical corpus and the
21-run presentation/trace matrix. The Python suite passes 60 tests (29 runner,
22 math and 9 acceptance checks), and the executable passes all 36 native CLI
checks. Negative-control, coupling-analysis, diagnostic-compatibility and ordinary
startup gates also pass, with exact evidence and limits below.
Corpus 02 retained a startup access violation before measurement, unresolved at
the Pass 2 checkpoint. Pass 3A later reproduced a resource-backed TLUT over-read;
the bounded staging correction passed its native helper and rebuilt-engine gates,
including 192 fresh startup trials on the fixed executable. PASS3A.md separates
these results from the earlier completed fixtures and retained failures.
Native 60/120-Hz Player simulation remains unavailable; 30-Hz gameplay is deferred.
Pass 3A's fixed executable also passes 37 native CLI checks, the retained original
36-run corpus and 21-run matrix, and the new 24-run draw corpus plus 72-run matrix.
At the Pass 3A checkpoint the tooling suite passed 105 tests. PASS3A.md retains
that checkpoint's acceptance receipt; PASS3B.md owns current acceptance, and
the Pass 2 counts below remain historical.
`BASELINE.md` records the untouched-engine receipt. Sections 1-7 retain the
original reconnaissance and broader testing design; the current implemented
boundary below is narrower than that future acceptance corpus. Historical line
anchors in those sections refer to the baseline revision.

## 0. Implemented canonical replay interface

`soh/soh/NativeSimulationTest.cpp`, `NativeSimulationTestInput.cpp` and
`NativeSimulationTestBoot.c` implement developer-only fixture execution. Without
`--native-sim-test` the test hooks return immediately and ordinary boot, input,
audio scheduling and gameplay arithmetic remain on their original paths.

The executable accepts:

```text
soh.exe --native-sim-test <fixture.json> --output <fresh-directory> [--trace]
```

Use the Python runner below for process isolation, asset identities, timeouts,
hash generation and comparisons. A direct invocation must also use an isolated
working directory containing the locally generated archives. Fixtures and source
contain only recipes and input metadata; no extracted Nintendo data is committed.

### Boot, steps and determinism envelope

The graph loop selects its existing Play overlay for test mode. The boot recipe
calls `SaveContext_Init`, SRAM global-option initialization and the existing
debug-save initializer, with explicit child/adult age, entrance, English language,
normal game mode and noon. Age is set before debug-save initialization because
it selects equipment. The recipe follows scene-select semantics and invokes the
ordinary load-game hook. It does not restore a heap image or load a player save.

Each process starts with fresh static/global state. `setup_ticks` complete legacy
transactions run with neutral input. Optional `initial_player.pos`/`yaw`, HUD
timer, message, loaded-bank Ice Keese and ocarina-memory recipes are applied once
at the measurement boundary; these construct the fixture without changing gameplay
timing.
Snapshot 0 records the resulting initial state. Then exactly `ticks` transactions
produce snapshots 1 through N. `time_q = tick * 6` uses the future 120-unit/second
clock representation; it does not execute a hidden 120-Hz world loop.

`RunFrame` consumes input, then `Graph_Update` runs update, complete CPU draw/pose
generation and `Audio_Update` control. `Graph_ProcessGfxCommands` runs the test
mixer blocks before GPU presentation, followed by savestate-request work. The
completion snapshot is after that complete transaction. In admitted 20-Hz steps,
the mixer runs three 528-sample blocks before `RunCommands`; CPU draw/pose generation
has already completed. This fixed test sink does not copy the device-buffer
feedback policy of ordinary audio. Test mode requires `R_UPDATE_RATE == 3` and
exactly one `Play_Update` and `Play_Draw`
per measured transaction. A fixture entering an unsupported pause/transition
cadence fails; this initial runner does not reinterpret authentic 30/60-Hz menu
states as 20-Hz world updates. Rendering may still pace execution, but wall time
and sleeps do not decide the number of authoritative steps.

The runner creates a fresh repository-local working directory for every process,
hardlinks or copies the local archives and controller database, and sets that
process's TEMP/TMP inside its run directory. No existing config is copied.
`Configure` pins interpolation FPS, disables refresh matching, mouse gameplay,
alternate-asset hotkeys, savestates, easy frame advance, host-time synchronization,
seasonal snow and remote Crowd Control/Sail/Anchor integrations. Raw F-key/TAB
shortcuts are suppressed in `Graph_StartFrame`; window events still pump.
This is a controlled default configuration, not coverage of arbitrary mods,
network interactions, user configuration or physical-controller mapping.

### Input schema and consuming seam

Schema 1 input entries provide integer `time_num`, positive integer `time_den`,
strictly increasing `sequence`, `buttons`, `stick_x` and `stick_y`. Optional
`port` defaults to 0; the native provider accepts ports 0-3 and unsigned 32-bit
`buttons`. Right-stick axes default to zero and `connected` defaults to true.
Each entry is a full normalized pad state for its
port. Numerators and denominators are bounded to one billion; both sticks use
signed 8-bit coordinates. Disconnected entries must be neutral. Gyro fields are
explicitly rejected in this version. Core validation also rejects invalid schema,
non-20 rate, malformed integer fields, invalid age/entrance/tick limits, non-finite
positions and out-of-range yaw before boot.

At the beginning of time `t`, replay consumes every ordered event with rational
timestamp `<= t`. Rational comparisons retain sub-tick input times; no early
rounding to a 20-Hz frame occurs. `PadMgr_HandleRetraceMsg` selects the replay
provider before hardware polling. Each due transition passes through the original
`PadMgr_ProcessInputs`; a step with no transitions samples its held state once.
`GameState_ReqPadData` uses the existing consuming request to copy and clear edges.
Consequently a short press/release between boundaries sets both edge masks while
the final held mask is clear, and holding a button does not repeat its press edge.
Verbose traces record original time/sequence, application time and full event
state. The rumble retrace callback still runs once per transaction; physical
rumble, device queries and mouse sampling are absent from replay.

This retains existing PadMgr conventions, including its 16-bit cast for button
edge accumulation despite the project's 32-bit held-button field. It does not
repair or redefine extended-button edges, right-stick accumulated deltas or
disconnection handling. Initial corpus assertions focus on port 0 and ordinary
N64 button bits. The Python runner currently restricts input to port 0 and 16-bit
buttons, a narrower contract than the native provider. Multiport and extended-button
acceptance are not proved by the port-0 corpus. Device mapping/deadzones and
simulated device lag are upstream of this seam and outside its coverage.

### Observation, hashes and first divergence

Snapshots serialize named world/save, Player, camera, collision, actor-base,
input, RNG and audio fields. Floats carry exact IEEE-754 binary32 bits plus a
readable round-tripping decimal. Actor identities use scene/spawn ordinals;
execution/list order is recorded without changing it. No pointer addresses,
padding or raw savestate bytes enter hashes. Player action symbols are mapped;
ordinary actors currently expose base fields, not complete family-specific
action/timer serializers. Snapshot coverage is therefore explicitly partial.

CPU drawing remains authoritative. Optional traces bracket `Play_Update`,
`Play_Draw`, `Actor_DrawAll`, `Interface_Draw` and `Message_Draw`, as well as
input, presentation and audio. Before/after semantic differences identify writes
in those covered fields. Player pose/collider state, actor culling/lifecycle,
HUD timers and message progression stay at their original call sites. A trace
cannot prove absence of mutations in fields the serializer does not yet cover.

Gameplay/explicit-state RNG arithmetic and call order are retained and observed
with phase, actor, generator-site, state and count. Audio uses synchronous legacy
block grouping, a fixed 528-sample test sink and deterministic counter inputs;
the ordinary hardware-buffer feedback path remains the default outside replay.
Ocarina memory setup exercises its real audio-RNG dependency. This does not prove
all audio/ocarina scenarios or all enhancement RNG streams deterministic.

The engine writes `snapshots.jsonl`, optional `trace.jsonl`, and a completion
`result.json`. Missing completion, malformed/non-finite fields, wrong counts or
noncontiguous tick/time labels fail validation. `run_corpus.py` adds SHA-256 for
each whole snapshot and domain, plus a sequence hash in `hashes.json`. Strict
comparisons use exact values/bits and report the first differing tick and field;
there are no broad float tolerances. `--trace` also compares complete trace order.
Presentation variants use `--allow-presentation-difference`, which permits only
fixture `presentation_fps` and configuration `interpolation_fps` to differ while
comparing every serialized semantic field exactly. It cannot be combined with
`--trace`: presentation-count events intentionally differ across those runs.
The corpus receipt records executable/source/submodules, local archive hashes,
fixture identities and per-process results; the engine completion also records
the resolved fixture and pinned configuration values. Coverage assertions establish
that movement, turning, contact or other named behavior actually occurred;
repeat equality alone is insufficient.

### Reproducible commands

From the repository root, with the selected Python 3.12 interpreter:

```powershell
& 'C:\Users\Chopin\AppData\Local\Programs\Python\Python312\python.exe' -B -m unittest discover -s scripts/native-simulation -p 'test_*.py' -v
& 'C:\Users\Chopin\AppData\Local\Programs\Python\Python312\python.exe' scripts/native-simulation/baseline.py build --config Release --jobs 4
& 'C:\Users\Chopin\AppData\Local\Programs\Python\Python312\python.exe' -B scripts/native-simulation/run_corpus.py run --output build/native-simulation-runs/canonical20 --repeats 3 --trace
```

The default corpus is `scripts/native-simulation/fixtures/*.json`. `--fixture`
can select a bounded subset; `--exe` and `--assets` select explicit local inputs.
The output root must be fresh and ignored. Completed output directories can be
compared or used for the negative control:

```powershell
python -B scripts/native-simulation/run_corpus.py compare <reference-output> <candidate-output> --trace
python -B scripts/native-simulation/run_corpus.py compare <20-fps-output> <60-fps-output> --allow-presentation-difference
python -B scripts/native-simulation/run_corpus.py negative-test <completed-output> --output build/native-simulation-runs/negative-control --tick 3
python -B scripts/native-simulation/validate_native_cli.py --output build/native-simulation-runs/native-cli-validation
```

The negative control changes one float bit and its matching decimal in a copy of
real diagnostic output, requires changed hashes, an exact tick/field report and
comparison exit 1, restores the original rows, then requires exit 0. It never
leaves a deliberate perturbation in game source or game state. Runner exit codes
are 0 pass, 1 mismatch/coverage failure and 2 invalid fixture/infrastructure
failure; the engine uses 2 for a rejected/incomplete test and 0 only on completion.
Measured build, repeatability and negative-control outcomes must be added to the
receipt after execution; the commands above are not those outcomes.

`validate_native_cli.py` launches the actual executable on malformed fixtures in
empty working directories, without archives. It requires exit 2 and an
initialization-phase failure before snapshots, config or saves are created.
Cases cover typed integer limits, unsupported rate/schema, input ordering and
axes/connection/gyro constraints, player setup, and preservation of an existing
result or trace file. The trace-only case supplies a valid fixture and `--trace`
so a missing freshness guard cannot hide behind fixture rejection. This
complements the Python parser tests by exercising the native entry point directly.

For a separate Windows ordinary-startup smoke, run:

```powershell
python -B scripts/native-simulation/smoke_default.py --output build/native-simulation-runs/default-smoke
```

This launches the same executable with no replay arguments, fresh local assets,
and an isolated config setting integer `gSettings.Volume.Master` to zero. It
observes the owned game window for 12 seconds, requests a graceful close, and
requires exit 0, a scene-initialization log entry, and unchanged executable/assets.
Only its child process may be killed if the close times out; that outcome fails.
`smoke.json` records window titles, log/config hashes, and process evidence.
This is startup coverage, not interactive gameplay acceptance or visual inspection.

### Pass 3A draw-state observation and startup stress

The optional fixture boolean `observe_draw_state` adds a named `draw_state`
snapshot domain. Its absence retains the Pass 2 snapshot and event schema exactly.
The eight recipes in `fixtures/draw-state/` are separate from the original twelve
top-level fixtures. They observe legacy authority before extraction:

| Fixture | Bounded behavior |
|---|---|
| `hud-zero` | One-second main countdown: preview, slide, zero, STOP and OFF |
| `hud-zero-input` | B edges around STOP/OFF and Player item gating |
| `hud-warning` | Twelve-second countdown and ten-second/urgent warnings |
| `hud-old-digit` | Seventy-two-second countdown and previous drawn ones-digit warning dependency |
| `hud-message-gate` | Main countdown held by a two-page message, then resumed |
| `message-pages-natural` | English 0x1043 opening, natural character progression, A page advance and close |
| `message-pages-skip` | The same message with B acceleration and A close |
| `message-fade-observed` | Existing 0x305F quicktext/fade path, retained as unsupported extraction fallback |

`hud-zero-input` uses Kokiri Forest: the earlier Link's House recipe disabled B
item use and could not exercise the intended Player behavior. Three revised
probe runs and strict observer checks pass; the retained evidence is
`build/native-simulation-hud-input-probe-01` and
`build/pass3a-design/hud-input-observe-review.json`. This focused pre-fix candidate
result does not accept the entire draw corpus or the corrected renderer.

The completed corrected-renderer acceptance is now
`build/native-simulation-draw-state-02` (24 runs plus strict draw/coupling analysis)
and `build/native-simulation-draw-presentation-01` (72 runs). Use the former as
the immutable Pass 3A draw-state reference for the next extraction. Its exact
source/executable identity and all retained failed candidates are in PASS3A.md.

The serializer records hidden HUD divisors, state counters, retained digits,
eligibility inputs, preamble state and main/sub-timer coordinates. Message
observations include cursor/delay/mode state, decoded-page lifetime, text settings,
DoAction dependencies and bounded buffer fingerprints. Buffer contents and resource
payloads are not serialized. Actual timer clock/digit emissions and ordered text
glyph/icon metadata are observed adjacent to their existing display-list calls.
The paint fields therefore catch omission, stale geometry/color, premature glyphs
and incorrect icon selection without changing event fingerprints. No authority is
moved by these diagnostics. Unsupported text paths explicitly mark the ASCII
paint observation incomplete.

`analyze_draw_state.py` reconstructs every measured phase from the initial
snapshot and the full trace, checks each transaction against its completion
snapshot, and checks source-derived timer, input, warning, text and paint behavior.
It requires exactly the eight declared fixtures and three completed matching
repeats each. Equality alone cannot bless a missing glyph or shifted transition.
The analyzer's corruption tests must remain green when its acceptance logic changes.

Run these commands with the selected Python interpreter and fresh output paths:

```powershell
$drawFixtures = Get-ChildItem scripts/native-simulation/fixtures/draw-state/*.json | Sort-Object Name
$drawArgs = @()
foreach ($fixture in $drawFixtures) { $drawArgs += @('--fixture', $fixture.FullName) }
python -B scripts/native-simulation/run_corpus.py run --output build/pass3a-draw-corpus --repeats 3 --trace @drawArgs
python -B scripts/native-simulation/analyze_draw_state.py --corpus build/pass3a-draw-corpus
$drawMatrixArgs = @()
foreach ($fixture in $drawFixtures) {
    $drawMatrixArgs += @('--fixture', $fixture.FullName, '--trace-disabled-fixture', $fixture.FullName)
}
python -B scripts/native-simulation/presentation_matrix.py --reference build/pass3a-draw-corpus --output build/pass3a-draw-matrix --fail-fast @drawMatrixArgs
```

The draw matrix is 24 cases / 72 fresh processes: all eight fixtures at 60 and
120 presentation FPS, plus all eight with tracing disabled at 20 FPS, three
repeats each. The preceding corpus covers 20 FPS with tracing enabled. The
original presentation matrix remains separately required. It proves exact CPU
state and requested display-list replay counts; it does **not** repeat C drawing
helpers or attest GPU completion. The next High extraction pass must add a direct
repeated-presentation-helper test with unchanged live state/events/RNG and equal
paint output, as specified in ARCHITECTURE.md.

`startup_stress.py` writes the complete scheduled attempt list before launching
anything and retains each process receipt, partial output, crash/resource log
evidence, executable/asset/fixture identities, exit status and diagnostic host
duration. Scene and measurement progress require positive durable evidence;
absence of buffered output is recorded as unknown. Failed starts are never
replaced or omitted. The default startup matrix is two scenes x three presentation
rates x trace on/off, round-robin. Each process has one setup and one measured
transaction. The separate `full-gravity` profile uses the original full fixture.

```powershell
python -B scripts/native-simulation/startup_stress.py --exe x64/Release/soh.exe --source-commit <compiled-runtime-commit> --expected-exe-sha256 <verified-sha256> --output build/pass3a-startup --starts-per-cohort 15 --timeout 45 --fail-fast
python -B scripts/native-simulation/startup_stress.py --exe x64/Release/soh.exe --source-commit <compiled-runtime-commit> --expected-exe-sha256 <verified-sha256> --output build/pass3a-gravity --profile full-gravity --starts-per-cohort 12 --timeout 45 --fail-fast
```

Stop on any new native crash, retain its logs/partial outputs, and report it.
Wait for user direction before debugging or reproduction; do not deliberately
induce a crash. The matrix/stress `--fail-fast` option retains the first failure
and stops before another launch; corpus runs must omit `--keep-going`. Mocked
controller tests verify this behavior without starting the game. The commands
above are for later source changes, not a reason to repeat completed campaigns.

The source argument declares compiled provenance; it must be bound to the actual
build receipt and executable hash, not inferred from today's checkout HEAD or the
embedded configure-time version stamp. Always specify the executable path: Pass
3A found pre-scene DirectX stalls when identical binaries were launched from
copied `build/` locations, while the original `x64/Release/soh.exe` path completed
the stress campaign. The association is measured; its cause is unresolved. Keep
the immutable reference copies, but run a reference only at a verified working
location with its hash checked before/after, sequentially with candidate work.
Do not overwrite the candidate while it is executing. These stalls are separate
from the reproduced TLUT source over-read. [PASS3A.md](PASS3A.md) owns campaign
denominators and final receipts, including failed and interrupted attempts.

The preserved-reference campaigns completed 180 short starts and 12 full gravity
replays. Keep these 192 successes separate from the five copied-path timeouts and
from the later candidate failure. `native-simulation-corpus-05/corpus_result.json`
remains `infrastructure-error`: 34 runs completed of 35 attempted, gravity run 002
exited with `0xc0000005`, and gravity run 003 was not attempted. Its crash log
captures `gLinkChildSwordTLUT` at `[0x0000025956AFDE50, 0x0000025956AFDF28)`,
216 image bytes inside a retained 296-byte file buffer. The 512-byte TLUT request
ends at `0x0000025956AFE050`, 296 bytes beyond owned storage.

The reviewed fix in `ChocoChopin/libultraship`, branch `codex/tlut-source-bounds`,
is committed as `c6bbb8c328938c115f4a1cbeaca3d00a4502269d`. It bounds
resource-backed staging copies by image and owned-buffer extents, preserves
defined bytes and partial CI4 writes, and zeroes only the requested unavailable
tail. Raw-source fallback is unchanged. This is a defined missing-storage policy,
not byte-identical emulation of the original N64 transfer. The complete archive
scan found eight palette references, all with an audited CI8 jewel consumer whose
maximum index is 106; none observes the missing entries. Original ROM comparison
and exact ranges are recorded in PASS3A.md. Archives remain unchanged.

`build/native-simulation-tlut-bounds-02/tlut-bounds-result.json` records 31 passing
ordinary native helper checks, including bounded copies and cache-address tokens.
No guard-page or intentionally crashing test was performed. This is synthetic
memory-copy coverage. Separate rebuilt-game gates passed on executable SHA-256
`e3da61b9397dee5d2e1ef3e168927d9525742bb6626142291853e879ff6864f4`:
36 original canonical runs, 21 original matrix runs, 37 native CLI checks,
ordinary startup and 192 fresh startup trials. See PASS3A.md for the source/asset
binding and the new draw-state acceptance; retain failed candidate evidence.

For the next High pass, compare the full original corpus to
`build/native-simulation-corpus-04`, and compare the entire draw-state corpus to
the accepted Pass 3A draw corpus in PASS3A.md using `run --reference ... --trace`.
Run Python/native CLI, both matrices, the deliberate mismatch control, ordinary
startup, coupling/draw analysis and fresh-process stress after the change. A
completed semantic or event mismatch stops extraction acceptance; an incomplete
startup remains a retained reliability failure and cannot be blessed by rerunning.

The original-corpus gates use these existing commands (choose fresh paths):

```powershell
python -B scripts/native-simulation/run_corpus.py run --output build/high-canonical --reference build/native-simulation-corpus-04 --repeats 3 --trace
python -B scripts/native-simulation/analyze_couplings.py --corpus build/high-canonical
python -B scripts/native-simulation/presentation_matrix.py --reference build/high-canonical --output build/high-original-matrix --fail-fast
python -B scripts/native-simulation/run_corpus.py negative-test build/high-canonical/gravity-fall/run-001/output --output build/high-negative --tick 17
python -B scripts/native-simulation/validate_native_cli.py --output build/high-cli
python -B scripts/native-simulation/smoke_default.py --output build/high-default-smoke
```

Both presentation matrices must use a newly produced passing corpus from the
**same candidate executable**, since the tool requires matching executable bytes.
The preserved corpora are `run --reference` comparison inputs, not direct matrix
references for a newly built candidate. For the new draw-state run, use the
`$drawArgs` above and add `--reference <accepted-Pass3A-draw-corpus>`; then run its
analyzer and matrix with that newly produced corpus as their reference.

### Repaired integration checkpoint

`build/native-simulation-coupling-probe-01/corpus_result.json` records three exact
fresh-process repeats of `message-draw` and `draw-rng-keese`, including complete
verbose trace equality and behavioral assertions. The executable SHA-256 is
`c82c484661417a924e6dcedde498b41e7ba3bf3c4b8bf4c84f1e5887b7a384dc`.
`build/native-simulation-cli-validation-02/native-validation.json` records 36/36
native rejection/preservation checks on that executable. The runner also rejects
unmapped Player actions and missing/duplicate actor identities; base actor state
is deliberately partial, and an unmapped animation-resource key is not by itself
a failed run.

The startup-output repair preserves the runner's Windows stdout/stderr handles
instead of reopening a console in test mode, and delays JSON stream opening until
after Context logging initializes. Any earlier trace events are buffered in order.
The malformed initial outputs are preserved, never trimmed or accepted. The
precise operating-system handle reuse was inferred from the six startup log lines
and their initialization sites, not independently captured at the handle level.

### Pass 2 final validation references and historical reliability

[PASS2.md](PASS2.md) owns final gate accounting. The runtime source is
`68cd6a6520dcc9e3c4147fbc9dec62cd2f702417`; the final executable SHA-256 is
`e64ec79a23627f7d288ee0a6e96fbbc701ddefee1a8d403b7f1aa856459dadbf`.
Later tooling/documentation commits have separate identities. Results below apply
only to their recorded inputs and do not establish every scenario in the broader
Phase 1 design.

| Gate | Evidence under `build/` | Status |
|---|---|---|
| Native Release build | `native-simulation-evidence/build.log`, `build-invocation.json` | PASS, exit 0 |
| Full canonical corpus, three fresh repeats | `native-simulation-corpus-04/corpus_result.json` | PASS, 12 fixtures x 3 runs; 3,420 measured steps and 3,456 snapshots |
| Native CLI rejection/preservation | `native-simulation-cli-validation-04/native-validation.json` | PASS, 36/36 on final executable |
| Presentation/trace matrix | `native-simulation-presentation-01/matrix_result.json` | PASS, 7 cases x 3 runs; all semantic snapshots exact |
| Deliberate snapshot perturbation and restoration | `native-simulation-negative-04/negative-test.json` | PASS, one-bit mismatch at tick 17 in `actors[0].displacement.x`; restoration matches all 81 snapshots |
| Ordinary-mode startup and graceful close | `native-simulation-default-smoke-02/smoke.json` | PASS, one game window and scene initialization; graceful exit 0 without forced termination |
| Coupling/event analysis | `native-simulation-corpus-04/measured_couplings.json` | PASS, all 36 complete runs and expected repeats |
| Diagnostic-change compatibility | `native-simulation-diagnostic-comparison-01/comparison_result.json` | PASS, 12 completed run-001 pairs; 1,152 snapshots and 346,149 trace records exact |
| Revised Python tooling/math suite | `unittest discover` invocation above; PASS2.md | PASS, 60/60: 29 runner + 22 math + 9 acceptance |
| Inventory regeneration | `inventory-final-check/` | PASS, all four generated files byte-identical |

The matrix includes 18 runs at 60/120 presentation FPS and three runs with tracing
disabled. The presentation cases request three/six display-list submissions per
measured transaction respectively; this counter measures requests, not GPU
completion. The simulation remains 20 Hz, complete CPU draw still runs, and
semantic snapshots remain exact. The ordinary-mode smoke proves startup and
graceful shutdown, not interactive gameplay, visual quality or audible acceptance.

`native-simulation-corpus-02/corpus_result.json` is an `infrastructure-error`
receipt, with 35 of 36 engine runs completed. In `gravity-fall/run-003`, the native
crash log records access violation `0xc0000005` at
`Fast::gfx_load_tlut_handler_rdp` in the unchanged libultraship interpreter during
startup, before measurement. Its wrapper eventually timed out and its trace is
incomplete. The stack identifies the failing operation, not the root cause;
at that checkpoint there was no established fix or basis for calling this a
timing-conversion defect. The later Pass 3A reproduction and reviewed correction
are recorded above without replacing this historical receipt.
The failed run remains preserved and cannot be omitted from reliability claims.

Corpus 03 was intentionally stopped for a rebuild correcting diagnostic capacity;
its `interruption.json` preserves that decision. It is neither a complete
acceptance corpus nor evidence of a new gameplay failure. Debugger probes 01/02
stalled during driver initialization and captured no AV; those are separate
debugger-infrastructure failures. Further clean runs or non-reproducing startup
probes can strengthen a baseline without proving the original failure resolved.

Before extracting HUD/message authority, establish a stronger reliability baseline
and preserve the exact admitted executable plus these failed/interrupted receipts.
No result here admits higher-rate gameplay or replaces interactive acceptance.

### Initial measured draw/input observations

The first completed `animation-sword` replay under
`build/native-simulation-corpus-01/animation-sword/run-001/output` contains 101
snapshots for 100 measured steps. Three injected B presses enter the sword action
`Player_Action_808502D0`. Melee state is active at ticks 15-18, 42-45 and 72-75;
all three weapon geometry slots activate, and AT registration count reaches 3.
The `draw.actors.begin` to `draw.actors.end` differences show Player body/focus/
left-hand and weapon-vertex writes, with six AT-count changes inside actor draw.
The fixture now explicitly asserts active weapon geometry and AT registration,
in addition to changing animation frames and melee state. This proves covered
draw authority in that run; the final repeatability receipt must separately
establish the full corpus and final fixture identities.

All three completed `input-short-pulse` runs in the same initial corpus satisfy
the explicit edge assertions. Snapshot 2 has held=0 and pressed=released=32768
for the A press at 10 ms and release at 20 ms. Both original timestamps remain in
the trace and are applied at q=6 (the interval beginning at 50 ms). Snapshots
3/4/5 show Z press, held-without-repeated-press, and release respectively, from
events exactly at 100/200 ms. Snapshot labels are interval ends, while event
application labels are interval beginnings; this accounts for the tick offset.
The initial corpus nevertheless failed its strict output-integrity gate: the
third pulse run's trace and a later idle run's snapshots began with process-log
text instead of JSON. Those runs are infrastructure failures, despite passing
engine completion and the pulse snapshots' behavior assertions. Preserve the
initial evidence and rerun after correcting Windows console/output handling;
these partial observations are not a complete repeatability acceptance receipt.

## 1. Original baseline findings and available seams

| Existing facility | Source evidence | What it establishes; remaining work |
|---|---|---|
| Native controller read | `libultraship/src/libultraship/libultra/os.cpp:29`, `libultraship/src/libultraship/controller/controldeck/ControlDeck.cpp:56` | `osContGetReadData` zeroes pads, pumps SDL and reads mapped controllers. A future replay provider can supply normalized pads here; no timeline record/replay implementation was found in the controller path. |
| Mapping, lag, extra axes | `libultraship/src/libultraship/controller/controldevice/controller/Controller.cpp:26` | Buttons, both sticks, gyro, and a six-entry simulated-input-lag buffer are upstream of `OSContPad`. Record this complete normalized representation; pin/disable simulated lag. |
| Input edge accumulation | `soh/src/code/padmgr.c:290`, `:370`; `soh/src/code/game.c:252` | PadMgr accumulates press/release edges; `RequestPadData(mode=1)` copies and clears them. A held button must not become a new press on each substep. Right-stick/gyro handling and accumulated deltas also require coverage. |
| Native frame envelope | `soh/src/code/graph.c:476` | `Graph_StartFrame`, `PadMgr_ThreadEntry`, `Graph_Update`, graphics processing and savestate requests establish actual ordering. Do not infer an authoritative update boundary from a render callback name. |
| Hooks | `soh/soh/Enhancements/game-interactor/GameInteractor_HookTable.h:13`, `:28`, `:40`; `soh/src/code/game.c:357`; `soh/src/code/z_actor.c:2698`; `soh/src/overlays/actors/ovl_player_actor/z_player.c:12322` | Game-frame, player, actor, scene and draw hooks can instrument lifecycle and traces. `OnGameFrameUpdate` precedes `gameState->frames++` and is not a universal post-simulation fence. Hook coverage/order must be pinned before using it as a snapshot contract. |
| Frame advance | `soh/src/code/z_frame_advance.c:16`, `soh/src/code/z_play.c:698` | A CVar/controller gate exists for Play update. It does not prove a paused, deterministic whole-process single-step API; rendering, audio, menus and globals have separate work. |
| Scene/debug start | `soh/soh/Enhancements/Warping.cpp:52`, `soh/src/overlays/gamestates/ovl_select/z_select.c`; `soh/soh/Enhancements/debugconsole.cpp:402`, `:442`, `:1516` | Boot-to-warp, debug save, scene select, `entrance`, `reload`, `save_state`/`load_state` are useful entry points. These are game facilities, not an existing unattended CLI fixture runner. |
| Save files | `soh/soh/SaveManager.cpp:1371`, `:2093`, `:2268`; `soh/src/code/z_sram.c:83` | Versioned save fields reconstruct persistent progress; load can remap entrances. Save files do not serialize the running actor world. |
| Runtime savestates | `soh/soh/Enhancements/savestates.cpp:86`, `:247`, `:425`, `:455` | Whole heaps, selected globals and manually enumerated overlay statics are copied under the audio mutex. Some audio pointers are explicitly relocated. State slots live in an in-process map. This is a useful diagnostic tool, not an established portable or complete deterministic snapshot format. |
| Tests | `libultraship/CMakeLists.txt:84`; `libultraship/tests/CMakeLists.txt:3`, `:11`, `:49` | `LUS_BUILD_TESTS=ON` enables a `lus_tests` GoogleTest target with CTest discovery. Existing tests cover library utilities/resources, not gameplay replay. No authoritative gameplay regression target was found in top-level/SoH CMake. |
| CLI/window | `soh/soh/OTRGlobals.cpp:309`, `:410`, `:1521` | The original baseline initializes a window and passes arguments into extraction; it has no unattended replay contract. Pass 2 adds the `--native-sim-test` interface in section 0. `--simulation-rate`, `--replay` and `--headless` remain unimplemented proposals. |

### A savestate is not yet a reset proof

`SaveStateInfo::rngSeed` is declared at `savestates.cpp:94` but is never saved or
loaded in that file. The core RNG state `sRandInt` is a translation-unit static
in `soh/src/code/code_800FD970.c:4`; copying the system heap does not capture it.
The manually enumerated static-state functions cover selected modules, not all
global/static/C++ state. `Audio_NextRandom` also owns a function-local `audRand`
(`soh/src/code/code_800E4FE0.c:850`). Controller history, C RNG, randomizer state,
resource caches, hooks and interpolation history need independent audits.

Do not export raw savestate memory as a cross-process fixture: pointers,
allocator layout, function addresses and loaded resource ownership make such a
file build/process specific. Do not claim an in-process reset is equivalent until
restore/replay produces the same trace repeatedly, including scene transitions.

## 2. Reset and execution model

Prefer **sequential fresh processes**, one fixture/rate/repetition per process.
The current `gGameState`, `gPlayState`, `gSaveContext`, static actor/camera/audio
state, singleton `Ship::Context`/`OTRGlobals`, hooks and resource ownership make
two independent worlds inside one process an extensive refactor. Separate
processes can later run concurrently for throughput or visual comparison, but
sequential runs make initial determinism failures easier to isolate.

Proposed fixture boot sequence:

1. Verify executable SHA, source/submodule commits, compiler/options, fixture
   schema, archive hashes, CVars and enabled mods. Reject an unknown schema/rate
   rather than silently choosing 20 Hz. Keep a baseline executable separately.
2. Create an ignored repository-local run directory with a fresh configuration,
   explicit save fixture or semantic debug-save recipe, logs and output paths.
   Use read-only local references/copies for required asset packages. Verify
   resolved paths before launching and never use a person's normal save directory.
3. Disable network game interactions, crowdsourced changes, uncontrolled hooks,
   randomizer generation, wall-clock cosmetics and real controller input. Pin
   language, camera/graphics settings, enhancements, frame advance and lag.
   Deliberate mod/enhancement coverage becomes a separate fixture matrix later.
4. Initialize all relevant seeds/clocks **before the first affected draw** and
   before actor initialization. Loading a scene currently reseeds gameplay RNG;
   replacing only a post-load seed misses randomized initialization. Select a
   stable seed for every scene-init ordinal, not elapsed host time.
5. Enter the declared entrance/room/age/time-of-day through a deterministic
   fixture boot entry; await a bounded resource-ready condition independent of
   wall-clock duration. Run a declared setup sequence. Compare the resulting
   semantic initial-state digest against the fixture contract.
6. Set test elapsed time to zero at a documented quiescent step boundary. Do not
   reset only `gameplayFrames`: actor timers, audio, input, camera and global
   phases still need their declared initial values. Record the setup trace.
7. Inject input, run exact fixed steps, emit snapshots and event records, and
   terminate after an exact elapsed-time/condition limit. Write a result manifest
   atomically after completing output; absence of that manifest is a failed run.

Portable Windows builds resolve `Context::GetAppDirectoryPath` to `.` unless
`NON_PORTABLE` is defined (`libultraship/src/ship/Context.cpp:539-584`). `SHIP_HOME`
is only consulted in the Apple/Linux branches there. Thus choose an isolated
working directory on Windows and verify effective paths; do not assume setting
`SHIP_HOME` isolates a Windows run. A future explicit test-root argument is safer
than dependence on build-specific default paths. Keep `TEMP`/`TMP` process-local
inside the workspace if any harness subprocess uses temporary files.

## 3. Input timeline and comparison clock

The simulation clock uses signed/unsigned checked 64-bit quanta of 1/120 second.
Its supported Player step sizes are 6, 2, 1 quanta at 20, 60, 120 Hz respectively;
unrelated world steps retain six quanta. Runtime 30-Hz gameplay is deferred.
Use a rational or integer-nanosecond **input** timestamp so tests can deliberately
place events between simulation boundaries. Never round timestamps to 20-Hz
frames before playback. Identical timeline data is used in every run.

Proposed event fields: `{time_num, time_den, sequence, port, buttons, stick_x,
stick_y, right_stick_x, right_stick_y, gyro_x_bits, gyro_y_bits, connected}`.
Times are seconds since the declared test origin; a stable sequence resolves
equal timestamps. Fixtures declare full pad-state changes, legal axis ranges and
gyro representation. Record hardware-mapped pads after mapping/deadzone/lag for
the normalized-pad replay layer; test device mappings independently.

At step start `t`, consume all input events with timestamp `<= t` that have not
already been consumed; never expose future input. The state drives `[t,t+dt)`;
the resulting snapshot is labeled `t+dt`. An event exactly at a boundary affects
the next interval. For an event between boundaries, the first possible response
is the next simulation boundary. Record both input time and application time.

Process all transitions in order, preserve final held state, and accumulate
press/release edges since the previous sample just as PadMgr does. A press and
release between samples can set both edge masks while leaving the button up.
Multiple taps in one interval cannot be fully represented by one legacy bitmask:
record their ordered event trace, use one edge bit per button for the legacy
consumer, and log this as an explicit input-resolution policy. Never synthesize
extra gameplay steps to replay those taps. Test short pulses separately from
held-input equivalence. Reusing one immutable sampled input for multiple steps
must not reissue edge presses. GUI focus and SDL sampling must not alter a replay.

Pass 2 implements the normalized-pad provider in `PadMgr_HandleRetraceMsg`, before
the hardware call. Every due transition passes through `PadMgr_ProcessInputs`,
preserving ordered edge accumulation rather than overwriting `OSContPad` once.
No libultraship submodule change was required. Section 0 defines the current
input limits; gyro, multiport corpus coverage and higher-rate playback are future work.

All supported rates share authoritative endpoints every **6 quanta = 50 ms**.
Use these for cross-rate field comparisons, every Player step for same-rate
tests, and timestamped contacts for reconciliation with world-20. Include both
legacy-aligned and intermediate input edges to prove responsive Player behavior.
No 30-Hz gameplay fixtures, nonlegacy comparison boundaries or jitter gates are
required. The standalone helper oracle retains cheap s=2/3 adversarial coverage.

Keep separate simulation tick, legacy cadence/epoch, world-active time,
menu/cutscene clocks, host elapsed time and presentation frame IDs. Pausing must
not advance frozen world deadlines, and the runner must not hang waiting for a
world-time limit during a menu pause. Bound total engine steps and host duration
independently. Test both controller time and world-active time in pause fixtures.

## 4. RNG, audio and drawing are prerequisites

The initial harness must report its determinism envelope rather than promise
that one seed makes all of Shipwright deterministic.

| Domain | Evidence | Required test policy |
|---|---|---|
| Gameplay LCG | `code_800FD970.c:12-40`, `z_play.c:521` | Fixed seed at the actual scene reseed seam; retain generator arithmetic and draw ordering at 20 Hz. Record state/count and caller/site identity without consuming a draw. |
| Explicit per-object LCG | `code_800FD970.c:47-81` | Capture every state used by the fixture; global seed alone does not set caller-owned RNGs. |
| Audio clocks/RNG | `code_800E4FE0.c:71`, `:850`; `audio_seqplayer.c:1363` | Audio RNG mixes `osGetCount`, task count and function-local state. Supply a deterministic test clock/initial state and deterministic audio task schedule; preserve call ordering. |
| Audio affects gameplay | `code_800EC960.c:2432` | Ocarina memory-game note generation calls `Audio_NextRandom`. Muting sound is not proof that audio can be skipped or omitted from all authoritative tests. |
| Host-buffer feedback | `OTRGlobals.cpp:1054-1073` | Audio task sample sizes vary with host buffer occupancy; define a deterministic sink/sample schedule for test mode before requiring audio-state equality. Trace queued sound/sequence/ocarina events independently of PCM/device output. |
| C/C++ enhancement RNG | `OTRGlobals.cpp:1579-1587`; `ShipUtils.cpp:125-148` | Pin time and `srand` for covered code. `ShipUtils::RandInit` sets state, but default `next32` can lazily reseed from `random_device` if `default_init` remains false: a seed call alone is not a validated default-stream reset. |
| Draw-side RNG and mutation | `ovl_En_Firefly/z_en_firefly.c:740-770`; `ovl_Boss_Goma/z_boss_goma.c:1987`, `:2104`, `:2134` | Limb callbacks consume gameplay RNG, update focus/collider state and spawn effects. Preserve CPU pose and side effects until intentionally separated and regression-tested. |
| UI draw-side time | `z_message_PAL.c:1599`; `z_parameter.c:6052` | Message and HUD draw paths update timers/state. A no-draw run is not currently equivalent to an ordinary update. |

Paths abbreviated in this table are under `soh/src/code`,
`soh/src/overlays/actors`, or `soh/soh` as identified by their filenames.

First prove repeated **20-Hz** runs with identical render/audio settings; then
prove identical 20-Hz authoritative traces across interpolation/presentation
settings. Initially use a small ordinary graphical window with full CPU game
draw semantics. A null GPU sink or hidden/minimal window is a later experiment:
verify the graphics backend actually supports it and compare traces against the
ordinary renderer. There is no evidenced existing headless switch.

Neither rendering every new simulation tick nor retaining old draw cadence is
automatically correct when draw performs gameplay work. Instrument dependencies,
move authoritative pose/collider work to a declared update phase, preserve
compatibility ordering, and classify residual cosmetic cadence/RNG questions.
Changing all random streams to per-actor generators would alter 20-Hz behavior;
do not use that as a quick determinism repair.

For random opportunities, preserving `p(dt)=1-(1-p20)^(20*dt)` preserves no-event
survival probability, **not** seeded trajectories or random draw order. Keep
legacy-cadence streams for literal compatibility tests; separately validate any
approved hazard model using fixed seed ensembles and predeclared distribution
tests. A single divergent random trajectory is neither automatic failure nor
automatic acceptance. Report the first draw-count/site divergence and the
affected gameplay outcome. RNG-consuming render variation remains a blocker to
claiming presentation-independent simulation.

## 5. Snapshot and trace contracts

Snapshots are **diagnostic serialization**, not automatically restorable saves.
Use an explicitly versioned schema with field names, fixed-width values,
canonical byte order, fixed actor order and no raw addresses/padding. Every
manifest includes source and executable hashes, submodule hashes, fixture/input
hashes, archive identity (hash/size only), compile flags, rate, render cadence,
audio policy, CVar/config digest, seeds and snapshot phase.

Give actors stable IDs assigned at spawn: scene epoch + monotonically increasing
spawn ordinal, plus actor type/params for diagnostics. Record parent/child IDs,
spawn reason and deterministic update/list order. Never sort by pointers or
silently match actors by nearest position after divergence. Actor list ordering
is itself part of the evidence. Map function/action pointers to explicit symbolic
IDs; if a state lacks a serializer, mark coverage incomplete rather than hashing
its address. Scene/static/dynamic collision identities use resource keys,
polygon indices and actor IDs, not pointer values.

Minimum snapshot domains:

| Domain | Fields |
|---|---|
| Clock/world | Exact elapsed quanta, tick, relevant legacy counters/phases, scene/room/entrance, transition, pause/menu/message/cutscene state, world time, switch/chest/event flags and state of deferred queues. |
| Player | World/previous position, velocity/speed/gravity, yaw/shape rotation, action/state flags, health/magic/ammo, targeting IDs, invulnerability/cooldown deadlines, grounded/wall/ceiling/water flags, floor polygon and moving-platform ID. |
| Actor | Stable ID/type/params/category/list order, action ID, position/velocity/rotation, animation, health, timers and callsite-specific state; explicit coverage list per actor family. |
| Animation | Resource ID, previous/current frame, speed, looping direction, morph weight/time, root motion, and emitted marker events. |
| Camera | Camera ID/mode/state, at/eye/up/FOV, smoothing state and target IDs. Camera differences can change culling and actor scheduling; do not automatically dismiss them as visual. |
| RNG/audio | Audited stream states/counters, site sequence, deterministic audio task phase, queued sound/sequence/ocarina events. Hardware buffer depth/PCM are separate diagnostics. |
| Input | Original event IDs/timestamps, applied held/pressed/released values, axes, consumed sequence range, connection state and input sampling phase. |

Initially capture one snapshot after the **complete legacy frame transaction**,
including gameplay-affecting draw work, at a fixed pre/post counter-increment
position. Optional checkpoints before/after actor update and pose/draw identify
the source of divergence. Phase 1 must name the actual C/C++ call sites and prove
that render interpolation does not execute the snapshot hook a second time.
After pose separation, migrate the schema boundary explicitly and regenerate
baselines only through reviewed schema/fixture updates.

Use a versioned canonical binary encoding for hashes, or a canonical JSON format
with ordered keys/arrays and floating values encoded by IEEE bit strings. Emit
readable decimal values alongside the bits. Use SHA-256 per domain and whole
snapshot; hashes detect a change, field-level diffs explain it. Reject non-finite
authoritative values. Do not mask NaNs, coerce negative zero or quantize floats in
the strict hash unless that normalization is an explicit field contract.
Cross-rate tolerance comparison is separate from strict hashing.

Proposed JSONL event fields:

```json
{"schema":1,"time_q":12,"tick":3,"phase":"collision","sequence":71,"actor":"scene0:spawn4","kind":"floor-contact","other":"scene0:spawn2","resource":"scene-floor","polygon":17,"scheduled_due_q":null,"input_sequence":6,"site":"Player.ResolveFloor"}
```

Add transition old/new action, collision candidates/results/normal/TOI or
bracket, damage attacker/victim/amount, timer arm/due/dispatch, animation marker,
RNG stream/site/draw/result, moving-platform delta and scene-load begin/end.
Preserve sequence ordering within equal timestamps. Trace all steps near the
first mismatch with a bounded ring buffer; avoid unbounded per-frame asset dumps.
Never place copyrighted asset payloads in committed fixtures or traces.

## 6. Comparator and classification

Run a same-rate repeatability gate before comparing rates. A flaky 20-vs-20
trace is test nondeterminism until investigated; it is not evidence of a temporal
conversion bug. Compare original 20-Hz code plus minimal deterministic test seams
with the candidate's compatibility path using the same seams and toolchain.
Test seams must be disabled by default; show the untouched default baseline still
builds/launches. Original upstream cannot be retroactively called deterministic
merely because a seed/clock-controlled reference variant is deterministic.

| Comparison | Acceptance |
|---|---|
| Reference 20 vs candidate 20 | Exact integer/bit/float-bit state and event sequence equality within audited coverage; identical RNG state/draw ordering. No float tolerance excuses a changed legacy operation order. |
| Repeat candidate at one rate | Exact audited domain hashes and event order. Repeating at a different wall-clock speed must not change the trace. |
| Same rate, different render cadence | Exact authoritative state and event sequence; visual output may differ. Preserve deterministic CPU pose work. |
| Pure mathematical primitives | Exact rational schedule/deadline/linear/affine results; explicit float error bounds for decay/smoothing, then production C/C++ float tests with the actual compiler. |
| Cross-rate continuous fields | Compare at common 50-ms boundaries using per-field `abs_error <= abs_tol + rel_tol*max(abs(a),abs(b))`; report maximum/RMS drift and first violation. Angles use wrap-aware distance. |
| Discrete outcomes | Inventory, damage amount, quest flags, spawn counts, transitions and animation event ordering remain exact unless a specific documented resolution/ambiguity exception applies. |
| Timed events | Compare exact intended deadlines and actual dispatch separately. Same absolute deadline must survive conversion; dispatch delay is bounded by the owning step/cadence and declared phase. |

Do **not** invent one permissive world-position epsilon. Each fixture sets
tolerances from primitive float error bounds and geometric/semantic contracts
before inspecting the candidate result. For initial isolated linear/ballistic
fixtures, measure compiler-specific rounding against analytic/reference answers,
document the bound and duration, and reject drift that exceeds it. Never widen
all tolerances until an actor passes. Keep tolerances versioned with a rationale.

For a monotone continuous threshold with the same starting state, finer sampling
can shift detection within the old bracketing interval; event phase/order can add
a documented dispatch step. A universal `<=50ms` allowance is invalid for
nonmonotone thresholds, different trajectories, repeated contacts or nonlinear
state transitions. Compare crossing brackets and causes before assigning class.

Every mismatch must enter one of these records:

1. **Class 1, mathematical conversion bug:** wrong deadline, linearized damping,
   duplicate animation event, lost input edge, dropped debt, wrong order/units,
   changed 20-Hz behavior. Fix and add a focused fixture.
2. **Class 2, expected resolution consequence:** finer sampling legitimately
   detects a ledge/collision/condition earlier, supported by a trace and approved
   mathematical semantics. Preserve evidence and a narrow expected range; do
   not reintroduce 20-Hz stepping to eliminate it.
3. **Class 3, semantic/design ambiguity:** competing valid extensions such as
   collision opportunity balance, RNG coupling, multi-tap coalescing or pose
   cadence. Document options/default/impact in `KNOWN_DIVERGENCES.md`; continue
   unrelated conversion. A gameplay-affecting undecided case cannot silently
   become a golden result.

Classify missing assets, driver/window failure, compiler failure, timeout,
permission error and nondeterministic test setup separately as infrastructure
failures. Never label them Class 1 gameplay regressions without supporting data.

## 7. Corpus and autonomous workflow

Start small and earn coverage in this order:

1. Clock/deadline/edge unit tests: supported rates, optional s=2/3 mathematical adversary, long runs,
   pause/freeze/debt, zero/negative/sentinel timers and strict legacy dispatch.
2. Deterministic 20-Hz idle/flat movement fixture; then repeat and render-cadence
   matrices with an enemy/particle to expose draw-side RNG.
3. Isolated motion/turning/damping/animation/ballistics; input pulses, held attack,
   targeting/camera, morphs and animation marker crossings.
4. Floor/wall/ceiling collision, slopes, ledges, moving platforms, swimming,
   climbing, horse, hookshot, bombs/projectiles, doors and scene transitions.
5. Damage/invulnerability, AI opportunity rates, enemy/boss state loops, NPC and
   dialogue/cutscene time, pause/menu transitions, minigames including ocarina.
6. Save/reload/restart sequences, long sessions, randomized fixed-seed input
   fuzzing constrained to reachable scenarios, and structured input minimization.

Each conversion-ledger entry names its fixtures and trace fields. Claiming an
actor converted requires the shared primitive tests, strict 20-Hz compatibility,
repeatability at each supported rate, cross-rate contract and presentation
independence within that entry's coverage. A passing library unit test cannot
stand in for a gameplay fixture. Initial unconverted-rate runs may be expected
to diverge; mark coverage incomplete, not supported.

Multi-rate workflow (implemented for the bounded Pass 4B Player profile):

```text
verify manifests -> build candidate -> unit tests
 -> reference20 three times -> candidate20 three times -> strict comparison
 -> candidate60 Player three times -> candidate120 Player three times
 -> compare common times, events, temporal contracts
 -> render-cadence variants -> classify first divergence
 -> write result.json + readable diff + bounded event context
```

`scripts/native-simulation/run_corpus.py` provides the canonical entry point and
the internal fixture Player-rate selector described above. Wider gameplay profiles
remain future work. Its process lifecycle contract is: give each process a host timeout,
exact simulation limit and captured exit code; preserve failed run artifacts;
cancel only processes it created. Hash current inputs/config so resuming never
mistakes stale output for a fresh result. Proposed exit statuses distinguish
pass, regression, infrastructure failure and unresolved semantic exception.

The agent loop is: claim bounded subsystem -> inspect its ledger/semantics ->
patch -> compile -> focused fixtures plus required compatibility gates -> inspect
first divergence -> classify/fix -> rerun affected gates -> update ledger and
divergence records -> atomic commit. Never automatically bless new goldens,
delete failing evidence, broaden tolerances, skip admitted Player coverage or keep rerunning a known
permission error. Bisect/minimize the input sequence after deterministic replay
is established. Keep human experiential acceptance a separate late phase.

## 8. Commands that exist now

The dependency-free oracle uses `fractions.Fraction`, `math` and `unittest`.
From the repository root on Windows:

```powershell
python -B -m unittest discover -s scripts/native-simulation -p test_semantic_oracle.py -v
```

The original math checkpoint used Python 3.14.2 and passed **22 tests**. The Pass 2
Python 3.12 suite passed **60 tests: 29 runner, 22 math and 9 acceptance checks**
using the full discovery command in section 0. `-B` avoids bytecode cache artifacts. The
math tests create no temporary files and need no ROM, extraction,
graphics context or external Python packages. They verify rational scheduling,
causal timestamp dispatch, adversarial s=2/3 deadline jitter without drift (math only), common time
boundaries, linear movement, the constant-acceleration fractional legacy map,
exponential decay, stationary-target smoothing and hazard survival. They also
demonstrate that naively scaled semi-implicit Euler misses canonical endpoints.

The affine oracle uses `s=20/r`, `v'=v+s*a`,
`x'=x+c*(s*v+a*s*(s+1)/2)` for **constant** acceleration/coefficient; `c=1` and
the legacy actor coefficient `c=3/2` are covered. It does not approve using that
formula across clamps, collision, nonlinear forces or state transitions. The
20-Hz reference executes its legacy algebraic branch, but Python exact-rational
results and coefficient bit identity do not prove the actual game's C/C++
float operation order or behavior.

Existing optional libultraship unit-test route, **source-supported but not run by
this document's author** (use the baseline's generator/options/environment):

```powershell
cmake -S . -B build/native-simulation-tests -DLUS_BUILD_TESTS=ON
cmake --build build/native-simulation-tests --config Release --target lus_tests
ctest --test-dir build/native-simulation-tests/libultraship/tests -C Release --output-on-failure
```

GoogleTest is fetched at version `v1.16.0`. Verify CTest discovery and actual build
directory layout; if necessary run the built `lus_tests.exe` directly. These
commands may require the same dependency/toolchain setup as the baseline and are
not a claim that gameplay, headless execution, or deterministic audio passed.
Any Python harness using pytest must set `--basetemp` inside the repository;
independent tempfile users additionally receive process-local `TEMP`/`TMP`.
# Focused aim/swimming follow-up (2026-10-16)

One run per new case: `aim-bow-20`, `aim-bow-120`, `aim-slingshot-120`,
`swim-current-20`, `swim-current-120`, plus existing `next-frame-motion-120`.
All passed after the retained observer/camera failures described in
WORLD_INTERACTIONS.md. New fixtures live under `fixtures/player-high-rate/`.
Native animation queue checks:53 passed. No matrix, repetition campaign or
full successful substep trace. Aim receipts assert first-step aim and prepared
camera response; equal500ms bow angular travel is recorded in
`build/aim-swim-04/aim-comparison.json`. Swimming metrics/limits are in
`build/swim-01/comparison-summary.json`. Human motion acceptance is separate.
# Adult spin follow-up (2026-10-16)

`spin-charge-{20,120}` and `spin-early-{20,120}` use event-only charge/action
receipts. The early fixtures assert an actual spin below the magical threshold.
Comparison additionally checks unchanged magic, release atq108, equal18-quanta
wind-up and charge-stage timing within one world tick. Final results and retained
observer/setup errors: WORLD_INTERACTIONS.md, `build/spin-charge-04/timing-comparison.json`.
Only affected120 cases repeated after the wind-up correction; no broad campaign.
# Spin release leading-edge regression (2026-10-16)

`spin-too-early-{20,120}` must cancel a700ms hold; `spin-boundary-{20,120}`
must accept708.33ms. `expect_spin` checks rejection as well as acceptance;
`spin_release_q` checks the actual action's execution opportunity, including
same-step q97 at120. Both pairs, interior release120 and full charge120 pass
in `build/spin-boundary-02`. The paired pre-fix failure in `spin-boundary-01`
is retained. These complement the prior interior-window tests, which alone
were insufficient to qualify minimum hold timing.

### Epona mount offer (2026-10-16)
Retain the BG-produced mount offer for the current world transaction only; canonical producer/reset slots remain unchanged. One run each of horse-mount-120, horse-mount-20 and horse-carrot-120 passed in build/mount-offer-01. The 120-Hz fixture asserts mount acceptance on the exact intermediate A step (q61). Prior mounted-start fixtures did not cover mounting. No horse cadence change.

### First-person aiming presentation (2026-10-17)
The candidate fix records first-person model matrices during the existing draw and rebases their interpolated presentation from the interpolated camera onto the current prepared Player camera. Gameplay pose, aim sensitivity and input cadence are unchanged. Matrix references are cleared at the next draw recording. Build succeeded; bow120, slingshot120 and bow20 passed once each in build/aim-hands-01 using compact output. These fixtures check aiming behavior, not visible hand smoothness; human motion acceptance remains pending.

### Dialogue closure and stationary aim endpoint (2026-10-17)
A reported Player120 no-empty-bottle message reopened after dismissal. Source
inspection found that Player_Action_Talk could leave TEXT_STATE_CLOSING on an
intermediate step while its world-produced automatic offer was still retained.
Closing now releases the talk action only at the ordinary world opportunity;
intermediate input also honors the original post-textbox A/B/C-Up cooldown.
No world producer or message timer runs at Player cadence. The focused
`talk-close-120` fixture injects a normal textbox close with an automatic offer,
requires intermediate talk ownership to remain intact, and requires no open
message at completion. This is a handoff regression check, not a complete Poe quest test.

The remaining stationary aiming tremor exposed a candidate precision issue:
first-person rebasing used a floating camera on interpolated frames but decoded
16.16 camera data at the empty-map endpoint. The view recorder now retains the
original floating camera for that same transaction; it is invalidated at the
next recording. The direct first-person-view check compares identical stationary
endpoints and includes the old quantized path as a sensitivity control. Gameplay
pose and aim input are unchanged. Validation results and visual acceptance pending.

Validation completed 2026-10-19: build exit0; first-person endpoint test exit0 (including quantization sensitivity control); talk-close-120 passed with five closing substeps and no reopen; aim-bow-120 and aim-bow-20 passed once each. Compact receipts: build/aim-talk-final-01. Retained initial observer failure: build/talk-close-01 (animation-hold expectation corrected, gameplay not changed to satisfy it). Executable SHA256 c036bd18ad59a94cbd6110bcb0674bd3d0b8a61a920215c4c0d5bce49d454462. Actual Poe interaction and residual hand tremor await human confirmation.

### First-person motion follow-up (2026-10-19)
Human acceptance: dialogue is fixed. Human rejection: the prior hand rebase and
precision adjustment did not fix tremor; idle breathing shakes subtly and aim
movement shakes severely. Prior passing endpoint/aim-speed checks did not prove
motion quality. Those receipts remain historical failures of visual acceptance.

The replacement captures each first-person limb matrix in the world draw's
camera space, interpolates those local endpoints, then transforms the result
through the inverse current responsive camera. It no longer multiplies separately
interpolated world-model and camera matrices. Previous data contains only value
matrices, never previous frame-arena pointers. Owner, weapon profile, matrix
count and camera-cut epoch must match to blend; a missing first-person draw
breaks continuity. Canonical20 is untouched; animation and input gameplay are
unchanged. Focused bow/slingshot runs now check displayed camera-space origin
and orientation probes online, emitting aggregate counts/error only. The direct
helper check covers changing camera transforms plus local breathing movement at
all six subframes. Visual acceptance of this replacement is pending.

Camera-space replacement validation: build and direct helper check passed. One run each bow120, slingshot120, bow20 passed (build/aim-local-01). Each high-rate run checked 4,218 displayed matrices over 222 rendered frames, 216 with local interpolation; maximum view-space probe error was 0.000367 world units (bow) and 0.000185 (slingshot). These are mathematical presentation checks, not human visual acceptance. Build SHA256 55f842ada1c19293fdb8d921332a19ab9d2dad12a5f9b8e10e121a0471a93942. No native crash. Dialogue fix remains human accepted.

### Held arrow presentation (2026-10-19)
Human accepted first-person hand/bow motion. The remaining held arrow lag is a
separate EnArrow draw still using world interpolation. The held arrow skeleton
now records a separate camera-space attachment stream only when parent and
Player heldActor agree and that Player recorded first-person hands this frame.
It uses the same presentation alpha/current camera as the bow. Attachment
appearance/disappearance cannot invalidate hand interpolation; release returns
the arrow to its ordinary world draw. Arrow update, collision and release
semantics are unchanged. Previous attachment transforms are values only and
match actor identity; frame-arena pointers remain confined to the current draw.
Focused aim-bow-release-120 requires attached matrices to be observed and then
absent after release. Direct helper checks cover bow/arrow relative motion and
attachment removal. Validation and human acceptance pending.

Held-arrow validation: build and direct hand/arrow helper passed; aim-bow-release-120, aim-slingshot-120 and aim-bow-20 each passed once in build/aim-arrow-01. Bow test observed 198 attachment matrix checks, zero remaining at completion after release, and maximum view-space probe error 0.000367. Source build warning was an explicit size conversion in diagnostics, corrected; no native crash. SHA256 625659423a25e8351daecf654054bb9169ba3c903b3fc1d605f5a2002495f808. Human visual acceptance pending.


## Player/world collision boundaries (2026-12-03)

Base `508bc1fd2b90ae51d5733da6e34d7bb899aad717`. The Release build used unchanged
libultraship `5ad2ca80a138df8bcded4edde0b674fd39663a34` and Torch
`2ab12fe9660aec04e02ee89fe81baed304a1a1d6`. Built with
`baseline.py build --jobs 4` and ran focused `run_corpus.py run` fixtures.
Evidence roots below are under `build/`.

| Check | Result |
| --- | --- |
| Small chest at 20 and 120 | `collision-qa-20261203-cases`. 28 and 176 wall samples and zero chest-floor samples. The old 120 path had zero wall samples and 14 chest-floor samples in `collision-qa-20261203-before120`. The old 20 geometry check passed internally. Its copied gameplay-tick assertion still expected the reward fixture length. |
| Authored Deku Baba at 20 and 120 | `collision-qa-20261203-baba-contact`. Each observed five attack registration opportunities and health dropping from 224 to 184. Early approaches missed the attack even at 20 and exited gracefully. The final fixture steers toward the real enemy using ordinary controller input. |
| Dynamic lift and Stalfos shield release at 120 | Both passed in `collision-qa-20261203-guided`. |
| Authored Deku Tree floor web at 20 and 120 | The real web set switch 5 and Link dropped to Y -940 at both rates. Evidence is `collision-qa-20261203-web-settled` (20) and `collision-qa-20261203-web-impact` (120). The 110-tick 120 trial recorded the same web outcome before failing the idle animation verifier at tick 93. The focused fixture ends at tick 90 after crossing the web. The later animation mismatch remains open. |

The floor-web executable SHA256 was
`49c51be6faea188ff88652cf6b46da1c3ed7f73371826776eef492cd95264081`.
Successful checks used compact receipts. Failures retain their inputs and bounded
evidence. The floor-web discrepancy investigation kept one explicit 7.6 MB snapshot
file. No broad matrix, human playthrough, or Bongo drum encounter was run.

## Right-stick C buttons (2026-12-03)

Physical SDL right-stick axes mapped to C buttons use the greater of the port's
right-stick deadzone and the C-button activation threshold. The threshold
defaults to 45 percent and is adjustable from the gear on the affected mapping.
Each press still takes effect on the first sample past the threshold. The
control applies at all Player rates. Keyboard, direct gamepad button and other
axis bindings use their existing paths.

Release built with libultraship `c53be97a8ea4fc7e941f8cdc99ddeb9dabe88ed6`.
Executable SHA256 `741a985563847acf878a2b35ce592962837ebdbf9d97d50b90e6595ad63b32cc`.
Ordinary startup passed with one game window, one scene initialization and exit 0
in `build/collision-qa-20261203-controller-startup`. The playthrough launcher
resolved this exact executable with the existing asset set. Physical stick
snapback remains a controller playtest.

## Deku Tree epilogue, landing recovery, platform and stick (2026-12-03)

The two authored epilogue fixtures reach script frame 119 and show dialogue at
141 measured world boundaries. All 241 common checkpoint hashes and the three
animation transitions match between Player20 and Player120. The 110-tick
Player120 floor-web replay passes after correcting the verifier's expectation
on the update that releases the authored landing hold.
See `build/recent-reports-deku`.

The Player120 burn and expiry fixture and the Fire Temple lift fixture pass.
See `build/recent-reports-control`. The reported rider and flame motion still
need visual verification.

## DirectX 11 pixel-perfect scaling (2026-12-03)

The DirectX 11 game image uses point sampling in N64 mode and with integer
scaling enabled. The ImGui render state is restored immediately after the game
image so the menu keeps its own filtering. Supersampled downsampling and
independent output resolution are still open.

Release executable SHA256
`8825034ddb94c3468fd2d37707f283ce69970be923795ffc92d678c0dbb0be84`.
The N64 preset startup smoke reached one title scene and exited normally in
`build/recent-reports-n64-startup-22s`. The initial ten-second observation ended
during startup with a normal process exit and no scene receipt. The launcher
resolves this executable and its current assets and saves.

## DirectX 11 sharp bilinear output (2026-12-03)

Output Sharpness in Settings > Graphics uses the manual prescale mode from
[Themaister's RetroArch shader](https://github.com/libretro/glsl-shaders/blob/master/interpolation/shaders/sharp-bilinear.glsl).
The slider uses the upstream range 1 through 10 with default 4. The shader
runs when the game framebuffer is drawn into the window. It uses a linear
sampler for that image and its own pixel shader constant slot. Texture Filter
still controls the game's texture sampling. The menu uses its ordinary shader.

The embedded HLSL compiled as ps_4_0 with the installed DirectX compiler.
The 240p preset at sharpness 7 reached the DirectX 11 title scene and exited
normally in `build/dx11-sharp-bilinear-smoke`. The launcher's executable SHA256
is `1ac5acf5bc6d73fe2a211d39d9708643a2f1822861ddda8da61588004459916e`.
No visual comparison of the slider endpoints was performed.

## Independent resolution and supersampling (2026-12-07)

Output Resolution in Settings > Graphics sets the size of the game image
before Sharp Bilinear scales it to the window. Match internal resolution is
the default. Fixed output preserves the internal aspect ratio and uses a
DirectX 11 compute shader on feature level 11 hardware. The shader averages
covered source pixels, including partial coverage at fractional ratios.
It operates on the resolved game color texture when MSAA is active.
Integer scaling and its settings use the output dimensions.

Direct3D pixel readback passed for the 4x4 to 2x2 checkerboard and the
fractional 3x3 to 2x2 gradient. Both in-game startup checks reached the title
scene and exited normally. The UHD run requested 2x MSAA and reported a
3840x2160 source and a 427x240 output. The window-sized internal run reported
a 640x480 source and a 320x240 output. See `build/independent-output-uhd`
and `build/independent-output-window`. Release executable SHA256
`b7c4da4b80ca6890786a79214523f9c08629d79630d24acd3d86b3b6b1a2b9b9`.

### Enemy and item contacts (2026-12-09)

Rechecked the authored Deku Baba lunge, Stalfos block release and counter,
Kokiri Boomerang flight and normal arrow switch at Player120 in
`build/combat-items-20261209-regression`. The corrected Baba fixture places
Link after the dungeon introduction ends. The earlier bounded exit 2 for
scripted Player cutscene admission is in `build/combat-items-20261209-baseline`.

The arrow observer follows the released projectile to a real ObjSwitch actor
spawned for the replay. Every passing case expends one arrow, detaches at world
tick 32 and latches on its only eye hit at tick 34. A normal arrow costs zero
magic, Fire and Ice cost four, and Light costs eight. Fire matches at Player20
and Player120. Ice and Light were checked at Player120. Receipts are in
`build/combat-items-20261209-extended`. Enemy-specific elemental effects and
cancellation were outside this check.

The authored Gohma is staged in her normal floor-stun action. The replay sends
one ordinary Kokiri Sword input and observes the live eye collider response.
Gohma loses one HP in one actor update at both rates, at world tick 7 for
Player20 and tick 5 for Player120. This measures contact during that opening.
Receipts are in `build/combat-items-20261209-boss-switch`. Full boss
progression, stun entry and death are open.

The replay uses the authored rusty switch in Fire Temple room 17. Pressing the
assigned C button to equip the hammer and pressing it again to strike sets
switch 9 on its one collision update. The latch occurs at world tick 29 for
Player20 and tick 27 for Player120. The prior replay pressed B after equipping
and had no hammer contact. That failure remains in
`build/combat-items-20261209-boss-switch`. Passing runs are in
`build/combat-items-20261209-hammer-control`.

These checks change the fixture setup and observers. Production gameplay
logic is unchanged. Build used `baseline.py build --jobs 4` with MSBuild
17.14.51 and the existing dependency pins `libultraship 8209f34b` and
`torch 2ab12fe9`. The initial baseline executable SHA-256 is
`799319f76ed84612aeeb73c5e64cd0eaa235d5aea3033d0237015c33f3798c48`.
The arrow, Gohma and hammer executable SHA-256 is
`0b785ef81ed2d37b14431b8c6ed4630f2fbcf1b5555a215085dab5c91a315602`.
Archive and executable identities are in the corpus receipts.
The replay runner and storage tests passed 40 tests and 277 subtests.

After giving the debug save a valid Deku Nut capacity, one nut at either
rate costs one ammo, hits on world tick 10, and stuns the Baba starting at
tick 14 for 60 world updates without damage. The earlier fixture exercised the
same contact but clamped the debug inventory to zero because it had no
capacity upgrade. That graceful failure remains in the extended receipts.
The corrected Baba lunge check at Player20 also passes. In the paired lunge
runs Link reaches 152 HP from 224 and the enemy registers nine attack updates
at each rate. The startup-idle fixture passes. Final receipts are in
`build/combat-items-20261209-final`, executable SHA-256
`da96c942bbdedb111e4c1423909315f0f1379c488a3632149a1073b600350dac`.

This pass recorded 18 passing runs across 17 distinct cases. The normal arrow
ran both before and after the observer change. No full successful snapshot or
trace dumps were generated. Retained evidence occupies about 160 MB including
test asset copies, and includes all three graceful setup or fixture failures.
Human gameplay was outside this pass.

### Shield projectiles, Hookshot and child spin (2026-12-09)

The Sacred Forest Meadow replay spawns the normal Deku Scrub projectile in
front of a child with the Deku Shield. The shield collider bounces the enemy
projectile once and its world update transfers ownership to the Player.
The nut travels away and Link keeps his starting health at both rates.

Fire Temple room 15 supplies its original torch stand. Ordinary C-item
input releases the Hookshot on world tick 28. The unchanged torch collider
takes contact on tick 33, followed by pull and return on tick 38 at both
rates. At Player120 the replay records 29 one-quantum pull samples. The
latched-to-return horizontal displacement is approximately 114.51 units
at Player20 and 112.50 at Player120. Both satisfy the original pull and
return outcome. The target is stationary. Neither the latch nor the
movement is injected. Receipts are in `build/ranged-progression-20261209`.

The child spin replay enters the release at q108 at both rates with charge
approximately 0.14 and no magic cost. This measures the standing early
release, without exercising quick spin or zero-magic equipment.
Receipts are in `build/ranged-variants-20261209`.

Build used `baseline.py build --jobs 4` with MSBuild 17.14.51,
`libultraship 8209f34b` and `torch 2ab12fe9`. Executable SHA-256
`1ed0ed1b6a93822c41b060ad1b1fd6f6c0c93f4b854355edf2077a063e2fca0e`.
Asset identities are in the corpus receipts.

At the same torch, Longshot at Player120 has the same flight, latch, return
and pull-sample receipts as Hookshot. The two earlier placements nearer the
wall did not line up the shot and exited gracefully. Their evidence remains in
`build/ranged-variants-20261209` and `build/ranged-gallery-20261209-adjusted`.
The passing run is in `build/longshot-torch-20261209`. Longer range is open.

The Market gallery replay pays the normal 20-rupee fee and confirms the
instructions through regular controller edges. The NPC and target actors own
all six rounds. The run lets the targets pass and dismisses the normal result.
Initial schedule failures before completing the run are retained in
`build/ranged-progression-20261209` and `build/gallery-progression-20261209-corrected`.
The full Original20 run recorded six rounds, 688 active world updates, zero
hits, and the exit.

The first full Player120 run raised a replay assertion after its result
dialogue opened and closed. The results actor kept Link frozen from the last
high-rate sample at tick 1082 until high-rate work resumed at tick 1185.
Legacy world poses advanced the serial by 103 across that interval. The
verifier had compared those samples as consecutive steps. It now brackets
pose serials on each high-rate step, requires the expected begin/end pair,
and checks animation and position deltas between adjacent samples. The
original failure ring is retained in `build/gallery-progression-20261209-full`.

Both final gallery runs complete six rounds in 688 active world updates and
spend 20 rupees once. Player120 checks 7,488 poses over 7,488 high-rate steps,
records one observation gap and commits 984 high-rate steps after results.
The focused Hookshot and ReDead regressions pass with the same verifier.
Receipts are in `build/gallery-resume-20261209`, executable SHA-256
`8310315649059d1ddb3609f75147e23ecfd5b670af422149e9918314fd1d96aa`.
The cleanup manifests remove three redundant successful input streams and
retain the gallery input log and failure rings. No full successful traces or
manual playthrough were run. The checks and verifier changes leave runtime
gameplay code untouched. Scored gallery shots, prizes and fishing progression
remain open.

### Market Shooting Gallery scored run (2026-12-10)

The Market replay pays the regular fee, readies the weapon with B, aims over
the raised lip and lands one Deku Seed on the first green target. It checks
the actual target collider, one debit from the gallery ammo counter, one
score and one lit marker. After six rounds it declines the operator's
retry offer and dismisses the response. The Player120 observer requires
high-rate steps after control returns and continues to validate per-step
pose counts across the results pause.

Setup trials under `build/gallery-scored-20261210*` preserve the first
weapon-ready input, the seed intercepted by the lip, the mistaken Yes
selection on the retry prompt and the false control-coverage demand from
a non-boundary button release that retained menu stick deflection. The
final fixture uses explicit No selection and world-boundary releases for
that held menu stick. The 120 Hz release used to shoot still occurs between
world boundaries. These were graceful replay failures. Runtime gameplay
code is unchanged.

Both final runs pass with physical flight starting at world tick 467,
contact and score on tick 472, one ammo spent, one marker lit, 20 rupees
spent and six completed rounds. Each records 637 active world updates.
The Player120 run validates 7,578 poses over 7,578 high-rate steps, one
observation gap and 168 high-rate steps after the results. The final
corpus is `build/gallery-scored-20261210-final`. Its cleanup manifest
retains the representative 120 Hz input log and finds no redundant
successful JSONL. All failure rings were retained. No human playthrough
or prize award was exercised.

Build used `baseline.py build --jobs 4` with MSBuild 17.14.51, the
existing `libultraship 8209f34b` and `torch 2ab12fe9` pins and the
existing local archives. Executable SHA-256
`5dd8469c1da1b982e4a84fb65e59bee2ccc91e03e924b442645dfc6d9410444a`.
Archive identities are in the corpus receipts.

### Paid fishing and Fire Temple boss approach (2026-12-10)

Run `pond-fishing-session-20.json` and `pond-fishing-session-120.json`
once each from `scripts/native-simulation/fixtures/player-world`. The
replay uses world-sampled A edges for the owner’s authored instructions,
then ordinary pad movement, B to cast and A+R to reel. The controller
reads the instruction states and sends pad input. The pond owns the fee,
rod, lure and line.

Both paid sessions spend 20 rupees, cast at world tick 981 and enter water
at tick 1018. The lure is retrieved at world tick 1142 for Original20 and
1144 for Player120. The runs observe 95 and 97 ordinary fast-reel
increments of 1.5 segments, respectively, and both see six near-shore
increments of 3.5. The larger increment includes the original two-segment
shoreline adjustment. Player120 observes 1,922 high-rate steps with the
rod in hand. This covers reaching water and retrieving the unhooked lure.
Hooking, fighting, landing and weighing a fish remain open.

The passing fishing case receipts are in `build/pond-boss-20261210-verified`.
That campaign stops on the separate boss scene-transition assertion.
Earlier fixture failures preserve missed counter placement, unfinished
instructions and the overstrict shoreline assertion. The fishing
executable SHA-256 is
`4cc441c6b86febed6a8f4a4d310a5d655a709c6441155d8921e950929297c97f`.

Run `fire-temple-boss-shutter-20.json` and
`fire-temple-boss-shutter-120.json` from the same fixture directory.
The fixture stages Link after Darunia’s introduction with the Goron Tunic
equipped. It observes the authored boss shutter refuse Link while the
Boss Key is absent, then grants the key in the test inventory. Link opens
the door through the normal A input. The live shutter rises 200 units,
sets its unlock switch, and leads from room 2 through room 26 to
Volvagia’s scene. Link keeps the Boss Key and spends no small key.
Player120 starts opening on q19, the first eligible high-rate step.
Original20 starts on q24. The new scene loads at world tick 47 and 48,
respectively. The ordinary Dodongo’s Cavern shutter passes as the adjacent
regression. The boss fight and key acquisition were outside this run.

The boss results are in `build/boss-shutter-20261210-final`. Earlier
`boss-shutter-20261210*` receipts preserve Darunia’s introduction before
the staging fix, rejection of the expected scene transition, and the
heat warning that deferred A to the world update. The final transition
check permits only the authored Volvagia entrance after observing the
approach room and the unlock switch. The final cleanup manifest removes
one redundant successful input stream and retains the boss input stream
and all failure rings.

Build used `baseline.py build --jobs 4` with MSBuild 17.14.51 and
the existing `libultraship 8209f34b` and `torch 2ab12fe9` pins.
Final executable SHA-256
`3d5d529aa365191b76bc715c2ab87e98af4545e38730ce1165323f8949dbae98`.
Archive identities are in the receipts. This checkpoint adds test input,
fixture setup and observation. Gameplay behavior is unchanged. No native
crash or human playthrough occurred.

### Moving Hookshot target and landing (2026-12-10)

The Ice Cavern replay uses an authored mobile Freezard, its stock collider and
ordinary Hookshot input. Both rates start flight on world tick 160 and attach
on tick 165. The Freezard travels 10.50 units while the hook is in flight, and
two world updates move the attached anchor with zero tracking error at each
rate. The hook returns on tick 170 at 20 Hz and tick 169 at 120 Hz. Player120
records 23 one-quantum pull samples. Both rates apply one complete terminal
displacement with zero vector error before the original floor correction.

ArmsHook writes the terminal displacement after the hook returns to Player.
The old high-rate path multiplied that one-shot correction by the pull's time
fraction. The new verifier measures the displacement immediately around the
Player action. The first post-fix verifier compared against the earlier world
position and rejected a 1.76-unit difference even in Original20. The corrected
check compares the motion with the vector supplied by ArmsHook. The original
later-shot fixture also stopped gracefully because the contact was too close
for the required moving-anchor observation.

`build/hookshot-landing-20261210-final` holds the paired Freezard receipts and a
passing Player120 synthetic pull-cap regression. Earlier receipts are retained
in `build/hookshot-freezard-20261210`, `build/hookshot-freezard-20261210-earlier`
and `build/hookshot-landing-20261210`. The semantic oracle and unit inventory
checks passed (22 and 1 tests). Build used `baseline.py build --jobs 4`,
MSBuild 17.14.51, `libultraship 8209f34b` and `torch 2ab12fe9`. Executable
SHA-256 `b293dfc1cd76d02d0b90f2726ab0aa4a66ccd0c9d985fd82569f709f861e1af9`.
Asset hashes are in the corpus receipt. Moving platforms, pulled targets,
maximum range and a hands-on visual check remain open.

### Pond bite and fight observations (2026-12-10)

The paid adult replay casts toward the eastern fish and uses a normal lure
wiggle followed by A and stick pullback. The comparison build observed the bite
and successful hook one world update apart at both rates. The Original20 lure
splashed at approximately `(671, -36, 326)`. The fish bit at world tick 1090
and stayed hooked for 1,010 updates. Its last horizontal distance from Link
was 65.29 units, outside the 50-unit landing radius. The Player120 lure
splashed at approximately `(687, -34, 308)`. The fish bit at tick 1053 and
escaped after 376 hooked updates. Link retrieved the lure. Both runs exited
through the catch verifier.
Neither landed a fish. These are different fight outcomes with different
initial casts, so the result does not establish a rate-dependent landing bug.

Receipts and failure windows are in `build/pond-fishing-catch-20261210-complete`
and `build/pond-fishing-catch-20261210-player120`. Earlier cast placements and
reel-only attempts are retained under `build/pond-fishing-catch-20261210*`.
Executable SHA-256 `c421eb2aaa81bb29ae8ca1a7829267767816cd73270aa38981c76a54dd3473e0`.
The opt-in observer, pad controller and authored fixtures are preserved in
`build/fishing-catch-20261210-draft`. The branch carries the verified Hookshot
fix separately. A stock catch at 20 Hz provides the next comparison for
landing, keeping and weighing. The child gallery prize remains a separate
handoff after a perfect score, with the initial Bullet Bag upgrade from 30
seeds to 40 and the result closure to verify.

### Market Shooting Gallery prize handoff (2026-12-10)

Each replay pays 20 rupees, hits the first green target with one real Deku
Seed on world tick 472, and completes all six rounds. At the handoff to the
host on tick 1032, the fixture supplies a score of ten while preserving the
one observed seed contact and one lit marker. The normal host and item code
handle the prize from there. The result opens on tick 1033. The owner offers
`GI_BULLET_BAG_40` on tick 1166. At Original20 the Player acquires the item
parent on tick 1176 and upgrades the bag on tick 1198. At Player120 those
happen on ticks 1175 and 1197. Both runs grant 40-seed capacity once, set the
child reward flag on tick 1274, dismiss the message, and walk over 225 units.
Player120 commits 1,344 high-rate steps after the result. The adult prize and
a live ten-hit win remain separate checks.

Both runs passed in `build/gallery-prize-20261210`. One compact input log is
retained; successful runs generated no full traces. Build used
`baseline.py build --jobs 4`, MSBuild 17.14.51, `libultraship 8209f34b` and
`torch 2ab12fe9`. SHA-256
`ef81b02490d36cc2f2fcbd4d0af99983f1d4d294aa968cca67635cbdabf42773`.
The remaining asset identities are in `corpus_result.json`. No gameplay source
changed for this verification.

### Forest Temple Small Key shutter (2026-12-10)

The authored door at `(-1761, 1228, -1820)` links rooms 19 and 11. The replay
observes Navi’s missing-key prompt and absence of a door offer at zero keys,
then supplies one Small Key in the fixture inventory. The door consumes the
key, sets its own unlock switch, rises 200 units and loads room 11. Both rates
restore control. Original20 accepts the A edge at q24 and Player120 at q19.
The unchanged Fire Temple boss-entry fixture also passes at Player120 and
consumes zero Small Keys.

The first placement failed before measurement. A two-tick diagnostic showed the
corridor floor came from the authored `BgMoriHineri` background actor. The
placement now accepts that floor for the Forest Temple fixture. No gameplay
source changed. The setup failure and diagnostic remain in
`build/small-key-shutter-20261210` and `build/small-key-shutter-20261210-probe`.
The passing compact cases are in `build/small-key-shutter-20261210-hallway`.
Its cleanup manifest retains the new 120 Hz input receipt and removes one
redundant 230-byte boss input log.

Build used `baseline.py build --jobs 4`, MSBuild 17.14.51,
`libultraship 8209f34b` and `torch 2ab12fe9`. Executable SHA-256
`d1261dce67caf8ceeffcb05a907a93816456c227f655fdbab49f46820ccc79e8`.
Asset hashes are in the corpus receipt. No human playtest was performed.

### Kokiri Shop first-purchase fanfare (2026-12-10)

Both rates start at the established Kokiri counter with 50 rupees and an
empty nut slot. Normal controls select the five-nut pack and enter the
shopkeeper’s fanfare state on world tick 362. The shopkeeper acknowledges
Link’s item handoff on tick 365. Advancing the acquisition
text to its end triggers one 15-rupee debit on tick 541. The run declines more
shopping on tick 557, ends with five nuts and 35 rupees, and restores control.
Player120 commits 504 high-rate steps after shop exit. The earlier Player120
refill path also passes the focused regression.

The first replay reached the acquisition text but awaited a page advance.
The second consumed both pages, bought the pack and dismissed the menu, and
ended on the message-closing update before Player could restore control. Both
graceful failures remain in `build/shop-fanfare-20261210` and
`build/shop-fanfare-20261210-pages`. The final `build/shop-fanfare-20261210-final`
corpus keeps compact results and the representative 120 Hz input log. The
cleanup manifest records the redundant refill input log. The test
observes the fanfare purchase state and item handoff. Audible playback and
on-screen item alignment remain playtest checks.

Build used `baseline.py build --jobs 4`, MSBuild 17.14.51, `libultraship 8209f34b`
and `torch 2ab12fe9`. Executable SHA-256
`bb1ca908057cda8b5ebe89e7eccf7d9ac82149a021db3f38351fc2b568ff699c`.
The asset identities are in the corpus receipt.

### Barred-shutter replay crash checkpoint (2026-12-10)

Original20 passed the Dodongo’s Cavern switch-barred shutter from room 5 to
room 0 after the fixture staged switch 34. Original20 also passed the Ice
Cavern room-clear shutter from room 7 to room 6. The latter arranged the
White Wolfos removal and observed normal temporary and permanent room clear
flags. Both ignored the initial A press while barred and opened on q1926
once Link could approach. The standalone passing receipts are under
`build/barred-shutters-20261210-settled` and
`build/barred-shutters-20261210-ice-settled`. Their executable SHA-256 is
`88a577d6dbabfc953e20ea9edae65f1e864bce87f130a7df2d75efb08bff80e8`.

The final replay changed the refusal verifier to sample the 120 Hz Player
input edge. In the first case, `dodongo-switch-barred-shutter-120`, the engine
opened a native window titled Crash. The runner timed out on the modal and
stopped the campaign. The Ice Cavern 120 Hz case and adjacent Small Key
regression did not start. See the 2026-12-11 diagnosis below.

`build/barred-shutters-20261210-final` retains the process log, invocation,
partial outputs and the modal observation. Its `crash-build` folder contains
the matching executable and PDB. Executable SHA-256
`802910588f99532d5ce932771b88aa4b6936e307db4744a79297b5dee84def7f`.
Build used `baseline.py build --jobs 4` with the existing dependency pins.
The verifier and fixtures are checkpointed on the local
`codex/barred-shutter-crash-20261210` branch. The next entry records the repair.

### Barred shutters and Kokiri Shop refusals (2026-12-11)

The retained game log points to the animation failure report in
`NativeSimTest_PlayerStepCommitted` at line 5243 of local checkpoint
`da3de0ca3`. The report dereferenced a cue even when the cutscene context
was idle. Its initializer `func_8006450C` leaves the cue field unset.
The verifier now reads it only for a live scripted Player action.
`build/barred-20261211-cue` retained the resulting graceful failure. On
tick 12 Link entered the attention camera action from `8084370C` at
animation frame 1. The interrupt returns zero and skips the animation
update. The verifier now requires that precise hold instead of advancing
to 1.166667. No gameplay code changed.

The corrected Original20 refusal check ran in `build/barred-20261211-canonical`.
The two Player120 receipts and Forest Temple key regression passed in
`build/progression-20261211`. The fourth case, Sheik’s lesson, exited 2
at tick 7 on a presentation assertion during the script handoff. That
corpus as a whole failed.

| Shutter | Rooms | Trigger | Fully open bars | First offer | 120 Hz pose / phase checks |
| --- | --- | --- | --- | --- | --- |
| Dodongo’s Cavern | 5 to 0 | switch 34 | 25 | 87 | 2520 / 2293 |
| Ice Cavern | 7 to 6 | final White Wolfos removed | 55 | 301 | 2520 / 2296 |

Times in the table are world ticks. Each staged trigger occurs on tick 12.
Both rates see five bar retractions and a 200-unit rise, complete the room
change and restore control. Original20 refuses A at q24 and accepts q1926.
Player120 refuses q19 and accepts q1921. Ice Cavern checks temporary and
permanent room clear. These cases isolate the door from combat and plate use.

`build/shops-20261211` passed all four cases. One rupee short at both rates
gave message 0x85 and kept 14 rupees and two nuts. A full bag at Player120
gave 0x86 and kept 50 rupees and 20 nuts. Exactly one refusal occurred on
tick 362, browsing resumed on 421 and control returned after exit on 449.
The Player120 success control bought five nuts for 15 rupees once.

Build used `baseline.py build --jobs 4` and its `run_logged` helper for the
incremental Release target `soh` with `/p:PostBuildEventUseInBuild=false`
after asset staging. MSBuild 17.14.51, libultraship 8209f34b and torch 2ab12fe9.
Executable SHA-256 `946efba3e4eae97ca540e310f134a9ca514601405f2ae60db88469cc76e546f9`.
Each `run_corpus.py run` used the named player-world fixtures once, default
compact output and fail-fast. Each corpus receipt records source, dependencies,
archive identities and individual invocations. No manual playtest.

### Minuet scene ownership and Player120 recovery (2026-12-11)

The December 3 expectation of intermediate scripted placements predates
the Great Deku Tree cutscene repair. At tick 7 of the retained Player120
failure in `build/progression-20261211`, the lesson began after Player's
world-slot update. The scheduler revoked further updates for that interval
and kept the packet. The verifier had counted that packet as a fresh pose.

The revised verifier requires the script rejection, world rate, same step,
same pose and byte-identical packet for all five remaining presentation
opportunities. Subsequent scripted cue changes are observed after Player's
world update before the script can publish a different cue. Any intermediate
Player update during the lesson script fails. Normal admitted submissions
retain the first-due-render rule.

`build/lesson-20261211` passed both `sheik-minuet-lesson` fixtures and
`player-high-rate/next-frame-motion-120.json` once each. Used
`run_corpus.py run --timeout 270` for the 2,070-tick lessons. Source base
`615c975d6`, same incremental build command, pins and toolchain as above.
Executable SHA-256 `de2d7b0027a84745e0bfb268039a94d84894eeaae8fc406d0ac4d2d7c57968df`.

| Player Hz | Start | Playback | Control | Forward motion | Held submissions | Dropped renders |
| --- | --- | --- | --- | --- | --- | --- |
| 20 | 9 | 1109 | 1799 | 2027 | 0 | 0 / 12420 |
| 120 | 8 | 1108 | 1798 | 2025 | 5 | 4 / 12420 |

Both runs reached script frame 1612 with 1,779 world updates observing
a Player cue. The compact receipts matched on all 16 consumed cue changes
(5, 2, 5, 1, 5, 1, 5, 48, 6, 5, 17, 62, 63, 48, 47, 49). All 16 matched
their authored XZ start positions at both rates. Player120 committed 1,681
high-rate poses with one gap across the scene. The separate input replay
rendered 300 of 300 fresh poses and consumed all four marked events at
q7, q67, q91 and q211 on their first due submissions. This does not measure
physical display latency. The four dropped lesson renders remain unexplained.
Visual continuity and pacing still require a playtest.

Tooling on the shutter and shop changes passed 161 tests via
`python -B -m unittest discover -s scripts/native-simulation -p 'test_*.py'`.
The initial three Git-ignore errors came from clearing the Windows process
environment in a test. Replacing its mapping in isolation preserved empty
inherited values. `inventory.py --output build/inventory-checklist-1211`
found all 429 actor entries and one extra overlay, En_Partner.

### Anju’s adult exchange in Kakariko (2026-12-11)

Base `1cf92f243`, libultraship `8209f34b`, torch `2ab12fe9`. Release
SHA-256 `605d19d8a9129c8d6ab1496337aac89eccd6d23c0889f2f0e3092f5fe6b71b52`.
The incremental build used the baseline helper and unchanged staged assets as
above. Build log `build/native-simulation-evidence/anju-linked.log`. One
`python -B scripts/native-simulation/run_corpus.py run` with a separate
`--fixture` for each player-world `anju-trade-{accept,wrong,decline}-{20,120}.json`
and `--output build/anju-20261211-linked` passed six cases. Source, command
and asset identities are in the corpus and individual invocation receipts.
The six runs retained about 1.6 MB combined.

The fixture waits for the village introduction, positions adult Link by the
authored Cucco Lady and requires her actual Pocket Cucco offer. It stages the
egg receipt and inventory. Only the Cucco cases stage Talon awake. C-left
at q61 starts the exchange at q61 on Player120 and q66 on Original20.
The controller uses A for completed pages and the linked prompt. Decline
uses stick down before confirming. The engine owns dialogue and rewards.

| Route | Player Hz | Choice | Refusal | Cojiro | Completion flag | Control |
| --- | --- | --- | --- | --- | --- | --- |
| Accept | 20 | 462 | — | 487 | 547 | 550 |
| Accept | 120 | 460 | — | 482 | 543 | 545 |
| Decline | 20 | 462 | 464 | — | — | 549 |
| Decline | 120 | 460 | 462 | — | — | 547 |
| Pocket Egg | 20 | — | 38 | — | — | 56 |
| Pocket Egg | 120 | — | 36 | — | — | 54 |

All times in the table are one-based world ticks. Both valid offers took
0x5043 to 0x5044. Acceptance saw one talk request, one parent handoff, one
inventory change and updated C-left. Both game logs confirm one item 0x2F
and one item flag 0x2E. Decline showed 0x5045 and kept the Cucco. The
wrong item triggered Link’s own 0xCF response without an NPC request and
kept the egg. Neither refusal set the flag. All six ended idle with no
open message and zero reported dropped renders. Player120 checked 4,440,
3,480 and 1,320 poses for accept, decline and wrong item respectively.

The choice-to-grant interval shortened by three world ticks. These results
establish outcomes and input timing. They do not explain that interval,
qualify timed deliveries or establish visual and audio continuity. A manual
decline followed by re-offer in one visit remains on the playtest itinerary.

Retained setup failures under `build/anju-20261211-*` include `check`
(no settled offer at setup tick 145), `settle` (dialogue still displaying
at tick 360) and `pages` (0x5043 waiting for linked text). The fix waits
for scene setup and advances the linked textbox before choosing. The
initial build warning on narrowing a tick was fixed with 64-bit counters.
All 161 Python tests passed. The fresh inventory in
`build/inventory-anju-1211` mapped every one of the 429 actor entries.

### Trade duration follow-up (2026-12-11)

At `79c2bf812` the two acceptance cases were repeated with
`observe_action_transitions` to explain the difference above. The event-only
receipts in `build/anju-timing-20261211` show the exchange exit, WaitForPutAway
and reward action at q2778/2784/2790 vs q2761/2762/2763. For Player120,
subtract the 255 setup ticks (1530 quanta) from this particular event log.
The interval to a new action shrinks with the Player step. Separately,
LinkAnimation_Once reported completion on the next step after clamping,
shortening the terminal pose before both text and grant. The new online
checks use measurement-relative quanta for both rates.

Incremental Release from that checkpoint plus the timing fix and verifier,
same dependencies and staged assets. Log
`build/native-simulation-evidence/anju-durations.log`, SHA-256
`c92ddf90a8c5cacbb7821ffd067f471276c38d0dd583a0c0f03acb1f5f203ad6`.
Ran `python -B scripts/native-simulation/run_corpus.py run` with one
`--fixture scripts/native-simulation/fixtures/player-world/<id>.json`
per row and `--output build/anju-durations-20261211`. All six passed
with zero dropped renders and about 1.56 MB total retained.

| ID | Show to text (q) | Receive to grant (q) | Control or shop exit (world tick) |
| --- | --- | --- | --- |
| anju-trade-wrong-20 | 66 → 222 | — | 56 |
| anju-trade-wrong-120 | 61 → 217 | — | 56 |
| anju-trade-accept-20 | 66 → 258 | 2784 → 2916 | 550 |
| anju-trade-accept-120 | 61 → 253 | 2774 → 2906 | 548 |
| anju-trade-decline-120 | 61 → 253 | — | 549 |
| kokiri-shop-fanfare-120 | — | separate shop observer | 557 |

The prompt now appears on tick 462 at both rates. After confirmation
at q2772 the two Player steps to accept take 12 vs 2 quanta. Each grant
takes exactly 132 quanta from clip start. This puts the inventory changes
on ticks 487 and 485 and preserves the quicker handoff. Both grant once.
The decline keeps the Cucco. The shop grants five nuts and charges 15
rupees once. The unchanged decline20 reference above was reused.
All 161 tooling tests passed and `build/inventory-anju-durations` mapped
429 actor entries. No human play, 60 Hz run or timed delivery in this check.

### Shoreline fish capture and release (2026-12-11)

Base `3d8196dee`, same pins and staged assets as the trade follow-up.
Incremental Release `f2afe436c8faad30262ed8ec52af4e8263bd028221c1122a021e43b6935bedaa`,
log `build/native-simulation-evidence/fish-pages.log`. Ran
`python -B scripts/native-simulation/run_corpus.py run` with one
`--fixture scripts/native-simulation/fixtures/player-world/bottle-fish-<hz>.json`
each for 20 and 120 and `--output build/fish-release-1211`. Both passed
the ownership and recovery checks. Receipts total 493,182 bytes.

The existing wading setup equips the empty bottle. The test spawns one
unique swimming fish 16 units ahead. The fish must make its own offer.
C-left at q7 starts the interaction. The controller advances the actual
0x47 pages with A. The second C-left at q1621 occurs after control returns.
Both runs saw one scoop sound, one parenting handoff, removal of the source,
two inventory changes, one dropped fish with 83 world updates and final
idle with an empty bottle. Both started pouring at q1626 and released on
the frame 76 crossing at q2082. Player120 submitted 2,580 current poses,
zero dropped renders. Original20 dropped 451 of 2,580 render attempts.
The control run does not establish presentation pacing.

| Hz | Swing q | Catch q | Estimated triggering frame | Last page tick | Ready tick |
| --- | --- | --- | --- | --- | --- |
| 20 | 36 | 66 | 5 | 257 | 261 |
| 120 | 29 | 53 | 4.00000048 | 254 | 257 |

The catch replaces the clip immediately. The verifier reconstructs the
outgoing frame from the previous sample and the adjusted swing rate.
Player_Action_SwingBottle converts the difference from frame 5 to an
integer before testing it. A fractional negative difference above -1
truncates to zero. This explains why the current window accepts an earlier
sample. The 50 ms difference relative to swing start remains open.
Check the leading edge and sound together. No human visual or audio check.

Retained two graceful Original20 fixture failures. In
`build/fish-shoreline-1211` the controller waited for final text while a
page needed A. In `build/fish-pages-1211` the second C-left arrived during
text, before control returned on tick 261. The final fixture moved that
press and extended the end to tick 430. Neither failure was a native crash.
All 161 tooling tests passed. The fresh inventory in `build/inventory-fish-1211` mapped all 429 actor entries.

### First due bottle input, water catch and milk (2026-12-11)

Base `77a5ae8e1`, libultraship `8209f34b`, torch `2ab12fe9`. Incremental
Release SHA-256 `434e33a930155709809beff250c3b774ce57f0b1ed5a52b059f0a0d0e8bc2565`.
The baseline helper reused staged assets. Build log
`build/native-simulation-evidence/bottle-response.log`. Ran
`python -B scripts/native-simulation/run_corpus.py run` with a separate
`--fixture` for `player-high-rate/next-frame-motion-120.json`,
`player-world/bottle-fish-{120,20}.json` and
`player-world/bottle-milk-{20,120}.json` under
`scripts/native-simulation/fixtures`, output `build/bottle-response-1211`.
Five passed once each, 1,153,846 bytes retained. No dropped renders in
these cases. This does not explain earlier isolated dropped renders.

| Event | Original20 q | Player120 q |
| --- | --- | --- |
| Start water swing after draw | 36 | 29 |
| Scoop sound and capture | 66 | 59 |
| Start pour on q1621 input | 1626 | 1621 |
| Spawn released fish | 2082 | 2077 |
| Start first milk serving on q61 | 66 | 61 |
| Start second serving on q903 | 906 | 903 |

Each q is 1/120 s from measurement start. The old Player120 scoop took
24 q. Both now take 30 q. The original and high-rate releases both take
456 q from the start of pouring. Each run saw one source handoff, one
replacement fish with 83 updates and two inventory changes. Milk started
at four hearts out of fourteen and changed from full to half to empty,
with five hearts restored per serving. Both runs recorded 40 quarter-heart
updates, 40 sustained voice requests at six-q intervals within each sip,
two breaths and an idle finish.

At 120 Hz the input sequence, consumption step, action response, changed
packet matrices and rendered submission all passed together on the first
due frame at q7/67/91/211 for motion and sword, q7/1621 for empty bottle
draw and pour, and q61/903 for milk. The draw checks a new upper action
and the empty bottle ID. The other bottle checks require the named action.
The three runs submitted 300, 2580 and 1860 fresh poses respectively.
This is software submission evidence. It cannot measure display latency,
perceptual alignment or audible quality. The shared pour/drink dispatch
also covers blue fire, bugs and potions. Their effects, dry-land swings
and 60 Hz were not exercised. All 161 tooling tests passed. The inventory
at `build/inventory-bottle-response` mapped all 429 actor entries.

### First due spells and ocarina (2026-12-11)

At `3bdedcf91` the Din Player120 control in
`build/spell-entry-before-1211` accepted the q7 request into the cast
action at q12. The spell cost and spawn test alone passed. Historical
Farore and Nayru receipts under `build/farore-return-20261203/verified`
and `build/nayru-20261203/measured` also recorded q12.

Changed Handler0 dispatch and extended the first-render check. A marked
event may name a required new action in `response_action`. The check
requires the input sequence on the due Player step, a different action
with the specified name, changed pose matrices and an actual render.
The run also fails if a marked input has no corresponding observation.
Empty bottle draw retains its upper-body check. Physical button-to-screen
time, individual visible pixels and perceived motion are unmeasured.

Release SHA-256 `56244a23f88cdd42f1d76c4926226f474f36d6fcf082d886f20fa91af313acc7`
with the same pins and staged assets. Baseline incremental build log
`build/native-simulation-evidence/item-entry-1211.log`. One
`python -B scripts/native-simulation/run_corpus.py run` per folder below,
one `--fixture` per ID plus `.json` in `scripts/native-simulation/fixtures/player-world`
unless noted. Each folder is the `--output` path. The new checks on bottles
verify that generalized dispatch preserved the earlier fix.

- `build/item-entry-1211` passed spell-din-120, ocarina-free-play-120,
  spell-farore-120, spell-din-20, bottle-milk-120, bottle-fish-120 and
  spell-nayru-120. The eight marked inputs all passed on their due render.
- `build/item-entry-return-1211` passed `player-high-rate/next-frame-motion-120`
  and farore-return-120. Four motion/sword responses and both Farore
  requests (q7 cast and q1327 return choice action) passed. The real
  return consumed the point, resumed at 120 and moved after arrival.

| Spell | Player Hz | Entry q | Exit q | Spawns | Cost | Hold updates |
| --- | --- | --- | --- | --- | --- | --- |
| Din | 20 | 12 | 780 | 1 | 12 | 10 |
| Din | 120 | 7 | 769 | 1 | 12 | 10 |
| Farore | 120 | 7 | 1129 | 1 | 12 | 70 plus 9 respawn |
| Nayru | 120 | 7 | 838 | 1 | 24 | 10 |

Nayru protection lasted 1,200 world updates. Ocarina draw began on q7,
free play started, B canceled and movement resumed. No dropped renders
in these nine cases. The two folders total 2,124,573 bytes. All 161
tooling tests passed. The inventory at `build/inventory-item-entry`
mapped all 429 entries. No 60 Hz, other item variants or human play here.

### Z stance evasion and jump attack (2026-12-11)

Same executable and assets as the spell checks. One run each, 2/2
passed, 780/780 renders each, 431,350 bytes in total.

```text
python -B scripts/native-simulation/run_corpus.py run --fixture scripts/native-simulation/fixtures/player-world/z-evasion-20.json --fixture scripts/native-simulation/fixtures/player-world/z-evasion-120.json --output build/z-evasion-1211
```

With sword drawn and Z held, press A with right, back, then neutral.
Times are 1/120 s quanta after setup. Each pair lists Original20 then
Player120. The three marked Player120 inputs all passed the same-render
action and changed-pose checks. Launch speed is in legacy units.

| Action | A due | Enter | Landing or hit clip | Wait clip | Launch speed |
| --- | --- | --- | --- | --- | --- |
| Sidehop | 61 | 66 / 61 | 102 / 97 | 138 / 126 | 8.5 |
| Backflip | 243 | 246 / 243 | 312 / 307 | 342 / 332 | 6 |
| Jump attack | 461 | 462 / 461 | 510 / 506 | 648 / 638 | 5 |

Jump attack recovery began at 564 / 561. Both returned to idle on Z
release at 672. Measured from launch, the waiting clip began 7, 7 and
9 quanta earlier at 120. This measures animation changes only. No
follow-up press, hostile target, contact test or manual play here.

### Shield input edges and active defense (2026-12-11)

Both Player120 shield fixtures now place R down and up at q85 and q265,
one quantum after world boundaries. They require the consumed sequence,
the shielding flag change, one AC and AT registration each on press and
neither on release, plus changed matrices on the first due render.
The existing intermediate-pose assertions remain.

Same build command, dependencies and assets as the item dispatch test.
The first test build stopped at MSVC C4244 on the count result. Using
std::ptrdiff_t fixed the test type. Logs in build/native-simulation-evidence
are shield-response-1211, shield-edges-1211 and shield-guard-1211.
Each row used `python -B scripts/native-simulation/run_corpus.py run`,
one `--fixture scripts/native-simulation/fixtures/player-world/<id>.json`
per listed case, and the indicated `--output`. One run per case per change.

- `build/shield-edges-1211` before the gameplay fix, Release SHA-256
  `5a131fe9394d900b35cd3f91825af8d99a3dd35d4fb99f387fd994c6540b440c`.
  shield-transition-120 passed both edges and had five blended poses.
  shield-transition-z-120 failed the q85 assertion. R was consumed, the
  pose changed and rendered, but defense was false with AC/AT counts 0/0.
  Retained exit 2 and the failure ring. No native crash.
- `build/shield-guard-1211` after the Z entry fix, Release SHA-256
  `157ffef83fe88e75d6282310f966465ad5ecfbaad44c0c9ffe95e32035938808`.
  3/3 passed. shield-transition-z-120 had AC/AT 1/1 at q85 and 0/0 at q265
  with ten blended poses. stalfos-block-release-120 exited recoil after
  three observed world ticks, moved for 45 and kept health 208/208.
  shield-transition-20 retained zero added blended poses. No human test.
  Registration measures readiness. The Stalfos test covers a separate
  attack and does not assert simultaneous impact on the R press.

### Guard at the start of landing recovery (2026-12-11)

Same executable as shield-guard-1211, same single-case run commands as
above. No gameplay edits. All runs used the Z evasion inputs with three
additional R presses. The transition log shows the recovery clip began
at q97, q307 and q561 at Player120. The next sample in each case was
the guard request. An active collider is the criterion here. These
trials had no opponent and did not measure impact or display latency.

| Case and output folder under build | R down | R up | Shielding world boundaries |
| --- | --- | --- | --- |
| Original20 short, z-landing-guard-1211 | 98, 308, 562 | 110, 320, 574 | 0 |
| Player120 short, z-landing-short-1211 | 98, 308, 562 | 110, 320, 574 | 6 |
| Original20 longer, z-landing-control-1211 | 98, 308, 562 | 116, 326, 580 | 3 |

The initial z-landing-guard-20 assertion failed on the absence of
shielding (exit 2, retained). The stance transitions were at q108,
q318 and q570. Each release was sampled before the next held guard
could protect Link. The committed z-landing-guard-20 control keeps
the same presses and assertions and extends each hold from 100 to
150 ms to check that explanation. To replay the initial result, use
the short release times from the table with that control.

z-landing-guard-120 uses the original 100 ms holds. AC and AT counts
changed to 1/1 on press and 0/0 on release. All six changes occurred
on the input submission with a changed rendered pose, with 30 blended
poses overall. Do not delay defense to match Original20. A follow-up
attack may have different eligibility and remains a separate check.

### Landing attack response (2026-12-12)

At 18b04a74d with the verified shield-guard-1211 Release binary and
unchanged pins, ran once with local TEMP/TMP under .tmp.

```text
python -B scripts/native-simulation/run_corpus.py run --fixture scripts/native-simulation/fixtures/player-world/z-landing-attack-120.json --output build/landing-attack-1212
```

Passed. Recovery clips began at q97, 307 and 561 after sidehop,
backflip and jump attack. Each following B sample (q98, 308, 562)
entered Player_Action_808502D0 with the normal slash animation and
a changed rendered pose on that submission. No hostile target or
physical latency measurement. No timing change or manual play.

### Open Gohma jump contact (2026-12-12)

Local test changes over d818f76e8, baseline incremental gohma-jump-1212,
Release A7BDB27CD987C6282139063C04C6DFCC7EF1C6A1B7D45A34F6F1FE9EDE9036FB.
Restored two unrelated diagnostic apostrophes in source during build.
run_corpus.py run with player-world/gohma-jump-20 and gohma-jump-120
in build/gohma-jump-1212. At 78 units, Original20 jumped q24, hit
clip q72, damage 2 once on tick 14. Player120 jumped q19, hit clip
q64, moved q259, zero damage. Control .tmp/gohma-aligned-120.json
in build/gohma-aligned-1212 changed press to q24, still zero. Both
failed the damage assertion (exit 2). Keep evidence and resolve before
pushing the fixtures. No native crash. No gameplay changes.

### Gohma landing resolution (2026-12-12)

Diagnostic build/gohma-window-1212 used the same pair shortened to
16 ticks with --trace. Retain as the representative comparison for
the failed collision. The high-rate q64 active landing sweep was
followed by negative priming. At q72 the bridge delivered a body
contact away from the eye. Begin had cleared the active window on
the finish transition. Reapply the retained state there.

Incremental baseline helper landing-window-1212, unchanged pins and
assets. Release 44AD8FE30CE1BDB23C2719D337C7074FF40DFCBF935F6A13A507C81E6A24D30E.
run_corpus.py run --output build/landing-window-1212 with player-world
fixtures gohma-jump-120 and dungeon-gohma-eye-120 passed once each.
Jump damage 2 once at tick 12 versus original tick 14. Launch and
movement rendered on q19 and q259. Ordinary swing damage 1 once at
tick 5. No claim of equal impact timing, hostile lock acquisition,
full boss progression or manual play. Prior failures retained.

### Crouch stab and Gohma (2026-12-12)

At 1e2e7bf99, run_corpus.py run with player-world/gohma-crouch-20
and -120 in build/gohma-crouch-1212 gave one damage on tick 15 and
zero respectively. Starting attack tracking alone still gave zero
(build/crouch-start-1212). A 17-tick --trace comparison retained in
build/crouch-window-1212 recorded contact at tick 11 but no damage
at high rate. All three failures were exit 2 assertions. Same pins,
assets and incremental baseline helper as landing-window-1212.
Final Release C2AC5E27F5F8731DB905CD9CE095FCAEC1FA91DDB260ACD6F35257A39F9C0D4E.

run_corpus.py run --output build/crouch-eye-1212 with player-world
fixtures gohma-crouch-120, gohma-jump-120 and dungeon-gohma-eye-120
passed 3/3, one damage update each, amounts 1/2/1 at ticks 13/12/5.
Guard and movement rendered on q7 and q235. Stab animation started
on q61 within guard. No manual chain, prior damage inheritance,
other boss, or full encounter tested.

### Adult Biggoron Sword (2026-12-12)

Staged adult encounter solely for a known target. Check the drawn
unbroken sword after setup and attack from 72 units. No maximum reach,
natural progression, chained cancels or human feel claim.

Incremental baseline helper heavy-clock-1212, unchanged pins and assets,
Release 0858F9269DFA5EEDBCD6BDD4F4E7760D79ACADF43CF27D9586BA9D54219514E2.
run_corpus.py run --output build/heavy-clock-1212 with player-world
gohma-heavy-20 and gohma-heavy-120 passed. Separate player-high-rate
next-frame-motion-120 passed in build/heavy-clock-motion-1212.
Each case ran once per relevant change.

Original20 / Player120 in replay quanta. Entry 12 / 7, damage on
world tick 6 / 5, recovery clip 66 / 50, waiting 120 / 102, movement
186 / 181. High transition times after impact include six quanta
of hit stop missing from the Player clock. Both high input submissions
passed at q7 and q181. Four damage once at each rate. Three frozen
world frames versus one. Review the difference in repeat feedback.
The verifier checks freeze timer expiry and absence of high steps and
high actor updates during hit stop, retaining per-step pose checks.

Retained exit 2 checks under build. gohma-heavy-1212 rejected hit stop
as a cadence failure. heavy-observe-1212 exposed a pose comparison across
the skipped update. heavy-stop-1212 incorrectly assumed one pause at
20. heavy-stop-high-1212 checked stick input six quanta late because
it used elapsed active steps instead of replay tick plus step offset.

### Static wall slash (2026-12-12)

Link's House did not produce a swing. The Deku Tree wall near x166,
z1200 did. Both setup probes were pruned per the applied manifest
build/native-simulation-evidence/wall-probes-cleanup-1212.json.
Retained wall-slash-1212, wall-retreat-1212 and wall-turn-1212 under
build. All three 120 assertions saw zero intermediate camera changes
even after extending movement and adding a Z turn. This room has
dynamic geometry. For this fixture only, accept measured world
direction changes while the camera explicitly reports that reason.

Incremental baseline helper wall-camera-1212, unchanged pins and assets,
Release 3ADD9A03E3D7E0D88A3637118CFBF27220C2F653DA7A6E341E3792C82A0746F1.
run_corpus.py run --output build/wall-camera-1212 with player-world
wall-slash-20 and wall-slash-120 passed once each. One negative-speed
episode during attack, followed by rest then movement. Minimum sampled
speed -9 / -13.167, maximum retreat from first negative sample 22.23 /
28.35. Different sampling intervals can affect these measurements.
Player120 showed 30 dynamic world camera changes. Swing q7 and movement
q163 both changed the rendered pose immediately. No manual play or
claim of exact displacement or earliest possible cancel.

### Wall braking correction (2026-12-12)

At 8dd0a59fa a 22-tick diagnostic ending before the second input
(build/wall-end-1212) showed settled X 145.18 / 137.98 from 166,
equal final Z 1200.28. Applied wall-end-cleanup-1212.json in
build/native-simulation-evidence after comparison.

Incremental baseline helper wall-brake-1212, same pins and assets,
Release 4CBFBDABEAE387CCF8B787474FFB5734C65C6893CE9D793182D5FD9C0793F3E6.
run_corpus.py run --output build/wall-brake-1212 with player-world
wall-slash-20, wall-slash-120 and .tmp/wall-slash-60.json (120 input
with Player60 and without equal-rate response markers) passed once
each. Rest X before movement was 145.180 / 145.517 / 145.527.
A two-unit tolerance detects the previous overshoot while allowing
substep and root motion differences. One recoil each. At 120 the
attack and movement changed rendered pose on q7 and q163. No manual
test or claims about other wall angles or equipment.

## Heavy swing across impact pause (2026-12-15)

Release swing-stop-1212 on 7983c5be3 plus the two source edits, SHA256
0F2AEC67FACB31CB0598072B66441269C99B33F17C6D0905E794C7C90C510DE8.
Reused matching build/swing-stop-1212 run_corpus receipts for
gohma-heavy-120 and stalfos-counter-120. Same active swing through pause
and resume, four damage once on tick 5, one frozen frame. Both q7 and
q181 inputs changed the submitted pose on the same step.
run_corpus.py run --exe x64/Release/soh.exe --assets build/playthrough
--output build/swing-check-1215 with player-world fixtures gohma-heavy-20
and gohma-jump-120 passed once each. Original heavy dealt four once on
tick 6 with three frozen frames. Jump dealt two once on tick 12.
The fix protects swing identity. It does not equalize repeated feedback.
No new human playtest or broad campaign.

## Repeat contact and cross-system checks (2026-12-15)

Incremental baseline run_logged repeat-eye-1215, Release on 06b35a3cf
plus the repeat-eye verifier, unchanged pins and assets. SHA256
66B95951CB2891A532602C77AAE50540224267B798B0B306E350357AD529E6FC.
run_corpus.py run --exe x64/Release/soh.exe --assets build/playthrough
--output build/checklist-1215, one --fixture per name below, one run each.

- player-high-rate c-up-look-120 and controls-120 passed. Low-health look
  edge and response q127. Locked controls covered 600 steps and 490
  held-target checks.
- player-world bunny-timing-120, freeze-analog-120, door-lock-120,
  dungeon-chest-120, kokiri-bomb-throw-120, ocarina-minuet-arrival-120,
  stalfos-strafe-120 passed. The door spent one key and both sides
  unlocked at q72. Chest set treasure, awarded 20 rupees and released
  controls. The outdoor encounter is not a visual flicker test.
- player-world gohma-repeat-20 and gohma-repeat-120 passed. Two B
  presses at q7 and q181 separated by recovery. The verifier splits at
  the second press (zero-based world tick 30) and checks each health
  loss independently. Damage ticks 6/35 and 5/34 respectively, four
  per hit, six and two total impact pauses. Both high-rate presses
  submitted changed poses immediately. Staged eye, no actor reset
  between swings. No claim about normal story progression.

Same binary and command with --output build/checklist-1215-actions,
one player-world fixture each. All seven passed. roll-recovery-120
recorded ten Roll boundaries followed by twenty in Player_Action_80842180
(observation only for visual blending). targeted-strafe-reversal-120
checked 87 samples. knockback-wait-120 recorded one damage event.
status-cadence-120 passed, kokiri-like-like-grab-120 returned movement
on message closure at tick 186, kokiri-fairy-revival-120 resumed at
120 Hz and moved at tick 301, and carry-clock-120 finished with 15
world changes after the controlled handoff. The two groups retained
462,349 bytes of direct output files. No new human playtest.

python -B -m unittest discover -s scripts/native-simulation -p test_play_scenarios.py
passed four launcher tests. play_scenario.py --list reports 22 setups.
See CHECKLIST_EVIDENCE.md for earlier results matched by internal ID and
SHA256 of fixture bytes in local build/*/corpus_result.json receipts.

## Inventory pause with attached projectile (2026-12-15)

Release baseline helper pause-1215 at 8dc9e47cf plus the test-only
NativeSimulationTest change. SHA256
325F9A1F5E1C040B99E72B0941F436308E5DF8E9E36C07CE3C3B799580EDF46E.
run_corpus.py run --exe x64/Release/soh.exe --assets build/playthrough
--output build/pause-1215 with player-world pause-aim-20 and pause-aim-120
once each. Both passed. Start opens and closes the inventory while C is
held. Of 160 ticks, 61 skipped the switch update and 29 were in menu
state 6. Checked parented arrow and unchanged ammunition throughout the
pause, attachment on resumption, no high steps while paused, and six per
active tick at Player120. Both resumed at 82, detached at 102, hit and
latched at 104 with one arrow spent. Existing uninterrupted switch cases
still require all updates. No equipment edit, save reload or visual claim.
The two fixtures exercise ordinary pause via input, without injecting state.

## Sign input and contact phase sweep (2026-12-15)

X01/X02. Release from 805f2b498 plus NativeSimulationTest measurement,
baseline helper sign-phase-1215. SHA256
D7DF6E6F898E825991BF2327E30F70F6F28D726B3E132FF053922E8BBC0DD756.
Run python -B scripts/native-simulation/sign_latency.py --output build/sign-phase-1215
with a fresh output path. Six different offsets of the same Kokiri sign fixture,
one each, 120 Hz Player and presentation, 20 Hz world. Total output 1.26 MiB.

|Input and first changed submission q|Overlap interval end q|Cut world start q|Extra wait q|
|---|---|---|---|
|6|21|24|3|
|7|22|24|2|
|8|23|24|1|
|9|24|24|0|
|10|25|30|5|
|11|26|30|4|

The replay indexes submissions by interval start. The native verifier checks
input sequence, consumption on that step, action change, changed pose matrices
and rendering. Contact time is the end of the first reserved sweep against
the sign proxy. The first change to sign partFlags timestamps the world
response. Subtracting absolute clocks removes setup time. A zero wait means
adjacent intervals share a boundary. The 15q input-to-overlap interval includes
the swing. The extra 0–5q (mean 20.83 ms) comes from delivery via
PlayerContact::Consume at the next world boundary. One reservation, commit
and cut per case. The verifier checks the existing boundary contract.
Immediate contact response remains open. No physical display timing,
human play, other actors or production timing change claimed.

## R02 Bomb Flower (2026-12-15)

Incremental Release baseline helper flower-clock-1215 on 3aacdbc53 plus
NativeSimulationTest changes. SHA256
778F415998FAD9C9B40B35B6F8B001C1F1717B36EC1137829B8E45DE33F15CE5.
Initial flower-1215 build rejected narrowing of test tick counters.
Corrected to uint64_t. Two unrelated diagnostic strings had their original
encoding restored after the build. No production behavior changed.

run_corpus.py run --exe x64/Release/soh.exe --assets build/playthrough
--output build/flower-clock-1215 with player-world trail-flower-20 and
trail-flower-120 once each. Place child near an existing trail plant with
strength one. No forced parent, carry action or spawned bomb. A at q19
and q217. Body parent and held actor agreed on tick 9 / 7. Released on
41 / 39. Both held 32 ticks, fuse decremented one per world observation
and ended at 79 / 77. The 100 ms earlier handoffs remain a timing
difference. No explosion, rock opening or normal-save claim.

### R02 Kakariko letter exchange

Release build kak-gate-1215c on 5cce205b7 plus this harness, libultraship
8209f34b2, executable SHA256 D06AAD8829227219697284288D15E4C186738DBBF661A2C03934CFFF7C625777.
Run run_corpus.py run with x64/Release/soh.exe, build/playthrough assets,
player-world/kakariko-letter-{20,120}.json and a fresh output directory.
Both passed in build/kakariko-letter-1215h. Earlier outputs without suffix
and b through g retain short-window assertion failures during normal text
or shutter motion. The second message alone spans ten page breaks.

Stage child Link facing the guard with the quest prerequisite and letter.
C-left at q61 started exchange at q66 / q61. Advance dialogue on world
opportunities. Acceptance text appeared at tick 44 / 43. Both opened at
513 and flagged at 1460 with the letter retained. First non-talking state
outside cutscene after text closed was 1463 / 1461 (100 ms earlier at
120). Both ended idle. Player120 recorded 9300 steps over 1550 ticks.
No walk-through, save persistence or castle acquisition claimed.

### R02 Death Mountain Trail running throw

Release trail-cavern-release-1215 on f4dfbb822 plus this harness, unchanged
dependencies, exe B9E14A3165C0264E89DF91DC32C80BEEA8640C3CB5A3A26AE6F78378DDD17737.
Run run_corpus.py run with x64/Release/soh.exe, build/playthrough assets and
player-world/trail-cavern-{20,120}.json. Outputs build/trail-cavern-1215i
(20) and h (120). Stage bracelet at the plant. Steer from q174 toward
(-1579,-610), press A q217 and release q223. Both throws opened the
entrance (156/155), then main camera outside cutscene (219/216).
No scene crossing asserted. The intermediate release check verifies the
released button on the due step while an unchanged stick remains held.
A new stick direction still requires immediate motion or action response.

Retained build/trail-cavern-1215 initial Player120 verifier failure at
q223. With steering from q150 toward (-1579,-790), 20 opened at 151
and 120 (suffix b) landed high and missed. Different release speeds
5.58/8 and landing positions remain unexplained. Other steering and
run-up attempts c-g missed or set the flower down. No gameplay changes.

### Locked door control recovery in Spirit Temple and inside the castle

Release key-return-1215 on 8ce1de027 plus harness, same dependencies.
SHA256 FF019FB18744DA26EFAADFE078520322348AAB23CBBC61D7347531D0CA95E5D2.
run_corpus.py run with x64/Release/soh.exe, build/playthrough and the three
player-world/*-key-return-120.json fixtures passed in build/key-return-1215d.
Each accepted A at q19 and consumed and responded to the post-door stick
at q631 over 870 Player steps. Maximum horizontal displacement and main
camera eye travel in scene units were 107/151 (child), 181/138 (adult),
182/142 (castle). Prior key-return-1215, b and c retained false failures
requiring intermediate camera rotation on world-owned dungeon cameras.
These cases require main camera travel after room retirement while the
fast camera path declines ownership. No gameplay edit or whole-route claim.

### R03 Fountain fish offering

Release jabu-entry-1215 on 906b8fb92 plus harness, unchanged dependencies.
SHA256 F336270CF4FB3A08CE49F11F3487FCC190853B0F7099EC7B13B25BEF01D39D29.
run_corpus.py run with x64/Release/soh.exe, build/playthrough and
player-world/jabu-entry-{20,120}.json passed in build/jabu-entry-1215b.
The first 150-tick setup in build/jabu-entry-1215 did not start pouring
at 20. Allow 330 setup ticks for the entrance introduction. Stage child
at the feeding spot with fish on C-left. Press q61 and release q67.
Pour q66 / q61, one dropped fish, offering flag tick 113, entrance 0x28
at 480, main camera idle outside cutscene at 621 / 620. Player120 ran
1230 additional steps. No fresh movement or save reload tested.

### R03 Basement Ruto handoffs

Release ruto-1215 on 91cdc033c plus harness, unchanged dependencies.
SHA256 1768A304CE31588E680533D3B4184EE958BBD9E6A2C0013B537A88FD4B328CF2.
run_corpus.py run with x64/Release/soh.exe, build/playthrough and
player-world/ruto-carry-{20,120}.json passed in build/ruto-carry-1215c.
Stage the meeting flag before room 3 loads. Use the authored NPC and
dialogue. First conversation flag 342/341, seated 662/661. A at tick 720
occurred during shock recovery on Player120. Next A at 760 started pickup.
Both sides agreed on lift 766/764, release 815/813, second lift 866/864.
Player120 recorded 5460 steps and poses. Prior Original20 attempts retained
in build/ruto-carry-1215 (outside pickup range) and suffix b (ended after
set-down). No forced carry state. No claim of carrying to the next room.

### R03 Ruto across the basement shutter

Release ruto-cross-1215 on 0c8272898 plus harness, unchanged dependencies.
SHA256 C292A2360A54B9F0EF062D3D51057C1B9C94CE1C25F931F9D5FC4A02EFEDE2C6.
Same run_corpus.py command as above with the extended ruto-carry pair,
output build/ruto-cross-1215. Both passed. Walk from tick 900 and press
A on the first world poll offering a sliding door while carrying Ruto.
No forced door action or room change after setup. Room 14 settled outside
cutscene at 964 / 962. Both took 98 ticks from second lift. No loss of
held actor identity or parent at any observed world boundary after that
lift. Player120 recorded 6480 steps and poses. Final x differed by 5.12
units. No assertion of identical trajectories or intermediate attachments.

### Temple Longshot landings (2026-12-15)

95aea7d70 plus this harness change, libultraship 8209f34b2, torch 2ab12fe96.
Release soh SHA256 8207DBF82450F80EACFB9B78DB391E164A167B34FA0C61C1F81883EA6F3ADE58.
Run run_corpus.py run with x64/Release/soh.exe, assets build/playthrough and
player-world fixtures water-temple-longshot-20, water-temple-longshot-120 and
shadow-temple-longshot-120. All passed once in build/pull-landing-1215c.
One terminal displacement each, zero XYZ error, grounded outside cutscene,
final XZ gaps 24.09, 23.50 and 24.67 within combined cylinder radii plus
one unit. The earlier hook sample remains diagnostic. Requiring equality
failed even at Original20 (1.76 gap versus 0.14 at Player120, retained in
pull-landing-1215 and b). Earlier temple-pulls-1215 attempts retained for
forced dialogue, floating, underwater equipment delay and aim setup.
These are staged interactions. No change to gameplay or input timing.

### Six warp pads (2026-12-15)

1abcbd474 plus this test-only change, libultraship 8209f34b2 and torch
2ab12fe96. Release soh SHA256
77A4952FB9809A136EE0ED5028624886EF8454D437AD69CD522ADDB7CA7B83DC.
Use run_corpus.py run with --exe x64/Release/soh.exe --assets build/playthrough
and player-world/ocarina-<song>-arrival-120.json fixtures. The test grants
the song, then verifies actual note recognition, choice, destination, one
departure actor, hiding, expected entrance and scene, arrival effect,
40 hidden world updates, reveal, grounding, cutscene release and walking
over eight units with effective Player120. The walk is delayed deliberately
and does not measure first-input latency.

- build/song-pads-1215 Nocturne passed (transition 294, arrival 317,
  control 422, walk 455). Child Requiem prompt came at tick 236 after
  the scripted press at 220. Retained failed assertion, no transition.
- build/song-pads-1215b Requiem, Prelude, Serenade and Bolero with
  confirmation at quantum 1621 passed (344, 367, 472, 505). Unchanged
  Minuet passed (294, 317, 422, 455). No gameplay changes.

### Progression saves (2026-12-15)

49c76ceee plus this verifier, libultraship 8209f34b2, torch 2ab12fe96,
Release soh SHA256 21A08202C704FB2DFC69ABFA9E3FC87AD2ACC63739F367359DA15A0750E545BC.
run_corpus.py run --exe x64/Release/soh.exe --assets build/playthrough
--output build/save-progress-1215 with player-world fixtures
kakariko-letter-120, anju-trade-accept-120 and sheik-minuet-lesson-120.
All three passed once. check_progress_save runs only at replay end in a
fresh corpus work/Save directory. After SaveFile and worker completion,
InitFile must change progress and LoadFile must recover inventory items,
owned equipment, quest bits, eventChkInf, infTable and itemGetInf exactly.
The slot sizes were 46672, 46770 and 46682 bytes respectively.
route_save.py independently found the gate flag, Cojiro and Minuet in
the corresponding disk files. Four test_route_save.py unit tests passed.
No menu save, cold boot, equipped gear swap or normal route claimed.

### Fresh process after a learned song (2026-12-15)

55c2ce400 plus this harness change, libultraship 8209f34b2, torch 2ab12fe96,
Release soh SHA256 6C2F571C24DB0C3A8B2EE8F92E47288778999D40B04F1974FEC0BBD8D9425DA6.
Run sheik-minuet-lesson-120 with a fresh corpus directory (allow --timeout 240).
Reuse a verified source when available. This run used the preceding checkpoint's
disposable slot, SHA256 9711141bbbfa921fc2832e1b9c8da0dc9ce70ae155596ec7b777c22f1b2780fd
before and after the run.

```powershell
python -B scripts/native-simulation/run_corpus.py run --exe x64/Release/soh.exe --assets build/playthrough --fixture scripts/native-simulation/fixtures/player-world/minuet-restart-120.json --progress-run build/save-progress-1215/sheik-minuet-lesson-120/run-001 --output build/restart-1215
```

Passed once. Private slot copied into a fresh process. Sram_OpenSave chose
0x5F4, saved quest and event flags checked, C-right played the saved Fairy
Ocarina. No debug save, placement or item grant. Prompt 212, Meadow 0x600
at 304, control 409, walking beyond eight units at 455 with effective 120.
Timed inputs start walking later than release. This does not measure latency.
Normal file-select UI and a continuous personal playthrough remain untested.
34 test_replay_runner.py tests passed including source refusal and copy isolation.

### Water Temple Lullaby panels (2026-12-16)

8a22194a4 plus this test change, libultraship 8209f34b2, torch 2ab12fe96.
Release soh SHA256 9FCB96AF88C686037A66F191B942ECB20684B02219E6FEBE9D50D97DF90A6624.
run_corpus.py run --exe x64/Release/soh.exe --assets build/playthrough
--output build/water-panel-1216b with player-world water-temple-{low,middle,high}-120
fixtures. Stage prior level, Ruto introduction complete and position near
the real panel in rooms 17, 1 and 0. Controller Lullaby triggered each
switch at tick 216. All eight collision surfaces moved together by five
units per changing world tick. Low reached -15 in 156 changes, middle 445
in 92 and high 765 in 64. All three cleared the prior level switch.
Each player-validation.json records edge and response q2581 on the same
intermediate step. Subsequent travel exceeded eight units. Main camera
travel during motion was 74.03, 40.94 and 68.21 units respectively.
No claim about display latency, panel approach or continuous dungeon play.

The first low run in build/water-panel-1216 failed the generic intermediate
camera angle requirement after the level and movement checks passed.
For a world-owned camera the verifier now checks actual main-eye travel
during post-panel movement, following the shutter check. Input, animation
and motion checks remain required. No gameplay changes.

### Forest Temple Song of Time passage (2026-12-16)

4cc1db056 plus this harness change, libultraship 8209f34b2, torch 2ab12fe96.
Release soh SHA256 39872D7269BA409336D2551E0C3F579925CEB1C3EADFADCA7C0B8693D3278DC6.
run_corpus.py run --exe x64/Release/soh.exe --assets build/playthrough
--output build/time-block-1216d with player-world forest-time-block-20
and forest-time-block-120. Both passed. Staged adult, instrument and
position near room 2 block. Both recognized Song of Time at 57 and
removed the block at 179. Visibility matched dynamic collision throughout
the approach. Player120 responded at input q2071 and crossed the center
at tick 359 versus 362 at Original20. One A input q2365 through q2370
reached room 8 at 395 versus 396. Both unloaded room 2 and left cutscene
mode with switch 0x19 set. The camera check allows measured main-eye
travel during world-owned movement as in the water panel test.

Retained setup failures in build/time-block-1216 and b (unchanged early
input during opening cutscene), c (walk stopped at closed door beyond
the block). Waited through the intro and required actual door traversal.
Paired relocating blocks are a different actor and remain open.

### Paired Song of Time blocks (2026-12-16)

0b8ef4197 plus this test change, libultraship 8209f34b2, torch 2ab12fe96.
Release soh SHA256 B04DBB7EC7C2B88B0E917E2FFC2FA1986A5069BF20F1E0AF16E993BABF095E05.
run_corpus.py run --exe x64/Release/soh.exe --assets build/playthrough
with player-world fire-entry-pair-120 and fire-upper-pair-120 passed in
build/paired-block-1216b. spirit-pair-120 passed in build/paired-block-1216c.
Adult Link staged near each pair. All recognized the song at 57, exchanged
endpoints at 179 and moved over eight units at 303. Input and response
q1801 matched in all three. Floor probes identified the specific dynamic
collision ID and expected top height at the source before the exchange
and at the destination on every subsequent world tick. Main camera travel
during movement was 58.65, 2.23 and 57.46 units respectively.
First Fire entry (build/paired-block-1216) and Spirit (b) placements
passed the swap but lacked unobstructed movement samples. Repositioned
on open floor without changing the movement checks. No gameplay changes.

### First blue portal rewards (2026-12-16)

eb264bd6a plus this harness change, libultraship 8209f34b2, torch 2ab12fe96.
Release soh SHA256 240D006B53ABF6BD28EA18890E3668951F403EB21E638BFE21E7A018FF411DC5.
run_corpus.py run --exe x64/Release/soh.exe --assets build/playthrough
--output build/portal-1216c with player-world {deku,dodongo,forest}-boss-exit-120.
Stage room 1 clear before loading the boss and remove the relevant quest
and first-use flags. Approach from outside the portal with a diagonal
stick input. All three responded on q7 to q7 input. Require portal range,
first-use flag, reward bit, transition to the expected entrance and one
scene change with reward retained. Entry / award / arrival world ticks
were 10 / 112 / 165 for both child exits (Emerald and Ruby) and
9 / 192 / 215 for Forest Medallion. No post-cutscene movement claim.
Earlier build/portal-1216 set the wrong room clear. Suffix b passed
Emerald arrival but straight movement lacked camera rotation coverage.
Both setup failures retained. No gameplay changes.

### Rainbow bridge approach (December 16)

05bc86edb plus this harness change, libultraship 8209f34b2, torch 2ab12fe96.
Release SHA256 1CFD43A794F3E6A1503F458C94DCB5A5A8175BCA1AF138FB357642AFC5E74826.
Run from the repository with a fresh output directory.

    python -B scripts/native-simulation/run_corpus.py run --exe x64/Release/soh.exe --assets build/playthrough --fixture scripts/native-simulation/fixtures/player-world/castle-approach-120.json --output build/castle-1216e

One pass. Scripted stick and A inputs, then camera-relative stick steering.
Cue 6, bridge draw/collision and event 575, control 834, 87 supported ticks
at Player120, static landing 946 and inside arrival 970. Earlier attempts
in build/castle-1216 through suffix d stopped on assertions during setup
(flyby), text advancement or insufficient crossing duration. No gameplay edits.

### First blue portal rewards in four adult temples (December 16)

6dd0b9b29 plus harness changes. Release builds temple-exits-1216 and
spirit-intro-1216. See corpus_result.json provenance in each output for
source diff, dependencies, executable and assets. Run from the repo with
fresh output paths and workspace TEMP/TMP.

    python -B scripts/native-simulation/run_corpus.py run --exe x64/Release/soh.exe --assets build/playthrough --fixture scripts/native-simulation/fixtures/player-world/fire-boss-exit-120.json --fixture scripts/native-simulation/fixtures/player-world/water-boss-exit-120.json --fixture scripts/native-simulation/fixtures/player-world/shadow-boss-exit-120.json --fixture scripts/native-simulation/fixtures/player-world/spirit-boss-exit-120.json --output build/temple-exits-1216a
    python -B scripts/native-simulation/run_corpus.py run --exe x64/Release/soh.exe --assets build/playthrough --fixture scripts/native-simulation/fixtures/player-world/spirit-boss-exit-120.json --output build/temple-exits-1216e

First three passed in a. Spirit setup assertions retained in a through d.
The separate entrance introduction flag 0xC0 was missing in a through c.
In d Link ran through the newly loaded portal and stopped 68 units past it.
In e allow 130 setup ticks after room placement and release the stick sooner.
Spirit passed. All four recorded entry 7, reward with transition 189 and
arrival 212 in world ticks. Fire and Water check vanilla event bits. Shadow
and Spirit check the completion flags written by DoorWarp1 alongside the
medallions. No production changes or continuous save claim.

### R03 first blue portal reward (December 16)

9b9342e66 plus this harness change, libultraship 8209f34b2, torch 2ab12fe96.
Release ruto-exit-1216 SHA256 7F01C12052717CF648E2488A8FAFB2B9E7A00DFDD869E336557A018088D713C5.
Use a fresh output with workspace TEMP/TMP.

    python -B scripts/native-simulation/run_corpus.py run --exe x64/Release/soh.exe --assets build/playthrough --fixture scripts/native-simulation/fixtures/player-world/jabu-boss-exit-120.json --output build/temple-exits-1216-ruto

One pass. Room 1 staged clear without the Sapphire or prior warp.
Ready portal parent checked against En_Ru1. Stick edge and movement
both at q7, 1350 Player steps across 225 high-rate world transactions.
World ticks from boss-exit.json recorded proximity 8, dialogue 0x4022
at 25, warp after dismissal 124, Sapphire and first-use flag with
transition 225, fountain entrance 0x10E at 278. Isolated arrival only.

### R09 castle save and restart (December 17)

bda08df82 plus harness changes. Release logs castle-restart-1217 and
castle-camera-1217. See each corpus_result.json for build and asset identities.
Use workspace TEMP/TMP and new output paths. The second command requires
the first command's verified disposable slot.

    python -B scripts/native-simulation/run_corpus.py run --exe x64/Release/soh.exe --assets build/playthrough --fixture scripts/native-simulation/fixtures/player-world/castle-approach-120.json --output build/castle-save-1217
    python -B scripts/native-simulation/run_corpus.py run --exe x64/Release/soh.exe --assets build/playthrough --fixture scripts/native-simulation/fixtures/player-world/castle-restart-120.json --progress-run build/castle-save-1217/castle-approach-120/run-001 --output build/castle-restart-1217b

Play_PerformSave recorded the dungeon after the bridge crossing. The game
reloaded the 46724-byte slot in process. A fresh process then opened a copy
via Sram_OpenSave without fixture placement or inventory setup. The original
castle-restart-1217 assertion expected intermediate camera motion. Retained
that failure. The revised verifier measured 79.88 units of main DUNGEON1
camera travel on world updates. Player moved 76.5 units, responded at q7
to input at q7 and completed 192 steps in 32 world ticks without gaps.
Check preserved scene, health, bridge flag, both medallions and Light Arrows.
This extends a staged approach, not a continuous playthrough.

### R09 dungeon restart to trial entrances (December 17)

b7c8b7caa Release for the hub, then trial-room-1217 with optional
walk_toward_room steering for the two branches. See corpus_result.json
provenance per run. Use the verified castle save above and fresh outputs.

    python -B scripts/native-simulation/run_corpus.py run --exe x64/Release/soh.exe --assets build/playthrough --fixture scripts/native-simulation/fixtures/player-world/castle-hall-120.json --progress-run build/castle-save-1217/castle-approach-120/run-001 --output build/castle-hall-1217
    python -B scripts/native-simulation/run_corpus.py run --exe x64/Release/soh.exe --assets build/playthrough --fixture scripts/native-simulation/fixtures/player-world/castle-trial-entry-120.json --progress-run build/castle-save-1217/castle-approach-120/run-001 --output build/castle-trial-entry-1217e
    python -B scripts/native-simulation/run_corpus.py run --exe x64/Release/soh.exe --assets build/playthrough --fixture scripts/native-simulation/fixtures/player-world/castle-west-trial-120.json --progress-run build/castle-save-1217/castle-approach-120/run-001 --output build/castle-west-trial-1217b

The controller targets a doorway only in room 1. No scene, position or
inventory override. Room deltas 1, 5, 17 passed with zero net health and
scene epoch changes. Player steps 1830, 2700, 2880. Fresh movement inputs
at q1645 in the hub and q2581 or q2761 after the second shutter responded
on the same steps. Retained unsuccessful room assertions in trial-entry
base through d (steering missed the doorway) and west-trial base (stopped
by the door before a later A press was added). No gameplay timing changes.

### R01 new game opening (December 17)

60ac29e46 plus test harness changes, libultraship 8209f34b2, torch 2ab12fe96.
Release opening-fixed-1217 SHA256 0AF8E8C97966E250E0283748939F42EBDFA5EFC9727F7B55D0CCB8BEEBA9399E.
Use a fresh output and local TEMP/TMP.

    python -B scripts/native-simulation/run_corpus.py run --exe x64/Release/soh.exe --assets build/playthrough --fixture scripts/native-simulation/fixtures/player-world/new-game-opening-120.json --timeout 420 --output build/new-opening-1217b
    python -B scripts/native-simulation/route_save.py build/new-opening-1217b/new-game-opening-120/run-001/work/Save/file1.sav

Sram_InitNewSave with the normal child entrance, time and introduction.
Controller A advances ready messages. Check house, field, forest and house
in order during 5000 setup frames, at least 30 settled frames, three hearts,
no Kokiri Sword and no quest items. Setup does not establish cutscene timing
equivalence. Measured 192 Player steps over 32 world ticks. Input and movement
both q7. First run new-opening-1217 retained the assertion expecting camera
motion. The corrected test requires unchanged fixed-camera eye and target.
Play_PerformSave and LoadFile passed. A temporary Emerald bit added only
after writing and clearing the slot proves reload replaced blank inventory.
The saved scene was 52 and route_save found no tracked milestones.

### R01 house exit and Saria greeting (December 17)

7cc17691c plus harness changes. Release forest-greeting-1217 SHA256
A1AD23726BE77ABE9AE115C02D5171944A2DA5C7BBE2554B72AABBCD324DC673.
Use the opening run above and a fresh destination with local TEMP/TMP.

    python -B scripts/native-simulation/run_corpus.py run --exe x64/Release/soh.exe --assets build/playthrough --fixture scripts/native-simulation/fixtures/player-world/forest-greeting-120.json --progress-run build/new-opening-1217b/new-game-opening-120/run-001 --output build/forest-greeting-1217c

One scene change to 0x211 at tick 65. Cutscene 66, greeting flag and
Player120 control 377, stick travel 39.27. Both movement edges responded
on their due steps (7 and 3241). 1560 steps, no observation gaps. Save
and reload retained the info table and forest scene. Source slot SHA256
ae5320d12ff2e7dde3fd389b52e5ca2ef63cfba9a28017520e48e716cbe04364 unchanged.
Retained base and b assertions from late exit and early dialogue input.
Only the single-link copy in the new run's Save directory was resaved.

### R01 connected Kokiri Sword route (December 17)

3bdc66c06 plus harness changes, libultraship 8209f34b2 and torch 2ab12fe96.
Release forest-path-1217 then forest-sword-1217 SHA256
B8E4A3B05465761DBAFF30D56E52B5643660AE4F908D1C6CA637F1C1D5505BC6.
Use fresh outputs and workspace TEMP/TMP. Run only the chest case for full
coverage. The shorter tunnel case isolates navigation.

    python -B scripts/native-simulation/run_corpus.py run --exe x64/Release/soh.exe --assets build/playthrough --fixture scripts/native-simulation/fixtures/player-world/forest-sword-tunnel-120.json --progress-run build/forest-greeting-1217c/forest-greeting-120/run-001 --output build/forest-path-1217b
    python -B scripts/native-simulation/run_corpus.py run --exe x64/Release/soh.exe --assets build/playthrough --fixture scripts/native-simulation/fixtures/player-world/forest-sword-chest-120.json --progress-run build/forest-greeting-1217c/forest-greeting-120/run-001 --timeout 200 --output build/forest-sword-1217c
    python -B -m unittest discover -s scripts/native-simulation -p test_route_save.py

Both continued the verified greeting save. Stick steering follows XZ points
and literal ladder/crawl inputs. A is pressed at the tunnel and sword offer.
No placement or item grants. Base path attempt held up on the ladder.
Tunnel b passed with down input and transition observations (now omitted).
Sword base and b reached the chest with quarter-heart loss and unfinished
item text. Retained failures. Sword c followed the boulder loop and cleared
the text with no net health loss. Arrival 65, crawl 193 world ticks, camera
125, treasure 1006, sword 1159, 9312 Player steps. Movement at q7 and q685
on input. Play_PerformSave and reload retained equipment and chest bit 0.
Five report tests passed. The saved slot reports greeting and sword ownership.

### R02 Bomb Flower first free world update

e6d30b0b1 plus test observation, Release flower-boundary-1217, libultraship
8209f34b2, torch 2ab12fe96, SHA256 513DA70BFACAC2B939ABFD479BC516AEE3E450D5682BFF8933B30EEA7810D44F.
run_corpus.py run --exe x64/Release/soh.exe --assets build/playthrough
with --fixture build/trail-cavern-1215/trail-cavern-20/fixture.json and
build/trail-cavern-1215b/trail-cavern-120/fixture.json, respectively.
Outputs build/flower-first-{20,120}-1217. Retained Player120 assertion
(exit 2, missed entrance). Original20 passed. Both began tick 40 free at
speed 8. Original20 started at (-1422.68,1443.45,-664.81), rebounded
(yaw -23478 to -10774, speed (8 - .025) * .7). Player120 started at
(-1437.03,1437.58,-675.11), yaw stayed -23382, speed 7.975.
The older end-frame speed includes different amounts of world processing.
The different release positions remain a route sensitivity to watch.

### R02 courtyard capture and ejection

6cd9efe57 plus this change, libultraship 8209f34b2, torch 2ab12fe96.
Release courtyard-travel-1217 SHA256
E99C9561FDABCFD74E201C2E0BDBD972AB9D44AC6FB10AD892D8E18717021099.
Run python -B scripts/native-simulation/run_corpus.py run --exe x64/Release/soh.exe
--assets build/playthrough --fixture scripts/native-simulation/fixtures/player-world/courtyard-capture-{hz}.json
--output build/courtyard-1217e{hz} for 120 and 20. Stage child Link near
patrol 0 before Zelda flees. One A press. Both passed with ejection flag 51,
exterior 79, idle 131. Stick q1441 responded q1441 at 120. Displacement
86.57 vs 79.11 at 20. Camera eye travel 51.17 vs 43.48. No claim of
identical positions or an undetected route.

Retained build/courtyard-1217 variants. Base debug file omitted patrol.
b missed detection at Player120 (zone -1), orig captured at 20 but walked
into an obstruction and used a 120-only verifier. c120 and d120 after the
fix returned to control but counted only camera rotation. Final check
requires camera travel from recovered idle and uses the selected rate.

### R02 cavern staircase

d5a2aa908 plus test harness. Release cavern-stairs-1217 with libultraship
8209f34b2 and torch 2ab12fe96. SHA256
3765405D12EC0039C8B10EC0C867E7639DC338C8A5E84D44C3671BEF50C53945.
python -B scripts/native-simulation/run_corpus.py run --exe x64/Release/soh.exe
--assets build/playthrough --fixture scripts/native-simulation/fixtures/player-world/cavern-stairs-120.json
--output build/cavern-stairs-1217. One pass. Stage child and bracelet
near the loose plant. No spawned explosives or switch writes. Lift 7,
release 107, switch and 220-unit descent 417, main camera and idle 472.
This does not measure ascent, damage avoidance or comparative timing.

### R03 Ruto blue pressure plate

90e0f71b0 plus harness, libultraship 8209f34b2, torch 2ab12fe96.
Release ruto-plate-cross-1217 SHA256
4417C46EECCFD13DB2087796C51B1CE83DC29878E781AAD65AB0A947877B80CD.
python -B scripts/native-simulation/run_corpus.py run --exe x64/Release/soh.exe
--assets build/playthrough --fixture scripts/native-simulation/fixtures/player-world/ruto-switch-120.json
--output build/ruto-switch-1217g. Staged room 7 return flags and child position.
No direct plate activation or forced door. Lift 194, release 347, Ruto
grounded on switch 56 without Link at 383, room 10 with room 7 unloaded
at 454. World camera moved 296 units on approach. Input and response
matched at q1370, q2270 and q3001. Moved 69.77 units after crossing.

Retained attempts in build/ruto-switch-1217. Base and c requested walking
during dialogue and a scripted camera lock respectively. b released early,
d/e overshot the facing target and dropped outside the plate. f crossed but
the rotation-only coverage check missed world camera travel. g measured
main camera travel during free movement and added the post-door walk.

### R04 and R07 repeat time travel

5267a0257 plus harness. Release pedestal-wait-1217 with libultraship
8209f34b2 and torch 2ab12fe96. SHA256
3D0B765967B09F5F6BC06448A87AF214CF855FB703C4EE69777BD75F2B5A0044.
python -B scripts/native-simulation/run_corpus.py run --exe x64/Release/soh.exe
--assets build/playthrough --fixture scripts/native-simulation/fixtures/player-world/pedestal-{age}-120.json
--output build/pedestal-{age}-1217 (adult suffix c, child no suffix).
Stage temple room 0 after Prelude, prior sword pull and story scenes,
including the earlier age's sword and ranged weapon. A at q19. The game
owns the script, age swap and equipment restoration. Adult arrival 257,
idle 356 with Master Sword and bow. Child arrival 240, idle 310 with
Kokiri Sword and slingshot. Both matched stick q2521 on q2521.
Retained adult base missing offer in room 1 and b verifier mismatch
on the held WaitForCutscene frame. The action does not advance animation
until the script takes over. Check exact hold while the action persists.
No gameplay code changed. No first-pull or connected-save inference.

### R05 Fire Temple dynamic obstacles

ec51e9796 plus harness. Release puzzle-route-1217, libultraship 8209f34b2,
torch 2ab12fe96. SHA256
1FF62E73939D20BE2B0D7386934231F3A13AF865729E46D44F48493DCA3712A8.
python -B scripts/native-simulation/run_corpus.py run --exe x64/Release/soh.exe
--assets build/playthrough --fixture scripts/native-simulation/fixtures/player-world/{id}-120.json
--output build/{id}-1217. Staged adult and C-left item. Check initially clear
switches, persistence to end and final position after regaining control.
fire-totem flags 13/12/6 all set by tick 146, stick and response q1201,
ended 0.17 units from statue center. fire-bomb-wall flag 7 set tick 75,
stick and response q841, crossed 50 units past wall. Both passed once.

### R06 Ice Cavern red wall

58a7736f9 plus harness. Release ice-wall-1217 with libultraship 8209f34b2
and torch 2ab12fe96. SHA256
158725F38E36DDA77C14B861C4DF7B8BE841E0E9B3748C8F5DD2143EB3352417.
python -B scripts/native-simulation/run_corpus.py run --exe x64/Release/soh.exe
--assets build/playthrough --fixture scripts/native-simulation/fixtures/player-world/ice-blue-fire-120.json
--output build/ice-blue-fire-1217b. Room 3 adult with Blue Fire in bottle 1.
C-left q7. Initial run (no suffix) requested walking at q661 during the
119-frame pour and failed the movement assertion. Retained. b moved on
q901 at input, set switch 13 on tick 174 and finished past the wall
at x -217.55 with an empty bottle in inventory and on C-left. Passed.

### R07 Lens edges and false wall

ad04c6930 plus harness, libultraship 8209f34b2, torch 2ab12fe96.
Release lens-world-1217 SHA256
7D1F9BA2E481ADAA4EE0A5E3471417670CD758DCFAF933942E0B99F90A9D1C71.
python -B scripts/native-simulation/run_corpus.py run --exe x64/Release/soh.exe
--assets build/playthrough --fixture scripts/native-simulation/fixtures/player-world/shadow-lens-120.json
--output build/shadow-lens-1217c. Adult, staged Lens and room 2 position.
Single-step C-left at q7 and q607 toggled exactly twice on those steps.
One magic spent. Stick q121 responded q121. Crossed x326 while active
and ended at x239.21. No pixel or invisible-platform claim.
Initial room 0 run hit a hint cutscene which turns off the Lens. b crossed
but the observer lacked the world sample for camera travel. Both retained.
c observes Player and world samples and requires arrival while active.
