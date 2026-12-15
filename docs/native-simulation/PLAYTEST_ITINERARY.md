# Focused player-test itinerary

## Direct-boot scenario menu

Double-click [Playtest-Player120.cmd](../../scripts/native-simulation/Playtest-Player120.cmd).
Choose a number; the console lists exactly what to make Link do and what to watch
for, then opens the current `x64/Release/soh.exe`. No build, file-select sequence,
recorded input or trace capture. Each launch starts a fresh maxed temporary debug
save with the selected age/items; normal `build/playthrough/Save` is untouched.
Close that scenario's game before launching it again. Settings persist inside
`build/playtests/<name>`; assets are hardlinks, not copies. It does not write or
load a normal save slot. Age/equipment overrides apply only to opted-in debug boot.

From the repository root:

```powershell
python scripts/native-simulation/play_scenario.py --list
python scripts/native-simulation/play_scenario.py horse
python scripts/native-simulation/play_scenario.py water --rate 20
```

`--rate 20` changes Player cadence; in the Stalfos experiment it also restores
the enemy's original cadence. Rendering remains120 for a useful A/B.
`--prepare-only` prints the steps and build identity without launching.

| Name | Prepared setup | Startup check |
| --- | --- | --- |
|child-controls|Kokiri; child; slingshot/bombs/Bunny Hood; known open-ground position|Passed ordinary boot to Kokiri, exit0|
|child-items|Same Kokiri position; boomerang/stick/nut|Config prepared; early and full-timer boomerang return pass at20/120 in isolated fixtures. Face into the clearing for a longer throw. Held-model alignment still needs a visual check.|
|adult-combat|Forest Temple entrance; adult; bow/bombs/longshot; real entrance Wolfos|Config prepared; not separately booted; enemies remain20|
|dungeon|Fire Temple entry room; adult; hammer/longshot/bombs; known position|Config prepared; position used by focused fixtures|
|floor-switch|Dodongo’s Cavern upper ledge; start alongside the real latching floor switch|Position used by focused fixtures|
|ledge|Kakariko Village; child Link faces the edge from six units back|Climb and drop pass in the engine; visual check pending|
|kokiri-ladder|Kokiri Forest; child Link at the base of the authored ladder|Position used by the ascent fixture; visual and descent check pending|
|ranged|Lake Hylia shore; adult; bow/fire arrow/longshot|Config prepared; known fixture position|
|water|Lake Hylia shore; child; empty bottle/boomerang/bean|Config prepared; known fixture position|
|water-adult|Same shore; adult; bottle/longshot/ocarina; boots in inventory|Config prepared; known fixture position|
|river-entry|Zora’s River; child Link starts above the upper pool facing downstream|Placement used by the fall-to-swim fixture; visual check pending|
|spells|Fire Temple entry room; Din/Nayru/Farore on C buttons|Config prepared; all three casts, Nayru expiry and Farore’s Return pass engine checks. Try real damage while protected, Dispel/cancel and the visual return handoff.|
|ice|Ice Cavern authored entrance; adult; empty bottle/bow/longshot|Config prepared; not separately booted|
|slopes|DMT authored entrance; child; bombs/Bunny Hood/ocarina|Config prepared; uphill force checked; extended artificial slope correctly enters a real void transition; no whole-terrain equivalence claim|
|quicksand|Haunted Wasteland, adult|Listed. Walk across the current, stop, sink and check respawn.|
|windmill|Kakariko Windmill gear, adult|Listed. Stand still, then step off. Watch for drift while rotating.|
|collapsing-platform|Deku Tree room 2, child|Listed. Ride the tilt through collapse and check landing and control recovery.|
|horse|Hyrule Field; adult; existing already-mounted setup enabled|Passed boot to Field, exit0; no new human ride acceptance|
|fishing|Fishing Pond authored entrance; adult with rupees; obtain rod from owner|Passed boot to pond, exit0; actual minigame not played|
|gallery|Gallery authored entrance; child with slingshot and rupees|Config prepared; not separately booted|
|minuet-lesson|Sacred Forest Meadow; adult Link just before Sheik’s trigger|Direct-boot config prepared. Walk forward to start the lesson, follow the prompts and check the camera and return to movement.|
|stalfos|Open Hyrule Field; adult sword/shield; one ground-following type2 enemy, automatic replacement and health refill|Engine death/respawn at20/120 passed; outdoor human feel pending|

