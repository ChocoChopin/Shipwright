# Native simulation conversion ledger

## Wall recoil displacement (2026-12-12)

Row 21. Center high-rate slash braking samples on the original
post-brake speed. The Deku Tree settled X difference fell from
7.20 to 0.34 at Player120. The 60 check was within 0.35.
No control timing change. See TESTING.md and TIMING_SEMANTICS.md.

## Static sword wall response (2026-12-12)

Row 21. One recoil and return to movement at both rates. Retreat differs
and remains open. The dungeon fixture checks actual world camera changes
under dynamic geometry ownership. No gameplay edit.

## Adult heavy slash (2026-12-12)

Row 21. Fixture-only equipment before ordinary B draw. Both rates reach
Gohma at 72 units. One four-point health change each. The verifier now
uses replay time for intermediate movement checks across a frozen world
and breaks pose adjacency only for observed heavy hit stop. The 3/1
pause count difference remains open. No gameplay edits.

## Crouch stab and Gohma (2026-12-12)

Row 21. Guard-owned stabs now begin an attack on accepted use.
Only the eye reserves a Gohma hit across world ticks. The three
Gohma attacks each changed health once. No other boss qualified.

## Landing contact (2026-12-12)

Row 21. Reapplied retained melee state to the high-rate landing window.
Gohma jump now deals two damage once, ordinary slash one. Earlier
damage in the jump case is recorded in TESTING.md. Flip finish shares
the branch but has no independent encounter test.

## Landing attack response (2026-12-12)

Rows 12 and 21, verification only. z-landing-attack-120 entered the
normal slash on all three first recovery inputs. Hostile contact and
pre-landing inputs remain separate checks.

## Guard during landing recovery (2026-12-11)

Rows 12 and 23, verification only. A 12-quantum R hold started on
the first Player120 step after each recovery began. All six edges
passed the live shield and submission checks. At the same absolute
press times, Original20 changed stance but missed protection with the
short holds. Extending each hold by six quanta produced three guarded
world boundaries. Retain the high-rate advantage. See TESTING.md.

## First eligible shield contact (2026-12-11)

Rows 01 and 23. The Z guard initializer now publishes shielding and
selects the shield model on the accepted high-rate R press. Free guard
already did this. Tests require one live AC and AT entry on press and
zero of each on release, alongside input consumption and a changed
rendered pose. Stalfos recoil exits without damage. World attacks still
resolve at their own cadence. See TESTING.md for the retained failure.

## Z stance input response (2026-12-11)

Rows 12 and 21, verification only. Sidehop, backflip and jump attack
each entered on the first eligible Player120 render. Original20 waited
5, 3 and 1 more quanta for the same inputs. Launch speeds matched.
The waiting animation returned sooner relative to launch at high rate.
See TESTING.md for transitions. First cancellable landing and enemy
contact require separate checks.

## Explicit item dispatch on Player input (2026-12-11)

Rows 01, 35, 38 and 43. A pending use request in Player_ActionHandler_0
dispatches at Player cadence. Other handler work stays world-owned.
Handler13 keeps the original eligibility, dispatch and lifetime rules.
The replay can require a specific new action on the first due rendered
pose and fails if any marked sample was skipped. Din changed from q12
to q7. Farore and Nayru also enter on q7 with the original spell counts,
costs and holds. Ocarina free play enters on q7 and cancels normally.
Original20 Din remains q12. See TESTING.md for the hardware latency limit.

## First due bottle response and timing (2026-12-11)

Rows 01, 10 and 35. Handler0 starts pours and drinks between world ticks.
The water swing and sound now agree on frame 5. A per-sip voice pulse
limits sustained requests to one per 50 ms without delaying input or
the check for finished healing. The Player lifetime clears the pulse.
Original20 keeps the legacy calculation and opportunities. The paired
fish and milk fixtures verify the outcomes. First-due Player120 submission
checks cover both presses in each, plus the existing four motion/sword
inputs. See TESTING.md for the measured boundaries and limits.

## Shoreline fish capture and release (2026-12-11)

Checklist 35 and 10. The world fish offers GI_MAX and observes Link as
parent. Player owns the swing, inventory transitions and release at frame
76. The replay checks source removal and updates of the released fish.
The water catch occurred 24 vs 30 quanta after swing start at Player120
vs Original20. See TESTING.md for the open leading-edge difference.
No gameplay timing changed in this checkpoint.

## Trade animation completion (2026-12-11)

Checklist 37, 41 and 42. Player_Action_ExchangeItem now holds the trade
presentation through the original completion point before text and SFX.
Player_Action_8084E6D4 observes the same rule for the first ready standing
get_itemB grant. The existing clip-local completion tracker resets on clip
change and passes through at Original20. Anju’s exchange, wrong-item and
reward intervals are 192, 156 and 132 quanta at both rates. Fresh input,
parent handoff, world message progression and heart countdowns keep their
existing owners. See TESTING.md for the two remaining ticks of earlier
control after acceptance.

## Kakariko adult trade (2026-12-11)

Checklist 37 and 41. Link starts the exchange on the first eligible Player
step. The Cucco Lady processes the request, choice and completion on world
updates. The replay checks one parent handoff and one trade slot replacement
on acceptance. Decline and wrong-item checks leave the slot and C-left intact.
The initial prompt and recovery timings differ across rates. See TESTING.md
for the measured boundaries. No gameplay timing changed.

## Scene script handoff verification (2026-12-11)

For items 43 and 44, scene scripts own Player cue changes at 20 Hz. A script
can start after the world-slot Player update. The current packet then holds
for five more submissions at 120 FPS until the next world boundary. Those
submissions do not count as new Player responses. The Minuet lesson checks
the consumed cue before the script advances and verifies the requested
rate after control returns. This supersedes the intermediate cue expectation
in the December 3 replay. The scheduler and game timing are unchanged.

## Dynamic supports and surface checks (2026-12-09)

The Player applies the DynaPoly carry at the world opportunity, then uses
the current geometry on intermediate steps. Presentation samples the support
transform pair before the world commits it and rebases the rider and stick
flame during display-list replay. The inventory of interactions and their
individual evidence is in [SURFACE_CHECKLIST.md](SURFACE_CHECKLIST.md).

## Surface cadence (2026-12-09)

Sinking floors keep the original 20-Hz depth recurrence and respawn check.
Water particles, waist-motion sampling for ripples, the looping slip sound and
hot-floor death flames use world opportunities. Player steps still resolve
collisions, ice friction and conveyor motion at the selected Player rate.
See [TESTING.md](TESTING.md).

## Settled C-Up camera (2026-12-03)

At 60/120 Hz, the settled C-Up view can consume the current Player focus
without a static-floor query or a minimum-health check. FOV, collision and
entry phase still follow the existing camera policy. See [TESTING.md](TESTING.md).

## Like Like grab and theft (2026-12-03)

Checklist item 28 gains a timed Like Like attachment, ejection and theft of
both equipped items at Player20 and Player120. The replay also checks the
theft message, half-heart loss and movement afterward. See [TESTING.md](TESTING.md).

## ReDead analog escape (2026-12-03)

Checklist item 28 gains a stick-only escape from the real Market Ruins grab.
Both rates match the original world-sample score sequence and release boundary.
The Player120 replay checks that no score is awarded on intermediate steps.
See [TESTING.md](TESTING.md).

## ReDead grab and button escape (2026-12-03)

Checklist item 28 gains a real ReDead gaze, grab, damage and release in
Market Ruins. The replay checks five points per fresh press, release on the
21st press, original world damage intervals and movement afterward. The
Market prerender pivot remains on the world camera path. See [TESTING.md](TESTING.md).

## Bombchu release and first-person exit (2026-12-03)

Checklist item 29 gains a real C-item Bombchu release at Player20 and
Player120. The replay checks ammo, flat-ground displacement and fuse
decrements, the B-button camera exit, and the spawned explosion. See
[TESTING.md](TESTING.md).

## Stationary bomb drop (2026-12-03)

Checklist item 29 gains a standing A-button drop at Player20 and Player120.
The oracle checks zero launch speed and the original fuse, damage and
invulnerability through the same test path used for thrown bombs. See
[TESTING.md](TESTING.md).

## Thrown bomb fuse and self-damage (2026-12-03)

Checklist item 29 gains a real C-item and moving-throw replay at Player20/120.
The test follows the released bomb through ordinary stick input, checks the
world fuse and one damage application, and verifies the invulnerability timer.
See [TESTING.md](TESTING.md).

## Game-over restart after a fatal landing (2026-12-03)

Checklist item 30 gains the no-fairy branch at Player20 and Player120. The
replay chooses No at Save and Yes at Continue through controller input, checks
one entrance reload and verifies the restored Player cadence. See [TESTING.md](TESTING.md).

## Fairy revival after a fatal landing (2026-12-03)

Checklist item 30 gains a Player20/120 comparison through the real death,
bottle consumption, revival and control handoff. The harness starts its next
pose comparison from the first resumed high-rate sample. See [TESTING.md](TESTING.md).

## Sheik’s first Minuet lesson (2026-12-03)

