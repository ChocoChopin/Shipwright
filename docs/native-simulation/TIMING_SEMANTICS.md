# Temporal semantics and mathematical contracts

## Static sword recoil braking (2026-12-12)

func_80842DF4 sets a speed impulse of -14 in legacy units. For
Player_Action_808502D0 the same update then brakes by 5 per 50 ms.
With step fraction s, the average of the first 1/s post-brake samples
would be -14 + 5(1+s)/2 instead of -9. Add 5(1-s)/2 once at impact.
This centers each full braking interval before clamping to zero.
The final partial interval and root movement can still differ.
No retained state. Original20, ordinary movement, jumps in flight,
guard stabs and hard collider bounce keep their existing paths.
The wall-slash pair checks rest and subsequent input separately.

## Guard attack identity (2026-12-12)

func_808428D8 begins one high-rate attack on accepted crouch stab
because the action remains guard. Its existing animation opens the
window. Normal resets and action changes close it. Original20 and
inherited damage flags stay unchanged. Gohma reads only sphere zero
for health. Preserve body contact feedback and same-tick AC_HIT,
but only an eye hit consumes the opportunity across world ticks.
Body feedback can repeat on subsequent ticks. See gohma-crouch.

## Landing melee window (2026-12-12)

func_80837948 keeps the airborne melee state on flip and jump finishes.
On high Player steps, after Begin resets the attack window, apply that
same signed state to the new window before late pose. Only positive
values activate it. No new sample, duration, history write or world
collision opportunity is added. Subsequent melee updates and reset
sites still own closure. Original20 bypasses this handoff. See gohma-jump.

## Z guard entry is a Player event (2026-12-11)

At high rate, func_80834758 selects the defensive upper pose and sets
PLAYER_STATE1_SHIELDING and the holding model on the same eligible R
sample. Previously only the following held-R update set the flag.
The normal Player update clears it every step. The upper action renews
it while held, and PlayerContact removes inactive registrations. The
late pose remains the sole shield geometry producer. No new clock,
input buffering, extra animation update or collision pass is involved.

The six-quanta visual transition described below has no authority over
guard readiness. Original20 keeps the original entry and held actions.
Use shield-transition-120 and shield-transition-z-120 for input edges
and stalfos-block-release-120 for a real hit and recoil recovery.

## First eligible item actions (2026-12-11)

Player_UseItem sets unk_6AD to 4 after checking the item request. The
other producer, forced ocarina, calls Handler13 directly. Handler0 now
passes pending requests to Handler13 at the current Player opportunity
without selecting by item type. Handler13 still checks ground, water and
mount eligibility and owns action selection. Camera, Navi and script
requests using other values retain their previous world opportunities.

Only dispatch changes. The request lives in existing Player state and
resets through the same action transitions. No second input queue, actor
update, timer scaling or presentation delay is introduced. Measure the
start on its first due render, then check authored effects separately.
For example, Din’s Fire now enters on q7 with an unchanged world hold and
magic cost. This supersedes the narrower item dispatch descriptions below.

## Bottle input, catch window and drinking audio (2026-12-11)

Handler0 now lets a pending pour (fish, blue fire, bugs) or drink (potions
and milk) reach Handler13 on the input step. Existing use restrictions and
the action list still apply. Empty bottles start changing the held item on
the press. The swing follows the draw. World producers still own offers.

On high-rate forward bottle swings, convert the nonnegative animation
position to an integer frame at the same Q16 precision as marker crossings,
then subtract firstActiveFrame. Negative fractions would otherwise truncate
toward zero. Frames 5 through 8 are eligible in water, 2 through 5 on land.
The water sound uses the frame 5 crossing. This keeps fractional contact
opportunities inside the active window. Original20 uses the existing integer
difference. Selection of the catch clip ends eligibility.

Player_Action_8084EAC0 arms PLAYER_PULSE_DRINK_VOICE on entering its wait
loop. Its first request is immediate on the first wait update and subsequent
refreshes are six quanta apart. Each sip resets the pulse and the existing
Player scope reset clears it. Original20 keeps every wait update. Healing
remains a world HUD operation. Animation, readiness, the bottle change
and the frame 29 breath keep their original Player owners.

## Showing a trade item and receiving a standing reward (2026-12-11)

LinkAnimation_Once clamps to the last frame on one update and reports
completion on the next. A single Player120 step only holds that frame for
8.33 ms. For the trade introduction and ordinary standing reward, count
the original animation updates from selection, including the final hold.
PlayerTemporal_AnimationLegacyComplete tracks this on the current clip and
resets on animation change. The actual pose still advances on each Player
step. At Original20 the normal completion result alone decides readiness.

Player_Action_ExchangeItem opens text after give_other or take_out.
Player_Action_8084E6D4 waits before the first ready get_itemB grant.
Anju’s fixtures measure the interval to the first text phase and from
starting the reward clip to inventory replacement in 1/120 second units.
The producer of the offer and the textbox still run at world cadence.
Player can observe closing and start accepting on successive Player steps.
No wait is added to those handoffs or to further dialogue input.

## Warp-song arrival (2026-12-03)

Minuet enters `Player_StartMode_WarpSong` with the draw callback cleared.
`Player_Action_8084F698` starts the arrival effect and assigns the 40-tick
wait. The hidden Player updates stay at world cadence. When the cutscene
ends, `func_80851688` queues action 7 and holds the previous animation frame
on that step. The next Player opportunity exits to idle. The two handoff
steps can occur between world ticks at Player120.

## Farore’s Wind return (2026-12-03)

The message system closes the Return choice, and `Player_Action_8085063C`
requests the reload with respawn flag 3. `Player_StartMode_FaroresWind`
starts the arrival with the Player draw callback cleared. That lifetime
condition suspends high-rate steps while `Player_Action_8085076C` counts 21
world updates. The next update reveals Link. The warp-point draw effect
finishes the vanishing point and clears its saved flag. The Fire Temple
fixture observes both paths and verifies that Player120 resumes after landing.

## Nayru’s Love protection (2026-12-03)

After the orb phase, `MagicDark_DiamondUpdate` owns the 1,200-tick
`nayrusLoveTimer`, the invulnerability refresh and the expiry clear. The
Player cast uses the shared ten-count world hold. The one-shot animations
clamp to the authored last frame and signal completion on the next eligible
animation update. That can shorten the cast at finer Player cadence while
the world-owned protection interval remains 60 seconds.

## Boomerang ownership (2026-12-02)

Player advances the upper-body throw and catches its frame-six release marker.
`EnBoom_Update` owns flight, early return and the catch proximity check on world
ticks. The Kokiri fixture observes one actor lifecycle and verifies the world
update counter even while Player advances between world ticks. During running,
`func_80841EE4` samples the leg pose using `unk_868`; the base animation’s
`curFrame` holds while this gait phase advances.

## Running off a ledge (2026-12-02)

`func_8002E2AC` keeps the usual grounded downward velocity before leaving a
dry floor. Player movement applies its gravity and displacement before scene
collision. When the floor check clears ground contact, `func_8083AA10` can
select `func_8083A4A8` and assign the authored jump velocity at that Player
opportunity. That assignment is an impulse. The launch Y is the position at
the end of the step that crossed the edge, so the launch point can differ
between full and fractional steps even when the subsequent arc agrees. The
Kakariko comparison in TESTING.md isolates this effect.