The authored-entrance option uses the scene's real spawn/room rather than guessed
coordinates. The menu now has 22 configurations. Four config tests check
rate-only comparison, preferences, spawn selection and mounted-start isolation.
Three12-second ordinary startup checks pass on SHA256
`54f23ace408c9ad9e72a74a8a4e8d28bb019f24689a92fbab2a3f2ffd783a845`.

### First enemy comparison

[Play-Stalfos120.cmd](../../scripts/native-simulation/Play-Stalfos120.cmd) goes
straight to the repeating Hyrule Field duel. Lock on, circle the enemy, block a
slash, dodge the jumping attack, then counterattack. Look for smooth enemy
feet/sword/shield motion, normal attack duration, reliable damage/blocking and
no body-contact vibration. Compare with `play_scenario.py stalfos --rate 20`.
The enemy's tactical choices stay20 in both modes. Other enemies and variants
are not converted by this trial. After destruction, wait two seconds for a fresh
opponent and health refill.
Receipts: `build/motion-effects-20261030/scenario-startup/`. Startup is not visual
or gameplay acceptance. Fishing/gallery still use their real owner to start the
minigame. Progression/saving should also be tested through the ordinary launcher;
a maxed disposable save cannot validate normal reward progression.

Use the [current launcher](../../scripts/native-simulation/Play-Player120.cmd),
Player120 and the already accepted rendering settings. Keep normal playthrough
saves separate from disposable test saves. This route follows
[the48-area source review](COMPATIBILITY_REVIEW.md); it is not a requirement to
repeat everything already accepted or visit every room/enemy.

**Before asking for these sessions:** the agent must repair and run a focused
engine check for the remaining movement/effect issues listed in the review.
Fishing/gallery and carry-delay checks now pass. Those are agent
work, not mystery bugs delegated to the player. Sessions involving an unresolved
known issue are marked below and should wait for its fix. Other sessions can
happen naturally during a playthrough. No need to complete the route in one sitting.