Checklist items 43 and 44 gain the first-visit lesson at Player20 and Player120.
The replay drives the real dialogue and repeat-back input, observes the song
and learned event, and verifies recovery. The pose oracle checks exact scripted
placements and holds the outgoing base frame during scripted walk and exit
handoffs. Scope is replay validation and a direct-boot scenario for visual
review. See [TESTING.md](TESTING.md) for the observed boundaries.

## Minuet arrival and recovery (2026-12-03)

Checklist items 43 and 44 gain the full Minuet route to the Meadow pad.
Both rates preserve the arrival effect and 40-update hidden wait, ground
Link at the same place, and resume the selected rate on forward movement.
The oracle validates the held frame at the cutscene exit handoff. See
TESTING.md for the test setup and measured boundaries.

## Farore’s Wind return and arrival (2026-12-03)

Checklist items 38 and 44 gain a real set, confirm, reload and recovery route.
The harness observes one scene lifetime change approved by the saved return
point and validates the 21-update hidden arrival, point consumption and
restored Player cadence. See TESTING.md for the receipts and boundaries.

## Nayru’s Love cast and expiry (2026-12-03)

Checklist item 38 now covers the actual Nayru cast and the entire protection
interval. The test observes spell spawn, casting holds, magic cost, 1,200
world-owned timer updates and expiry at both rates. The shorter Player120
cast follows the authored frame endpoints and world hold. See TESTING.md.

## Boomerang launch and return (2026-12-02)

Checklist item 33 gains native fixture coverage for a single C-item release
and catch while moving. The online receipt checks world ownership through
EnBoom’s active timer. The full Kokiri route verifies return at update 20 and
the shorter route exercises early return. The Player animation oracle checks
the held base frame for the two running actions that sample by gait phase.
See TESTING.md.

## Running autojump and landing roll coverage (2026-12-02)

Checklist item 13 adds the Kakariko running edge departure, automatic jump and
landing roll at 20 and 120 Hz. Both routes finish on the lower floor without
damage. The jump height difference comes from movement before takeoff, with
the same impulse and launch-relative arc. See KNOWN_DIVERGENCES.md and
TESTING.md for measurements. Runtime source is unchanged.

## Hard landing damage and stun coverage (2026-12-02)

Checklist item 13 adds the two fall-damage bands at 20 and 120 Hz. Each
landing charges once, holds its 10 or 20 world decrements and allows movement
when recovery ends. The longer drop’s first decrement differs by one world
tick. See TESTING.md and TIMING_SEMANTICS.md for the phase boundaries.

## River fall-to-swim coverage (2026-12-02)

Checklist item 13 gains a matched Zora’s River route covering initial water
entry and re-entry below the waterfall. Both rates finish swimming with no
health loss. The replay records the short-input stroke difference separately.
The existing runtime is unchanged. See TESTING.md for the route and receipts.

## Ledge release and authored ladder coverage (2026-12-02)

Checklist items 13, 15 and 16 gain matched native cases for A release from the
Kakariko ledge and the Kokiri ladder’s upper dismount. Both rates finish
grounded at the expected height with unchanged health. The cases reuse the
existing build and online assertions. See TESTING.md for scope.

## Ledge climb response (2026-12-02)

Checklist item 16 covers a real Kakariko ledge grab and climb. Once Link’s grab
animation permits climbing, high-rate input tests current stick strength. The
spin gesture ring keeps its world clock and the original20 path still uses the
ring. See TIMING_SEMANTICS.md and TESTING.md.

## Kokiri Shop purchase coverage (2026-12-02)

Checklist item 46 adds the real Deku Nut refill flow. The 20 and 120 Hz cases
buy once, debit 15 rupees and restore Link’s controls. Test pose accounting
recognizes the existing shop draw-suppression flag. The world shop state
machine, sale callbacks and gameplay timing are unchanged.

## Bow and eye switch coverage (2026-12-02)

A normal bow release at 20 and 120 Hz spends one arrow and hits a real eye
switch on the same world tick. The switch latches in its existing world update.
This adds focused evidence to checklist items 31 and 46. Gameplay code is
unchanged. See TESTING.md for the fixture bounds.

## Pickup and latching switch coverage (2026-12-02)

Checklist item 46 gains a matched route for a green rupee and the authored
upper floor switch in Dodongo’s Cavern. Credit and latch changes stay on world
steps, and the latch persists when Link walks off following the attention
cutscene. No runtime gameplay code changed. See TESTING.md for the receipts.

## Large chest and Minuet departure coverage (2026-12-02)

Checklist items 42–44 gain real large-chest and warp-song departure fixtures.
The Bomb Bag fixture drives the long opening through item presentation and
control return. The Minuet fixture observes confirmation, the warp effect's
world countdown and the Sacred Forest Meadow transition request. The test
oracle accounts for the world step that hides Link after admission. Runtime
gameplay code is unchanged. See TESTING.md for phase evidence and limitations.

## Dungeon progression and ocarina coverage (2026-11-29)

Checklist items 42–43 gain native checks for a small chest, an authored unlocked
shutter, ocarina cancellation and the Sun’s Song world effect. The test oracle
recognizes the shutter's walking blend and closing cutscene handoff. See
TESTING.md and COMPATIBILITY_REVIEW.md for variant limits and the failed probes.

## Heart container progression (2026-11-29)

Keep the minimum get-item hold on the world clock. The real heart-container
pickup fixtures cover the reward, collectible flag and exit from Link's item
action after message dismissal. See TIMING_SEMANTICS.md and TESTING.md.

## Locked-on strafe (2026-11-29)

Convert the strafe action's velocity approach, reversal braking and travel-yaw
convergence to Player elapsed time. Convert its shared left/right animation
blend increment to the same clock. The matched fixtures reverse direction while
locked onto a real Stalfos. See TIMING_SEMANTICS.md and TESTING.md.

## Targeted block-release freeze (2026-10-31)

Reproduced main shield recoil remaining active throughout the Player120 run after
successful block and immediate R release; the matched original20 run recovered.
Add the missing high-rate exit when upper-body recovery is no longer busy. The
new block-release20/120 fixtures assert resumed movement, unlike the old block
fixture's damage-only gate. Skeleton flashing fix is now human accepted.

## Recovery and death-animation follow-up (2026-10-31)

Original roll braking confirmed in source and engine; optional smooth recovery
retains accepted momentum and defaults on. Targeted sword recovery preserves the
original terminal opportunity plus a pure visual stance handoff. Selected Stalfos
fractional animation uses equivalent Euler branches to avoid intermediate limb
detours. No new enemy scheduling, world timing or framebuffer queue. Compact
comparison, build identity, retained failures and human limits: TESTING.md.

## Shield and selected Stalfos discontinuities (2026-10-31)

Player prepared-packet shield transitions gain a50ms local visual handoff without
delaying live blocking. Selected Stalfos radial sidestep, heading progression,
spawn Y/scale, hitstop rendering ownership and breakup-matrix handoff corrected.
Canonical20 bypasses these high-rate operations. Six focused cases passed; see
TESTING.md for the retained verifier failure, build identities and motion limits.

## Arena controls and roll recovery (2026-10-31)

Right bumper toggles requested20/120 once per press using port0's connected
physical gamepads; mapper-blocked input does not toggle. In the arena it toggles
Stalfos too. No gameplay button is synthesized or consumed. The disposable arena
requests normal scene teardown/reload after Player death or leaving Hyrule Field.
Ordinary saves are unaffected. Roll-to-run outgoing pose now retains its original
elapsed recovery interval while high-rate movement/input remain responsive.
See TIMING_SEMANTICS.md and TESTING.md for ownership and bounded evidence.

## Repeating outdoor Stalfos setup (2026-10-31)

The human test now uses one owned type2 enemy in Hyrule Field, admitting its
existing temporal work without type1's original home-height floor. A world20
40-update post-destruction wait supplies a fresh opponent and restores health.
Scene lifetime owns the test actor; ordinary saves/enemies are unchanged.
See STALFOS120.md for the confirmed vanilla pit behavior and TESTING.md for checks.

## Upper Forest Temple Stalfos and slope/void (2026-10-31)

One opt-in type1 Stalfos has fine-step motion/animation/pose and explicit Player
contact sampling. AI, timers, damage consumers, effects and all other enemies
remain world20. Original20 remains available. STALFOS120.md records source owners;
TESTING.md records bounded qualification. Human duel acceptance is pending.

The long-slope run reaches an actual static void surface and starts the original
world transition. The new fixture tests that handoff instead of requiring120
during respawn. This closes the misclassified admission failure; it does not
claim identical20/120 trajectories or justify changing shared floor hysteresis.

## Air steering/braking (2026-10-30)

func_8083DFE0's raw airborne velocity/yaw increments now use duration adapters,
retaining canonical clamps and zero-speed reversal. Ordinary-ground20/120 fall/
landing, next-frame motion and startup pass. Canonical51 slope hashes match.
The longer120 slope still reaches a void; no whole-terrain equivalence claim.
See TESTING.md for the corrected helper and retained integration limitation.

## Traversal and analog escape (2026-10-30)