## Hard landing stun (2026-12-02)

`func_80843E64` selects the fall damage band from distance and surface type.
The neutral dry landing hands off to `Player_Action_Idle` with an animation
endpoint of frame 8 and a stun count of 10 or 20. Once the animation completes,
idle decrements the count at world opportunities. Movement becomes eligible
when the count reaches zero. Player-only steps can advance the landing
animation and keep the active counter held. The 900-unit fixture observes the
first eligible world decrement at tick 47 in Original20 and tick 46 at
Player120. Both consume 20 decrements. See TESTING.md for the 550-unit case.

## Ledge climb input (2026-12-02)

`Player_Action_8084BBE4` accepts a climb only after the grab animation reaches
its existing ready marker. The original action checks whether the current spin
history slot is nonnegative, which encodes a processed stick magnitude of at
least 55. That history advances at world cadence. At high rates, the climb
reads the same threshold from the current Player input sample. This is a
unitless input predicate, with no timer, latch or carried remainder to reset.
Original20 still checks the history slot. Spin sampling, the ready marker,
climb animation, root motion and the A drop path retain their existing owners.

## Heart container reward hold (2026-11-29)

`Player_Action_8084E6D4` uses `av2.actionVar2` for both the reward phase and its
minimum hold. Values above 1 count remaining world opportunities after the
animation reaches its endpoint. Value 1 permits exit once the message and health
refill conditions allow it. The heart container starts at 20 and takes 19 world
decrements to reach 1. The counter resets on action entry. Player animation and
the existing item and message handoffs retain their clocks. Original 20 Hz
already supplies one world opportunity per update. The heart-container fixtures
exercise pickup through the real actor offer and check the counter and reward.

## Locked-on strafe (2026-11-29)

`Player_Action_8084193C` changes stored speed by up to 2 units when accelerating
and 3 when braking per legacy 50 ms update. The Player step adapters apply that
budget over elapsed time. Reversal still snaps travel yaw once speed reaches zero.
Ordinary travel yaw uses the existing fractional angle filter with the legacy
effective proportional gain. Its remainder belongs to Player yaw and clears on
action or scheduler-scope changes. `func_80840138` uses the same elapsed fraction
for its 0.3-per-update left/right pose blend. The 20 Hz path keeps its original
arithmetic and thresholds. The targeted strafe reversal fixtures measure the
acceleration, braking and blend sampled during the locked-on strafe action.

## Targeted block release (2026-10-31)

Player_Action_808435C4 owns shield recoil. At fine cadence, releasing R can move
the upper action through shield release and back to idle before the main recoil
action observes func_80834B5C. The main action then waits on an interrupt window
in the idle upper animation, which is no longer advancing. High-rate recoil now
also terminates when Player_UpdateUpperBody reports not busy: recovery/release
has already finished. No timeout, skipped recoil animation, new input buffering
or collider scheduling change. Canonical20 retains the original condition.

The focused sequence holds Z, presses R at q42, releases R at q67 after contact,
then holds a strafe from q90. Its online gate requires recoil entry, exit within
ten world samples, at least ten moving world samples, and unchanged health.

## Roll choice and targeted recovery (2026-10-31)

Original roll ends into idle, whose REG(43)/100 braking is8 with normal boots.
The matched two-roll test reaches8.25 before recovery and0.25 after it. High-rate
idle previously applied only one duration slice, then entered run:6.666667.
`gDeveloperTools.SmoothRollRecovery` defaults1, preserving that accepted behavior.
When disabled, the roll-to-idle transition consumes the original single braking
amount and holds the resulting speed cap for the remaining50-ms recovery sample.
The cap clears on action/scope/scene changes; fresh attacks, steering and input
remain high-rate. Canonical20 bypasses the option. This restores recovery braking,
not20-Hz input quantization or identical fine-step trajectories. Visual roll
recovery remains independent of the option.

Hostile-target sword recovery now uses the existing legacy-completion observer
before switching to targeting idle. The horizontal recovery measured69 quanta
before the fix versus78 at20; it now measures78 at both rates. A50-ms packet-only
handoff smooths the final stance switch, without holding live collider/input state.

Explicit fractional normal-animation sampling now selects the nearest equivalent
Euler representation between rotation keys, using the already tested Player
sampler rule. Translation is excluded; ordinary SkelAnime_Update stays unchanged.
The Stalfos death test exercised41 such corrections while limbs remained attached.

## Shield and Stalfos presentation recovery (2026-10-31)

Shield entry selects the final authored pose in the original action code. The
high-rate prepared packet now blends that transition over six 120-unit quanta
(50 ms), in actor-local space. Targeted release uses the same visual handoff;
ordinary release retains its authored animation. Live joints, blocking readiness,
input and collider registration are unchanged. Scene/player reset invalidates
the cache; canonical20 bypasses it and a melee action cancels the visual blend.

The selected Stalfos' radial sidestep displacement and spawn vertical scale are
per-world-frame quantities integrated with the existing duration. Tactical yaw
targets remain world20, with shape/head pose progressing across the six quanta.
Spawn actions retain their explicit home-Y anchor between world updates. Body
break allocation/counting/spawning remains world20; stored limb matrices are
refreshed from the latest high-rate pose before the next world-owned spawn.

## Roll-to-run recovery (2026-10-31)

The roll's authored playback rate was already correct. At high rate, the
roll->idle->run chain completed its pose handoff earlier: the original20 trace
enters idle at tick10, run at11, and finishes its run blend at12; uncorrected120
already entered run at10 and completed the blend at11. Input/action responsiveness
is retained. Only the outgoing roll pose continues over the missing interval.
For authored speed v, legacy frame advance is v*R_UPDATE_RATE/2. The first sample
at or above roll frame20 defines the legacy exit; the following advance defines
blend start, and one more defines blend end. Player quanta sample the outgoing
animation continuously and blend into current running joints. Movement, invulnerability,
action acceptance and SFX do not replay. Action change, scene reset and Player
destruction clear the resource reference. Canonical20 bypasses this helper.
Fixtures: roll-recovery20/120; next-frame-motion120. This is not a blanket claim
that every action/animation transition has been validated.

## Stalfos continuous work (2026-10-31)

For the opt-in type1 actor, duration is Player step quanta/6. Normal-animation
playSpeed remains authored frames per world update; velocity retains the legacy
R_UPDATE_RATE/2 displacement gain. Gravity is velocity change per50ms, integrated
with the affine full-step endpoint before floor/terminal constraints. OC correction
is consumed once. Main and shield animation/morphs use this duration; integer
waits, tactical choices, reaction consumers and RNG stay world20. Original20
bypasses the temporal actor path. Scene/actor deletion clears ownership, frame
boundaries clear prepared graphics bindings, and action changes reset sword-hit
deduplication. See STALFOS120.md and its focused engine fixtures.

## Air-control correction (2026-10-30)

func_8083DFE0's air acceleration0.05, braking0.1 and reverse braking1 are velocity
increments per legacy50-ms update. Its yaw cap200 carries the original
R_UPDATE_RATE*0.5 angular gain. Use the existing scalar/angular Player adapters;
the jump-speed clamp and zero-speed reversal remain immediate constraints.
Canonical20 retains the original operations. Action/scope changes reset the
existing angle remainder; no new timer or world/input cadence is introduced.
The retained long-slope divergence exposed this branch after Link became airborne:
120 was braking and steering six times too quickly, changing his landing path.

