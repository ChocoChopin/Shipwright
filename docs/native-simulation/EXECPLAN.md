# Execution plan: authoritative fixed simulation rates

The ledge climb now reads fresh stick input in the high-rate Player action.
The Kakariko fixture verifies the grab, stationary hang and climb at 20 and
120 Hz. The `ledge` playtest entry is prepared for visual motion and drop checks.
See COMPATIBILITY_REVIEW.md for remaining traversal and progression checks.

Current human venue is the repeating outdoor Hyrule Field duel, replacing the
claustrophobic Forest Temple sequence. Test one converted opponent repeatedly;
Original20 toggles both cadences. The earlier pair was a different unconverted
reviving variant. See STALFOS120.md for the source-confirmed pit-walking explanation.

## Slope/void resolution and one-enemy experiment (2026-10-31)

The extended slope case now checks the actual static void polygon and original
world-owned transition, rather than demanding uninterrupted Player120 during a
respawn. No shared collision tolerance was changed; different fine-step terrain
trajectories remain documented. See TESTING.md for the exact observation.

The opt-in upper Forest Temple Stalfos now has high-rate movement, animation,
pose and Player contact sampling with world20 tactical decisions. The14th
direct-boot scenario is ready; see STALFOS120.md. Next is human duel acceptance
and the existing playthrough itinerary, not automatic conversion of all enemies.
Leave the game closed until the user requests the playtest.

## Air-control follow-up complete (2026-10-30)

Raw airborne braking/yaw is repaired. Ordinary-ground20/120, next-frame input
and startup pass; canonical51 slope hashes match. The longer slope/void case
remains an open terrain check; do not broaden shared collision changes from
that artificial placement alone. The13-case menu is prepared for ordinary
playtesting. No human or actual120 enemy acceptance is implied; the Stalfos
experiment remains outstanding after the earlier compatibility work.

## Traversal/escape checkpoint (2026-10-30)

Uphill slowdown and ledge yaw are adapted; analog escape quantization is repaired
and checked against the canonical world-score/release boundary. Focused native,
next-frame and tooling checks pass; see TESTING.md for precise limits. The48-area
source review and13 named direct-boot scenarios are available. Human gameplay is
still needed for the remaining variant checks, and the retained long-slope path
divergence is not explained. Resolve that narrow question before extending the
single actual120 Stalfos experiment. No enemy code has changed.

## Motion/effect checkpoint and scenario preparation (2026-10-30)

The swim/scoop/Bunny Hood/lift/void/dedicated-slide batch passes12 focused mechanic
cases, fresh-input regression, CLI48, tooling160 and startup. See TESTING.md for
source reuse and retained slope trajectory limitations. Next repair the known
uphill slowdown and ledge yaw, investigate analog struggle quantization, and
finish the prepared human scenarios. Do not infer that all48 review rows are
fully gameplay-qualified. The actual120 enemy experiment remains last.

## Action-clock continuation resumed (2026-10-30)

The user authorized crash diagnosis. The fixture omitted the original carry flag;
it is corrected with a graceful precondition check. Heavy recovery also exposed
a real high-rate wait defect, now repaired. Gallery/fishing/carry/heavy20/120,
next-frame motion and startup pass; canonical heavy251 hashes are unchanged.
Saved crash evidence remains in build/action-clocks-20261030/crash01 and corpus03.
Continue slope/swim, mask RNG and bottle event ownership, then prepared scenarios.
No enemy work has started; it remains last. See TESTING.md for exact scope.

## Proactive gameplay continuation (2026-10-30)

The user explicitly requests further source-driven gameplay and rendering work,
not only reactive playthrough support or handoff tooling. Start with concrete
cadence defects. Bean planting, grounded small-knockback recovery and an early
BG exchange-offer gap are now corrected and covered by focused online20/120
checks. Ordinary controls remain120. TESTING.md records exact build reuse.