Uphill push acceleration and ledge-hang yaw use existing elapsed-step adapters.
Analog struggle preserves original world-sampled integer scoring; fresh A/B
bonuses remain Player-rate. Action/scope/lifetime resets own the retained angle.
Uphill20/120 operation checks pass; analog freeze20/120 has identical35 points,
61 passive opportunities and q372 ice break. Button-only escape and next-frame
motion regressions pass; temporal249/tooling160 pass. Ledge experience and actual
enemy grabs remain manual checks; the longer slope trajectory is unresolved.
See TESTING.md for source reuse and retained verifier failures. No enemy retiming.

## Motion/effect ownership (2026-10-30)

Repaired swim entry/turn/rise, dedicated slope slide acceleration/yaw, small-object
attachment settle, void countdown, Bunny Hood spring/RNG and repeated scoop/slide
audio. Twelve bounded20/120 cases pass, plus next-frame input, startup, CLI48 and
tooling160. Results are reused where source paths stayed unchanged. No world
actor retiming. Bunny ears remain20; uphill slope slowdown and the retained long
slope/void trajectory divergence are still open. TESTING.md records exact limits.

## Gallery, fishing and carry clocks (2026-10-30)

Gallery closing and failed/heavy lift recovery consume world opportunities.
Fishing manual blend advances authored frames with Player duration, using the
existing fractional sample loader. Eight20/120 checks pass, plus next-frame
motion and startup. Canonical heavy251 hashes unchanged. The heavy fixture crash
was an omitted original carry flag; corrected test setup, retained crash evidence.
No blanket minigame/carry qualification; see TESTING.md.

## Push/pull and lift coupling (2026-10-30)

Player's Dyna intent producer is now world-owned. Real Armos push/pull20/120
passes with identical intent counts/magnitude and actor step cap. Real Fire
Temple lift20/120 passes with identical rise and no support-height drift.
No platform motion code changed. Current next-frame input check and ordinary
startup pass. These are four bounded mechanic cases, not all-platform coverage;
see TESTING.md for build reuse, retained verifier failures and source identity.

## Hookshot, freeze/electric and spell waits (2026-10-30)

Repaired direct hook displacement/pitch/continuous rumble, frozen passive ramp/
struggle/damage opportunities, electric recovery and the signed spell hold phases.
Ten focused20/120 cases pass, plus the existing next-frame motion check. Real
spell inputs are covered; hook latch and damage entries are controlled handoffs,
not enemy-hit or hookable-target qualification. Native CLI48/48 and startup pass.
See TESTING.md for build reuse, verifier failures and exact evidence limits.

The December 10 Ice Cavern replay verifies real contact and anchor tracking
against the moving Freezard. `ArmsHook_Shoot` owns the per-world pull vector
and writes a one-time position correction when the hook returns to Link.
`Player_Action_80850AEC` scales the pull by the Player step duration and
applies the return correction whole before entering the existing landing
action. The hook's return as Player's child identifies the handoff. There is
no new retained state or reset. See TESTING.md for the paired replay.

## Bean exchange and recovery (2026-10-30)

Corrected two action-owned countdowns (80-tick bean wait, four-tick grounded
small-hit recovery) and an early-world-producer exchange-offer/input handoff.
The bean test uses actual soil and C-item input; the knockback test uses the
public actor request and real damage/action setup. No world actor retiming.
Both rates pass their bounded checks; final-build dialogue/mount/input regressions
pass. Canonical bean hashes match at all111 boundaries. See TESTING.md for the
one failed candidate, exact source/build reuse and compact evidence.

[COMPATIBILITY_REVIEW.md](COMPATIBILITY_REVIEW.md) is the current mechanic-level
source review and remaining work list. It supersedes no historical evidence and
does not qualify all actors merely because the shared collision bridge exists.

## Hover and locked-door continuation (2026-10-29)

PlayerTemporal now distinguishes the actual hover velocity reset from free fall,
and the shared slippery branch scales speed/turn increments per Player duration.
An intermediate locked-door acceptance records one world notification fence;
Player waits and world lock then finish together without delaying input acceptance.
Ownership/lifetimes: TIMING_SEMANTICS.md. Focused tests and identities: TESTING.md.
Hover hold and capped movement, real locked EnDoor handoff, burning-stick expiry
and next-frame control are covered. Ice and DoorShutter share corrected source
but were not independently exercised. No world actor cadence/pacing change.

## Playthrough sprint (2026-10-29)

The accepted accumulated gameplay/presentation work is checkpointed and pushed
as `57cac8a50`; the persistent ordinary-playthrough launcher is `e15213331`.
Player120 and world20 scheduling remain intact. Burning stick/fishing recovery,
shock, body burn, Hover Boots countdown and both door waits now retain their
world-owned opportunities. A narrow pending FOOTSTEP event preserves flame
extinguishing across intermediate steps. Disabled/cutscene input matches the
canonical outer Player policy. Exact units/reset semantics: TIMING_SEMANTICS.md.

Built and ran status-cadence20/120 and next-frame-motion120 once each; all pass.
The paired status runs match40 shock ticks,20 natural burn ticks,3 health-loss
pulses, expiry and injected extinguish behavior. At120,400 intermediate checks
observe no status/effect advancement. Four existing input edges retain same-step
consumption, changed pose and rendered submission. Tooling:152 tests pass.
Hover/stick/fishing/door interaction and cutscene-input changes were source
reviewed, not independently exercised in this small runtime set. This is not
whole-game qualification. The exact receipts/identity are in TESTING.md.

## Horse skin presentation (2026-10-16)

CPU-deformed skin vertices now interpolate in separate graph-owned presentation
storage alongside the existing matrix interpolation. No horse action, input,
animation clock, collision or hoof callback was retimed. Skin lifetime and missing
history invalidate blending. Fourteen native helper checks and two mounted runs
passed;62 canonical boundary hashes match prior results. This is a standalone
upstream rendering candidate, not further Player/world conversion. See TESTING.md
for the compact evidence/build identity; human motion acceptance remains pending.

## Adult spin charge (2026-10-16)

The subsequent leading-edge fix preserves the original immediate first charge
gain. Too-early700ms releases cancel at20/120;708.33ms releases spin at both,
and120 executes on that same sampled release opportunity. Six focused cases
passed in `spin-boundary-02`; the earlier `spin-boundary-01` failure is retained.
No extra Player step is imposed when release coincides with first eligibility.

Normalized charge increments now use elapsed Player time; wind-up completion
uses the existing legacy animation opportunity. Release stays Player-rate;
magic/effects stay world20. Adult standing full-charge and non-magical early
release pass at20/120, with equal150ms wind-up and no magic consumed by the
early spin. WORLD_INTERACTIONS.md records the25ms charge-threshold refinement,
retained observer failure, exact build and untested moving/quick-spin variants.

## Aim and surface swimming (2026-10-16)

`PlayerTemporal_AimIncrement` owns signed per-50ms angular increments; the
existing angle filter owns target-based pitch convergence. Settled Subj3
camera evaluation follows current aim each Player step while entry and world
draw handshake timing stay unchanged. `PlayerTemporal_AdvanceMotion` composes
current/conveyor velocity before integration; swim drag/acceleration/buoyancy
and push convergence are duration-scaled. Canonical branches remain available.
Focused bow/slingshot/river/movement checks and53 native helper checks pass;
WORLD_INTERACTIONS.md records precise scope, shore divergence and failures.

## Independent presentation follow-up (2026-10-15)

Letterbox target/current sizes and world update timing are unchanged. A bounded
fill/scissor record in `shrink_window.c` interpolates presentation using the
existing replay fraction, restores canonical endpoint commands and drops arena
references at graph completion. `Camera_Demo9` starts a new interpolation epoch
on the first evaluation of crawl-exit cuts9601/9602. These changes are independent
of Player Hz. Build09 and 261 canonical crawl boundaries pass; the unchanged
letterbox implementation passed 57 focused command checks in Build08. The failed
Build08 camera-reset attempt and actual flash recording are retained. The corrected
build was human-reviewed: the user confirmed the crawl-exit flash fixed. Automated
capture did not validate its corrected appearance. TESTING.md records evidence. UPSTREAM_FIXES.md separates these and
earlier renderer candidates from mod-specific gameplay work.

## Ordinary world interaction extension (2026-10-15)

`PlayerContactBridge.cpp` owns retained sword samples, ordinary collider dispatch,
per-attack delivery deduplication and stable captured damage data. Body/shield
registration is restored without rerunning the world collision loop at Player
cadence. `z_player.c` accepts explicit talk edges at Player cadence; `padmgr.c`
retains message-owned edges through `PlayerTemporal_WorldInputButtons`.
No movement rate or presentation/pacing parameter changed. Exact fixtures,
remaining gaps and source review are recorded in WORLD_INTERACTIONS.md.

## Player120 presentation pacing (human accepted 2026-10-15)

The user accepted the current pre-Present visibility build with other applications
closed and authorized world collision/interaction work. Preserve that build's
movement and pacing. This supersedes the pending human status below; it does not
rewrite historical strict performance failures. See PLAYER_PACING.md for identity.

### Prior measurement status

