# Player120 surface checklist

Link updates at 120 Hz while world actors and authored countdowns retain
their 20 Hz opportunities. Original 20 Hz remains the comparison mode.
Test one representative encounter per distinct interaction. A different
room or texture adds a case when it introduces another collision, camera,
attachment, timing or lifecycle rule.

The inventory comes from the Player floor and wall handlers, scene collision
flags, DynaPoly carry flags, water boxes, and actors that create or remove
collision. Standard scene assets use ordinary floors, material types 1–12,
floor properties 5–9, 11 and 12, both non-default floor effects, several current
and conveyor strengths, and separate flags for hookshot, damage and exits.
Several material codes share an action, so the checklist follows the
behavior of those handlers.

**Verified** means the listed behavior has a passing replay or a recorded
human check. A row stays open for each variant under **Still to check**.

| ID | Interaction | Verified | Still to check |
| --- | --- | --- | --- |
| S01 | Flat floor, walking, stopping, turning | Ordinary motion and sampled input | Visual check of foot planting at a material seam |
| S02 | Static walls and short solid obstacles | Link's House approach and wall contact. Dungeon chest blocks motion at Player120 | Acute corners, diagonal wall sliding, low ceilings |
| S03 | Sloped ground, uphill push and steep slide | Slide, uphill-force and air-control replays | Long climb, oblique entry, exit onto level ground |
| S04 | Ice friction | Authored Ice Cavern braking and a walk from ice onto stone | Reversal and running off ice |
| S05 | Hover Boots, clearance and expiry | Timer limits and no uphill drift | Hover across a gap, ice to stone, lava and quicksand |
| S06 | Shallow sand | Desert Colossus stationary depth matches Player20. Exiting onto stone clears the accumulated depth | Enter sand at a run, then regain full speed on dry ground |
| S07 | Deep sand and quicksand | Wasteland depth and neutral current | Escape under input, sink and respawn, special sand exit tiles |
| S08 | Iron Boots and Hover Boots on sand | Iron Boots follow the original deeper sink recurrence. Hover Boots retain zero depth | Steering in deep sand with either boot |
| S09 | Dry conveyor | Jabu-Jabu push-speed convergence | Step on and off, oppose the motion, a second strength |
| S10 | Shallow water and shore | Bottle scoop, world-owned ripple accumulation | Dry ground to wading to swimming and back |
| S11 | Water current | Zora’s River replay | Exit current and verify decay, oppose flow and hold heading |
| S12 | Water landing and waterfall | Authored fall into water and healthy downstream exit | Shallow landing, high dive, water-to-land ledge grab |
| S13 | Swim, dive, rise and underwater floor | Swim entry, reverse and surface. Iron Boots sank and walked on Lake Hylia's bottom without current push | Dive limits, shallow headroom, surfacing after a boot change |
| S14 | Hot floor and lava | Normal-tunic damage and the Goron Tunic's authored 60-update delay | Fatal-floor and fatal flame presentation |
| S15 | Damaging wall and floor edges | Spirit Temple damaging wall delivers two world-owned hits separated by the invulnerability window | Other damage-wall shapes and lava-edge transitions |
| S16 | Fall and landing | Kakariko autojump, 550- and 900-unit landing bands, air braking | Fall-damage-exempt landing, targeted ledge exits, airborne wall contact |
| S17 | Special lip and landing floor properties | Ordinary autojump and ledge handling | One-way lip, no-autojump, forced grip, short grounded seam and animation-dependent landings |
| S18 | Void, exits and floor-script camera | Steep-slope void and respawn clock, ordinary door | Grotto exit, alternate exits and room handoff |
| S19 | Ladder up, through top and dismount | Authored Kokiri top transition. Partial ascent, reversal and dismount on the lower floor | Early A release |
| S20 | Vines and climbable walls | Earlier human vine timing check | Sideways motion, climb around a seam, get hit while climbing |
| S21 | Static ledge grab, hang, pull up and drop | Authored Kakariko climb and drop with A | Targeting on approach, moving ledges, low headroom on exit |
| S22 | Crawlspace entry, camera, traversal and exit | Earlier human exit-camera check. Automated Kokiri traversal and reverse exit on the entry side | A second tunnel |
| S23 | Push and pull on a DynaPoly wall | Real Armos and world-owned force receipt | Block edge release, uneven ground, blocking once the object has moved |
| S24 | Vertical moving support | Fire Temple platform rose 272 units with zero support drift. Rider presentation used 320 intermediate corrections | Human visual check of ride and shadow, boarding and jump-off |
| S25 | Horizontal and water-borne support | Earlier Deku Tree visual correction | Board and leave the floating block, reverse at its ends, ride through water-level changes |
| S26 | Rotating support | Off-center Windmill gear rode 46 world ticks at both rates with less than 0.005 units of radial drift. The 120 Hz renderer corrected 230 intermediate poses | Human visual check of heading, walking across and jumping off |
| S27 | Tilting, shaking and collapsing support | Real Deku Tree platform broke and released Link at both rates after 13 falling world updates. The 120 Hz renderer corrected 165 intermediate poses | Human visual check of shadows and held items, early exit during the shake or drop |
| S28 | Moving walls, doors and ceilings | Shutter look-back and door transition, chest-wall contact | Door closing against Link, rotating gate and moving-ceiling crush |
| S29 | Breakable floor and removable support | Authored Deku Tree web breaks and Link passes through | Bombable or hammer floor, cut ropes and disappearing tiles |
| S30 | Floor switches and actor-supported switches | Latching switch and pickup. A Dodongo's Cavern pressure plate pressed, held and cleared after Link stepped off | Hold and release with a block, platform activation by weight |
| S31 | Grapple surfaces and hookshot handoff | Authored static target, pull and release replay | Hook moving support and land on it, miss, and hit a non-hookable face |
| S32 | Material audio, light, echo and surface effects | Ice slip and water effects cadence, measured ripple holds | Listen and watch across cave, stone, sand and water seams |
| S33 | Floor decals, shadow and attachment alignment | Earlier path/depth fix and rendered crawl-camera check | Watch the shadow, held object and feet on a rotating or falling support |

The [scenario launcher](../../scripts/native-simulation/Playtest-Player120.cmd)
includes Windmill and Collapsing Platform starts for the two new rider checks.
It also includes Slopes, Ice Cavern, Haunted Wasteland, Zora's River, Lake
Hylia, Kokiri Ladder, Kakariko Ledge, Child Controls, and Fire Temple.
Pass --rate 20 to compare Player cadence at the same 120 FPS presentation
rate. Record the scene, action and symptom for open rows.