The user also requested a systematic compatibility list and agent review before
a player-test itinerary. The48-area COMPATIBILITY_REVIEW.md records that review,
bounded evidence and open code findings. PLAYTEST_ITINERARY.md provides ten short
sessions; known code defects remain agent-owned fixes, not user discovery work.
Hookshot displacement, frozen/electric timing and spell waits now have bounded
repairs and focused20/120 engine evidence. Block intent and real lift support now
also pass bounded checks. Remaining item/minigame clocks are next; see
COMPATIBILITY_REVIEW.md. After remaining repairs,
prepare direct-boot manual scenarios. The single actual120 Stalfos experiment is
last, with original tactical choice/reaction cadence; no enemy work is underway.

Moving-platform carry/render alignment remains a focused investigation. Source
review confirms DynaPoly previous transforms reset at the end of Actor_UpdateAll,
so a sixfold platform displacement must not be assumed. Test attachment, ground
contact and rendered relative pose before changing carry or interpolation. Other
remaining areas include enemy-specific damage/escape states, push/pull blocks,
hookshot arrival/release and item/cutscene handoffs. The review distinguishes
confirmed source cadence gaps from unqualified scenarios. No broad cross-product
or renderer rewrite.

## Sprint outcome (2026-10-29)

The continuation adds focused Hover Boots, burning-stick and locked-door checks;
it fixes demonstrated hover/slippery cadence defects and intermediate door-wait
ordering. Five final native cases pass, with the two unchanged stick cases
retained from the earlier build. Canonical hover/door hashes match. No broader
matrix was added. TESTING.md records failures, coverage and the latest binary.

Accepted gameplay checkpoint and persistent normal-playthrough launcher are
committed/pushed. The incremental timer/input correction passes the paired
world-status20/120 cases, the existing next-frame control case and152 tooling
tests; ordinary title startup is visibly verified. TESTING.md records limits
and the new executable identity. Next is the user's ordinary playthrough with
focused fixes for observed problems, not speculative conversion or a test matrix.


## Current direction (2026-10-29)

The user accepted Player120 movement/pacing, dialogue closure, first-person
hand/bow motion and held-arrow alignment, and chose ordinary playthrough with
focused fixes for observed defects. Historical stop/admission/pending-pilot
sections below describe earlier milestones and do not override this direction.
Horse gameplay remains world20 with accepted interpolated presentation.
Preserve the accepted executable SHA256
`625659423a25e8351daecf654054bb9169ba3c903b3fc1d605f5a2002495f808` as the
reference identity; do not rebuild merely to stamp a new commit. Current sprint:
checkpoint accumulated work, provide normal title/file-select startup with
persistent isolated saves, and correct only concrete source-confirmed gameplay
cadence defects. No broad qualification matrix or upstream PR submission.

## Current mounted pilot (2026-10-15)

Finish reliable carrot input and direct already-mounted human startup first.
The user is considering leaving Epona gameplay at20; assess the ride before
committing to coupled horse/rider120 conversion. Horse animation interpolation
is a separate outstanding presentation issue. WORLD_INTERACTIONS.md now lists
the bounded remaining gameplay checks; use ordinary progression and focused
reproductions instead of a broad campaign. Earlier high-rate-Epona requirements
below are pending that decision, not the current immediate implementation scope.

## Current direction: ordinary world interactions

The user accepted the current Player120/VSync pacing and authorized collision
with the rest of the world, including unreliable NPC talk presses. Follow
[WORLD_INTERACTIONS.md](WORLD_INTERACTIONS.md). This supersedes the historical
stop/Link-only instructions below. Preserve the accepted movement/pacing and
world20 scheduling; validate representative interactions with compact receipts.

Active human follow-up: vine timing, stationary-body vibration, crawlspace
progression and horse/rider coupling. The overhead bomb is confirmed working in
the live session; its earlier failure is unexplained and does not justify more
bomb variants. Crawling passes the focused Player120 route after preserving the
legacy ceiling-clearance envelope; the human also confirmed a round trip works.
The separate baseline crawl-exit camera flash and 20-FPS letterboxes have narrow
presentation fixes in build08, with live motion review pending. Epona is the next
test focus, followed by real game progression and fixes for observed problems;
do not start an exhaustive actor-conversion campaign. Controlled Epona needs
actual120-Hz authority alongside Link. Track the
current partial state in WORLD_INTERACTIONS.md; do not claim the slice complete.

## Idle-motion correction checkpoint