| Session | What to do once | What to watch for | Review IDs |
| --- | --- | --- | --- |
|1. Ordinary child route|Run/roll around Kokiri, talk/read/close, lift and throw a pot, and crawl both ways. Use `ledge` and `kokiri-ladder` for traversal.|Check clean control handoffs, camera motion and foot placement. Ledge climb, A drop and ladder top-out pass in the engine. Try the lower dismount in-game.|11–17,35–37,41|
|2. First actual combat|Fight a Deku Baba or Skulltula, then one moving/shielded enemy when encountered. Try ordinary/targeted/crouch/jump attacks, block, take one hit and recover. While locked on, sidehop, backflip and jump slash. Tap R at each landing, then try attacking instead. The engine checks confirm guard readiness during recovery without a hostile target. Compare control return in a real fight.|One hit response per attack, sane recovery/invulnerability, working block/bounce, no body vibration or lost lock-on. The engine checks cover the Baba lunge, Stalfos block and counter, and one sword hit on Gohma’s exposed eye. Check the boss’s phase transitions during ordinary progression.|21–26,28–29|
|3. Dungeon coupling|Push then pull a block; release midway; stand/turn/jump off an actual lift or rotating platform; operate a floor switch and locked door.|No accumulating push force, sliding/drifting attachment, vibrating feet, early door release or duplicate key use. Bounded Armos/lift engine checks pass; this session checks other variants and visible alignment.|19–20,42,46|
|4. Ranged objects|Use bow/slingshot on a switch and enemy; test the reported grotto beehive with the exact weapon noted; throw/recall a boomerang.|Stable hand/projectile alignment, one ammo use, sensible contact and return. Normal, Fire, Ice and Light arrows pass the eye-switch check. Try elemental reactions on enemies you encounter. A hive can shake or break depending on the weapon.|05,31,33,46|
|5. Hookshot and carrying|Hookshot a fixed target near/far, release and land; try a moving platform or a target pulled toward Link. Lift/throw a heavy object and carry a bomb or cucco.|Travel duration, latch/release, control return and prop alignment. The Ice Cavern Freezard latch, moving anchor and full landing correction pass at 20 and 120 Hz. Heavy pickup/throw also passes at both rates.|32,36|
|6. Water and terrain|Use `river-entry` for the waterfall, reverse direction, dive and resurface, and try Iron Boots underwater. Later cross ice, a steep slope and a Hover gap.|Check the splash and camera handoffs, steering and boots. Both river entries pass engine checks. Swim and local slide clocks pass. The steep-slope void handoff now passes. Check the camera and respawn in motion.|13,18,40|
|7. Bottles/trade/magic|Catch and release one creature, drink a bottle, plant a bean, show Anju the Pocket Cucco after waking Talon, decline, then offer it again and accept. Cast Din/Nayru/Farore when available.|One inventory/magic change, correct actor response and wait, camera/control return; no repeated sound or message. Fish and two-sip milk replays pass at both rates. Watch Link’s hand on each C press, listen for repeated scoop or drinking audio, and check the half-full icon between sips. Watch the handoff to Cojiro for a pose snap or rushed item reveal. Separate accept and decline runs, all three spells, Nayru expiry and same-room Farore return pass engine checks.|35,37–38,41|
|8. Adverse states|Encounter real ice/electric damage and one grabbing enemy during normal play. Try a Wallmaster or Like Like when available.|Watch recovery, health loss and whether fresh escape inputs still respond. The engine checks cover passive waits, analog freeze release, one ReDead button escape, fairy revival and game-over Continue.|27–30|
|9. Horse and minigames|Brief mounted ride with mount/dismount/carrot/fence; later gallery prize and fishing catch.|Check missed A, rider/horse separation and premature completion. The Market gallery’s fee, six rounds, first target score and result dismissal pass at both rates. The first Bullet Bag upgrade passes at both rates from a staged winning score. Check an actual perfect-score run and the adult prize. The adult pond’s fee, water cast and lure retrieval pass at both rates. Both rates hook a fish with A on the next world update after the bite. Compare reeling through a kept catch in both modes.|06,39|
|10. Progression and busy scene|Open a large chest, arrive via a warp song, change room, and save/reload. Try a purchase with insufficient rupees when convenient. Use `minuet-lesson` to watch Sheik’s cutscene and check one busy encounter during play.|Watch item alignment, the warp and story cameras, control handoffs and warmed frame pacing. Check that the failed purchase leaves money and inventory intact. Engine checks cover the chest award, Minuet’s lesson and warp arrival, the Kokiri Shop refill and first-purchase fanfare, the Fire Temple boss entrance, and a Forest Temple Small Key shutter through room entry.|02–04,07–10,42–48|

For a suspected timing bug, compare only that action in Original20, with rendering
unchanged. Note scene, child/adult, equipment, action and whether120 differs.
A short description of the transition is more useful than another huge trace.
For motion defects, use visible motion first; capture a short bounded clip only
when needed to isolate the frame transition. Do not request another capture after
the user has already confirmed the fix.

Record each session as **accepted**, **defect with a reproduction**, or **not run**.
One successful example qualifies that example, not all variants. The agent owns
the narrow reproducer/fix/online check and updated build. A new native crash stops
the active campaign with logs preserved; no deliberate reproduction without the
user's direction. Successful runs need compact receipts, not archived full traces.