## Uphill, ledge and analog escape ownership (2026-10-30)

Uphill pushedSpeed is a velocity adjustment per legacy50-ms update. It now uses
the existing elapsed-step scalar adapter; the slope still owns target selection,
reset and the change to sliding. Ledge-hang shape yaw uses the existing angular
step adapter, including the original R_UPDATE_RATE gain at20. No new motion clock.

Analog struggle originally truncates a stick-angle/magnitude score to an integer
once per world input sample. Truncating each smaller120 sample can erase the
whole gesture. High-rate struggle now retains the preceding world angle and
scores only at world opportunities, with the original wrapped difference,
magnitude and truncation. Intermediate samples do not replace that angle or
accumulate fractions. Action change, scope/rate invalidation and Player lifetime
reset discard it; first entry seeds from the previous control angle. The original
20 expression remains intact. A/B escape bonuses still consume fresh Player-step
edges, and ordinary controls/animation remain120. Actual enemy grab handoffs are
separate gameplay checks from the frozen-action timing fixture.

## Swim, slope, effects and void ownership (2026-10-30)

Swim entry's20-opportunity hold and void's post-increment >8 countdown use world
opportunities. Original zero-release, action-owned reset and transition ordering
are preserved. Swim turnaround speed, surfacing pitch, slope acceleration/yaw
and small-object attachment alignment use existing Player-duration adapters.
Angles retain the canonical R_UPDATE_RATE*0.5 gain;20 branches are unchanged.
Slope proportional yaw uses the established fractional angle model/remainder,
reset by action/scope/external writes. Uphill adaptation follows in the section above.

Bunny Hood's discrete spring and two RNG draws remain world20; the ear spring is
not claimed120. Repeated slide-level SFX also retain world opportunities. The bottle
scoop now uses the corrected window described above. Fresh controls and surrounding Player animation remain Player-rate.
The hidden warp-song/Farore return paths have draw=NULL, which suspends high
updates; their raw waits are not automatically cadence bugs. Tests and limits
are recorded in TESTING.md.

## Manual fishing and action holds (2026-10-30, implementation)

Fishing's manual blend clock uses the same authored frames per Player duration
as LinkAnimation_Update: quanta*0.25 at high rate, unchanged R_UPDATE_RATE*0.5
at canonical20. The manual advance reports its interval to the existing marker
observer; animation selection owns reset. Fractional sample loading already
exists in the blend helpers. Lure-direction producers remain world-owned.
Gallery's negative status is a world-actor closing handshake; only world
opportunities increment it. Failed-lift recovery holds15 world opportunities
after its animation completes, with the original action owning reset/release.
These changes do not throttle input or the surrounding pose animation.
Heavy-throw's final post-increment recovery also consumes world opportunities.
The block's cutscene halt does not cover the entire recovery; high steps resume
before it ends. Preserve the first0-to1 increment and the21 remaining increments
through the original >20 test. Setup/reset, pickup41 and throw229 markers remain
unchanged. Eight focused20/120 cases pass; canonical heavy251 hashes are exact.

## Dyna push intent (2026-10-30)

func_8084B840 produces signed push/pull intent for a world-owned accumulator.
The producer now runs only at Player's world opportunity; movement, animation
and input still execute at Player cadence. Original Dyna consumers own clearing
the accumulator. No sidecar or altered reset is introduced. Canonical20 retains
one addition in the same order. Armos statue uses the magnitude for displacement;
ObjOshihiki primarily uses its sign, so the defect was not a universal sixfold
block speed. Real Armos push/pull20/120 checks pass with35 push and50 pull
opportunities each, maximum intent2 and maximum actor displacement1.5.
The real Fire Temple lift also passes20/120:70 world updates, rise272,
maximum step4, zero relative support-height drift. No platform transform/carry
algorithm was changed. This does not qualify rotating platforms or visual alignment.

## Spell hold ownership (2026-10-30)

Player_Action_808507F4 uses actionVar2 both as an animation phase ordinal and as
a world-tick wait. Preserve the increment on animation completion, including
Farore's -10 to -9 transition. Only the subsequent negative wait and the positive
post-increment hold threshold consume world opportunities. Thus Farore retains
nine remaining respawn-wait increments and 70 final hold increments; Din/Nayru
retain ten final hold increments. The existing Fast Farore threshold remains ten.
Animation and action evaluation stay at Player cadence; the spell actor, magic
meter and respawn write keep their original ownership. Original action setup and
animation transitions reset the variables; no sidecar timer or rate multiplier.
Focused real C-item fixtures cover Din and Farore, not Nayru or Fast Farore.

## Hookshot and incapacitated actions (2026-10-30, implementation)

While pulling, ArmsHook authors a displacement vector per 50-ms world
opportunity. The flying Player action consumes that vector with gain
`stepQuanta/6` at higher rates. When ArmsHook returns as Player's child,
the same field holds the full handoff correction from Player to the hook
position, with the original 20-unit vertical offset. The flying action applies
that correction once on its next step, then performs the original floor check
and enters the landing action. Neither operation uses generic Actor velocity's
1.5 gain. Hook pitch uses the existing fractional angle adapter with an explicit
`shape.rot.x` owner, reset on action/scope changes or outside writes.
Continuous hook rumble remains once per world opportunity.

Frozen action's passive escape gain, six-step freeze pose ramp and world-frame
damage are world-owned. The struggle helper still samples actual button/analog
input each Player step; its discrete A/B bonus is not divided by six or deferred.
The existing action setup initializes both action variables and owns their reset.
Electrified action's20-tick recovery, periodic damage branch, body-shock refresh
and continuous voice keep world opportunities; animation remains Player-rate.
This is separate from the previously fixed bodyShockTimer helper. Canonical20
executes the same operations in the same order. Analog struggle quantization is
unchanged and is not claimed qualified by the button-only fixture.

Focused fixtures use actual damage entry and the real hook actor's latch handoff;
they observe progress, damage, per-step pull displacement and release online.
They do not substitute for an actual enemy hit or hookable-target launch test.

## Bean planting and small-knockback recovery (2026-10-30)

`Player_Action_8084279C` owns the bean exchange wait: `actionVar2` is initialized
to80 by the actual item handler, while ObjBean grows on world20. The countdown
and its exit/talk/camera release now run at world opportunities. The looking
animation still updates at Player cadence. The zero-timer enhancement path also
releases on a world opportunity; canonical20 executes the identical expression.

`Player_Action_8084377C` uses the same union as a four-opportunity grounded
recovery after a small knockback. Only its countdown/exit is world-owned; airborne
motion, grounded detection and animation continue at Player cadence. Countdown
eligibility still requires animation completion and ground contact. Original
damage/action setup owns initialization/reset; no sidecar timer or scale factor.
Neither change affects normal movement/input, world actors, or the renderer.

The real bean fixture also exposed an early-category exchange-offer gap. BG
actors offer before Player; an unaccepted offer is cleared by the canonical
Player update. PlayerTemporal captures that incoming actor/distance/item only
for producers earlier than ACTORCAT_PLAYER and borrows it on intermediate steps
only when no later producer supplied an offer. An unaccepted borrow restores the
empty slot; acceptance retains the real conversation state. World boundaries,
scope/lifetime changes, revocation and actor destruction clear the sidecar.
Offers from ordinary later NPCs keep their existing ownership and priority.

