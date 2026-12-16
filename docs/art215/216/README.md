# SHOP-20 · Gold Comb

[#216](https://github.com/barnabyg/fierceRPG/issues/216) · [Register](../../asset-register.md#provisions) · Halvar’s Provisions · Codex · 16 December 2026

Started 19:15 UTC on clean main 55d4deb. [Both trios](../../art192/195/README.md) I4, provisional Q3, target Q4, score 4 P3. The gold arch ends in a flat cut in LeftAngle. Keep its counter silhouette and soften the transition to the dome in close profile. Follow the sweep and separation in the [shelf study and reference notes](../../art192/193/README.md#target), retaining the original gold palette. Reuse project geometry and materials. No new designs, purchases, quotes or subscriptions. Service charges unknown.

Compare the painted crest and its bronze seat as a single shape trial. Reject a blunt end, lost recognition from LeftCounter or LeftAisle, clipping, flashing trim or changes to the open cheeks, rolled rim, turned base, adjacent stock, shelf lighting or trade focus. Inspect front and closest oblique at the cabinet. Hold LeftExit for review. Preserve the foot at (26, 395, 130.5) cm, clearance below Z 174.5 and the route to the pan. Require p95 ≤16.67 ms in each timed walk under [#215](https://github.com/barnabyg/fierceRPG/issues/215).

## Manual check

From the repository root on [Windows with Unreal 5.9, build tools](../../../README.md#play-on-windows) and PowerShell 7 run

```powershell
pwsh -File Scripts/Game.ps1 Package -Tests HollowVault.Market -Launch
```

Enter Provisions by the well. Face Halvar. Look left from the counter for a gold arch distinct from the red and teal sweeps. Approach the gold helmet as far as movement permits and sidestep. Look for both ends to run smoothly into the bronze seat, daylight above, open cheeks and the foot on the board. Pan quickly both ways across the six helmets and check for flashes. Talk, leave dialogue, return and buy one Rowan tonic at the pan. Expect 2 of 10 marks left. Look back at both shelves on leaving.

## First example for the next maker

At the [control](Before/LeftAngle.jpg), about 64 cm from the Comb axis, the near cut looks like an upright plank. The pale flat end stands clear of the dark dome above a second abrupt cut in the bronze. The [front](Before/LeftFront.jpg) is a wider check on the whole group.

In a clean disposable checkout, first follow the [two-pass shop build](../../art192/193/README.md#reproduce-one-piece) unchanged, including its mapping comparison. Use Blender 5.2.2 LTS and the original audio dependencies. Restore other Puzzle packages, package and capture as in [#194](../../art192/194/README.md#independent-reproduction). Keep only `Content/Puzzle/Provisions.uasset`. Check the second export against the first, then the packaged result against the trial below **before** adapting anything. FBX comparison covers mapped faces and materials. Check tint, smoothing, shelf shadows and neighbouring stock in Unreal. No manual placement.

[shop.py](../../../Scripts/Village/shop.py) places Comb at yaw −0.48 rad on the left. In [sallet.py](../../../Scripts/Village/sallet.py), `u` runs across the helmet and depth points toward the cheek opening. Keep the two closed lofts. Sample the iron dome’s 16 × 14 cm radii every 5 mm out to ±14 cm. From the centre to the tips reduce the width and exposed height using a fourth power, holding the full arch through the middle. At the last section leave 6% so the ends close without coincident vertices. The bronze extends inside the shell. The rolled gold spine sits between two lower folds that merge into that seat. Retain 4.8 cm above the 1.6 cm seat at centre for a maximum Z of 173.4 cm and 11 mm clearance. Keep the existing colour and do not alter the random sequence. Local cm convert to FBX metres with reflected Y. Preserve the [original pivot, import and collision settings](../../art192/193/README.md#reproduce-one-piece).

## Reproduction

Two Blender 5.2.2 LTS exports and Unreal 5.9 imports, no manual repair. [check_grain.py](../../../Scripts/Village/check_grain.py) matched all 277,153 Provisions faces, the three other meshes and ten texture files. The same comparison by mapped face against a fresh 55d4deb Blender export removed 344 Bronze and 344 Paint triangles and added 680 Bronze and 1,934 Paint triangles. All changes fit inside X 12.42–39.58, Y 386.31–403.69, Z 156.87–173.41 cm. No changed neighbouring geometry or UVs. Both room imports reported bounds (−408, −477.968353, −7) to (525.5, 477.968353, 644) cm. Package bytes vary. The second import increased Provisions by 55,906 bytes over main. Packaged Market passed on main and that second import.

## Packaged comparison

| View | 55d4deb | Comb only |
| --- | --- | --- |
| Counter | [Control](Before/LeftCounter.jpg) | [Trial](After/LeftCounter.jpg) |
| Aisle | [Control](Before/LeftAisle.jpg) | [Trial](After/LeftAisle.jpg) |
| Front | [Control](Before/LeftFront.jpg) | [Trial](After/LeftFront.jpg) |
| Closest side view | [Control](Before/LeftAngle.jpg) | [Trial](After/LeftAngle.jpg) |
| Turn from trade pan | [First 6 s](Before/Shelves.mp4) | [Full walk](After/Shelves.mp4) |

Windows Development, Epic at 100%, HUD on, 90° FOV, fixed 60 Hz. Main stills captured before editing at 19:18 UTC. Both sets of stills captured at 2560 × 1440, shown 1520 px wide. The 15 Shelves poses match exactly, including LeftAngle at X −3031.405, Y −1052.072, Z 458.150 cm, the walk’s closest approach to Comb. Both 30 fps films have the same 684 logged poses. The control was downscaled from 1440p and the trial rendered at 720p for faster capture using the same ShelfFilm walk. Use stills for fine detail. For identical full-resolution film settings repeat the standard Shelves pass.

**Keep for this placement pending combined review.** The front and oblique trial lose the upright slab. Both ends descend to the dome without visible clipping. The light catches the upper roll separately from the lower fold, although the surface still looks very uniform. The brow and open cheek remain distinct against the timber post. Contact and grain look unchanged. LeftAisle retains three different outlines. At the counter the arch is thinner at the ends, still readable beside Pine. The illuminated scale, books and surrounding pottery remain clear. The turn shows no obvious bright trim jump in consecutive downscaled frame strips 28–77 (0.93–2.57 s). The centre reticle briefly crosses the iron. This check cannot rule out fine flashes or judge smoothness at full speed.

Hold provisional Q3 P3. Reserve the reverse still for independent review. Confirm real-time motion, references, Visit, trade, human play, performance and the second maker’s replay under #215. Register and shared costs belong to integration.

| Work | Estimated active agent minutes | Machine time or wait, overlapping |
| --- | ---: | --- |
| Record, source and baseline | 2 | 12 s Blender, 5 min 40 s cold package. Shared Market controls counted elsewhere |
| One shape trial and checks | 2 | 86 s two builds, 19 s comparisons, 39 s package |
| Reproduction notes and camera setup | 2 | 22 min GPU queue after packaging |
| Capture, review and evidence | 2 | About 3 min capture and conversion |

One failed control invocation lacked a log directory. Fixed the invocation before export. No rejected art variants or manual fixes. £0 spent, no human time measured. Independent and combined review excluded.