The native SDL event backlog and DX11 vertex upload stalls have focused fixes.
Deferring the once-world visual visibility readback preserves Player cadence and
the one-frame queue limit. The initial human report of flawless VSync-on gameplay
was followed by recurring dips. A captured 33.5665-ms optional custom-equipment
load wait is now avoided by checking the existing asset index first. Canonical
idle still matches 41 boundaries; a follow-up trace has zero equipment waits.
The latest foreground minute has two missed refreshes in 7,195 frames, and the
human reports reduced but remaining dips. Strict pacing is still unresolved.
[PLAYER_PACING.md](PLAYER_PACING.md) records the failed readback-order experiment,
current source/build identity and limits of automated and human evidence.

## Idle-motion follow-up (2026-10-12)

`z_skelanime.c` selects equivalent Euler keys for fractional Player sampling;
`PlayerTemporal.cpp` excludes inert/uninitialized actor lifetimes and safely
defaults the pilot selector before the settings context exists. No accepted
movement parameters changed. DXGI one-frame-latency pacing retains continuous
deadlines without dropping poses or enlarging the frame queue. Aggregate profiling
is opt-in. The pre-initialization queue-check access violation is fixed:53 checks
pass. Idle1440 and next-frame300 submissions have zero discards; four input edges
respond on the first due submission; canonical idle matches41 checkpoints and
startup exits normally. Instrumented throughput remains101-105FPS, so sustained
live120FPS and human animation acceptance are unproven. Both earlier crashes and
the graceful diagnostic mismatch are retained. See PASS4C_PILOT_FIX.md for paths,
source scope, executable identity, and exact limitations.

## Roll effect cadence

The current human-approved movement acceleration/braking/blend behavior is retained.
The proposed target-locomotion retiming was withdrawn after user feedback; no
claim that those legacy per-update rates are converted is made. Only roll dust
uses the existing six-quanta effect opportunity owner, shared with sword lunge
dust. This changes effect/audio-request opportunity frequency, not movement or
input cadence. Canonical20 bypasses the opportunity filter. Fixture: `roll-120`.

## Live melee terminal-pose duration

`Player_Action_808502D0` now uses `PlayerTemporal_AnimationEndHeld` before natural
attack completion at high Player rates. The final attack pose lasts one original
50-ms interval (six clock quanta), rather than one 8.33/16.67-ms substep. This is
a duration owned by the Player animation interval, reset on animation/scope/actor
changes or departure from the end frame. Canonical20 bypasses it. Recoil retains
its existing early exit; ordinary recovery cancellation is not disabled. Focused
fixtures: `player-high-rate/z-thrust-{20,120}.json`; results are recorded in
`PASS4C_PILOT_FIX.md`. No world cadence or input sampling changes.

## Human pilot correction: ordinary state2 indicators

[PASS4C_PILOT_FIX.md](PASS4C_PILOT_FIX.md) qualifies ordinary world-produced Navi
alert and idle/fidget state at120 with walking. Only NAVI_ALERT/IDLE_FIDGET were
newly admitted; coupled-state masks remain closed. Hint handlers/clearing retain
world20 opportunities, fidget choice retains world20 RNG, and status now retains
admitted scheduler Hz across host-frame resets. One live-like case, one slash120,
one exact canonical idle comparison and startup passed; no broader campaign.

## Pass 4C completed scope

PlayerContactCore.hpp and PlayerContactBridge.cpp own bounded sign contact reservations and world20 response delivery. PlayerTemporal.cpp binds lifecycle and phase hooks. z_player_lib.c produces sweep availability and admits only known sign cylinders without body overlap; z_en_kanban.c reads captured animation only for bridged hits. Ordinary/Z-sign60/120 contact, rejection, canonical regression and local selection are qualified; human play is pending and broad combat is unconverted. See PASS4C.md for identities and compact receipts.

Baseline under investigation: upstream `develop` at `9eafd15fe1382c5a41e881f1b6ea87345c797d18`.
Through Pass 4A, **zero gameplay subsystems and zero actors have been rate-converted**.
Pass 3B extracts only bounded countdown/message authority at canonical cadence. The
source review below is representative reconnaissance, not a claim that every
branch of 429 actors has been audited. See [ARCHITECTURE.md](ARCHITECTURE.md),
[TIMING_SEMANTICS.md](TIMING_SEMANTICS.md), [TESTING.md](TESTING.md) and
[KNOWN_DIVERGENCES.md](KNOWN_DIVERGENCES.md) before claiming work.

## Auditable inventory and limits

### Pass 4B completed: gated fixed Player scheduler and dependency closure

The internal selector executes Player input/action, movement, static collision,
owned animation, control camera and extracted late pose at 60/120 Hz. World
actors/collision/blink/scripts/environment/HUD/message/audio remain 20 Hz. The
gate admits ordinary child idle, walking, ready-sword slash and distant friendly
targeting with default equipment/settings on bounded dry static geometry. Links
House fixed-eye walking additionally admits the tested nonclimbable static wall.
Unsupported input/state withholds remaining intermediate starts, preserves queued
logical events and resumes canonical execution at the next world boundary.

Owner: Codex on `mod/native-simulation-rates`, starting
`6153eb451a37dfc6b3bfa6f6edebece85d9e08e8`. Scope is the bounded ordinary child
input/action/movement/static-background/animation/control-camera/late-pose island
at 20/60/120, with world work held at 20 Hz. Shared world helpers retain their
original behavior. Exact canonical fixtures remain the oracle. No target damage
bridge, moving geometry, hostile combat or broader actor conversion is claimed.
See PASS4B.md for acceptance receipts, source identities, explicit omissions and
historical failures. Only internal fixtures select the gated high-rate capability.
The user's lean policy governs subsequent runs: one by default, compact successful
receipts/hashes, in-process invariants/comparisons and bounded diagnostic rings.
Default successes serialize no full snapshots/substeps. Explicit diagnostics and
failure dumps preserve needed detail; `PASS4B.md` records parity and output sizes. Cleanup manifests
replace redundant raw success archives; they do not replace comparison results.
Player-step/next-world QA is implemented. Immutable evaluated packets live within
one synchronous world draw arena. High-rate sword history/geometry advances once
per Player interval, with no global Player collider registration or target damage.
Motion/animation per-interval checks, held-target/world ownership and rendering
independence are separate gates; passing one does not establish the others.
`player-temporal-units.json` records units, continuation choices and reset owners.
Pass 4C remains the contact bridge and interactive target-contact qualification.

### Pass 4A completed: temporal core and canonical QA

Owner: Codex on `mod/native-simulation-rates`, starting `f8fe6a7fd`.
Scope: native time/rate/context types, opportunity/attack/input/contact identity,
generation/reset ownership, unit inventory and full-transaction pause/step controls.
No gameplay scaling or cadence change. Legacy operations/reset sites remain exact;
new state is sidecar metadata with explicit scene/Player lifetime. The reviewed
native helper passes 104 checks and Python tooling 139 tests. Reviewed-build
acceptance is 30 Player runs, strict phase/contact and direct purity, 15 focused
original/HUD runs, six stepped runs, 15 presentation/trace-off runs and 45 CLI
checks. Controls and startup pass. The isolated final Player/world reset ownership
fix passes six fresh canonical/purity and three stepped-sign runs plus startup;
broader results have explicit source reuse, not a second complete rerun.
No new native crash occurred. Windows command-lock evidence and earlier findings
are retained. PASS4A.md and `build/pass4a-03/final-acceptance.json` record exact
identities, totals, omissions and the next boundary. No higher-rate admission.

### Pass 3D completed: canonical Player pose/contact extraction

Owner: Codex, `mod/native-simulation-rates`, starting at
`ce54b58bb94d5fc695494fb70a6c6aa1e98bd3d7`.
Claim: bounded ordinary child Player pose/contact authority at the existing late
skeleton slot, immutable same-transaction presentation, whole legacy fallback,
and direct CPU purity verification. No timing units, action cadence, collision
scheduling or high-rate support change. Authority uses the unchanged canonical
callback arithmetic and existing reset sites; packet storage expires with the
graphics transaction. Native source checkpoint `857722ae8507cb84aca9ed2d823fc4ffc187fec4`
passes all 30 canonical Player runs, direct purity and 20 admission negatives.
Focused presentation evidence totals 45 runs (39 source-verified reuse, six on
the final build); 24 broad regression runs, 131 Python tests, 43 CLI checks,
graceful controls and ordinary startup pass. See PASS3D.md for exact evidence,
omissions and unchanged dependency pins. No new native crash occurred.

### Pass 3C completed: design/reference work, explicitly reduced acceptance