Handler0 permits a pending item exchange (`unk_6AD == 4`, nonempty talk actor and
exchange item) on that same intermediate opportunity. The same rule now applies to all pending item requests.
Passive camera/Navi and unrelated cutscene items keep their world slot.
This avoids losing the offer when the producer next sees item/cutscene mode.
It does not poll the actor twice, queue extra inputs, or alter canonical20.

## World-owned Player timers (2026-10-29)

Burning-stick lifetime (`unk_860`), fishing recovery (the same field's negative
sentinel), shock duration/accumulator and body-flame timers retain their original
50-ms world opportunities. Their existing helpers also own effects, RNG, SFX,
ammo expiry and world-frame-based burn damage; the whole operation runs once,
not once per intermediate Player step. No numeric rescaling or new timer state
is introduced. Existing ignition, item-change, damage and expiry reset sites
remain responsible for lifetime. Motion/control still executes at Player rate.

The transient FOOTSTEP flag also requests accelerated flame extinguishing.
PlayerTemporal retains that one boolean event across intermediate steps and
consumes it at the next burn opportunity; it does not retain or rewrite the
global state flag. Player/scene lifetime reset and a non-burning update clear
the pending event. Returning to canonical20 consumes a still-pending event at
that boundary. Without this retention, gating the burn helper would lose
extinguishing pulses between world updates.

Hover Boots retain per-Player-step floor checks and grounded refresh to 19;
only the airborne countdown decrements on world opportunities. Removing the
boots still clears the timer immediately. Both door actions decrement their
signed `doorTimer` only on world opportunities, matching the world20 door
actors that initialize the lock wait to 10. An already-zero timer remains
immediately eligible; animation completion and other action conditions are
unchanged. Canonical20 always has a world opportunity and executes the original
arithmetic. These are legacy opportunity counters, not continuous durations.

Intermediate input now applies the same zero-input policy as outer Player_Update
for INPUT_DISABLED and IN_CUTSCENE before applying the existing textbox cooldown.
This does not delay ordinary input or move world actors to Player cadence.
Focused evidence and coverage limits are recorded in WORLD_INTERACTIONS.md.

### Locked-door notification opportunity

An intermediate A press starts the Player door action immediately, but EnDoor
and DoorShutter first acknowledge opening on the next world update; their lock
countdown begins on the following update. PlayerTemporal records that single
notification world ID for an intermediate accepted positive-timer door. Both
Player waits skip only that notification opportunity. The fence expires by ID,
clears on action/Player/scene changes or another acceptance, and survives a rate
fallback. No actor pointer or derived actor fields are retained. Ordinary20-Hz
acceptance has no fence. For the measured A atq7, notification isq12 and both
countdowns beginq18 and finishq72, just as the canonical q12 acceptance does.

### Hover velocity reset

The actual hover branch resets stored vertical velocity to1 after movement and
collision. With ordinary gravity-1, the next canonical move has zero vertical
speed/displacement. Repeating that reset through the free-fall fractional map
instead produces upward drift: the first focused120 run rose11.104 units during
its correctly timed hover window. The20 run stayed level after entry.

The high-rate adapter now records provenance at that exact reset branch for
only the next Player step. Matching Player/scope identity, next-step time and
unchanged reset velocity are required. Motion uses the current
canonical post-gravity speed `max(minVelocityY, resetVelocity + gravity)` as a
constant Y constraint for this interval; XZ and world corrections retain the
existing integration. Actor gravity and canonical20's velocity write are
unchanged. Prediction reads the same constraint without consuming it. Execution
consumes it once; scope/lifetime changes revoke it, and an overridden velocity
cannot use it. Ordinary action transitions that preserve the reset must retain
it: the first candidate incorrectly cleared it and reproduced one upward step.
Expiry therefore leaves ordinary post-gravity velocity,
not a rate-dependent residual. Entry/landing remain collision decisions at
Player cadence and are distinct from sustained hover-height invariance.

The slippery movement branch shared by Hover Boots and ice approaches actual
`speedXZ` by0.35 legacy velocity units per50ms. High-rate updates use that cap
times `quanta/6`; desired speed and displacement already have their own temporal
conversion and are not scaled again. Turning uses the existing Player angle-step
adapter, including its fractional remainder, rather than the full legacy angular
step on every substep. Canonical20 retains the original arithmetic. The focused
hover fixture exercises starting/stopping motion; ice is shared source, not a
separately qualified gameplay scenario.

## CPU-skinned horse presentation

Skin animation, CPU skinning, hoof positions and post-draw collision callbacks
remain world20. The renderer blends the previous/current CPU-skinned positions
and normals at the existing world interpolation fraction, alongside the root
matrices. UVs, flags and alpha retain current values. A separate graph-owned
vertex buffer receives presentation writes; the two canonical skin buffers and
limb matrices are never modified by replay. Endpoints are owned by the existing
adjacent-frame recording tree, matched by draw occurrence, skin, limb and
resource/count. Missing history starts at the current pose. Skin_Free invalidates
history, and graph completion clears output pointers. This adds no Player delay
or horse simulation step and works without the Player-rate mod.

## Spin charge follow-up

`func_80844E3C` adds normalized charge at0.02 per50ms. The first eligible
charge sample retains the original immediate0.02 gain; subsequent high-rate
increments scale by stepQuanta/6. Scaling the initial gain as well delayed the
leading release edge by almost one world tick. Zero charge is reset at the
original charge-entry site, so the initial gain occurs once without extra state.
Canonical20 keeps the original expression. When high-rate charge first becomes
eligible with B already released, that same Player step starts the spin rather
than imposing an additional substep delay. Too-early release still cancels.
The same owner serves standing and moving charge actions. `unk_858` remains live
Player state and retains its original charge-entry/reset sites; no new timer or
retained charge state is introduced. Release is still checked every Player step.
The wind-up in `Player_Action_80844E68` retains the authored legacy completion
opportunity through the existing animation lifecycle helper, including its
terminal-pose observation. Selecting a new animation resets this state.
EnMThunder/magic/effect updates remain world20 with their original thresholds.
Adult full-charge and early non-magical release fixtures compare these timings.

## Aiming and swimming follow-up

Stick and SDL gyro aiming produce angular increments per legacy50-ms Player
update. The high-rate path retains signed sixths and applies the increment for
the current6/2/1-quanta interval; sensitivity/inversion/nonlinear stick curves
and limits remain upstream. Fractional aim state resets on Player/action/rate
invalidation and unexpected external angle changes (including clamps). Canonical20
returns the original integer increment. Pitch auto-centering is a target filter,
so it uses the existing elapsed-time angle filter instead of scaling its target.
Input is still sampled and consumed on each Player step.

Settled Subj3 aiming cameras follow the current focus orientation at Player cadence.
Camera entry transitions remain on the original world path; their animation timers
are not accelerated. The prepared view is submitted on that Player opportunity.
The world frame retains its late draw handshake (`view.unk_124`); intermediate
steps evaluate the settled view without creating another pending draw request.
Settled Subj3 has no camera collision query, so distant DynaPoly actors do not
exclude it. Entry transitions retain their original collision handling.

Water/conveyor push is velocity in the original Actor units. Compose it with the
Player's horizontal velocity before the existing single high-rate integration,
using the original push eligibility rules. Current-speed/yaw convergence, swim
stroke acceleration, drag and buoyancy acceleration are per-legacy-update changes,
scaled by stepQuanta/6. Stroke phase and input targets are not scaled again.
Canonical20 retains the original arithmetic. World water/collision production
remains20; no global actor timing or render queue changes belong to this fix.