The pre-initialization input-check crash is corrected and the focused build,
53 native checks, idle/fidget120, next-frame120, canonical idle20 and startup
checks pass. Equivalent-Euler pose sampling and continuous low-latency pacing
are ready for human motion review. Preserve accepted movement. The harness still
measures101-105FPS, not sustained120; live pacing remains an open pilot issue.
Do not expand world conversion or run a broad campaign to substitute for that
review. PASS4C_PILOT_FIX.md records the retained crashes and exact checks.

## Current user direction: finish Link before expanding world behavior

Human feedback accepts the sign interaction and reports an improvement from the
thrust terminal-duration correction. Prioritize Link controls, animation/action
transitions and pacing; keep world actors at20 and assess their feel afterward.
Do not generalize world contacts or raise actor simulation rates in this slice.
The unrestricted live selector remains available. Preserve the movement feel already accepted by the user; proposed target
acceleration/turn/blend retiming was withdrawn. Current work only corrects roll
effect cadence. Controls and roll fixtures provide compact smoke coverage. Human
motion acceptance remains separate. Remaining Link areas include dodge/airborne
and water actions, item transitions, first-person controls, and sustained pacing;
completion of the current slice does not mean all Link behavior is converted.

## Pass 4C complete; stop for human qualification

Player-to-sign contact, generation invalidation and experimental local selection are qualified. PASS4C.md records the human-test build and focused evidence. Stop at the pushed handoff; the next action is human pilot feedback, not automatic broad combat/world conversion. Default one run per case and compact receipts.

This plan is for a Shipwright engine modification preserving history and canonical
20-Hz play. It proposes one Player-island architecture for 20/60/120 Hz over a 20-Hz world. Higher-frequency
render interpolation is not completion. Pass 2 established a bounded canonical
replay harness; Pass 4B now executes gated Player timing adapters internally.
BASELINE.md records the original build, and TESTING.md/PASS2.md distinguish current
runtime evidence from unresolved reliability and future acceptance gates.

## Read first and decision authority

Pass 3D completes the canonical late-slot Player pose/contact split
specified by PASS3C.md. Its accepted results, limits and identities are in
PASS3D.md. Pass 4A implements explicit Player temporal types, timing-unit inventory,
reset/opportunity contracts and canonical QA controls while retaining the exact
legacy path; its completed focused acceptance is in PASS4A.md. Pass 4B is complete with the required online diagnostic harness. Implemented scope: fixed scheduler, Player-cadence input, bounded action/movement/static-
collision/animation/control-camera/late-pose integration. These owners are now
connected behind complete pre-mutation admission and synchronous packet publication.
The internal fixture selector exercises idle, ready-sword slash, movement/turn/
attack, static wall and held-world targeting at 60/120 Hz. B at quantum 7 enters
attack at 8/7 respectively, before world quantum 12. Player-step and next-world
QA plus pre-mutation fallback pass; public selection remains closed. Final
compatibility/render gates and their receipts are tracked in PASS4B.md.
PASS4B.md records accepted evidence, compact retention and omissions. Target-response/contact
bridging remains the subsequent Pass 4C boundary.

### First interactive milestone: Press B at 120 Hz

The first experiential target is a **60/120-Hz Player island over a 20-Hz
world**, with 20-Hz reference mode. B edges must begin attacks at intermediate
Player boundaries; animation, evaluated pose, sword sweep/contact state and
necessary control camera must actually advance there. Rendering interpolation
alone does not qualify. Compare three/six Player steps with one canonical
transaction at every 50-ms endpoint without delaying intermediate input.

Runtime 30 Hz is deferred and creates no admission/QA/settings/release burden.
Keep 120 clock units/sec and steps 6/2/1. Cheap s=2/3 helper tests remain an
adversary against hardcoded /3, not a gameplay mode. Preserve authentic menu
cadences and authored animation units.

PASS3C.md and player-island.json specify the dependency closure. Global enemy AI,
NPCs, bosses, dialogue, environment, world timers, unrelated RNG, projectiles and
moving platforms do not need conversion before this constrained milestone.
They remain world20 or outside admission. Phase 5-8 expansion below is optional
future scope after the Player pilot, not a prerequisite for it.