Owner: Codex, `mod/native-simulation-rates`, starting at `39344b1c4`.
Scope: bounded Player pose/contact ownership design, optional semantic observation,
canonical fixtures, and the Player-rate/world-20 boundary. No authority extraction,
timing primitive, gameplay rate conversion or actor admission is claimed. Runtime
targets are now 20/60/120; 30-Hz gameplay is deferred, with cheap fractional math
coverage retained. Opt-in Player snapshots now observe joint/body/attachment
geometry, active windows, collider flags/registration, combo state and real sign
contacts at their original phases. Ten canonical fixtures cover idle, slash,
third-attack combo, shield posture, Z attack, turn/move attack, static wall and
ordinary/Z-targeted sign contacts. Observer counters have fresh-process lifetime;
gameplay field units/lifetimes and the extraction graph are recorded in PASS3C.md.
At the instrumentation checkpoint, the original 36 runs match Pass 3B exactly,
all 30 new Player runs and their phase/target-consumption analysis pass, and
43 native CLI checks and 129 Python tests pass. The final campaign also passed
the 36-run original purity-on corpus, the 24-run HUD/message purity-off corpus
and its phase analysis, plus 31 TLUT and 20 coverage checks. The HUD/message
purity-on campaign stopped after nine successes on a new startup exception
0xc0000005 in `hud-zero-input/run-001`; 14 runs remain unattempted. No reproduction
or debugging followed before the later explicit crash-fix authorization.
PASS3C.md and ignored `pass3c-evidence/crash-stop.json`
record that historical boundary, when the claim was not yet accepted. The later
repair and user-approved acceptance below preserve those stopped receipts and
the Pass 3B references.

### Pass 3C crash-only renderer repair (scoped dependency change)

Owner: Codex. User-authorized scope: fix and validate the retained crash, then stop.
The fault is a resource-backed I4 importer reading a 128-byte magic-meter request
from a 64-byte image at the end of its owned file. This is renderer application
source failure, not a gameplay timing conversion. Source/row strides are bytes;
row counts and requested texture dimensions keep their existing convention.
`CopyTextureResourceRows` stages only a short resource request, retains available
bytes and zeroes missing bytes. The scratch buffer has one-import lifetime; the
resource's existing shared ownership remains intact. Valid resources retain their
original path and dimensions. Raw/replacement pointers and other decoders are
outside this fix. TLUT keeps its API and behavior through the shared extent helper.

The separate dependency commit is `9280b17ddc504da6630892a46440e86be41ac571` on
`ChocoChopin/libultraship`, branch `codex/i4-resource-bounds`; the root pin and
branch hint advance together. The reviewed source payload is three files only.
The Release build, 24 texture checks, 31 TLUT checks, 129 Python tests and 18 focused
fresh-process replays pass. All 18 execute the bounded magic-meter path; exact
canonical state/events and direct helper purity are preserved. Twelve traced HUD
runs pass phase/input/paint checks. The old failed run and both preserved reference
executables remain unchanged. See PASS3C.md and ignored
`build/pass3c-crashfix-01/crash-resolution.json` for source/build/asset bindings.

The refreshed inventory contains 2,433 files / 697,288 lines, 1,525 candidate files /
63,860 candidate lines; all 430 actor claims remain unclaimed. Two scans are
byte-identical across all four generated outputs. No timing edit or actor admission
is claimed. The repair stopped at the user's model-switch boundary. The user's
subsequent continuation authorizes the remaining acceptance gates, now using fresh
`build/pass3c-resume-01` paths and the same bound repaired executable. Existing
reference/failure receipts remain unchanged; same-executable matrix prerequisites
and the reused completed HUD matrix are accounted for explicitly in PASS3C.md.
The repaired continuation has passed all 90 canonical runs and their strict
analyses. A later 120-second presentation timeout retains 75 exact snapshots
and active output through the cutoff, with no native exception marker. The
continuation under `build/pass3c-resume-02` used a 300-second presentation
allowance. The user then explicitly trimmed repetitive testing. Accepted coverage
is 90 canonical plus 135 matrix replays, including 42 Player variants; 43 CLI
checks, focused controls and ordinary startup also pass. The remaining 48 Player
variants and 39 startup-stress runs are omitted, not accepted as passing.
`build/pass3c-resume-03/final-acceptance.json` binds the completed reduced scope:
225 replays / 21,381 snapshots, two engine controls, no new native crash, retained
timeout and unchanged old evidence. All 430 actor claims remain unclaimed;
the next canonical extraction is unstarted.

### Pass 3B completed (bounded authority extraction, no rate conversion)

Owner: Codex. Runtime checkpoint: `ae9c2bfc2dfa778712da05b118bbceb3727316ef`.
Only ordinary main countdown and English null-talker 0x1043 authority moved,
at their existing late HUD/message slots. Whole-profile rejection retains the
legacy path; per-transaction packets are immutable and not a second authority.
Eligible-call units, reset/lifetimes, STOP duration, prior-digit warnings and
message entry-mode/DoAction/icon timing are unchanged. All original and new
canonical corpora, direct helper/admission/control checks, both presentation
matrices, CLI/startup/TLUT/tooling gates and focused review pass. PASS3B.md owns
the exact source/build/asset identities, counts, retained failures and limitations.
No actor claim changed and no higher-rate gameplay conversion is claimed.

The accepted Pass 3B inventory covers **2,432 files / 697,043 source lines**,
with **1,524 files / 63,848 candidate lines**. All 429 table actors resolve to
source; one separately registered actor remains outside that table. All 430
actor claims remain unclaimed. The four generated files are byte-identical
across two scans at this runtime checkpoint; these are heuristic denominators,
not proof of conversion or exhaustive per-field auditing.

Run from the checkout with the intended Python interpreter:

```powershell
python scripts/native-simulation/inventory.py
```

The standard-library-only scanner reads Git-tracked `.c/.cpp/.cc/.cxx/.h/.hpp/.inc`
files in `soh/src`, `soh/include`, `soh/soh`, `libultraship/src` and
`libultraship/include`. It does not read ROMs or extracted asset packages.
Generated source references under `soh/assets`, extraction tools, and nested
third-party dependency implementations are outside its declared scope. Current
extraction data is not required to run it. Initialize libultraship first.

Committed inventory files:

| File | Meaning |
| --- | --- |
| [inventory/summary.json](inventory/summary.json) | Source/submodule revision, every scanned file's SHA-256 and line counts, explicit rules, limitations and class counts |
| [inventory/timing-candidates.csv](inventory/timing-candidates.csv) | Deterministically ordered path, one-based source line, candidate classes and matching rule IDs |
| [inventory/actors.csv](inventory/actors.csv) | All 429 non-unset entries from `soh/include/tables/actor_table.h`, source mapping and actor description |
| [inventory/unmapped-actor-sources.csv](inventory/unmapped-actor-sources.csv) | Overlay source outside the legacy table: `ovl_En_Partner/z_en_partner.c` |
| [actor-claims.csv](actor-claims.csv) | Human-maintained work ownership/status; regeneration never overwrites it |

Initial snapshot: **2,422 files / 694,621 source lines**, of which **1,516 files /
63,411 lines** match one or more heuristic rules. All 429 table actors resolve to
source. `En_Partner` is separately registered in
`soh/soh/Enhancements/ExtraModes/IvanCoop.cpp:19` and has its own claim row.
Unset table slots are not actors. Overlay files, actor IDs and live instances are
different denominators; actors with variants need multiple fixtures.

The Pass 2 runtime-checkpoint inventory covers **2,427 files / 695,783 lines**, with
**1,521 files / 63,630 candidate lines**, at runtime checkpoint
`68cd6a6520dcc9e3c4147fbc9dec62cd2f702417`. The additional files are replay and
observation seams. The denominator remains 429 table actors plus En_Partner;
all 430 actor claims remain unclaimed, with no conversion implied by a fixture.

The accepted Pass 3A inventory at runtime checkpoint
`b14ea69cea954685803aa8d334a5424f8bdde190` covers **2,430 files / 696,478 lines**,
with **1,523 files / 63,699 candidate lines**. It includes the two observation
headers and the separately reviewed dependency helper; libultraship is pinned
to `c6bbb8c328938c115f4a1cbeaca3d00a4502269d`. There are still 429 table actors,
one separately registered actor and no missing table sources. All 430 claims
remain unclaimed. These counts are heuristic coverage denominators, not proof
of conversion or complete per-field auditing.

The Pass 2 checkpoint's candidate class counts overlap: A 28,129; B 7,896; C 3,635;
D 32,702; E 31,929; F 3,234; G 38,370; H 8,002. Class I cannot be diagnosed by regex.
These are **not** numbers of defects, necessary edits or independently verified
temporal dependencies. The scan includes comments, strings, prototypes, reads,
audio sample counters and non-temporal loop indices. It misses aliases, opaque
fields, interprocedural timing and many direct assignments. Never bulk-replace
matches, and never infer rate safety from zero matches.

Line anchors below refer to the baseline; find the symbol again after rebases.
The file hashes make a stale inventory detectable. Regenerate after a source
change, review new/deleted actors, and carry claim history forward manually.
The scanner accepts `--output .tmp/native-simulation-inventory-check` for a local
repeatability check; output outside the checkout is rejected.

## Claim and completion protocol

Claim a narrow subsystem row below, or one actor row in `actor-claims.csv`, before
editing. Record owner and branch/worktree in `owner`; never take another active
claim silently. Complex coupled actors (boss and projectiles, horse and rider,
minigame controller and targets) need a named joint owner or explicit interface
agreement. Shared helpers must have their contracts approved before bulk callers
are changed.