Sinking floors (floor types 4, 7 and 12) accumulate depth once per world
opportunity. The same legacy depth recurrence drives the gravity adjustment,
speed cap and late respawn threshold. Player steps reuse the current depth for
gravity, and leaving the material clears it at the next collision sample. The
world respawn check still reads the depth before the update at that slot.
Shallow-water ripple accumulation, its prior-waist sample, bubbles and their
random draws use world opportunities. Grounded ice and Hover Boots still
change speed and direction at Player cadence. Their looping slip sound and
flame timer draws on the hot-floor death action use world cadence.

### Moving supports

DynaPoly advances a support transform on the world tick. Player120 collision
samples the existing polygons every step, but applies the support carry on
the world opportunity. The old intermediate inverse/forward multiply could
change horizontal position even with an unchanged rotation and zero input.
Original20 and other actors retain their existing carry path.

The Player draw packet stays at the current authoritative coordinates.
Before committing DynaPoly's world history, capture the rider's support
transforms for that world interval. When rendering a grounded rider, use the
same interpolation fraction and angle rule as the world renderer. Rebase
only the emitted Player model matrices and held-stick flame for that frame.
Position follows the same axes as geometric carry. Orientation follows the
support's interpolated yaw only when its carry policy inherits yaw. Apply
the rebase for a matched support before the final interpolation endpoint.

## Letterbox presentation and crawl camera cuts

`ShrinkWindow_Update` still approaches the target once per world update using
the original integer screen-pixel step. Pause/camera consumers still read that
canonical current value. Drawing records the previous/current bar sizes and a
bounded set of fill/scissor commands. Each presentation replay uses the existing
interpolation fraction to position both bars and clipping together. This is
presentation interpolation, not another update or a new elapsed-time clock.
Explicit current-size assignments and scene resets discard interpolation history.
The final replay restores exact canonical commands; the end of the synchronous
graph transaction clears all arena references. No image or input is deferred.

`Camera_Demo9` invalidates camera interpolation on the first evaluation of
crawl-exit cutscene9601/9602, before recording its first view. This spline path
does not call `Camera_SetCSParams`, which normally invalidates camera history.
The cut changes from the tunnel's first-person view to a shot facing Link; the
captured failure blends these unrelated views through Link and a squeezed image.
An initial reset in `Camera_Finish` was too late and has been removed. Camera/world
timing is unchanged. Both presentation changes apply with Player20 as well.

## Player/world interaction ownership

Talk acceptance is a discrete input opportunity (class E): an explicit A edge
may accept the last world-produced offer on its due Player step. Passive hints,
automatic talk offers and NPC updates remain world20. Putting away an item and
opening the textbox retain their existing action transitions. While talk/message
owns controls, PadMgr retains button edges for the next world input consumer;
ordinary Player movement/attack/roll buttons otherwise remain Player-rate.

Body/shield registration is set membership, not a rate: geometry changes in place,
and an inactive collider is removed without duplicate entries. World OC generates
geometric displacement, applied once by the existing common-boundary motion rule.
World AT/AC, damage and target response still execute once per 50 ms.

Produced sword sweeps are geometric samples, not damage opportunities. Up to two
quads per Player step (twelve at120 per world transaction) survive to collision N+1.
The existing shape dispatcher evaluates masks, nearest geometry and bounce; an
attack/opportunity/target-collider is delivered once. Source damage data survives
target consumption independently of subsequent Player poses. No frame image,
render queue, world timing multiplier or deferred movement input is introduced.

## High-rate VSync visibility readback

The environment graph callback computes sun/lens-flare and point-light glow
visibility; its results are consumed by the next world CPU draw. With an active
high-rate Player packet and VSync, it runs once after the first frame's draw
commands, before Present and the queue wait, instead of before that first render.
This groups the synchronous depth query with the frame's existing GPU work rather
than issuing new work after the queue wait. It reads that first frame's depth
rather than the preceding frame's depth:
this is a visual occlusion-source change, not a gameplay or input timing change.
Canonical20, VSync-off and other graph callbacks retain the original slot.
The pending callback is consumed within the same synchronous graph transaction,
with scene/context identity checks and a no-render completion path. No image is
queued or retained for this change. The developer-only
`gDeveloperTools.DeferVisibilityReadback=0` retains the original pre-render slot;
mode 1 is the current pre-Present placement, and mode 2 retains the previous
post-queue-wait placement for a same-build diagnostic. The synchronous callback
and its depth values are unchanged; no new asynchronous readback machinery or
cross-frame results are introduced.

## High-rate idle-to-run response

The ordinary idle action used to select the run action/animation and return with
zero speed. If input yaw was already aligned, the first due sample changed neither
velocity nor yaw, failing the next-frame response check after a long idle. At60/
120 the idle transition now invokes the existing run velocity/yaw gain once, using
the existing `stepQuanta / 6` scaling. It does not execute a second action or advance
animation twice. Subsequent gains and the canonical20 branch are unchanged. The
repeated movement event at quantum4807 in the sustained performance run exercises
this case. Velocity response is distinct from physical input-to-scanout latency.

## Fractional authored-pose representation

High-rate Player animation sampling chooses the nearer of equivalent ZYX Euler
representations `(x,y,z)` and `(x+pi,pi-y,z+pi)` before interpolating an authored
key interval. Units remain binary angles and authored animation frames. This
prevents an artificial half-turn when an idle key changes representation; it is
not an animation-speed or movement change. The operation is stateless, root
translation remains linear, and canonical20 retains integer-frame sampling.
The idle/fidget fixture and asset-free matrix-equivalence checks cover this change.

## Melee terminal-pose duration

Melee once-animation completion has an implicit terminal-pose duration: reaching
`endFrame` returns false, and the following legacy update completes it. For the
normal 20-Hz Player this is 50 ms. Scaling frame advancement while retaining a
single-substep completion shortens that terminal interval at60/120. The melee
action now measures six clock quanta from the first terminal-pose update before
natural completion. This does not force the subsequent recovery animation to
finish; legacy held-movement cancellation remains. Canonical arithmetic is unchanged.

## High-rate Player keyframe sampling

Player animation time remains in authored frame units (30 units per second at
playSpeed1). High-rate Link frame loads now sample the fractional authored time:
linear root translation and shortest signed-angle interpolation of limb rotations,
with the packed face field kept discrete. Loop playback wraps the upper sample;
once playback holds the last sample. This happens before existing morph/blend
operations and late pose/contact evaluation, including the manual locomotion
blend loaders. No prior gameplay transform or future input is used. There is no
retained sample history to reset. Canonical20 keeps integer loads and arithmetic.
The focused fixture is `player-high-rate/next-frame-motion-120.json`.

The [human pilot correction](PASS4C_PILOT_FIX.md) classifies NAVI_ALERT as a
WORLD_20HZ hint indicator and IDLE_FIDGET as an ordinary animation-state marker.
Hint producers/clearing remain at world opportunities; idle choice/RNG was already
world-owned. Admitting these bits does not retime their producers. Persistent
admitted-Hz status is distinct from the transient currently executing interval.

## Pass 4C sign adapter

