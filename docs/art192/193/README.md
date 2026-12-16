# SHOP-20 · Halvar’s pine crest

[Register](../../asset-register.md#provisions) · [#193](https://github.com/barnabyg/fierceRPG/issues/193) · Codex · 16 December 2026

I4, target Q4. Facing Halvar from the entrance, improve only the centre on the left. Keep both trios at local X −70, −22, 26 cm and Y ±395. Keep the 30 cm foot at Z 130.5 and crest below the 174.5 cm underside. Preserve the bounce, timber mapping, exposed stands and clear route from threshold to pan. Test recognition from counter and aisle, thickness, opening and contact close and oblique, turning highlights in motion. Reserve a reverse view near the exit. Protect SHOP-01, 02, 11, 18, 19 and SCN-03. Require 16.67 ms p95 per segment.

## Ledger

Started 08:20 UTC. Estimates of active agent time, with no human time measured. £0 purchases, nothing quoted or subscribed.

| Work | Agent minutes | Machine or queue time, overlapping |
| --- | ---: | --- |
| Brief and shared shelf route, including missing-switch check | 3 | 5.5 min cold package, 9 min GPU queue |
| Target and baseline assessment | 1 | 24 s generation, 12 min controls including Market and Visit |
| First profile and placement | 2 | 40 s export and import, 30 s packaging |
| Lighter sections and crest rework | 1 | 30 s export and import, 20 s packaging |
| Reproduce and check neighbours | 1 | 40 s rebuild and comparison, 30 s package and tests |
| Evidence, review and register | 4 | About 7 min shelf passes and 2 min Market, plus shared GPU waits. Candidate deferred from 08:42 to 08:57 and 08:58 to 09:00 for other tickets. |

Count the shared route once. These estimates exclude independent review, manual work and the combined performance checks.

## Target

[Study](Study.png) · built-in OpenAI image generation, one selection, using the project’s [earlier opposite shelf](../../art165/176/Shelf.jpg). Original study for reference only, no generated texture or third-party material imported. Reuse the shop palette and adapt the turned trim and grain techniques. Make new geometry because the existing solid shell cannot show an open face. No licensing or recurring purchase, service cost unknown.

> Use case: stylized-concept. Input is our existing RPG gameplay screenshot, a reference for the room and palette. Make a single close frontal design study of the shelf on the far right with only the middle helmet in focus and the red and gold neighbours partially visible at either edge. Preserve dark timber shelf, narrow headroom, existing light, scale and pine-teal swept crest. Invent an original refined shop display helmet, with a continuous rounded iron dome, small swept teal fabric plume clearly visible below shelf, warm bronze rolled brow with a central raised lozenge, small old rivets, curved cheek plates framing a deeply hollow eye opening lined with dark leather, tapered bronze nasal guard and a turned stepped wooden stand firmly resting on the shelf. Crisp believable first-person fantasy game art, readable shape and restrained highlights. No people, HUD or writing.

Choose the flared cheek edge and crest sweep for silhouette, the hollow between brow and post for depth and the lozenge to repeat the shop banner. Ignore its tighter crop, theatrical light, invented neighbours and fine stitching. Use the existing [three shop gameplay references](../../halvar-refinement/README.md#reference-check) for spacing, selective highlights and the counter sightline. The modded shots and unknown edition leave an unmodified, comparable near helmet unverified.

## Control · 08:38 UTC

50fdf08 with only the opt-in review changes. SHOP-20 I4 Q2 P1 independently on both sides. Counter shows the trios but little crest. From the aisle each outline repeats and from about 64 cm the eye bar lies on a solid faceted face, the cheeks hang straight, and the foot is a plain chamfer. Left shows much less bronze than right. Preserve shelf grain and contact, keep the corrected bounce. Left is the harder test.

## Reproduce one piece

From the repository root use the [Windows prerequisites](../../../README.md#play-on-windows), Blender 5.2.2 LTS, Unreal 5.9, PowerShell 7 and Python with the [shop audio dependencies](../../../Scripts/OakSounds.py). Start with a clean checkout. The two builds below regenerate all Puzzle packages. Only keep `Content/Puzzle/Provisions.uasset` in this change. A disposable checkout avoids overwriting any other local work.

```powershell
foreach ($run in 1..2) {
    pwsh -File Scripts/RebuildShop.ps1
    if ($LASTEXITCODE) { throw "Shop build $run failed" }
}
$second, $first = Get-ChildItem Saved/Shop-* -Directory | Sort-Object CreationTime -Descending | Select-Object -First 2
Blender -b --factory-startup --python-exit-code 1 -P Scripts/Village/check_grain.py -- "$first/Saved" "$second/Saved"
```

[CarveCottage](../../../Scripts/CarveCottage.py) exports FBX in each Shop run’s Saved directory. [ImportShop](../../../Scripts/ImportShop.py) imports normals, assigns existing slots and sets complex collision. No manual placement, extra texture, light or wearable item. [VaultShop](../../../Source/HollowVault/VaultShop.cpp) places /Game/Puzzle/Provisions at (−2700, −1080, 300) cm, yaw 90°. In [shop.py](../../../Scripts/Village/shop.py), +X points outdoors, +Y left. The centre pivot projects to the board at (−22, 395, 130.5). The side sign controls facing. Retain the original sixteen solids’ UV draws by restoring the generator and skipping those draws. No new random seed.

[Display recipe](../../../Scripts/Village/sallet.py) uses a 15 cm radius turned Heartwood foot and tapered post. A smooth iron dome meets the rolled bronze band. Each cheek row sets height, outside radius and half opening in radians, narrowing from 0.88 to 0.49 below the eye. Keep the wall 1.5 cm thick and follow its opening with the edging. A dark inset hides the post at eye level. The lozenge sits on the folded nose. The crest uses three painted folds. Keep X within ±22 cm of the centre and Z below 174.5 cm. Other profiles and side reversal still need checks.

## Test in play

From the repository root with those Windows prerequisites, run

```powershell
pwsh -File ./Scripts/Game.ps1 Package -Tests HollowVault.Market -Launch
```

Enter Provisions beside the well. Speak to Halvar, dismiss, aim at the bronze pan and buy a Rowan tonic. Expect one dose and 2 marks. Turn quickly through both shelves. The left middle helmet should catch a narrow brow highlight above an open shadow, with a swept teal crest and a stepped wooden foot. Walk until the cupboard stops you, strafe towards the door, repeat opposite and return to the well. Look for shimmer, clipping and changing grain or prompts. Both flanking helmets and all three on the right should keep their old shapes.

## Matched frames

Package as above without `-Launch`, close other games and use FFmpeg on PATH. Run `pwsh -File Scripts/ReviewMarket.ps1 -Shelves`, then repeat with `-Preview` and `-Visit`. Archive Saved/Checks/Market before the next capture. Windows Development, 2560 × 1440 Epic, 100%, 90° FOV (65° in dialogue), fixed 60 Hz simulation. Stills after one second settling and continuous 30 fps film from a separate pass, presented at 1520 px wide. The opt-in inspection keeps the timed Market unchanged. It starts with a sweep from the trade pan, then walks to each side using ordinary movement.

| View | Control | Rebuild |
| --- | --- | --- |
| LeftCounter | [Before](Before/LeftCounter.jpg) | [After](After/LeftCounter.jpg) |
| LeftAisle | [Before](Before/LeftAisle.jpg) | [After](After/LeftAisle.jpg) |
| LeftFront | [Before](Before/LeftFront.jpg) | [After](After/LeftFront.jpg) |
| LeftAngle | [Before](Before/LeftAngle.jpg) | [After](After/LeftAngle.jpg) |
| RightCounter | [Before](Before/RightCounter.jpg) | [After](After/RightCounter.jpg) |
| RightAisle | [Before](Before/RightAisle.jpg) | [After](After/RightAisle.jpg) |
| RightFront | [Before](Before/RightFront.jpg) | [After](After/RightFront.jpg) |
| RightAngle | [Before](Before/RightAngle.jpg) | [After](After/RightAngle.jpg) |
| Goods | [Before](Before/Goods.jpg) | [After](After/Goods.jpg) |
| Scale | [Before](Before/Scale.jpg) | [After](After/Scale.jpg) |
| Merchant | [Before](Before/Merchant.jpg) | [After](After/Merchant.jpg) |
| ExitShop | [Before](Before/ExitShop.jpg) | [After](After/ExitShop.jpg) |
| LeftExit | [Before](Before/LeftExit.jpg) | [After](After/LeftExit.jpg) |
| RightExit | [Before](Before/RightExit.jpg) | [After](After/RightExit.jpg) |
| Reserved | [Before](Before/Reserved.jpg) | Check combined build |
| Shelves | [Before](Before/Shelves.mp4) | [After](After/Shelves.mp4) |
| Visit | [Before](Before/Visit.mp4) | Check combined build |

## Attempts

1. The original pine crest reached Z 176.83, crossing the underside of the shelf by 2.33 cm. The first hollow trial lowered its folded plume to 173.59, clearing the underside by 9 mm. Bevels on every skirt edge put this version at 25,568 mapped faces for one piece. Too expensive to repeat without testing a simpler section.
2. Kept the profile and removed bevels from the broad skirt and pins. Fewer sections around the dome and upright crest slices bring it to 7,392 mapped faces against 936 original, with the same clearance. Package grew by 240,590 bytes. The lighter version is the candidate.
3. Two isolated rebuilds from copied inputs matched 245,231 Provisions faces, 3,264 frame, 5,928 leaf and 2,276 trade pan faces by position, UV and material, and all ten PNGs by bytes. Reimport bounds matched. The packages differed in bytes. Comparing the original and rebuilt FBX via the same surface counters localized all changed faces to the selected piece. No position, UV or assignment changes to the five others, cabinet, counter or displays. Normals and vertex colours are outside that counter.

## Decision

Keep the centre for this placement at provisional Q3. SHOP-20 remains Q2 P1 with five originals. The integration reviewer graded the candidate against the study and room references before comparison. The rounded silhouette, opening, studs and trim stood out at LeftFront. The opening still reads at LeftAngle. At LeftCounter the narrow bronze line and teal survive but the face is dark and small details disappear. The crest bends sharply and grain runs hard across the turned foot. Check the opposite lighting before adapting.

All fifteen shelf poses matched the control. The two lighter imports also looked alike at the counter, in the aisle and close. Their PNGs differ slightly. FFmpeg full-frame RGBA PSNR was 76.75–87.78 dB across those four left views. Against the original, right-side equivalents remained at 72.84–89.29 dB. The hollow gap, bronze line and post replace a flat dark bar without shifting the other pieces. Contact is visible on the stepped base. No new shader, collision policy or lighting change. The regular spacing remains.

Packaged TradeBuy, Cabinets and Market passed. The separate [663-frame control visit](Before/Visit.mp4) covers greeting, pan and return. This ticket does not repeat that route on the prototype. Recheck the complete visit on the combined package. Free play, human preference, independent clean checkout reproduction and the three-run Market performance decision remain unverified here. Another maker should rebuild the piece before extending the set. Record independent motion grades and randomised pairs, including the reserved exit angles, separately from this provisional still grade.

The two shelf films have 684 matching camera records each. Samples at the pan, through the turn, near both stands and on exit showed a distinct teal silhouette on the approach, a changing iron highlight and no obvious missing parts. Quick changes in the near line of sight and small glints between samples still need play-speed inspection. All nineteen Market preview poses match. Goods was pixel-identical. Scale, Merchant and ExitShop ranged from 76.58 to 82.80 dB against the controls. The capture build precedes integration of the #196 fir and #199 greeting work. Judge the window again after combining.