Pass 4B integrates the bounded fixed Player scheduler and Player-owned input,
animation, camera and static pose/collision while preserving the world suffix
and exact Hz20 branch. Pass 4C should integrate authored
contact opportunities with world20 target responses and qualify the interactive
sword pilot. After Pass 4B acceptance, estimate one substantive Pass 4C, with a
possible separate qualification pass for unresolved interactive/contact cases.
This is an estimate, not a
promise of high-rate support. Each passes its canonical gate before the next starts. PASS3C.md is
the ownership specification; PASS3D.md records its bounded implementation.
Pass 3C is complete on the scoped renderer repair under the user's revised
acceptance scope: 90 canonical replays, 135 matrix variants, focused controls
and ordinary startup pass. The omitted 48 Player variants and 39 startup-stress
runs are explicit in PASS3C.md; they are not passing results. Its canonical Player
extraction successor is complete; Pass 4B is the separately authorized scheduler.

Read AGENTS.md, ARCHITECTURE.md, TIMING_SEMANTICS.md, TESTING.md, CONVERSION_LEDGER.md,
and KNOWN_DIVERGENCES.md. Source anchors refer to baseline
`9eafd15fe1382c5a41e881f1b6ea87345c797d18`; re-resolve after upstream merges.
Record each claimed subsystem, prerequisite closure, model choice, tests, evidence,
and commit. Keep unrelated work moving when a Class 3 decision is deferred.

Each phase may use several reviewable commits. The phase boundaries are dependency
gates, not estimates of effort or authorization to skip validation. Ultra/High/
Medium below recommend reasoning effort for later agents; they are not measured
model guarantees. Shared primitives and complex semantics merit review by an
independent agent; mechanical actors should consume the established contracts.

## Phase 0: reproducible baseline and safe local infrastructure

**Prerequisites:** legal compatible ROM locally, supported Windows C++ toolchain,
GitHub or public Git read access. Pass 1 established this phase and architecture.

**Files:** upstream BUILDING/MODDING/supportedHashes, pinned submodules, ignore
rules, AGENTS.md, `scripts/native-simulation/`, BASELINE.md and evidence under build/.

**Work:** preserve upstream develop identity; fork and remotes; build untouched
engine source; generate soh.o2r and extract oot.o2r with current Torch; launch if
possible; record exact compiler/SDK/dependencies and assets. Separate initial build,
process-start and interactive evidence. Establish inventory and pure math oracle.

**Tests/gate:** native build and extraction exit 0 or precise external blocker;
supported SHA1 and extraction-config entry; ignored assets; clean staged source
audit; oracle green; inventory reproducible. A blocker is not a passing game gate.

**Failure modes:** vcpkg/dependency drift, VS BuildTools omitted by default vswhere,
Python selection, global temp permissions, stale asset packages, false launch claim.
Classify failures before source edits. **Effort:** High for setup diagnosis; Ultra
for this first architecture and cross-subsystem investigation.

## Phase 1: canonical observational replay, clocks, and state schema

**Prerequisites:** Phase 0 baseline compiles; usable assets; documented portable
working directory and config. Complete any Phase 0 blocker before engine changes.

**Files:** `OTRGlobals.cpp`, `src/code/graph.c`, `src/code/padmgr.c`, libultraship
controller seam, `z_play.c`, `code_800FD970.c`, GameInteractor hooks, new test module
under `soh/soh/` and local runner under scripts. Inspect submodule seams before
deciding whether a submodule change is actually necessary.

**Work:** add opt-in canonical-only fixture boot, timestamped pad injection,
controlled clocks/seeds, non-mutating semantic snapshots and first-divergence
traces. Declare integer clock/rate types with selected rate fixed at 20. Record
draw side effects, audio/RNG calls and thread ownership. Keep normal play inert
when diagnostics disabled. Use separate process per fixture, not heap savestate.

**Tests/gate:** same fixture replays bit-identically at 20 on the same binary at
least three times; canonical traces match a reference20 build carrying the same
minimal input/clock/seed/observation seams (not the later timing refactor) for movement,
pause/scene reset, sword/shield, dialogue, seeded enemy and audio/ocarina fixtures.
Fixture failures exit nonzero, report first causal record and preserve logs.
Wall-time and physical-pad changes must not affect injected runs. Snapshot schema
includes source/config/ROM IDs and excludes unstable pointers/padding.

