# First-person equipment review

[Assessment history](../../asset-register.md#assessment-history)

15 December 2026 · [#186](https://github.com/barnabyg/fierceRPG/issues/186) under [#165](https://github.com/barnabyg/fierceRPG/issues/165) · [Register](../../asset-register.md)

## Brief

KIT-01, KIT-02 and KIT-02B each start at I5 Q3, score 5 P2, target Q4. Keep the [accepted designs](../../equipment/refinement/README.md) and [existing study](../../equipment/target.md). The [previous glove review](../../gloves/README.md) found lost folds passing through the seal. The [lesson](../../equipment/lesson/README.md) found weak separation against trees and clipping at the top of the practice view. Require readable seams, finger gaps and a continuous glove silhouette in daylight and firelight. Both designs should stay distinct in hand and in the pack. Reserve the reverse sector of the turns and the instant after the block. The first-person camera fixes the viewing distance. Use the raised pose for the closest view.

The Art165Base stills miss the complete turns and practice overlap. The four-second Lesson take contains a brief yaw change in town and ends during a partial pan underground. Practice ends before the shield is equipped. Use the existing Equipment and Sentinel walkthroughs to fill those gaps. Keep the HUD visible, preserve the original Lesson and Practice takes and compare them with the [earlier packaged run](../../equipment/combined/README.md).

## Play

From the repository root in PowerShell 7 with the [Windows prerequisites](../../../README.md#play-on-windows), run

```powershell
pwsh -File ./Scripts/Game.ps1 Package -Tests HollowVault.Equipment -Launch
```

Complete Bryn’s lesson, press R after leaving the anvil and turn all the way around. Check the iron portrait with Tab. Descend through the arch and repeat by Runa. Look for grain on the glove in direct light and distinct fingertips in shadow. The open centre should leave prompts readable. For the separate practice fixture use the same command with `-ArmouryRoom` before `-Launch`. Compare Sunbrand with the pack portrait, then check both hands as the shield rises and the Blocked label appears. This fixture supplies items outside the normal lesson.

## Capture

After packaging, run these separately from the same directory. Each pass checks the packaged interaction, recorded pose count and frame sequence. Outputs go to Saved/Checks/Equipment. Windows Development, D3D12 Epic, 100% at 1280 × 720, fixed 60 Hz sampled at 30 fps. Keep screenshot readback separate from the three integrated 2560 × 1440 timing runs per route, p95 ≤16.67 ms per segment.

```powershell
foreach ($pass in 'Lesson', 'Turn', 'Practice', 'Overlap') {
    pwsh -File ./Scripts/ReviewEquipment.ps1 -Pass $pass
}
```

## Evidence

Lesson and Practice on e5c7339 use the same 390 recorded positions, angles and fields of view as the [5254c89 controls](../../equipment/combined/README.md). These check for regressions across the combined scenery changes. The art, poses and material for both items and gloves are unchanged. Shield reverse and display work predates this review and differs from that control. The full turns and overlap use 906b3c9 with the new markers. Those angles have no historical matched take.

| View | Read at game scale |
| --- | --- |
| [Day 30](Day.jpg) · [Motion](Day.mp4) | The iron stripe and diamond separate from the anvil sign. The fingers are darkest under the eaves. At 52 the diagonal portrait is clear and the right panel identifies the equipped item. |
| [Below 30](Below.jpg) · [Motion](Below.mp4) | Weakest palm view. The glove turns pale pink under the arch and loses some folds. Fingertips stay separate against the wall and the cuff stitching remains visible. The bright vertical stripe competes with the gate but leaves its sun clear. |
| [Practice 42](Sentinel.jpg) · [Motion](Sentinel.mp4) | The circular badge with blue, gold and red reads through the diagonal pose. The right hand stays closed. The top edge crops the tip and the blade crosses the face briefly. The label, health and stamina remain visible. |

Compare the [torchlit Skyrim view](../../equipment/target.md#references) at similar first-person scale. The light there breaks into shorter warm highlights. Here the cold stripe stays conspicuously even at the arch. The reference lacks matched movement and daylight. It cannot support a Q4 rating.

No generated content changed. The existing [double import and portrait checks](../../equipment/lesson/README.md#reproduction-and-gameplay-checks) still apply to both designs. The [shared glove dye](../../gloves/README.md#art-recipe) affects every first-person pose including the dagger and axe. A blanket darkening to recover folds risks losing the fingers outdoors. Keep the approved art. A future test should isolate palm contrast in the arch without deepening the wrist shadow. No new surface, lighting, pose, camera, interaction, material slot or runtime draw cost introduced.

**Absolute grades.** Maker Q3 across KIT-01, KIT-02 and KIT-02B. The independent reviewer also judged Day, Below and Sentinel Q3 before comparison, noting good alignment, a paler glove at the entrance and a readable cue despite the helmet overlap. All three stay at I5 score 5 P2 targeting Q4. SCN-02 and SCN-04 retain Q3 P2, SCN-05 Q3 P3. The entrance side recesses are almost black during the camp turn. This is a local scene observation outside the checklist for hand art. Three randomised pairs, Day 30, Below 30 and Sentinel 42 with corresponding clips, are ready for [#165](https://github.com/barnabyg/fierceRPG/issues/165). Pair preference, independent continuous motion, human play and integrated frame cost remain open. All evidence here is automated and inspected at sampled frames.

## Additional angles and checks

[Daylight turn](DayTurn.mp4) and [camp turn](CampTurn.mp4) contain 150 frames each. The logs record yaw 0° at frame 0, 180° at 67 and 360° at 149 from fixed positions and 90° field of view. The [trees](DayTurn.jpg) and [stairs](CampTurn.jpg) show the reserved reverse. Right fingertips darken markedly at both angles, but their curved edges and the dots along the cuff remain visible. The left hand stays clear of the central objective and interaction area.

Both rendered walks failed the new pose-count checks against e5c7339 with no markers. On the first implementation the final wait ended the queued command immediately, cutting both clips at 134 frames. Restoring the view after the wait preserves the full pause. The five-second practice trial ended during Blocking. The revised six-second take includes the following transition. No changes to ordinary play inputs or delays.

[Overlap](Overlap.mp4) runs 180 frames. At [149](Practice149.jpg) the shield hides much of the helmet but stays to the left of the badge. Both wrists meet the hands and the raised left glove stays over the strap. The central label overlaps the edge of the shield briefly and remains legible. At [152](Practice152.jpg) Blocked appears with 94 stamina. Removing the shield restores the open left hand. The [Sunbrand portrait](PackEquipment.png) keeps the gold crosspiece and red centre at 2560 × 1440. Its fine blue ornament is much easier to see in hand. Reproduce with the packaged Inventory scenario and `-CaptureInventory`. Packaged Equipment, Sentinel and Inventory passed, including the shield change and return to the open hand. Portable source checks passed.

## Cost

Estimated active agent minutes, split once. Shared scenario setup and source checks 3, KIT-01 lighting and contrast review 2, KIT-02 turn coverage 2, KIT-02B overlap and portrait 2, recapture fixes 1, evidence and review 3. No new art, placement or commodity surface required. The second turn reuses the first route pattern, under a minute included above. £0 quoted or spent, no additional human production time logged, service charges unknown.

Machine time overlaps those estimates. About 13 minutes across three builds and packaging including compiler and cook queues, 11 minutes waiting on shared graphics, 8 minutes of captures and encoding including failed and short takes, under one minute for source checks. A separate exploratory headless replay with the graphics review settings warned about a deferred command taking 49.91 ms. Its result was discarded. The standard rendered test reproduced the missing poses without the warning. No new exceptions.
