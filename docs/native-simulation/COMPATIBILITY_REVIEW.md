# Player120 compatibility review

Use the [master checklist](MASTER_CHECKLIST.md) for project-wide priorities
and reporting. This review provides the C01–C48 evidence layer.

For terrain, water, traversal and moving supports, see the
[surface checklist](SURFACE_CHECKLIST.md).

Initial review 2026-10-30 against gameplay checkpoint `4c16f238e` (based on
`8dbb8a1d9`). Entries are updated as focused checks finish.
This is the working review list requested by the user, not a qualification
certificate. All48 entries below have an ownership/evidence review. Detailed
source inspection was concentrated on the unconverted action paths and their
callers; this is not a claim to have audited every line of all429 actors.

The intended architecture remains fresh Player120 controls over world20 actors,
with smooth presentation where supported. Making every enemy simulate at120 is
not required. Nor does a smooth rendering result prove correct action timing.
Historical admissions are not reintroduced as live gameplay restrictions.

**Evidence:** H = prior user acceptance of the stated example; E = bounded engine
check documented in TESTING.md/WORLD_INTERACTIONS.md; S = source review only.
**Open code** means a concrete unconverted operation exists; its exact visible
impact still needs a focused native case. **Check** means a remaining dependency
or coverage question, not a demonstrated bug. H/E never covers an entire row's
possible variants. Successful historical cases were not rerun just for this list.

Unless otherwise named, Player symbols are in
`soh/src/overlays/actors/ovl_player_actor/z_player.c`. Source symbols are given
instead of brittle line numbers. Existing evidence is linked from
[TESTING.md](TESTING.md) and [WORLD_INTERACTIONS.md](WORLD_INTERACTIONS.md).

## December 15 review

[Evidence for all 48 rows](CHECKLIST_EVIDENCE.md) separates current runs,
matching prior receipts and human observations. Use the final column for
untested variants. Motion, latency and perceived differences still need
hands-on checks. Save/load with active attachments and special camera modes
need independent coverage. No new gameplay change in this review.

## Resume the checklist