Allowed actor statuses are `unclaimed`, `claimed`, `audited`, `converted`,
`verified`, `blocked`, `excluded`. Representative reading in this document leaves
an actor `unclaimed`. `audited` means the full selected source scope and helper
contracts were inspected, with a field-by-field unit sheet; it is not a test
result. `converted` is an implementation milestone, not advertised rate support.
`verified` requires all gates below. `excluded` must state why and must not make a
scene containing that actor rate-supported. A released claim retains its audit
record and owner history in its linked notes.

Each row has `claim_id`, `owner`, `status`, `audit_commit`, `conversion_commit`,
`classes`, `tests`, `divergences`, `notes`. The actor catalogue resolves a claim
ID to sources. In `notes`, link a review sheet recording:

1. Actor variants/parameters, update/draw/limb callbacks, initialization/reset,
   spawn/death/culling/pause behavior, fields, original units and reader/writer
   sites. Include hidden `unk_*`, function statics and enhancement hooks.
2. Temporal classes A-I, chosen helper/clock for each field and return-value
   semantics. Distinguish a per-step rate from displacement, geometry, impulse,
   collision correction, lookup index or event count. Document scheduling order.
3. Tests/fixtures at 20/60/120 for the admitted Player island; world-20 dependencies, exact 20-Hz reference commit, same-rate repeat
   results, physical-time assertions, event multiplicity/order and scenario
   coverage. Shared mathematics tests alone do not verify an actor.
4. Relevant ND identifiers and evidence class. Record input phase, scene, seed,
   actor parameters, config digest and first divergent timestamp.

To mark `verified`: unchanged canonical 20-Hz trace; deterministic repeated runs
at each supported rate; invariant duration/rate checks with declared quantization
bounds; rendering-rate independence; pause/resume and scene lifecycle tests;
every deviation classified and linked. The canonical harness now exists, with a
strictly narrower envelope than these eventual multi-rate gates. Compiling or
passing a 20-Hz fixture cannot mark a gameplay conversion `verified`. Update
commit IDs and fixture IDs before closing a claim.

## Semantic inventory: shared infrastructure

The temporary Pass 2 observational claims for SYS-LOOP, SYS-RNG, SYS-AUDIO,
SYS-SAVE-SCENE and SYS-POSE/SYS-MESSAGE/SYS-HUD-TIMERS are closed as completed
instrumentation and bounded validation by `/root` and delegated replay agents on
`mod/native-simulation-rates`. This does not mark those systems timing-converted
or any actor verified. Other rows remain unassigned reconnaissance.
The symbols are starting points, not the full audit boundary.

The implemented instrumentation records full CPU draw, then synchronous test
audio mixing, then presentation before the completed-transaction snapshot.
Native normalized input accepts ports 0-3 and 32-bit held buttons; the corpus
runner deliberately admits only port 0 and 16-bit buttons, matching the audited
edge-mask scope. The Python suite passes 60 tests (29 runner, 22 math and 9
acceptance checks), and the final executable passes 36 native CLI checks. The
final 36-run corpus, 21-run presentation/trace matrix, negative control, ordinary
startup smoke, complete coupling analysis and diagnostic-change comparison pass;
TESTING.md/PASS2.md bind those results to their exact inputs and coverage.
Corpus 02's startup AV was unresolved at the Pass 2 checkpoint and remains a
failed historical fixture. Pass 3A reproduced a resource-backed TLUT over-read
and records its reviewed dependency correction and passing rebuilt-game
acceptance in PASS3A.md; the old log cannot prove the same resource identity.
Neither that renderer correction nor a successful startup is a timing conversion.
Pass 3A adds a bounded, reviewed main-countdown
and English 0x1043 message closure, new opt-in state/paint observation and eight
fixtures while preserving legacy authority. `/root` and the delegated HUD,
message and independent-review agents own that observation/design work on the
same branch; it is not a gameplay conversion claim. PASS3A.md owns acceptance
identities, stress accounting and final gates. ARCHITECTURE.md is the exact
next High implementation contract for SYS-HUD-TIMERS and SYS-MESSAGE, including
the future direct CPU-helper repetition gate and its separate purity receipt.
The existing presentation-FPS matrix does not repeat these helpers and cannot
close that gate. No purity test or authority extraction is implemented by this
design entry.
The fixed executable passes the original canonical gates and 192 startup trials.
Pass 3A adds 24 accepted draw-state runs, strict phase/input/paint/coupling checks
and 72 exact presentation/trace comparisons; the full Python suite passes 105
tests. This accepts the observation/design checkpoint, not the future extraction.
Other branches of those subsystems and all higher-rate conversion claims remain
unassigned. All 430 actor claims remain unclaimed.

| Claim ID / scope | Baseline anchors and observed semantics | Classes / conversion contract and verification focus |
| --- | --- | --- |
| SYS-LOOP: loop, retraces, rates, interpolation | `z_play.c:657` `Play_Update`, `:1652` `Play_Main`; `R_UPDATE_RATE` changes inside transitions; detailed platform flow in ARCHITECTURE | A,D,E,G,H,I. Distinct simulation, presentation, script and audio clocks; original Draw side effects are part of baseline transaction. No global `R_UPDATE_RATE` replacement. |
| SYS-ACTORS: actor scheduling | `soh/src/code/z_actor.c:2580` `Actor_UpdateAll`; freeze countdown `:2680`, color filter `:2695`, category/list traversal, talk/ocarina suppression and culling | D,E,G,H,I. Preserve traversal/spawn/death visibility and one-update latency. Admitted Player dependencies execute per Player step; unrelated actors deliberately remain 20 Hz, with explicit event bridges. Pause/freeze semantics are per timer domain. |
| SYS-PHYSICS: shared integration | `z_actor.c:1287` position adds velocity times `R_UPDATE_RATE*0.5` plus unscaled collision displacement; `:1295` applies gravity then clamps vertical velocity; `:1336` animation root motion | A,B,H,I. Differentiate authored velocity, once-only impulses, already-integrated root displacement and collision correction; avoid double scaling. Establish integration contract before actor callers. |
| SYS-MATH: step/approach/smoothing | `soh/src/code/z_lib.c:24` scaled integer step; `:49/:72` unscaled integer/float steps; `:386/:425/:514/:554` smooth/approach and integer angular variants | A,C,H,I. Multiplicative contraction is not a linear rate. Clamped/minimum-step and integer truncation require piecewise semantics plus fractional residuals. Helper return values trigger state changes. |
| SYS-ANIMATION: animation, morph and pose | `soh/src/code/z_skelanime.c:1178/:1215` Link rate `R_UPDATE_RATE/2`; `:1567/:1648` ordinary rate `R_UPDATE_RATE/3`; `:1413` `Animation_OnFrameImpl`; `Actor_UpdatePosByAnimation` | A,D,E,G,H,I. Preserve each authored timebase, reverse/wrap/terminal events and root-motion displacement. Morph blending is not uniformly exponential. Trace previous/current frame and event crossings. |
| SYS-COLLISION: AT/AC/OC, background, platforms | `soh/src/code/z_collision_check.c:2903` OC and `:3089` damage; `soh/src/code/z_bgcheck.c:2943/:2961/:3013` DynaPoly state; `z_actor.c:2710/:2731` BG setup and transform-history ordering | B,E,H,I. Collision displacements are geometric corrections, not velocities. Keep registration, resolution, hit consumption and platform previous/current transform ordering. Higher-resolution contacts need ND classification, not forced old tick delays. |
| SYS-POSE: draw authority / culling | `soh/src/code/z_player_lib.c:1789` `Player_PostLimbDrawGameplay`; weapon quad vertices `:1527/:1587`; Gohma limb callbacks below | E,F,G,H,I. Draw generates collision, body/focus/attachment positions and RNG side effects. Equivalent CPU pose work is prerequisite for skipping legacy command generation; retain old phase ordering at 20 Hz. |
| SYS-CAMERA: gameplay camera | `soh/src/code/z_camera.c:155` vector LERP; `:1247` clamp; `:1645` start-swing timer; `:1789` random wiggle; camera state families throughout file | A,C,D,E,F,H,I. Camera behavior affects input-relative motion, culling and targeting. A display-only camera interpolation does not convert camera simulation. Audit quakes and subcameras too. |
| SYS-EFFECTS: lifetimes and particle integration | `soh/src/code/z_effect_soft_sprite.c:254` acceleration then position; `:270` life decrements before callback; effect overlays and `z_effect.c` | A,B,C,D,F,G,I. Emission rate and lifetime are separate from particle motion. Allocation failure and RNG calls can influence later gameplay; cosmetic classification needs evidence. |
| SYS-TEXTURE: texture/environmental animation | `soh/src/code/z_scene_table.c:126` draw config reads `gameplayFrames` for texture offsets/modulo; arrow spin `ovl_En_Arrow/z_en_arrow.c:537`; `Gfx_TwoTexScrollEx` also carries interpolation information | A,G. Preserve physical phase/period using a phase representation; do not apply rate scaling to both authored offsets and render interpolation. Discrete texture indices remain discrete events. |
| SYS-ENV: day/night/weather | `soh/src/code/z_kankyo.c:934/:936` dayTime additions (night multiplier); `:1816` lightning has a 10% per-update jump plus random fractional drift; `z_scene.c:356` time reset | A,D,E,F,G,I. Preserve freeze/time-speed/Sun's Song and modular wrap. Lightning is a compound stochastic process, not merely one Bernoulli emission. See ND-003. |
| SYS-CUTSCENE: scripted frame identity | `soh/src/code/z_demo.c:225/:231` frame interval and equality; `:432` rewind; `:1647` dialogue-sensitive hold; `:2073` frame increment | A,D,E,G,I. Authored frame labels remain stable. Cross due boundaries exactly once, in original command order; account for hold, seek, rewind and same-frame commands. Never treat a repeated floor of script time as a new event. |
| SYS-MESSAGE: dialogue and ocarina UI | `soh/src/code/z_message_PAL.c:949/:1280` text Draw; `:1599` textDelayTimer consumption; `:3148` DrawMain and `:3551` state timer; textbox opening indexes coefficients using stateTimer `:272` | A,D,E,G,I. Some timers are also array indices. Draw drives text/gameplay progression. Separate logical script steps, continuous opening motion and button edge/cooldown; test textbox completion affects actor state once. |
| SYS-HUD-TIMERS: minigame/environment countdown | `soh/src/code/z_parameter.c:5102` Interface_Draw, static timers `:5144`; `:6052` countdown and `:6120` countup convert 20 calls into a second | D,E,G,I. This is authoritative duration inside Draw. Convert seconds and visual sliding separately; retain pause/gameover gating. Assert one decrement per second, not per display. |
| SYS-TRANSITION: fades/wipes/room changes | `soh/src/code/z_fbdemo_fade.c:44` adds integer updateRate to fadeTimer; `z_fbdemo_wipe1.c:70` uses `(speed*3)/updateRate`; transition caller `z_play.c:925` | A,D,E,G,I. Rate parameters have inconsistent directions/units; a global ratio breaks at least one family. Audit every transition implementation and entry-speed/door/camera lifecycle. |
| SYS-AUDIO: gameplay audio events and device audio | Player animation SFX `z_player.c:1819`; Epona sound-frame cursor `z_en_horse.c:611`; `soh/src/code/audio_heap.c:829` sample/update configuration | D,E,F,G,I. Timestamp gameplay one-shots and sustain/refresh events; do not multiply audio sample/mixer timebases by gameplay rate. Ocarina/rhythm timers need joint message/audio ownership and sample-clock traces. |
| SYS-RNG: deterministic random streams | `soh/src/code/code_800FD970.c:4/:12/:19/:28` shared static LCG plus variable-state versions `:47`; Gohma Draw below | E,F,G,I. Same seed is insufficient when call count/order changes. Retain exact 20-Hz sequence; trace source-site and ordinal before selecting higher-rate opportunity semantics. No global replacement RNG. |
| SYS-SAVE-SCENE: persistence/reset | `soh/soh/SaveManager.cpp` serialized SaveContext sections; `z_play.c:355/:371` Play initialization; `:614/:1136` scene/stat counters; `z_room.c:655` room timer; `Enhancements/ResetGameplayFrames.cpp:9` reset hooks | D,E,G,I. Save files are not snapshots of actor memory, function statics or RNG. Define scene-epoch reset, supported save serialization and rate-setting ownership; never serialize transient fractional accumulators accidentally into old fields. |
| SYS-PAUSE-DEBUG: pause/menu/frame advance | `z_play.c:698/:1116/:1129/:1286` frame advance and paused/gameplay/environment paths; `ovl_kaleido_scope/z_kaleido_scope_PAL.c:1295/:1322` held-page timer; `Enhancements/Cheats/EasyFrameAdvance.cpp:14` counter | D,E,G,I. Gameplay time may stop while UI/transition/audio still progress. Frame-advance must state whether it means one selected simulation step or one reference step. Debug/console mutations must enter the test log. |
| SYS-HOOKS-CONFIG: enhancement interactions | `soh/soh/Enhancements/game-interactor`, `soh/soh/Enhancements`, `soh/soh/ShipInit.hpp`; actor init/update hook points in `z_actor.c:1260/:2699` | All as applicable. Freeze fixture CVar profiles. Re-audit hook timing, gameplay stats, randomizer runtime, cheats and custom actor registration; do not claim default-mode conversion covers every toggle. |

