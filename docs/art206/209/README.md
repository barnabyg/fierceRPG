# VIL-02 · From the gate to the stalls

Codex · 16 December 2026 · [#209](https://github.com/barnabyg/fierceRPG/issues/209) · 15:10 London · importance 5, Q2 provisional, Q4 goal, score 10 P1.

## Prediction before editing

On the [#208 return](../208/RowBack.jpg), pale paddles hang beside the near stall. The [reverse bank](../208/FarRoof.jpg) shows stepped skirts and little sky between crowns. Apply [Spire’s shorter hanging shoots](../208/README.md) through roughly 5 m of Fir and Mantle. Expect smaller forks against the stall, uneven skirt gaps across the bank and better separation on turns. Protect [the full leader](../207/README.md), shutter taper, continuous bark, turf, shorter roots and their shadows. Leave placement, collision, UVs on protected surfaces and daylight fixed. Hold Home and the window behind Bryn out of tuning. Check both walks, signs, stalls and the road. Reuse family references and the existing generator. No spend.

## Manual check

With [Windows build prerequisites](../../../README.md), UE 5.9 and PowerShell 7.4+, run from the repository root

```powershell
pwsh -File ./Scripts/Game.ps1 Package -Tests HollowVault.Route -Launch
```

Walk from the road into the square, circle behind the striped stall and turn quickly towards the gate. Look for deep forks by the awning, a taper over the distant roof and a clear way through. Check the window behind Bryn and both signs. Turn back past the cart to the shutters and look down at the trunk. Expect grain into the roots and shadow attached to the grass. Strafe back towards the road watching for popping or foliage across the eye.

## Reproduction

Use [the original family setup](../../art165/166/README.md#build-and-repeat) with Blender 5.2.2 on PATH. The [recipe](../../../Scripts/Village/valley.py) uses centimetres, ground origin, +Z up, reflected Y on export. Set trailing_levels to 6 for Fir (seed 731, folded through 14, spread 1, leader multiplier 1.45) and Mantle (418, no folds, spread 1.12, droop 0.27). Keep Spire at 4. Use the existing Bark and Needles slots.

```powershell
. ./Scripts/Scenery.ps1
$dir = (Resolve-Path ./Scripts/Village).Path
foreach ($name in 'Fixed','Again') {
    Invoke-SceneryBuild -Name $name -Dependencies Vault,Camp -Packages 'Village/Fir.uasset','Village/FirMantle.uasset' -ExportScript "$dir/village.py" -ImportScript "$dir/import_village.py"
}
pwsh -File ./Scripts/Game.ps1 Package -Tests HollowVault.Route -JourneyPreview
pwsh -File ./Scripts/ReviewMarket.ps1 -Preview
```

Keep just those two Content/Village assets. For this run Mantle came from the second import of the initial pair. Fir needed another pair. Under Enter-GpuReview repeat [the two Alley checks](../208/README.md#recipe-and-geometry) and [the RowPan check](../207/README.md) using Market without still requests for the films. Windows Development, D3D12 Epic at 2560 × 1440, 100%, fixed 60 Hz, HUD on. Stills settle 1 s. Evidence at 1600 × 900, films 30 fps.

### Isolation

The first pair reproduced, but matching [FBX surfaces](../../../Scripts/Village/check_grain.py) to the repeated #208 export showed that 2,040 of 2,043 Fir foliage faces moved, up to 10.18 m. Reject that draft. Switching to the trailing shoots skipped seven random draws per folded fan. Advancing the original stream for each replaced fan keeps upper branches fixed without changing Spire. By material, position and UV, the final difference contains only these Needles quads. All 19 other FBXs including Spire and turf match. Needles.png matches byte for byte.

| Mesh | Replaced → new | Highest changed point, before → after | Unchanged bark faces | Imported bounds in cm |
| --- | --- | --- | --- | --- |
| Fir | 864 → 1,296 | 5.44 → 5.47 m | 2,360 | (−253.36, −245.64, −46) to (262.01, 207.54, 1048) |
| Mantle | 432 → 1,296 | 4.89 → 4.77 m | 2,648 | (−287.60, −307.63, −46) to (239.05, 300.34, 1048) |

Across [107 sites](../../../Source/HollowVault/VaultVillageArt.cpp), 27 Fir and 35 Mantle gain 83,808 full-detail triangles before culling. No new textures or slots. The two roadside Firs share the same six-tier treatment. Mantle keeps its narrow scales of 0.46 behind Provisions and 0.40 behind Bryn. All 45 Spires retain #208. Placement, collision, roots and light stay fixed.

The revised pair reproduces all 21 FBXs by material, position and UV, plus Needles.png by bytes. Both imports match the bounds above. Keep the first corrected Fir from the package. The repeated Unreal files differ in bytes. No independent material reload here.

## Packaged comparisons

Before unveiling pairs the coordinator rated VIL-02 provisionally Q3 at play distance. The trailing RowBack tips look convincing, the leader holds and a pale lower sheet remains. FarRoof Q3 for more organic groups despite the crowded centre. Square, Home and Road Q3 for signs and navigation despite black shade. BrynGreeting Q3 for hands and eye contact clear against the window. This reviewer has seen earlier trials.

| Check | [#208 prototype in place](../208/README.md) | #209 rollout | Maker observation |
| --- | --- | --- | --- |
| Near Mantle and 24 m Fir | [RowBack](../208/RowBack.jpg) | [RowBack](RowBack.jpg) | Forks separate beside the lantern, though a pale ribbon reaches down the stall. The pale leader still tapers. |
| Roadside Fir | [FarRoof](../208/FarRoof.jpg) | [FarRoof](FarRoof.jpg) | Irregular lower bunches above the cart and by the rock. The [pre-leader gap](../207/BeforeFarRoof.jpg) between central tops remains narrower. |
| Approach | [Road](../208/Road.jpg) · [Square](../208/Square.jpg) | [Road](Road.jpg) · [Square](Square.jpg) | Both awnings and gate remain clear. Well still hides much of the forge. |
| Reserved views | [Home](../208/Home.jpg) · [Bryn](../208/BrynGreeting.jpg) | [Home](Home.jpg) · [Bryn](BrynGreeting.jpg) | Smithy and Provisions signs read on the return. No tips across the flower box. |
| Shop | [Goods](../208/Goods.jpg) | [Goods](Goods.jpg) | Counter, shelves and Halvar clear. |
| Prototype | [Shutters](../208/Shutters.jpg) · [Eaves](../208/Eaves.jpg) | [Shutters](Shutters.jpg) · [Eaves](Eaves.jpg) | The taper over the cart holds. A long tip still runs down the jamb. |
| Contact | [FirBase](../208/FirBase.jpg) · [Alley](../208/Alley.mp4) | [FirBase](FirBase.jpg) · [Alley](Alley.mp4) | Continuous grain and short feet in turf, shadow attached. Overhang still black. No contact correction. |
| Stall turn | [RowPan after #207](../207/RowPan.mp4) | [RowPan](RowPan.mp4) | Oblique pass by the stall. This earlier comparison also predates Spire. |

Ruff format, Ruff check and mypy passed on valley.py. Both packaged Route tests and Journey, Market and Alley passed. All 24 Journey and 19 Market poses, three close poses and 120 Alley frames match #208 by logged camera data. The technical comparison uses the same Windows build setup on 0a2d53e with this fir change. No new exceptions.

## Decision

Random order drawn separately for each 768 × 432 pair against #208. Coordinator preferred the candidate at RowBack (A, greater foreground depth) and FarRoof (B, lower points look more natural, central gap still readable). Home, Square, Road and BrynGreeting tied for landmarks and eye line. Two wins, four ties. This improves the lower bank without recovering the smaller loss of sky in #207. Keep the upper geometry to protect the leader.

Retain these two imports with #208 Spire for the fixed-geometry daylight test. Improvement partial. VIL-02 and SCN-01 hold Q2 provisionally in [the register](../../asset-register.md). Close sheets, central crowding and lost detail under the eaves limit the scene. Recheck the near sprays against plaster and sky under both lights. Free play, rapid turns, real-time motion assessment, every background site, independent clean reconstruction, professional comparison, [timings](../../art192/204/Timing.md) and combined verification remain open under [#206](https://github.com/barnabyg/fierceRPG/issues/206). No Q4 claim.

RowPan also passed with all 120 poses matching the shared #206 control. Eight samples per film show the stall and passage remain clear, while pale blades still cross the top of Alley. Samples cannot establish shimmer or turn stability.

**Estimated effort, 15:10–15:22 London.** 12 elapsed minutes including 1 setup, 1 adaptation, 1 rejected draft and correction, 1 reproduction checks, 2 review and documentation and 6 machine waits net of overlap. No placement edits or human test time. Count [first-piece work](../208/README.md#decision), shared controls, coordinator review and integration separately. Existing project assets and terms. No purchases or recurring costs. Service cost unknown.
