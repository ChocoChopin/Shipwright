# Player120 checklist evidence index

One representative per [review row](COMPATIBILITY_REVIEW.md), audited December 15.
Fixture names are filenames without .json under scripts/native-simulation/fixtures
(player-world or player-high-rate). Each folder in the evidence column is under
build and contains corpus_result.json. Current means either December 15 checklist build documented in TESTING.md.
Prior means an earlier executable with the same fixture ID and SHA256. The
historical rows are useful for choosing reruns and do not certify this binary.
Human refers to previous observations, with limits in the review.

The last column lists additional checks. Visual and feel checks need motion,
and some variants still need dedicated automation. A related replay only covers
the named example. In particular, a door transition does not exercise save/load,
and target movement does not verify the reticle. See the
[playtest itinerary](PLAYTEST_ITINERARY.md) for direct boots and controls.

|Row|Fixture|Example|Evidence|Additional check|
|---|---|---|---|---|
|01|next-frame-motion-120|Input submission|Prior `heavy-clock-motion-1212`|Physical latency needs external measurement|
|02|pause-aim-120|Menu pause and resume with drawn arrow|Current `pause-1215`|Swap equipment during the pause|
|03|roll-recovery-120|Roll action exit|Current `checklist-1215-actions`|Watch root and upper-body blending|
|04|c-up-look-120|Low-health look|Current `checklist-1215`|Check quake and water camera motion|
|05|pause-aim-120|Arrow attachment and contact|Current `pause-1215`|Inspect hand and projectile alignment|
|06|—|Mounted ride previously played|Human|Jump fences and switch to archery|
|07|—|Vanilla comparison|Human|Rotate on sloping roads and watch shadow edges|
|08|targeted-strafe-reversal-120|Target movement|Current `checklist-1215-actions`|Watch reticle and bars through reversal|
|09|—|Prior pacing acceptance|Human|Check warm foreground session with VSync|
|10|bunny-timing-120|Mask spring|Current `checklist-1215`|Listen for duplicate sounds during repeated actions|
|11|controls-120|Directional input|Current `checklist-1215`|Compare locked and unlocked movement|
|12|z-landing-guard-120|Landing to shield|Prior `z-landing-short-1211`|Check hostile lock-on braking|
|13|kokiri-hard-landing-900-120|High fall|Prior `surface-coverage-20261209-existing`|Compare rolling out of smaller falls|
|14|wall-slash-120|Wall recoil|Prior `wall-brake-1212`|Check corner sliding|
|15|kokiri-ladder-reverse-120|Ladder reversal|Prior `surface-coverage-20261209-remaining`|Interrupt on contact|
|16|kakariko-ledge-climb-120|Ledge climb|Prior `surface-coverage-20261209-existing`|Try a moving ledge|
|17|kokiri-crawl-through-120|Tunnel traversal|Prior `surface-coverage-20261209-collapse-crawl`|Try a second tunnel|
|18|surface-ice-to-stone-120|Ice exit|Prior `surface-coverage-20261209-traverse`|Check sand respawn|
|19|dyna-lift-120|Lift support|Prior `surface-coverage-20261209-final`|Watch Deku Tree roller platform|
|20|dyna-push-120|Push travel|Prior `surface-coverage-20261209-existing`|Reverse pull onto switch|
|21|gohma-repeat-120|Second swing|Current `checklist-1215`|Compare impact feel|
|22|spin-child-early-120|Early release|Prior `ranged-variants-20261209`|Try empty magic and interruption|
|23|meadow-nut-deflection-120|Deflection|Prior `ranged-progression-20261209`|Check Mirror Shield light|
|24|dungeon-baba-damage-120|Enemy damage|Prior `combat-items-20261209-regression`|Check multipart boss phase changes|
|25|knockback-wait-120|Knockback timer|Current `checklist-1215-actions`|Check consecutive enemy impacts|
|26|status-cadence-120|Status timing|Current `checklist-1215-actions`|Enter water while burning|
|27|freeze-analog-120|Escape edge|Current `checklist-1215`|Check actual enemy freeze|
|28|kokiri-like-like-grab-120|Grab|Current `checklist-1215-actions`|Recover equipment and try Wallmaster|
|29|kokiri-bomb-throw-120|Running throw|Current `checklist-1215`|Check bombchu terrain transitions|
|30|kokiri-fairy-revival-120|Fairy revival|Current `checklist-1215-actions`|Check respawn elsewhere|
|31|dungeon-light-arrow-switch-120|Elemental shot|Prior `combat-items-20261209-extended`|Compare elemental enemy reactions|
|32|ice-cavern-hookshot-freezard-120|Moving target|Prior `hookshot-landing-20261210-final`|Verify pulled items|
|33|kokiri-boomerang-full-flight-120|Full return|Prior `combat-items-20261209-regression`|Collect drop around obstacle|
|34|item-stick-120|Burn timing|Prior `recent-reports-control`|Watch flame during swings|
|35|bottle-fish-120|Catch|Prior `item-entry-1211`|Release and retry with full inventory|
|36|carry-clock-120|Carry timing|Current `checklist-1215-actions`|Throw pot and carry cucco|
|37|anju-trade-accept-120|Exchange|Prior `anju-durations-20261211`|Finish timed delivery|
|38|farore-return-120|Warp return|Prior `item-entry-return-1211`|Carry Nayru through a door|
|39|pond-fishing-session-120|Hook|Prior `pond-boss-20261210-verified`|Keep catch and check weight result|
|40|swim-current-120|Current|Prior `surface-coverage-20261209-traverse`|Try underwater ledge and item|
|41|talk-close-120|Message exit|Prior `aim-talk-final-01`|Remount with one tap|
|42|door-lock-120|Lock|Current `checklist-1215`|Inspect item presentation|
|43|ocarina-minuet-arrival-120|Warp|Current `checklist-1215`|Try a song-triggered actor|
|44|deku-tree-epilogue-120|Scripted scene|Prior `recent-reports-deku`|Watch camera on return|
|45|forest-temple-key-shutter-120|Transition|Prior `progression-20261211`|Reload a disposable save after swapping gear|
|46|kokiri-shop-fanfare-120|Purchase|Prior `anju-durations-20261211`|Check another shop inventory|
|47|bunny-timing-120|Hood|Current `checklist-1215`|Compare child and adult gear separately|
|48|stalfos-strafe-120|Outdoor strafe|Current `checklist-1215`|Watch motion through death and replacement|