Paths shortened to filenames in the table are under `soh/src/code` unless the
actor overlay is specified. ARCHITECTURE owns the detailed platform main loop,
controller propagation, render interpolation and CVar source map.

## Semantic inventory: Player and coupled actors

`P` below means `soh/src/overlays/actors/ovl_player_actor/z_player.c`.
An actor's CSV claim is not complete until its related shared-subsystem work is
verified. The Player needs a subclaim per row below inside its audit notes.

| Scope | Observed baseline anchors | Classes / required scenarios |
| --- | --- | --- |
| Input, locomotion, rotation, friction | `P:11776` binds `sControlInput` and runs common action logic; `P:4003` deceleration; `P:6273` knockback velocity assignment; `P:14650` slope sliding; shared physics above | A,B,C,D,E,H,I. Stationary/accelerating/running/stopping, turn-in-place, analog thresholds, air control, slopes, surface changes, roll and knockback. Input transitions occur once while held state is available every step. |
| Swimming/diving/surfacing | `P:6962` gravity plus water-dependent modification `:6999`; `:7036` probabilistic bubbles; `:13751` swim state family | A,B,C,D,E,F,H,I. Water entry/exit, surface clamp, iron boots, strokes, dives and bubble cadence; moving water and collision queries are not rates. |
| Ledges, ladders, vines, crawling | `P:4947/:4953` six-count ledge gate; `:5005` three-count gate; `:11388` delay increment; `:13289` ladder dismount; `:13370` crawl animation and sounds | A,D,E,G,H,I. Count-down/up gate phase, continuous contact, grip/release edges, root motion, landing transitions. A fractional timer cannot be used directly as an animation/index field. |
| Targeting | `P:3767` `Player_UpdateZTargeting`; `:3793/:3795/:3855` hold/decrement/reset 5/15 semantics; `z_actor.c:2718` lock-on release | D,E,G,H,I. Hold/switch targeting, talk/first-person transitions, target removal, minimum target persistence. Timer means both duration and state thresholds. |
| Combat / damage / invulnerability | `P:4468` signed intangibility contract; `:11803` negative timer increments versus positive decrement; `:11606` burn with `gameplayFrames` mask `:11665`; `:15037` melee state logic; `z_player_lib.c:1527` weapon swept quad | A,D,E,G,H,I. Damage windows, repeated contacts, shield bounce, jump attack, stick burning and fire damage pulse counts. Do not normalize signed/sentinel values into an unsigned generic countdown. |
| Epona / rider | `ovl_En_Horse/z_en_horse.c:594` speed increments; `:1028` boost convergence divided by remaining timer; `:611` sound cursor; `P:13522/:13701` mount/dismount; `soh/src/code/z_horse.c` initialization | A,B,C,D,E,G,H,I. Acceleration/braking, carrots/regen, jump and slope, fence detection, race waypoints/timing, mount/dismount and horse archery. Rider/horse order and shared attachments are joint invariants. |
| Hookshot | `ovl_Arms_Hook/z_arms_hook.c:191` countdown; `:208` distance/retraction and `:214/:216/:218` step distances; `:242` writes Player velocity; `:259` prior-position sweep | A,B,D,E,H,I. Launch, range timeout, wall strike, retract, pullable actor, Player pull, moving target/platform. Some values named velocity are one-step displacement; convert contract at both ends once. |
| Bombs/explosives | `ovl_En_Bom/z_en_bom.c:104` 70-count fuse; `:176` bounce multiplies velocity by -0.3; `:265` decrement; `:269/:318` exact fuse events; `:323` bit-pattern blink; `:356` explosion duration | A,B,C,D,E,F,G,H,I. Fuse length, pickup/throw, rebound, impact detonation, chain reactions, ten-count explosion damage interval and optional random fuse. Impact restitution is per collision, not exponential time decay. |
| Other projectiles | `ovl_En_Arrow/z_en_arrow.c:243/:247/:258` lifetimes; `:308/:429/:438` countdown paths; `:313` gravity threshold | A,B,D,E,G,H,I. Arrow/nut seed variants, parent detach, dynamic target attachment, impact and stuck-arrow expiry. Expand to boomerang, magic, enemy projectiles through actor claims. |
| Doors | `ovl_En_Door/z_en_door.c:266/:272` scaled angular step; `:281` lock timer; `:285/:297` animation-triggered opening/closing sounds | A,D,E,G,H,I. Locked/open, two directions, interrupted interaction, room crossing and coupled Player door timer. Collision and sound share animation crossing semantics. |
| Moving background example | `ovl_Bg_Hidan_Fslift/z_bg_hidan_fslift.c:77` 40-count wait; `:102/:113` 4-unit position steps; child position `:62` | A,D,E,H. Ride up/down, hookshot attachment, child block, step off/on and obstruction. Translation inheritance must use transform delta exactly once. |

## Semantic inventory: actor families and high-risk interactions