**Failure modes:** missing statics/seed domains; draw RNG skipped; async resource
ordering; host audio occupancy enters gameplay; instrumentation changes RNG or
order; remote control mistaken for replay. **Effort:** Ultra for initial harness
design and RNG/audio boundary; High for scoped implementation and fixture work.

**Pass 2 status:** bounded implementation and validation are complete. The opt-in
engine runner, fresh-process boot, input timeline, snapshots, strict comparator
and trace instrumentation pass the 12-fixture, 36-run canonical corpus. The
21-run presentation/trace matrix, negative control, coupling analysis,
diagnostic-change comparison and ordinary-startup smoke also pass. The Python
suite passes 60 tests (29 runner, 22 math and 9 acceptance checks), and the
executable passes all 36 native CLI checks. Corpus 02 remains failed: it completed
35 of 36 runs and retained an unresolved startup AV
before measurement. Corpus 03 was intentionally interrupted for a diagnostic
capacity rebuild, not accepted as a completed corpus. See TESTING.md/PASS2.md for
the final corpus 04 and related receipts. This is not completion of every pause,
scene-reset, dialogue, combat or audio scenario required by the broader phase.

## Phase 2: preserve canonical behavior while separating cadence side effects

**Prerequisites:** Phase 1 exact 20-Hz oracle is trusted, including draw/contact data,
and startup reliability is strong enough to distinguish an extraction regression
from the unresolved intermittent failure. A single clean rerun does not close that
reliability question.

**Files:** `z_play.c`, `z_actor.c`, `z_player_lib.c`, `z_parameter.c`, `z_message_PAL.c`,
actor limb/draw callbacks, `OTRGlobals.cpp`, frame_interpolation, audio code and
libultraship presentation/control interfaces if required.

**Work:** identify and move authoritative pose/collider/culling/attachment/timer/RNG
work to explicit phases without changing canonical order. Inventory globally but
extract first for the complete dependency closure of admitted pilot fixtures;
remaining actor-specific draw extraction continues with later conversion batches.
No small fixture can establish global draw purity. Preserve prior-frame vs
current-frame contact ownership until fixtures justify a change. Retain legacy
display-list generation once per canonical transaction during transition. Define
snapshot history and interpolate presentation only. Introduce independent host
pacing, input event queue, audio sample/block budget, and pause/UI/world clock
ownership. No high-rate full world yet. Audio must advance correct real-time
sample counts when render stalls or simulation advances several steps.

**Tests/gate:** all Phase 1 canonical traces exact; presenting at 20/60/120 FPS (display rates only) and
uncapped, or omitting GPU submission with equivalent CPU work, leaves 20-Hz world
hash/event stream unchanged within explicitly audited fixture coverage.
Sword/shield/limb attachments, culling/offscreen
actors, interface timers, dialogue, audio and ocarina verified. Event pumping must
still work during catch-up; overload never drops authoritative steps silently.

**Failure modes:** a render callback still mutates the world; one-step collider
latency moved accidentally; RNG stream reordered; duplicate audio effects;
display-list lifetime invalidation; render interpolation becomes authority.
**Effort:** Ultra for design/order review, High for bounded extractions. This extra
phase is necessary; the brief's proposed order would decouple rendering too early.

## Phase 3: rate-parametric primitives in isolated fixtures

**Prerequisites:** Phases 1-2; exact legacy branches; approved unit annotations.

**Files:** new temporal context/helpers, `z_lib.c`, `z_actor.c` movement helpers,
`z_skelanime.c`, collision helper boundaries, timer/event helpers, new unit tests.

**Work:** validated three-rate Player enum and 120-unit clock; rational duration/phase,
linear rate, fractional angle, exponential/affine map, marker crossing, reset
ownership. Separate impulses/displacements from rates. Use compile-time/runtime
capability gating so unconverted world logic cannot run at a selected high rate.
Use restart-required selection initially. No setting-only global frequency switch.

**Tests/gate:** native helper tests against the reference oracle at the supported scales plus cheap adversarial s=2/3 cases;
exact old expressions for 20; long-run no drift; nested 50-ms duration boundaries exact;
constant-force and decay composition; branch/clamp/signed/reverse/loop edge cases;
simulated rate-switch requests rejected except admitted reset. C/C++ results, not
only Python tests, are required. Every helper documents who scales it.