Canonical20 retains the live Player melee-animation alias. Bridged high-rate sign events instead capture producing attack animation and damage identity. Detection follows committed Player pose; complete feedback is delivered after legacy AT at the next world boundary, before Player and sign updates. No target timers or updates run at Player cadence.

Status: bounded Pass 4B Player adapters and Pass 4C sign contact execute at 60/120 Hz; this is
not general gameplay support. Source inventory baseline:
`9eafd15fe1382c5a41e881f1b6ea87345c797d18`; current contact evidence is in PASS4C.md and the scheduler baseline is in PASS4B.md.
Read ARCHITECTURE.md for the actual call graph and CONVERSION_LEDGER.md for examples.

Pass 4B gated adapters (qualified only within the declared fixture closure) choose the constant-force
affine continuation below for Player vertical motion. `PlayerMotionCore.hpp`
retains legacy velocity units and gain 1.5 per 50 ms; a terminal hold is constant
velocity, while a clamp-crossing segment is rejected before commit. The
whole-profile preflight excludes it before any Player interval mutation.
World OC corrections remain displacements applied once at shared boundaries;
root deltas bypass this adapter entirely. This does not admit freefall or resolve
all coupled action-acceleration/contact cases under ND-001.

Bounded linear angular caps retain signed sixths residue for positive/negative
steps and wrap. Snaps, external angle assignments, action and Player scope changes
reset the residue. Nonlinear cap/snap and moving-target equivalence remain Class 3
choices. Combo-window
and target timers use event-anchored six-quanta opportunities, not render counts;
combo ordinal changes remain immediate, while late-pose combo extension and blur
each have a separate six-quanta owner. Canonical branches retain their old calls.

Pass 4A adds native vocabulary and isolated integer/marker/opportunity primitives,
not gameplay scaling. Its clock/reset tables and `player-temporal-units.json`
name owners explicitly. Step intervals share simulation availability time while
Player elapsed time advances only when Player updates. QA transaction time starts
after fixture setup; ordinary world elapsed time includes canonical setup work.
Authored Q16 intervals exclude their origin and include their destination in both
directions; the owner must provide unwrapped loop extent. Existing Link float
arithmetic, event tests and legacy sword resets remain unchanged. A positive
melee active-window edge is distinct from attack epoch and negative priming.
Player lifetime resets cannot erase an open world interval. Scene initialization
owns world-context reset; neither sidecar reset changes legacy sword history.
`unk_844` combines signed duration and B-release latch/opportunity semantics;
`meleeWeaponState` is encoded ordinal/window state, not elapsed animation time.

Pass 3C accepts the Player ownership/reference design under its documented reduced
test scope; it implements no timing primitive or higher-rate gameplay. Runtime
targets remain 20/60/120, with 30-Hz gameplay deferred and cheap s=2/3 math retained.

Pass 3D preserves these clocks and all prior-pose/contact latencies. Its admission
review confirmed a useful state distinction: `Player_UpdateHoverBoots` refreshes
`hoverBootsTimer` to 19 on ordinary grounded non-hover-boot updates, after its
earlier reset. A nonzero value therefore does not by itself mean hover boots are
active. Admission checks equipment and grounded/static-surface state instead.
The existing decrement/reset/refresh opportunities remain unchanged; this pass
does not reinterpret or scale that counter.

Pass 2 implements only the observation clock: one measured canonical transaction
advances `time_q` by six, and its snapshot is labeled at the interval endpoint.
Tick zero is captured after declared setup transactions and optional semantic
fixture initialization. Inputs retain rational timestamps in seconds; all due
transitions are fed through the original PadMgr accumulator at the next beginning
boundary. These controls do not modify movement, animation, timers or physics.
Measured non-3 legacy divisors and scene transitions are rejected rather than
mislabeling their elapsed time as canonical 20-Hz world steps. The deterministic
528-sample audio sink is a fixture envelope, not the proposed production scheduler.

## 1. Reference and units

Normal gameplay's canonical step is `h0 = 1/20 second`. For a selected rate
`f in {20,60,120}`, `h = 1/f`, and `s = h/h0 = 20/f`. Simulation uses fixed
steps; wall time decides how many steps to execute, never their size.

| f | h in seconds | s | integer clock advance at 120 units/second |
|---|---|---|---|
| 20 | 1/20 | 1 | 6 |
| 60 | 1/60 | 1/3 | 2 |
| 120 | 1/120 | 1/6 | 1 |

Use an integer/rational time domain for tick identity, deadlines and scheduling.
These are clock units, not a hidden 120-Hz gameplay loop. The selected rate advances the admitted Player island; unrelated world work
retains 20 Hz. All supported rates share authoritative endpoints every six units
(50 ms). Runtime 30 Hz is deferred. The standalone oracle retains s=2/3 as an
adversarial mathematical case against hardcoded /3; this adds no runtime, QA,
settings or release obligation. Interpolated observations are not authoritative snapshots.

Input timestamps may be finer than this lattice (integer host-counter ratios or
nanoseconds); do not round capture time prematurely. Rational comparisons assign
events causally to simulation boundaries. Use integer remainder accounting for
host clock conversion and audio sample budgets.

The engine mixes units already. `Actor_UpdatePos` (`soh/src/code/z_actor.c:1287`)
moves by `1.5 * velocity` at `R_UPDATE_RATE=3`, while gravity adds once per update
at line 1307. Link animation uses `R_UPDATE_RATE*0.5` and generic animation `/3`
(`soh/src/code/z_skelanime.c:1215,1648`). A stored velocity is not automatically
distance per canonical tick or SI velocity. Record each field's existing unit
before transforming it. Existing R_UPDATE_RATE 1/2 states and slowdowns need
their own reference cadence; do not redefine their behavior as 20-Hz gameplay.

20-Hz mode keeps the legacy arithmetic, casts, clamps, branch order, update order,
and random draw order. Evaluating a mathematically equal new expression can change
floating-point rounding. Helpers must have an explicit legacy branch until exact
equivalence is demonstrated. No compiler fast-math/FMA relaxation; pin compiler and
floating-point mode in receipts. Determinism across identical builds is the first
contract; cross-compiler/architecture bit equality requires separate evidence.

## 2. Conversion taxonomy

### A. Linear rates and periodic phase

If a legacy update adds `d`, a constant-rate continuation adds `s*d`. Prefer
named units (`LegacyDistancePerTick`, `RadiansPerSecond`, `DurationTicks`) at
boundaries instead of silently changing every stored field. Scale at one owning
layer only. A displacement already produced by animation, collision resolution,
or a platform transform is a displacement and must not be multiplied again.

For integer angles, alpha, texture offsets and similar accumulators, retain the
fractional remainder or a wider fixed-point phase, then quantize at the declared
consumer. Repeated `(int)(s*d)` can freeze motion at 120 Hz. Specify signed
rounding, wrapping, overflow and shortest-angle ties. Legacy quantization is
retained in canonical mode; new phase state needs spawn/reset/save ownership.

Texture/environment phase is generally `phase(t)=phase0+omega*t`, followed by
the original wrap. A frame-indexed lookup may instead be frame identity (G).
Animation advances an unwrapped phase, then wraps/clamps for display; marker
events test interval crossings, including reverse playback and loop wraps,
not float equality. Root motion comes from pose differences, not duplicate scaling.

### B. Acceleration, integration, and order