Start from the latest validated commit on `mod/native-simulation-rates` and
use the [repair order](#agent-owned-next-repair-order) below to pick up the
next open case. [TESTING.md](TESTING.md) records each replay, its expected
behavior, and the evidence for failures and passing runs. Use the
[playtest itinerary](PLAYTEST_ITINERARY.md) for checks that depend on seeing
or feeling the action in motion. Repository rules and build instructions
live in [AGENTS.md](../../AGENTS.md).

## Core and presentation

| ID | Reviewed area and source owner | Finding / remaining check |
| --- | --- | --- |
|01|Fresh controls and submission: `PlayerTemporal_AdvanceIntermediate`, OTRGlobals host deadlines|H/E movement. E movement, sword, bottle draw, pour, milk, spell and ocarina inputs reached changed poses on the first due Player120 render. Pending item actions no longer wait for Handler0’s world slot. Check other action starts independently from authored animation duration. Physical input-to-photon latency remains unmeasured.|
|02|Canonical20, rate changes, pause/lifetime: PlayerTemporal `PlayBoundary`, `InvalidateScope`, `ActorDestroyed`|E historical canonical/pause checks; current bean111 hashes exact. Pause/transition/death invalidate high scope. E menu pause with an attached arrow, resume and one successful shot at both rates. Swapping equipment and loading a save mid-action remain separate checks.|
|03|Animation frames/morph/root motion: `z_skelanime.c` LinkAnimation adapter, animation queue|H/E ordinary movement, attacks and aim. Main/upper Player skeleton clocks are adapted; manual clocks are not automatically covered (39). Root motion is an authored delta, not another velocity to scale.|
|04|Normal/control/aim camera: `z_camera.c` `PlayerCamera_AdvanceControl`, `Camera_Subj3`|H/E normal and settled aim. Unsupported camera modes use world dispatch and ordinary interpolation. Check special room cameras, low health, quakes, water distortion and moving geometry; do not force the narrow fast-camera closure onto them.|
|05|Hands, bow and attached arrow: `z_player_lib.c` post-limb work, `first_person_view`, `EnArrow_Draw`|H accepted after earlier shake/lag repairs. Check hookshot, bottle and carried models separately; bow acceptance does not prove those attachments.|
|06|Horse/rider and CPU skin: `Player_Action_8084CC98`, `z_skin.c`, frame interpolation|H/E mounted motion/skin. Horse gameplay stays20; rider/horse presentation shares interpolation. Jump/fence/archery transitions remain a check.|
|07|Ground shadows, decals and depth: `Actor_Draw`, shadow callback, renderer depth path|H prior terrain/path issue; S shadows remain world-drawn. Check moving-platform/held-object alignment. No speculative depth-bias change in this pass; preserve separate vanilla A/B ability.|
|08|HUD/message/letterbox/target indicators: interface/message extraction, `Letterbox_Interpolate`, `Attention_Update`|H/E message/letterbox fixes. Target selection and several projected indicators remain world-owned. Check reticle alignment against current camera/Player, especially moving hostile targets.|
|09|Pacing/resource/renderer lifetime: OTRGlobals, DXGI/D3D11, resource cache, graph allocation|H accepted ordinary pacing; S no renderer change this batch. Existing shader/readback/buffer fixes retained. Crowded/effect-heavy scenes are a remaining check, not grounds for a new broad performance campaign.|
|10|Cosmetic dynamics/effects/audio: `Player_UpdateBunnyEars`, Player pose/blur pulses|E Bunny Hood spring/two RNG draws now run only at world opportunities;20/120 checks pass, including244 intermediate zero-RNG samples. Ear dynamics remain20. Blur/status effects have separate world/pulse ownership. Audit repeated level-SFX/rumble requests with a bounded event count, rather than suppressing legitimate per-action events.|

## Movement and traversal

| ID | Reviewed area and source owner | Finding / remaining check |
| --- | --- | --- |
|11|Idle/walk/run/turn/target movement: Player movement helpers, `PlayerTemporal_AdvanceMotion`|H/E accepted responsive control. E locked-on strafe acceleration, reversal braking and pose blend now match elapsed time. Check other action-specific movement separately.|
|12|Roll, sidehop, backflip, jump attack: action/landing branches and animation markers|E shared air braking/steering now uses duration adapters; real fall/landing20/120 checks pass (15/91 samples). E sidehop, backflip and jump attack enter on the first due render with original launch speeds. Waiting animation returns 7/7/9 quanta sooner relative to launch. E Z guard works one Player step into each recovery. E B starts a slash one step into all three recoveries in Z stance. Check braking and hostile lock-on.|
|13|Falls, autojump, land, fall damage: scene collision and hit-response setup|E Kakariko ledge release and running autojump into a landing roll, Zora’s River fall-to-swim, and both hard-landing damage bands at 20 and 120 Hz. The running jump rises 36.75 units from takeoff at both rates. Finer steps lose 6.35 fewer units of height on leaving the ledge. The 900-unit hard landing first decrements stun one world tick earlier at 120 Hz. Targeting variants, other ledges and water approaches remain checks.|
|14|Static walls, corners and slopes: `Player_ProcessSceneCollision`, `PlayerContact_ResolveBlockingBody`|H/E wall/body examples. The shared grounded Player wall probe preserves the canonical vertical envelope for short obstacles. Check acute corners, low ceilings and diagonal approaches. Continuous constraint correction must not reapply reciprocal world impulses.|
|15|Vines/ladders: `Player_Action_8084BF1C`, `Player_Action_DismountLadder`|H earlier vine timing correction. E Kokiri’s authored ladder climbs and dismounts onto the upper floor at 20 and 120 Hz. The Player120 reverse replay also dismounts onto the lower floor. Sideways vine movement, interruption and visual alignment remain checks.|
|16|Ledge hang/climb/drop: `Player_Action_8084BBE4`, `8084BDFC`|E real Kakariko grab, steady hang, climb up and deliberate A release to the lower floor at 20 and 120 Hz. Both climb and release respond on the first eligible Player step at 120 Hz. Original20 climb checkpoints match and the spin boundary still passes. Moving ledges and visual alignment remain checks.|
|17|Crawl entry/travel/exit: crawl actions, camera handshake/interpolation cut|H crawl movement and exit-flash fix. Parked vanilla black wedge remains cosmetic. The Player120 reverse replay exits on the entry side. A second tunnel remains open.|
|18|Ice, Hover Boots, conveyors, steep slopes, sinking and damaging floors|E steep slide, uphill force and the slope-to-void handoff have focused coverage. Authored sand and quicksand keep world-tick depth updates. Ice Cavern braking and a real Jabu-Jabu conveyor pass elapsed-time checks. The surface review also covered authored ice-to-stone and sand-to-stone seams, both alternate boots on sand, Goron Tunic lava damage on world update 60, and paired damage from a Spirit Temple wall. Sand respawn and visual transitions remain playtest checks.|
|19|Moving/rotating/falling platforms: `func_800433A4`, `DynaPoly_UpdateBgActorTransforms`|E support carry applies once on the world tick. Fire Temple lift, Windmill gear and Deku Tree collapsing platform pass authority and intermediate pose checks. See the [surface checklist](SURFACE_CHECKLIST.md) for boarding, dismount and visual checks.|
|20|Push/pull blocks and switches: `8084B898/8084B9E4`, `func_8084B840`, `func_8002DFA4`, ObjOshihiki|E producer now adds intent only on world opportunities. Real magnitude-sensitive Armos statue20/120:35 pushes/50 pulls, max intent2, max world step1.5;625 intermediate ownership checks. ObjOshihiki uses its sign. Other block types/switches remain checks.|

## Combat and damage

| ID | Reviewed area and source owner | Finding / remaining check |
| --- | --- | --- |
|21|Sword slashes/combo/thrust: melee window, animation end/marker adapter, pose history|H/E basic/combo/targeted thrust and signs. E hostile-target horizontal slash retains its original recovery interval, with a visual transition back to stance. A Kokiri Sword swing damages Gohma’s exposed eye once at both rates. Jump slash starts on the first due render in Z stance. E jump slash does two damage once to the exposed eye at both rates. E crouch stab damages the exposed eye once at both rates. E adult Biggoron Sword reaches the exposed eye at 72 units for four damage once. Hit stop differs (3 vs 1 world frames). E one static wall recoil and movement recovery at both rates. Settled X now matches within 0.35 units at 60 and 120.|
|22|Spin wind-up/release/magic: spin action and charge adapter|H/E adult standing boundaries fixed and accepted. A standing child spin releases in the same non-magical window at both rates, at q108 and charge 0.14, with no magic cost. Quick spin, moving entry, low/no magic and interruption remain checks.|
|23|Shield/deflection: `PlayerContact_RegisterShield`, `Player_UpdateShieldCollider`|E geometry/order and real Stalfos held block and immediate release. Both R edges change shield AC and AT membership on the first due Player120 render in free and Z stance. The Z press previously changed pose without enabling defense. The release test verifies movement returns without damage. A genuine Scrub nut deflects from the child’s Deku Shield once, reverses ownership and flies away without damaging Link at either rate. Mirror Shield beams and other projectiles remain checks.|
|24|Enemy contact/attack damage: `ConsumeWorldSweeps`, world CollisionCheck|E grass/sign/body and one Stalfos encounter, including attack, block, counter and arena replacement. The authored Deku Baba lunge damages Link at both rates. The replay now waits for the dungeon intro to finish. Gohma’s staged eye opening also receives one world-owned sword hit at each rate. Full boss phase transitions, multipart actors and unusual damage types remain open.|
|25|Small/large knockback and invulnerability: `func_80837C0C`, `8084377C`, common timers|E new small-hit countdown20/120 fixed; body/status timers world-owned. Check actual enemy contact and large knockback separately. Small-hit fixture calls the real public request but is not an enemy encounter.|
|26|Fire and electric visual status: `Player_UpdateBodyBurn/BodyShock`|E prior status-cadence checks; durations/RNG/damage opportunities remain world-owned. This does **not** validate the electric action below. Check real ignition, water extinguish and equipment loss.|
|27|Frozen and electrified actions: `8084FB10`, `8084FBF4`, `func_80832594`|E repaired passive waits/damage; real damage-entry20/120 checks pass. Freeze96 passive opportunities, one fresh A bonus,19 damage pulses; electric20 recovery opportunities. Analog freeze20/120 now matches35 points and q372 ice break; fresh A remains q31 at120. Actual enemy hits remain checks.|
|28|Grabs/stuns: `8084F308`, `func_80832594`, enemy world update|E shared analog gesture scoring retains world samples. A Market Ruins ReDead delivers three half-heart pulses on the original intervals. Button escape takes 21 presses, all accepted between world updates at Player120. Stick-only escape matches across rates. A controlled Like Like holds Link for 100 world updates, steals the Hylian Shield and Goron Tunic, and returns control after its message at both rates. Wallmaster and recovery of dropped gear remain checks.|
|29|Bombs/bombchus and self-hit: explosive actor world update, body AC|H held-bomb damage works. E a running throw and stationary drop each use one bomb, keep the original 70-update fuse, and cost half a heart once with 20 world ticks of invulnerability at both rates. E a Kokiri Bombchu uses one ammo, releases, exits first person on B, and detonates after 66 world updates at either rate. Full Bombchu fuse expiry, specific surface transitions and other blast reactions remain checks.|
|30|Death/fairy revival/game-over: `PlayBoundary`, death/revival actions|E fatal landings cover bottled-fairy revival and game over at 20/120. Declining Save and choosing Continue reloads the Kokiri entrance on the same update at both rates, restores three hearts, and returns movement at the selected rate. Saving, returning to the title screen and other respawn entrances remain checks.|

## Items and water

| ID | Reviewed area and source owner | Finding / remaining check |
| --- | --- | --- |
|31|Bow/slingshot/fire/ice/light arrows: aim increment, EnArrow|H/E normal aim/release. E adult bow hits an eye switch at the same world tick with Player20 and Player120, spending one arrow. Fire arrows match at both Player rates. Normal, Fire, Ice and Light arrows at Player120 each spend one arrow and activate the same eye switch on world tick 34. Magic costs are 0/4/4/8. Projectile flight and collision remain at 20 Hz. Canceled shots and enemy-specific elemental reactions remain checks.|
|32|Hookshot/longshot: `Player_Action_80850AEC`, `ArmsHook_Shoot`|E repaired per-step pull, pitch, rumble and the full one-shot landing correction. Hookshot and Longshot reach the authored Fire Temple torch. At 20 and 120 Hz the Hookshot catches the moving Ice Cavern Freezard, follows its anchor and applies the full correction once. Maximum range, moving DynaPoly surfaces and pulled-toward-Link targets remain checks.|
|33|Boomerang: item launch/animation markers, EnBoom actor|E early and timed returns in Kokiri at 20 and 120 Hz. Single spawn on each route. The full flight begins returning on update 20 at both rates and catches Link moving on tick 67/66. Stun/collect, target loss and held presentation remain checks.|
|34|Hammer/sticks/nuts: shared melee/item handlers, `8084E604`, burning-stick helper|E burning-stick lifetime. The authored Fire Temple rusty switch receives one hammer hit and latches on that world update at either rate. One Deku Nut costs one ammo and stuns the authored Deku Baba for 60 world updates without damage at either rate. Stick contact/break/torch, hammer impact on other objects and nut reactions on other enemies remain checks.|
|35|Bottles/drinking/catching/releasing: `SwingBottle`, `8084EAC0/EED8/EFC0`|E water scoop sound and fish catch occur once at 250 ms from swing start. One release on frame 76. Empty draw, pour and both milk sips reach the first due Player120 submission. Milk heals five hearts per sip with 20 sustained voice requests each in this case. Both rates recover. Verify fairy, bugs, blue fire, potion/magic combinations and empty-bottle message closure separately.|
|36|Pick up/carry/throw/heavy blocks: `80846050/46120/46260/46358/46408/464B0`, post-limb heldActor|E failed/heavy lift20/120 now preserve15/21 world recovery changes; canonical heavy251 hashes exact. E ordinary pickup alignment8/48 elapsed-step checks now pass. Held transforms still need current-pose presentation checks separate from actor world motion. Check pot/cucco/bomb and silver/gold lift handoffs.|
|37|Bean/trade-item exchange: `ActionHandler_0`, early offer sidecar, `8084279C`|E new real bean20/120 fixture passes one-item consumption, switch and80 world ticks; q61 input acceptedq61. E Anju in Kakariko accepts the Pocket Cucco, offers a choice, grants Cojiro once and updates C-left. Declining keeps the Cucco. Presenting the Pocket Egg instead leaves it equipped. All three routes return to idle at both rates. Trade and reward clips now match the original durations. Player120 starts taking Cojiro ten quanta earlier and recovers two world ticks earlier. Timed deliveries and other NPCs remain open.|
|38|Din/Nayru/Farore spells: `808507F4`|E real C-item casts of all three pass magic, spawn and hold checks at 20/120. All three enter on the first due Player120 submission at q7. The second Farore use starts its return choice action at q1327. Nayru protects for 1,200 world updates at either rate. Farore’s Return consumes the point without charging again. Fast Farore, Dispel/cancel, interruption and Nayru protection through a room change remain checks.|
|39|Fishing/shooting gallery: `80850C68`, `8084FA54`, world minigame actors|E manual fishing blend now uses Player duration; gallery closing keeps two world increments. Focused clock cases pass at both rates. A normal Market gallery purchase spends 20 rupees, completes six no-shot rounds in 688 active world updates and closes the results at both rates. In the scored run, both rates spend one shot, hit the green target at world tick 472, light one marker, and return control after declining the retry. Player120 resumes after the results freeze. At both rates, the adult pond replay pays 20 rupees, takes the rod from the owner, casts into water and retrieves the lure. The world clock owns both open-water and near-shore increments. The first child Bullet Bag upgrade hands off once and restores movement at both rates after a staged winning score. Actual ten-shot wins, later prizes and keeping a fish remain checks.|
|40|Swim/current/dive/Iron Boots: `8084D610/D7C4/D84C/DAB4/DC48`, motion composition|H/E surface/current behavior accepted. E swim entry wait, turnaround braking and surfacing pitch use their owning clocks. Ripple accumulation stays on world cadence across 600 observed extra Player steps. The Lake Hylia replay verifies Iron Boots sinking and submerged walking. Dive limits, release/resurface, underwater ledges/items and carried actors remain checks.|

## Progression, interfaces and variants

| ID | Reviewed area and source owner | Finding / remaining check |
| --- | --- | --- |
|41|NPC/sign/message/mount A edges: talk closure, mount/early offer sidecars, world input retention|H/E latest NPC/closure/mount regression passes. Anju’s choice, decline and wrong-item paths pass at both rates. Check a moving NPC and simultaneous nearby offers. Keep single-consumption edges and world message ownership.|
|42|Doors/chests/get-item: EnDoor/DoorShutter, `8084E6D4`, item-parent handoff|E locked handle door timing/key/switch, heart container hold, small chest reward and unlocked Dodongo’s Cavern shutter from room 0 to 5. A real large chest selects the long animation and grants the first Bomb Bag at 20 and 120 Hz. Small and large chests and the shutter accept an intermediate A edge at 120 Hz. Walking into a small chest separately checks wall blocking and rejects accidental support on the lid. The authored Fire Temple boss shutter denies entry without the Boss Key, then unlocks with a staged key and leads into Volvagia’s scene at both rates. Player120 accepts A on q19 and no small key is consumed. The authored Forest Temple Small Key shutter refuses entry with zero keys, then spends exactly one key and opens room 19 to 11 at both rates. Player120 accepts A on q19. Switch-barred Dodongo’s Cavern and room-clear Ice Cavern shutters both refuse A, retract in five world updates and then accept a fresh press at both rates. The switch flag and final enemy removal were staged. Visual item alignment remains a playtest check.|
|43|Ocarina/song handoff: `8084E3C4`, message/ocarina update|E real C-left enters Fairy Ocarina free play, B cancels, and Link moves afterward at 20 and 120 Hz. The draw starts on the first due Player120 render at q7. E Sun’s Song recognition, world clock effect and exit at 120 Hz. Minuet input and confirmation reach the Meadow pad at both rates. Sheik’s first lesson grants the song, accepts all six notes and executes the same 16 cue changes on world updates at both rates. Player120 resumes after the script. Other song-triggered actors remain checks.|
|44|Warps/voids/cutscenes: `WaitForCutscene`, `8084F698/F710/F88C`, cue dispatch|E void waits retain ten world opportunities at 20/120. Minuet loads the Meadow and holds Link hidden for 40 world updates. Farore reloads Fire Temple, waits 21 updates and uses the saved point. Sheik’s Minuet lesson reaches its authored exit and restores control at both rates. Cross-room Farore and visual continuity of warp and story cameras remain checks.|
|45|Pause/equipment/save-load/scene transitions: lifecycle invalidation, input mask, playthrough launcher|S/E historical pause/core and isolated-launch checks; new ordinary startup passes. Check equip mid-action, reload, room changes and retained attachment/offer invalidation. No personal saves used by fixtures.|
|46|Pickups, shops and environmental switches: `EnItem00`, `EnOssan`, `ObjSwitch`|E across 20 and 120 Hz, a green rupee credits once, an authored floor switch stays latched, and normal and elemental arrows set an eye-switch flag on the world update that receives contact. A real Kokiri Shop refill grants five Deku Nuts and charges 15 rupees once, then returns control. The Fire Temple rusty switch accepts a hammer hit at either rate. The authored Dodongo’s Cavern pressure switch holds its temporary flag for 80 sampled world boundaries at Player120 and clears when Link steps off. A first Deku Nut purchase uses the fanfare, grants five nuts, charges 15 rupees once on confirmation, and exits shopping at both rates. A refill one rupee short is refused at both rates. A full bag is refused at Player120. Both refusals preserve the wallet and inventory. Other weapon/switch pairs remain open. `ObjComb_Wait` shakes for damage mask `0x4001F866` and breaks for other accepted hits. Record the weapon in any hive report.|
|47|Age/equipment/masks/enhancements: Player action/resource choices and hooks|S default ordinary paths only. Child/adult, shield/sword variants and Bunny Hood are not interchangeable evidence. Optional randomizer/free-look/custom models/hooks remain separate compatibility work; no exhaustive enhancement matrix.|
|48|Busy scenes and presentation continuity: world actor rendering, target camera, resources|S/H accepted ordinary session is the baseline. Check one busy encounter and a room transition for visible pops, shadow/attachment mismatch and warmed pacing. New skins/morphs/effects may need their own interpolation; a screenshot alone cannot prove motion quality.|

## Agent-owned next repair order

1. Completed bounded hookshot/frozen/electric/spell repairs (32,27,38); retain
   explicit real-target/enemy-hit/variant limitations above.
2. Completed bounded push/pull accumulation repair and real lift support checks
   (20,19). Other platform variants and rendered alignment remain checks.
3. Completed bounded fishing and gallery clock checks and carry recovery (39,36).
4. Completed swim/dedicated slide, mask spring/RNG and bottle event repairs
   (18,40,10,35). Uphill slowdown and ledge yaw are now adapted; analog struggle has matching
   canonical world-score/release checks. The longer slope reaches a real void
   polygon; preserve its different trajectory and original world transition evidence.
5. Checked Stalfos block/counter, the Deku Baba lunge, Gohma eye contact,
   boomerang return, arrow variants, the rusty hammer switch and Deku Nut stun.
6. Checked Deku Shield projectile deflection, Hookshot and Longshot on an
   authored torch, the child’s early spin, and the Market gallery’s paid
   six-round cycle through results.
7. Checked a scored Market gallery shot, ammo debit, marker and declined
   retry at both rates.
8. Checked the adult pond’s paid cast and retrieval, and the Fire Temple
   boss shutter from refusal through arrival in Volvagia’s scene.
9. Checked a moving Ice Cavern target and repaired the Hookshot landing handoff.
10. Checked the adult pond bite and next-world-update hook at both rates. A
    kept catch remains open. Resume from the paired observations in TESTING.md.
11. Checked the child Market gallery prize handoff and the 30-to-40 Bullet Bag
    upgrade, plus the Forest Temple Small Key shutter refusal and unlock.
12. Checked the first Deku Nut purchase through the fanfare, deferred debit and
    return to gameplay.
13. Checked both barred shutter types, Kokiri Shop refusals, Sheik’s
    world-owned Minuet cues and the return to fresh Player120 input.
14. Checked Anju’s adult exchange, refusal and wrong item at 20 and 120 Hz
    (37, 41). The choice follows 0x5043 in a separate textbox, 0x5044.
    Restored the final trade and reward poses (42). The prompt now
    arrives on tick 462 at both rates. The interval to grant is 25 vs 23
    world ticks because closing and accepting take two Player steps.
    Keep the faster response. Check visual alignment and re-offer manually.
15. Checked a swimming fish through capture and release (35). Both rates
    handed off the source once and spawned one new fish. Release matched.
16. Repaired the early scoop, filled-bottle start and repeated drinking
    voice (01, 10, 35). Checked the fish handoff and two milk servings at
    20 and 120 Hz. Separate time-to-start checks from time-to-effect.
17. Moved pending item requests to their first eligible Player step
    (01, 35, 38, 43). Checked all three spells, Farore return, ocarina
    free play and the previous bottle cases. Passive work stays world-owned.
18. Verified Z stance sidehop, backflip and jump attack entry (12, 21).
    The shorter return to waiting pose does not establish cancel timing.
19. Measured free and Z shield press and release between world ticks
    (23). Fixed the missing Z guard on the accepted R step. Stalfos
    recoil still exits after immediate release.
20. Verified a 100 ms guard tap on the first step after each landing
    recovery began (12, 23). All six Player120 edges changed registration
    on their due render. Original20 needs a longer hold at these phases.
21. Verified first-step B attacks in all three Z landing recoveries
    (12, 21). Fixed the lost landing contact on Gohma (21).
    Damage arrives at tick 12 versus 14 in the 78-unit setup.
22. Fixed high-rate crouch stab tracking and Gohma eye reservation (21).
    Movement after release passed. Check manual chains and other bosses.
23. Verified adult heavy slash hit and return to movement (21). Original20
    had three hit pauses versus one at Player120. Review repeat contact
    feedback separately without delaying inputs or adding damage.
24. Corrected excess sword wall recoil (21). Verified settled X at
    20/60/120 and both first-due Player120 responses.
25. Heavy hit feedback (21). Verified the same active swing survives
    the Player120 impact pause and first resumed tick. Both rates deal
    four damage once. Keep one high-rate pause versus three original
    pauses as an explicit feel difference pending human comparison.
26. Two deliberate heavy swings against the same eye passed (21, 24).
    After recovery, the second press deals four more damage exactly once
    at each rate. Both high-rate presses change the first due pose.

27. Verified inventory pause during aim (02, 05, 31, 45). Player120 resumed
    six steps per active tick. Both rates hit the switch once on tick 104.

For each repair: identify units and producer/consumer/reset, implement narrowly,
run one20 reference and one120 case when timing is the issue, assert boundaries
online, retain compact receipt, and test only the adjacent shared dependencies.
The rows distinguish repaired and still-open code findings. The source review
covered all48 areas; that is not full implementation or gameplay qualification.
No full-game completion is claimed.

[PLAYTEST_ITINERARY.md](PLAYTEST_ITINERARY.md) turns remaining experience checks
into short sessions; it does not ask the user to rediscover these known code gaps.

Twenty-two named direct-boot gameplay scenarios provide age, equipment, position
and expected results. The single high-rate Stalfos experiment uses a repeating
outdoor duel for hands-on checks and the Forest Temple for focused engine checks.
The user confirmed the attached-limb flashing fix. See STALFOS120.md and
TESTING.md for evidence and remaining variants.

## Recent playtest reports (2026-12-03)

- **Deku Tree platform below the spiked roller.** Link visibly jitters while riding at Player120. Compare Link and platform motion together against Player20 with 120 FPS interpolation. Link's render pose now uses the platform's interpolated translation. The Fire Temple lift replay passed its physics check. The reported Deku Tree platform needs a visual check.
- **Held burning Deku Stick.** The flame appears to move at 20 Hz while Link holds the stick at Player120. The newest flame sprite now follows the rendered stick tip. The burn and expiry replay passed. Flame alignment needs a visual check.
- **Great Deku Tree dialogue cutscene.** Link appears suspended high in the air with his arms extended while the Great Deku Tree speaks after the dungeon. Scene-scripted Player cues now use world cadence. Both rates reached the dialogue with matching animation transitions and all 241 common checkpoints.