| Scope / representative inspected | Concrete dependency and implication | Required next audit boundary |
| --- | --- | --- |
| NPC dialogue/blinking; Talon `ovl_En_Ta/z_en_ta.c:1067/:1091/:1170` | Blink countdown, randomized wait and action timer; same actor owns minigame logic. A,C,D,E,F,G. | Entire NPC action graph, not only walk speed; child actors and dialogue/cutscene callbacks. |
| Enemies; Stalfos `ovl_En_Test/z_en_test.c:394/:406/:481/:655` | Attack opportunity conditioned on gameplayFrames parity, random branch, random delay and timer modulus. D,E,F,G,I. | Movement, defense, animation hit windows, damage, AI opportunity semantics, spawn/death/loot. Shared seeded RNG alone cannot guarantee cross-rate identity. |
| Bosses; Gohma `ovl_Boss_Goma/z_boss_goma.c:604/:1100/:1747` | Approach smoothing and random actions gated by `%4`/`%16`. A,C,D,E,F,G. | All boss/limb/child actors jointly; intro/death cutscenes and room-clear effects. Boss timings are not reducible to the shared actor movement helper. |
| Gohma Draw `:1968/:1987/:2087/:2104/:2134` | Random limb color consumes gameplay LCG; post-limb callback writes focus and collider spheres. E,F,H,I. | Trace even when visually cosmetic; preserve original Draw culling and callback ordering at 20 Hz. |
| Fishing `ovl_Fishing/z_fishing.c:357/:374/:2157/:2167` | File-static weather/lure/rod state; lure timer doubles as oscillation phase, modulus and duration; probabilistic fish/effect logic `:1029/:1110`; scroll `:1425`. All relevant classes. | Whole pond scenario, line/rod physics, cast/reel input timing, fish AI, bites/catch window and rewards; fresh-process reset first. |
| Shooting gallery `ovl_En_Syateki_Itm/z_en_syateki_itm.c:161/:253/:342` | Round delay 50/30, target delay 60, two independent countdowns and repeated Player freeze writes. D,E,G,H. | Controller + target actors + projectiles + reward transition. Exact opportunity/order assertions in addition to total round duration. |
| Cucco game `ovl_En_Ta/z_en_ta.c:695/:738/:771/:811` | Capture grace countdown, ten-second warning, exact intro timer equality, HUD timer and random child starts. D,E,F,G,I. | Talon, three cuccos, carry/contact rules and HUD timer side effects as one fixture. |
| Race/horse archery/bowling and other minigames | Enumerated actors and machine candidates; not individually hand-audited in this pass. | Explicit actor/controller IDs and all variants before claiming support. No inference from shooting gallery or fishing coverage. |
| Other bosses/enemies/NPCs/environment actors | Every table actor has a claim row; source candidates are available. No manual-complete claim. | Batch by shared temporal contracts after one representative passes differential gates, then verify each row. |

## Conversion ordering and exit accounting

Infrastructure/20-Hz reference capture and Draw-side-effect mapping come first.
Then shared units/math/animation and Player/camera/collision, then actor lifecycle
and simple actor cohorts, then bosses/minigames/RNG-sensitive scripts. Follow
EXECPLAN for precise phase gates; the table is not permission to implement
higher-rate behavior in this reconnaissance pass.

Read totals directly from `actor-claims.csv` rather than manually editing a
percentage. A Player island is eligible only when every reachable interaction
has passed its Player-rate, preserved-world20 or event-bridge gate; unrelated
actors may retain their complete canonical paths. Excluded interactions must be
guarded explicitly. Global scene conversion is not a pilot prerequisite.
Enhancements, Master Quest,
randomizer options and custom/mod actors are separate coverage dimensions.
An actor cannot be declared converted merely because it calls a converted
movement helper; countdowns, event opportunity, Draw writes and RNG remain.
# Pass 4B partial QA/movement/static-wall checkpoint

The subsequent targeting/fallback checkpoint preserves queued logical input
across capability scope changes and validates next-Player friendly targeting
outside the unbridged contact region. Six fallback runs and six corrected target
runs pass; earlier missing/occluded targeting coverage is retained and excluded
from acceptance. See PASS4B.md. Final canonical/render gates remain pending.

Player step/next-world QA matches continuous execution; eight representative
world opportunities stay once per world transaction. Focused movement and
static-wall cases pass at 60/120; the wall adapter includes Links House NORMAL
fixed-eye control only. Evidence, precise totals and remaining gates are in
PASS4B.md (`build/pass4b-19`, `build/pass4b-21`). Not full Pass 4B acceptance.

## Human pilot pacing/control correction (human validation pending)

Presentation limiter follows rendering FPS, independent of Player Hz. World-only
C-Up/Start/Navi-on-L edges are retained; unconverted cameras execute their ordinary
world dispatcher and retain render interpolation. No gameplay rate, world
opportunity, or profile eligibility change. See PASS4C_PILOT_FIX.md.

The sustained idle slowdown revision removes competing per-world waits whenever
render FPS >= Player Hz. Build passed; live acceptance remains with the user.
First-person pose-verifier failure is retained, not counted as a pass.

## Current-pose presentation correction (human validation pending)

The high-rate renderer now excludes the currently bound Player packet matrices
from world interpolation. The world-slot packet was recorded for interpolation,
whereas the five intermediate packets were not: mixing these could rewind Link
once per world tick. The packet pointer is cleared at transaction/reset boundaries.
Canonical20 and world matrix interpolation are unchanged. Deadline ordering uses
integer rational comparisons; the focused 120/120 arithmetic check produced the
same six-step order before and after, so no scheduling failure is claimed from it.
The compact native receipt additionally checks the due Player update has completed
before each 120/120 submission. This is submission-order evidence, not measured
physical-button-to-display latency. Human next-frame motion acceptance is pending.

Incremental build passed. One 160-world-tick live-indicator/walk run checked
960/960 due-update submissions, but rendered only710 and dropped250. It does not
pass the next-frame visible-response requirement. This slow walking fixture was
also inadequate for the user's full-speed motion complaint. The ordinary playable
build was opened for attended testing. Evidence: `build/pilot-motion/`; the initial
blank window recording is not visual proof. No broad campaign or native crash.

The user subsequently confirmed that ghosting disappeared. Fractional authored
animation sampling is now implemented for the high-rate Link load/blend paths;
canonical20 still loads integer frames. A new full-stick motion/turn/slash fixture
checks input sequence consumption, immediate response and changed pose on the
first due 120-Hz render, failing if that response frame is dropped. These checks
establish software submission behavior only, not physical display scanout latency.
High-rate presentation requests a maximum frame queue of one (ordinary mode keeps
the backend default of two). Animation fluidity and frame pacing need live review.

The first next-frame motion test failed normally at the turn at quantum67:
input consumed, response present, pose changed, but render discarded. Running at
quantum7 had passed. The failure is retained in
`build/pilot-motion/next-frame-motion`. The focused libultraship change adds an
explicit input-response submission option: backend accounting still runs, but its
frame-discard recommendation cannot suppress this new gameplay image. Present
pacing and GPU backpressure remain active; ordinary interpolation keeps its
existing discard policy. This is a dependency API change, not world retiming.

After that correction, `next-frame-preserved` passes all four response edges
(quanta7/67/91/211: run/turn/attack/run), with300/300 submitted frames and zero
discarded frames. The instrumented run took3.125s (about96 submitted FPS), so it
does not prove sustained120Hz or physical input-to-display latency. The exact
41 canonical idle checkpoints still match the retained reference. Updated normal
playable build launched for human animation/pacing review. No native crash.

### Epona mount offer (2026-10-16)
Retain the BG-produced mount offer for the current world transaction only; canonical producer/reset slots remain unchanged. One run each of horse-mount-120, horse-mount-20 and horse-carrot-120 passed in build/mount-offer-01. The 120-Hz fixture asserts mount acceptance on the exact intermediate A step (q61). Prior mounted-start fixtures did not cover mounting. No horse cadence change.

## Player/world collision boundaries (2026-12-03)

Keep Player scene probes at the authored spatial envelope, separate active
world attack shapes from private solid constraints, and carry a dynamic-floor
landing to its next world-owned consumer. Scope covers the grounded wall pass,
enemy AT/OC precedence, and the floor web and drum readers of landing distance.
Player input and locomotion stay at Player rate. World actors, damage dispatch,
and reciprocal OC remain world20. See TESTING.md for the exact checks.

## Heavy swing across impact pause (2026-12-15)

Row 21. PlayerTemporal owns high-rate attack lifetime across a single
freezeFlashTimer tick. NativeSimulationTest checks the active epoch before,
during and immediately after the freeze in gohma-heavy-120. No input delay
or additional collision pass. See TESTING for remaining feedback difference.

### R02 daytime patrol and floor cameras

PlayerCamera_AdvanceControl checks the authored static floor camera index
at the normal camera's world opportunity in the unrestricted pilot. A new
valid zone delegates to Camera_Update before high-rate camera mutation.
The existing world dispatcher retains its own height and camera conditions,
transition state and reset. No stored zone, extra floor ray, Player input
delay or change to Original20. Check courtyard-capture-20 and -120.