`velocity += acceleration*s; position += velocity*s` is a semi-implicit integrator
with a changed trajectory. Correct dimensional scaling alone does not preserve
the canonical discrete trajectory at common times.

For the unclamped legacy map

```
v_next = v + g
x_next = x + c*v_next
```

an affine fractional continuation exists:

```
v_next = v + s*g
x_next = x + c*(s*v + g*s*(s+1)/2)
```

Here `v` on the second line is the pre-step value; `c=1.5` for the cited Actor
helper in normal play. Derivation: after n legacy steps, velocity is `v+n*g`
and displacement is `c*(n*v+g*n*(n+1)/2)`. Substituting real s produces a semigroup
for constant g: composition for a then b equals a+b. It agrees with canonical
endpoints and supplies actual intermediate positions, including the adversarial nonintegral s=2/3 helper case.

For the reverse explicit order `x_next=x+c*v; v_next=v+g`, the quadratic term
is `g*s*(s-1)/2`. These are different models. The semi-implicit embedding corresponds
to continuous initial physical velocity `c*(v+g/2)/h0`, rather than `c*v/h0`.

Preferred candidate: use the affine continuation for an isolated constant-force
segment when preserving legacy endpoints matters. This is **not** a universal
physics replacement. Terminal-velocity clamps, input-dependent acceleration,
contacts, bounces and force discontinuities break the simple semigroup. Their
split points and operation order require fixtures and a documented model. A
physical SI integrator is another valid high-rate continuation, but differences
at legacy sample times must be classified as a deliberate Class 3 choice, not
silently balanced away. This never permits changing the 20-Hz compatibility path.

Impulses (jump velocity assignment, knockback, explosion impulse) are instantaneous
state changes, not rates. Never multiply an impulse by s. A per-step collision
correction is not a force. Coupled damping/acceleration/movement must be analyzed
as a combined map, not a bag of independently scaled lines.

### C. Exponential and multiplicative processes

For `x_next=q*x`, positive q has continuation `q_s=q^s`, or
`exp(s*log(q))`. For convergence `x_next=x+alpha*(target-x)` with fixed target,
`alpha_s=1-(1-alpha)^s`. Linear `alpha*s` is not equivalent.

Use numerically stable `-expm1(s*log1p(-alpha))` offline to derive constants;
runtime libm results may differ by platform. Three fixed-rate, versioned coefficient
tables or a controlled implementation are preferable for reproducible engine math.
The canonical mode uses original coefficients/operations. `alpha=0/1`, q=0,
negative q, overshoot and unstable coefficients require explicit domain handling;
negative q generally has no real fractional continuation.

For affine `v_next=q*v+b`, q != 1 gives
`v_s=q^s*v+b*(1-q^s)/(1-q)`, with limit `v+s*b` at q=1.
For coupled `v_next=q*v; x_next=x+c*v_next`, displacement is
`c*q*(1-q^s)/(1-q)*v`, not simply `s*c*v_next`. Its q=1 limit is `c*s*v`.
This illustrates why individually correct decay scaling can still give wrong travel.

`Math_ApproachF`, `Math_SmoothStepToF`, and integer angle equivalents
(`soh/src/code/z_lib.c:386,425,514,554`) mix exponential response, maximum step,
minimum step, integer division and snapping. Scaling exponential alpha and linear
caps is a useful candidate, but not the exact fractional iterate of this piecewise
map. Region crossings, target changes and snap thresholds require explicit tests.
Never replace all smoothing calls with one unexamined coefficient formula.

### D. Durations, countdowns, and cooldowns

Pass 4B's bounded camera adapter provisionally selects the fractional exponential
for fixed-target gains in [0,1]. Camera position/speed observations retain legacy
distance-per-50-ms units; actual Player displacement is normalized once by 6/q.
Camera countdowns retain sixths of a legacy opportunity, and angle accumulators
retain fractional binary-angle output. Min-difference snap thresholds remain
spatial/angular thresholds. World parity scratch is replaced by a complete static
slope query only inside the high-rate camera scope. Overshooting gains use a
declared local-increment continuation, a Class 3 choice without a semigroup claim.
These branches remain unadmitted pending engine fixtures; Hz20 expressions remain
separate. See PASS4B.md for exact ownership and exclusions.

A legacy duration N normal-play ticks represents `6*N` clock units. Record an
absolute deadline or signed remaining time plus remainder; don't truncate N*s or
round N*f/20 independently on each reset. One canonical frame lasts 50 ms, exactly three Player steps at 60 Hz or six
at 120 Hz. No non-nested gameplay deadline-jitter machinery is required. The
standalone 2/3-scale oracle may still test ceiling dispatch as generalized math.

Distinguish the exact semantic deadline from when a fixed step can act on it. Do
not introduce variable substeps simply to hit every timer. A scheduled event may
carry its original timestamp while committing on the first eligible step. Retain
overshoot/remainder for repeats so accumulated drift does not grow each period.

Transcribe the original state machine: decrement-before-test versus test-before-
decrement; whether assignment and decrement occur in one update; zero/signed
sentinels; freeze behavior; reset/scene boundaries; and transitions after expiry.
For example, `if (timer) --timer; else Fire();` acts one invocation later than
`if (timer && --timer == 0) Fire();`. Both can use N but have different contracts.
Legacy branches remain exact; initial deadline mapping comes from these traces.

Pause/gameplay/UI/cutscene/audio clocks are distinct. An invulnerability timer may
freeze when actors freeze; a menu animation may continue; a render throttle must
not alter either. Names ending in timer can also be state identities or counters.

### E. Discrete opportunities and state decisions

Classify each condition as continuous responsiveness (collision, held movement,
aiming) or a scheduled decision opportunity (AI choice, periodic spawn attempt).
Responsive conditions run each selected authoritative step. Legacy authored
decision cadence may retain rational 20-Hz opportunities while movement genuinely
runs at the selected rate. The selected Player/control island must actually run at 60/120; unrelated
world logic deliberately remains 20 Hz. Report both effective cadences explicitly.

At shared 50-ms boundaries, dispatch each due world opportunity once,
with deterministic due-time order, then preserved legacy phase/category/list
traversal and callsite sequence. Stable actor IDs identify traces, not a new sort
order. Multiple deadlines
must not disappear; define whether all or only one state transition is admissible.
World decisions sample the declared held/current Player state at their legacy
phase. Log sampling ambiguities; do not move all Player decisions to world boundaries.

### F. Random processes and random stream identity

For independent per-tick event probability p, an exponential-hazard interpretation
gives `lambda=-log(1-p)/h0` and `p_s=1-(1-p)^s`. This preserves no-event probability
over equal elapsed time. It does not preserve random-call order, coupled outcomes,
or a Bernoulli process's event-count distribution. A Poisson continuation permits
multiple arrivals and is a design choice, especially for p=1 or p outside [0,1].

Preferred for authored discrete opportunities: preserve their cadence and random
draw schedule. For a explicitly selected continuous random process: stable seeded
streams/event IDs and cumulative hazard thresholds can couple runs across rates,
but change stream semantics and require review. Never multiply p by s blindly.
Separate seeds alone cannot compensate for changed call ordering or render-side
draws. Existing 20-Hz global stream order must remain untouched.

Test same-rate replay exactly; compare event schedules for cadence-preserving
systems and distributions/invariants for probabilistic redesigns. Do not require
bit-identical RNG state across high rates unless that is an explicit model contract.

### G. Frame identity, parity, and scripts