**Failure modes:** double scaling; scalar fixed dt leaks into wall clocks; integer
truncation; naive smoothing/probability conversion; mismatched animation events;
legacy non-20 state broken. **Effort:** High; Ultra for integration/clamped-map
choices; Medium only for fully specified unit/edge-case test additions.

## Phase 4: a complete player interaction pilot

**Prerequisites:** Phase 3 helpers; Phase 2 pose/contact separation; fixture scene
has a bounded, enumerated dependency closure including required actors/effects.

**Files:** Player `z_player.c`, `z_player_lib.c`, `z_camera.c`, targeting in z_actor,
background/collision helpers, a minimal static scene, required projectile/effect
modules and CVar UI entry with experimental admission guard.

**Work:** true high-rate held input and edges, walking/running/turning/jump/fall,
camera/aim/lock-on, floor/wall/ceiling, target/combat/knockback/invulnerability,
animation/root motion. Keep scene selection constrained; never imply entire game
support from an empty room. Respect existing enhancement/config multipliers.

**Tests/gate:** all rates run recorded input; compare common 50-ms boundaries and
event traces. Distance/speed/airtime/turning/animation/hit windows satisfy declared
invariants; thin-wall/projectile/edge input tests; canonical exact; rendering-rate
matrix independent. Every difference classified, with no unexplained Class 1.

**Failure modes:** cross-module collision ordering; sword hit lifetime; input edges
replayed each render; animation pose lags; camera still per-update tuned; pilot
uses hidden unconverted actors. **Effort:** Ultra for initial Player/collision
dependency analysis, High for small state families and test-driven changes.

## Phase 5: world lifecycle and reusable actor contracts

**Prerequisites:** pilot validated; clock/pose/contact APIs stable.

**Files:** actor traversal/spawn/destruction, DynaPoly and moving platforms, scene
transitions, effects, environment, audio dispatch, save/load diagnostics and pause.

**Work:** per-actor timing state lifecycle and stable IDs, deterministic scheduling
and decision opportunities, platform/rider intervals, effect lifetimes, environment
phase, timer ownership, reset and scene barriers. Migration of saved runtime timing
state only if needed; ordinary game saves are not full snapshots. Keep the
canonical RNG stream; review each new stream proposal explicitly.

**Tests/gate:** spawn/destroy/reuse/scene/pause/resume/reset corpus; platform rider
relative motion and collision; offscreen/culling; same-rate hashes; leaked/stale
timing state detected; audio event counts invariant; admission graph auditable.

**Failure modes:** actor pointer reuse corrupts sidecar; uninitialized timer on
spawn; stale interpolation/collider on scene swap; save mutates RNG/order; category
order changes. **Effort:** High; Ultra for RNG/lifecycle boundary decisions.

## Phase 6: systematic actor conversion by dependency family

**Prerequisites:** Phase 5 contracts; ledger claims and fixtures assigned.

**Files:** `soh/src/overlays/actors/`, effects, enhancement hooks touching each family;
CONVERSION_LEDGER and machine inventory. Work small independent actor batches.

**Work order:** props/simple mechanisms -> pickups/doors/platforms -> simple NPCs
and enemies -> projectile/explosion families -> interdependent actors. Each batch
records A-I classes, math model, dependency closure, changed direct increments,
draw side effects, timers and decision/RNG cadence. Scanner hits guide review;
zero hits do not prove absence of timing semantics.

**Tests/gate per batch:** canonical exact replay; 20/60/120 Player scenarios including
spawn/despawn, hits, pause, failure and reset; relevant invariants and classified
divergences; no untouched dependencies admitted to high-rate scenes. Ledger owner,
status, evidence and commit complete; review can reproduce without chat history.

**Failure modes:** regex conversion misses aliases/callbacks; mirrored helper and
caller scaling; AI probabilities multiply; actor handles crossing tables stale;
offscreen effects absent from tests. **Effort:** Medium for repetitive actors with
settled templates, High when a new semantic pattern appears, Ultra only for a
cross-family architectural ambiguity. Stop expanding a batch when scope changes.

## Phase 7: coupled gameplay systems and semantic decisions

**Prerequisites:** required actors and core phases complete; deterministic traces
cover coupled dependencies.

**Files:** bosses, Epona, swimming/climbing/ledges/hookshot, bombs, minigames,
cutscene/camera scripts, dialogue/ocarina/audio RNG, environment/day/night,
save/transition enhancements and randomizer interactions.

**Work:** complete authored event timelines, integer exact-frame tests, reverse/
loop animation, scripted camera and actor cues, puzzle/AI/RNG and boss phase
boundaries, horse/rider and projectile chains. Resolve selected Class 3 entries
with evidence; retain intentional Class 2 differences. Extend capability gate
only after each whole scene's dependency closure is validated.

**Tests/gate:** boss full phase/death/reset, minigame win/loss/time limit, ocarina
memory game, Epona mount/dismount/jump, swim/surface/dive, climb/ledge/drop,
hookshot attachment/retraction, bomb fuse/explosion chain, door/scene/cutscene skip,
day/night transition and normal save/reload matrix. Canonical exact; supported-rate
invariants and event traces reviewed; semantic decisions explicitly documented.

**Failure modes:** hidden gameplay dependence on audio RNG or frame identity,
balancing changed under smoother math, scripts skip exact matches, timer freezes
in wrong domain, enhancers still assume one20-Hz frame. **Effort:** High by default;
Ultra for coupled RNG/script semantics or disputed balance choices.

## Phase 8: divergence audit, full corpus, and experiential acceptance

**Prerequisites:** all admitted subsystems converted; no unresolved critical Class1;
fixtures provide meaningful coverage rather than only scanner completion.

**Files:** all touched systems, documents, ledger, fixtures/runner, metrics and UI.

**Work:** independent audit of uncovered patterns, helper ownership and scope;
cross-rate/render/config matrices; long-run drift, reset/replay and performance;
maintain upstream merge discipline and source identity. Profile cost at 120 Hz,
including collision and CPU pose work, without reducing authoritative step count.
Human playtest is separate evidence for feel, readability, balance and edge cases.

**Tests/gate:** regression corpus repeatable from clean local checkout; 20 exact
under declared deterministic envelope; duration/movement/animation invariants at
all rates; classified and reviewed Class2/3 corpus; overload behavior intentional;
120-Hz performance targets documented with hardware and P95/P99 tick times;
human acceptance receipt before claiming experiential parity. Release/publication
is separately authorized; no phase result implies it.

**Failure modes:** overfitting epsilon, suppressing resolution differences by
coarsening gameplay, corpus lacks rare branches, slow machines silently lose time,
fork drift or hidden submodule changes. **Effort:** Ultra for final semantic audit,
High for failures, Medium for established corpus maintenance.

## Historical handoff after accepted Pass 3B

Pass 3B completes only bounded main-countdown and English 0x1043 authority
extraction at their original late slots. Its exact canonical, helper-purity,
presentation and startup evidence is in PASS3B.md. Phase 2 remains incomplete:
actor pose/collision/culling, Player weapon contacts, draw RNG and broader UI
still own authoritative draw work. Ocarina and production audio scheduling
also retain their existing ownership and cadence.

Completed **Pass 3C: bounded Player pose/weapon-contact ownership design and
reference fixtures**. PASS3C.md identifies the smallest pilot closure, prior/current
pose and contact ownership, exclusions, whole-profile admission and packet/resource
lifetime. Its reviewed High implementation handoff specifies exact field/phase/
event/paint checks. No authority moved in this design/reference pass.

Later extraction must preserve the canonical references and prove its new CPU
helper pure. Choose additional presentation variants for the changed dependencies
under TESTING.md's proportional-validation policy; do not repeat the full matrix
without a stated reason. Pause/scene transition, NPC dialogue, complete ocarina and seeded
combat coverage still require explicit fixtures. Preserve failed evidence;
stop on any new native crash and wait for user direction before investigation.

Timing primitives, movement/animation retiming, audio scheduler changes and
60/120-Hz authoritative Player gameplay remain later phases. The 3C checkpoint is
a stop boundary, not authorization to begin those changes in the same run.