Preserve distinct identities: authoritative step index, canonical elapsed-time
phase, gameplay-active clock, UI clock, script authored frame, and rendered frame.
Do not globally redefine `gameplayFrames` or multiply every `% 2` by a factor.
Parity may alternate collision work, flicker an invulnerable actor, index history,
or trigger an event: four different semantics.

For an authored event at legacy frame k, test crossing of its authored-time
boundary, preserving first-frame zero and inclusivity conventions. Use monotonic
unwrapped phase and event identity to prevent duplicate/omitted events, including
reverse animation and loops. A literal ordinal state marker remains an ordinal.

### H. Resolution consequences

Smaller steps can reveal wall/floor intersections, ledges, targets and button
changes at different times, often sooner. For supported nested cadences, each legacy boundary is also a Player boundary.
Higher Player rate reduces the maximum sampling
gap, not every individual event's latency. Finer steps can change contact normal,
actor order interactions, projectile hit
target and state transition count. Preserve physical/time constants and ordering,
then evaluate the recorded first causal divergence. Do not enlarge collision steps
or delay all input to canonical boundaries to erase legitimate improvements.

Continuous collision detection is a separate algorithmic decision, not something
automatically proved by 120 Hz. Platform movement and rider displacement need
the same authoritative transform interval; applying a full canonical displacement
every native tick is a conversion bug.

### I. Genuine semantic ambiguities

Discrete clamped smoothing, ballistic embedding, minimum invulnerability dispatch,
AI cadence, random-event models, same-step transition chains, legacy oscillation,
and script events between tick boundaries often have no unique continuation.
Record alternatives, selected provisional model, affected fixtures, and decision
owner in KNOWN_DIVERGENCES.md. Make progress on unrelated systems. Do not silently
change challenge, hit windows, probabilities or artistic timing.

## 3. Correctness and diagnostic decision tree

Priority: canonical 20 unchanged; durations and movement per second preserved;
animation/gameplay synchronization preserved; ordering kept as close as practical;
finer intermediate states allowed; balance/art direction changes explicit.

1. Does 20-Hz replay differ from the baseline with identical fixture/build envelope?
   This fails the canonical gate; trace it before wider conversion.
2. Do dimensional/analytic invariants fail (distance, decay, gravity, repeat drift,
   duplicate marker, impulse magnitude)? **Class 1: conversion bug.** Fix it.
3. Is the first difference a newly resolved input/contact/threshold consistent with
   the chosen model and its bounded dispatch latency? **Class 2: expected resolution
   consequence.** Preserve evidence; do not restore coarse simulation to hide it.
4. Do valid models imply different behavior or authored intent is unknown?
   **Class 3: semantic/design ambiguity.** Record an explicit decision, not a patch
   disguised as mathematical correctness.

Allow field-specific numerical tolerances only with physical justification. Do not
globally widen epsilon until a replay passes. Exact IDs/enums/event ordering are
not floating-point quantities. NaN/Inf, missed collisions, accumulating timer drift,
or changed canonical state hashes cannot be dismissed as resolution effects.

The bounded Player head/focus adapter uses the same fractional exponential for
uncapped proportional angle motion. `SmoothPlayerAngle` carries fractional
binary-angle output per field; min/max increments are per 50 ms and scale by
q/6. Approach-to-zero's legacy 0.1 step followed by the 1.5 update multiplier
becomes gain 0.15 with caps 600/6000. This selects a continuous high-rate model;
legacy integer division and piecewise cap transitions do not define a unique
fractional iterate (Class 3). The 20-Hz helper is unchanged. External writes,
action/scope changes and snaps reset the respective remainder. Two explicit
scratch owners cover the derived focus-yaw difference and upper-body yaw;
neither stores a stack address. Native tests cover uncapped endpoints, caps,
wrap, reset and rejection; engine high-rate qualification is still pending.

## 4. Required primitive properties

The standalone semantic oracle in `scripts/native-simulation/` checks representative
math contracts without the engine. Future C/C++ implementations must add engine
tests for: s=1 legacy equivalence; constant-force composition; decay semigroup;
long-run integer remainder; signed angle wrap; marker crossings/reverse/loops;
duration off-by-one/reset/pause; coupled damping/integration; clamp boundaries;
optional adversarial s=2/3 deadline dispatch; and invalid-runtime-rate rejection. Oracle success is not evidence
that any actor has been converted.

## Grounded wall probes and attacking overlap shapes (2026-12-03)

The shared wall query samples at integrated Player Y plus wall-check height.
Canonical grounded motion applies its full downward bias before the query and
the floor solve removes that bias afterward. High-rate motion resolves the floor
each substep, making the probe systematically higher. In particular, the
dynamic-wall broad phase rejects a probe above the obstacle's top even when the
floor ray can land on it. Grounded, nonascending Player substeps reconstruct the
legacy probe height from the pre-integration vertical velocity and gravity.
Only the wall query receives the offset. The Player position, floor and ceiling
queries, 20-Hz world geometry, and canonical Player20 path retain their own inputs.

The world checks attack overlap before object overlap. High-rate Player movement
uses private copies of immovable world overlap colliders for solid contact.
When the world has registered a collider as an active enemy attack, the private
solid pass excludes its attack-enabled elements. Other elements of the same
collider can still block. The original collider, world damage pass, and world
overlap response remain authoritative.

## DynaPoly landing delivery (2026-12-03)

The floor web and Bongo drum are background actors that run before Player.
Canonical Player gives those actors its last landing distance at the next
world opportunity. At higher rates a second Player step can reset fall distance
within the same world transaction. The Player background solve records the
strongest positive ground-touch on a dynamic floor for that transaction.
It captures truncated fall distance in scene units and horizontal distance
to the hit actor at contact. Only that floor actor can read the sample,
on the next world opportunity. Actor destruction and scene replacement clear
the record. Player landing, damage, posture and motion continue to use their
live state. Canonical20 publishes no sample and retains its original reads.

## Player presentation on world supports and effects (2026-12-03)

Link's current pose is drawn against the interpolated Deku Tree platform.
The render submission applies the same remaining translation to Link and the
newest burning-stick flame. Collision and the camera inputs still use the
authoritative position. The newest stick flame is placed from the current
stick tip, then becomes part of the normal world-rate particle trail. Flame
spawn and expiry still run on world opportunities.

Scripted scene cutscenes dispatch Player cues on world opportunities. The
scheduler keeps Player on that cadence while a scene script controls Link.
It checks both at Player admission and before intermediate updates because
the script dispatcher runs after the world Player update. The usual
presentation interpolation supplies the frames between world updates.

## Heavy swing across impact pause (2026-12-15)

A one-world-frame impact freeze (50 ms) skips collision and actor work.
PlayerTemporal_PlayBoundary retains an active high-rate swing across that
gap, including its target records. The next active tick resumes the same
attack epoch. Pause, death, transitions and other interruptions still
invalidate it, even when suspension already began. Original20 is unchanged.
The contact bridge keys prior hits by swing and opportunity. Replaying
contacts to manufacture extra feedback would risk extra damage.

### Scene camera triggers

Camera zone selection is gameplay state. EnHeishi1 uses camDataIdx to enable
day patrol detection. Check a changed floor zone on the 50 ms world boundary
even while normal Player control runs between boundaries. The dispatcher
owns the actual change. Keep intermediate input and movement on Player time.
