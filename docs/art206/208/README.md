# VIL-02 · Spire at the shutters

Codex · 16 December 2026 · [#208](https://github.com/barnabyg/fierceRPG/issues/208) · [register](../../asset-register.md) · importance 5, Q2 provisional, Q4 target, score 10 P1. Started 14:40 London.

## Prediction before editing

At Eaves, 1.47 m horizontally from the trunk, the branches above the blue shutter run into broad flat points. At Shutters (9.8 m) they form an almost continuous green apron. Test narrower hanging shoots at staggered intervals on the existing woody ribs. Expect individual forks separated against plaster at Eaves and gaps between overlapping skirts at Shutters. Preserve the upper silhouette, contact at FirBase, open path, signs and stall clearances. Watch for a change in density or flashing on the Alley turn. Check Square and [the retained RowBack leader](../207/README.md). Hold back FarRoof for regression. Follow the [timing gate](../../art192/204/Timing.md) on the combined package.

Improve only the [one near Spire](../../art192/196/README.md) at (−3330, 1530, 290) cm with its existing Needle cutout, tapered crown and short roots as the design reference. Its mesh is shared with 44 background trees. Leave both other profiles, all bark, placement, collision and daylight unchanged. Adapt our [generator](../../../Scripts/Village/valley.py) to isolate the shape without another study, new materials or external assets. No purchase or licence change.

The control Alley is the fresh #206 packaged baseline, before #207. Its Spire is unchanged at 0dfbbde. Use #207 for the wider views where the new regular Fir leader matters. Windows Development D3D12 Epic, 2560 × 1440, 100%, 60 Hz fixed step, one second settle, HUD on.

## Manual check

From the repository root with [Windows build prerequisites](../../../README.md), Unreal 5.9 and PowerShell 7.4+, run

```powershell
pwsh -File ./Scripts/Game.ps1 Package -Tests HollowVault.Route -Launch
```

Walk past the cart into the alley beside the blue shutters. Strafe under the branches, look up, turn quickly and walk back towards the gate between stalls. Expect fine irregular ends against the wall, stable gaps above the trunk and no snagging, view obstruction or sudden loss of foliage.

## Recipe and geometry

Use the [family recipe](../../art165/166/README.md#build-and-repeat) with Blender 5.2.2 on PATH. Spire seed 927, centimetres, +Z up, origin on the ground, Y reflected on export. Replace the broad sprays on the first four whorls at 317, 362, 418 and 485 cm. A separate stream (seed + 3) varies length by a factor of 0.73–1.10 and spaces five hanging shoots along each narrower cutout. The central spray takes 39% of the old width. Each side shoot takes 21–35%. Preserve the two lowest tiers’ muted colours. Reuse Bark and Needles with existing slot assignments.

From the root run

```powershell
. ./Scripts/Scenery.ps1
$dir = (Resolve-Path ./Scripts/Village).Path
foreach ($name in 'First','Repeat') {
    Invoke-SceneryBuild -Name $name -Dependencies Vault,Camp -Packages 'Village/FirSpire.uasset' -ExportScript "$dir/village.py" -ImportScript "$dir/import_village.py"
}
pwsh -File ./Scripts/Game.ps1 Package -Tests HollowVault.Route -JourneyPreview
pwsh -File ./Scripts/ReviewMarket.ps1 -Preview
```

For this run I exported the first FBXs separately before the GPU became available, then supplied those files, the PNG and WAV to the first staging project. Only Content/Village/FirSpire.uasset from the repeat enters the package. Run the [two additional Alley walks](../../art192/197/README.md#play-and-capture) under Enter-GpuReview, one Market pass with -FirBase -JourneyViews and another with -FirBase -CastAlley=<fresh GUID>, both with -UseFixedTimeStep -FPS=60.

The first Blender draft lowered the bottom of the cutout from 131.30 to 113.18 cm. Limit the centre of each side tip to at least 135 cm to reduce the risk of eye-level clipping. Lowest corner now 125.49 cm. Against 0dfbbde the [surface comparison](../../../Scripts/Village/check_grain.py) matches all 20 other FBXs by material, corner position and UV, plus byte-identical Needles.png. On Spire, 2,636 Bark and 999 Needles faces match. Subtracting multisets leaves 498 old and 900 new Needles quads. Net +804 triangles per tree or 36,180 over [45 sites](../../../Source/HollowVault/VaultVillageArt.cpp) at full detail before culling. No new draw slot or texture. Check masking and overdraw in the integrated profiles.

### Trial one

Both imports reported bounds (−176.95, −212.63, −46) to (184.59, 209.09, 1048) cm. All 21 FBXs matched by material, position and UV on repeat. Needles.png matched byte for byte. The [Shutters silhouette](LongShutters.jpg) breaks into smaller groups but [Eaves](LongEaves.jpg) has long pointed streaks extending down the window. Eight samples half a second apart in the Alley film show bright spears coming towards the eye in the last second.

Before comparison the coordinator graded Shutters Q3 for depth, with a band at the top of the change. Eaves Q2–3 for the gaps but dense long sheets and pale straight edge. FirBase Q3 with angular stubs and a dark bank. In independently shuffled pairs the coordinator chose A at Eaves (control, less stretching), B at Shutters (trial, more natural edge and depth) and tied FirBase. Reject the long sheets.

### Trial two

Keep the spacing irregular but shorten the points to break up the long streaks. Change the central spray length range to 0.69–0.98 and width to 45%, side widths to 23–38%. Distribute the five junctions at 0.15 intervals plus 0.04–0.18 jitter instead of 0.12 plus 0.04–0.16. Reduce forward reach from 0.24–0.46 to 0.18–0.35 twig lengths, lateral reach from 0.61–1.16 to 0.56–1.05 half widths with taper coefficient 0.70 instead of 0.56, and fall from 0.27–0.91 to 0.16–0.68 half widths. No change to the upper tiers.

Across both fresh trial two imports the bounds match from (−167.62, −202.14, −46) to (176.82, 198.48, 1048) cm. On repeat all 21 FBXs and Needles.png match by the same criteria. Against control the same 498 quads are replaced by 900. Lowest changed corner now 132.04 cm. The other meshes and texture match. Reproduction by the maker only. Slot assignment uses the unchanged importer. No independent reload or package byte comparison.

## Matched views

| View | Control | Shorter sprays | Maker observations |
| --- | --- | --- | --- |
| Eaves | [Near](BeforeEaves.jpg) | [Near](Eaves.jpg) | The gaps show blue shutter and plaster between smaller sprays. One point hangs low on the left and several pale undersides read as cards. |
| Shutters | [Approach](../207/Shutters.jpg) | [Approach](Shutters.jpg) | Irregular light and dark groups replace the broad apron. The lowest edge still follows a band. |
| FirBase | [Root](BeforeFirBase.jpg) | [Root](FirBase.jpg) | The bark continues into the soil. Shadow changes at the foot. The dark overhang still merges with the bank. |
| Alley | [Pass](BeforeAlley.mp4) | [Pass](Alley.mp4) | At eight half-second samples the lower sprays split against the wall and the trunk stays clear. Several bright tips remain in the last second. |
| Road and Square | [Road](../207/Road.jpg) · [Square](../207/Square.jpg) | [Road](Road.jpg) · [Square](Square.jpg) | Gate, cart and striped awnings remain clear. The other profiles by the wall still form tiers. |
| RowBack | [Stalls](../207/RowBack.jpg) | [Stalls](RowBack.jpg) | The pale taper in front of the gable remains visible between stalls. Broad tips still frame the left edge. |
| Return | [Home](../207/Home.jpg) · [FarRoof](../207/FarRoof.jpg) | [Home](Home.jpg) · [FarRoof](FarRoof.jpg) | Both signs read. At reserved FarRoof the centre crowns overlap and the tree at right has broad regular tiers. |
| Other interiors and windows | [Bryn](../207/BrynGreeting.jpg) · [Shop](../207/Goods.jpg) | [Bryn](BrynGreeting.jpg) · [Shop](Goods.jpg) | No intrusion behind Bryn or near the shelves. These check clearance only. |

Both builds passed packaged RouteChapel and RouteDirect, Camp with Journey, Market, and both Alley passes. All 120 Alley camera records, three near poses, 24 Journey and 19 Market poses match the respective controls, including the lens. Keep the HUD in the 1600 × 900 stills and 30 fps films. Ruff format, lint, mypy and Git whitespace checks on the change passed. No new exceptions.

## Decision

Before comparison the coordinator provisionally rated all three close views Q3. Shutters has depth but a band at mid-height. Eaves has clearer gaps and one long shoot over the left jamb. Contact and dark recess remain as before. In a new random order per pair the coordinator slightly preferred A at Eaves for the staggered gaps, preferred B at Shutters for more natural massing and tied FirBase. Both preferences favour the shorter trial. The coordinator saw the previous trial, so recognition is possible.

Wider checks by the coordinator at preview size rated Square Q3 for landmarks, RowBack leader Q3 with Q2 foreground sheets and FarRoof Q2 for crowding and layers. Square, RowBack and FarRoof tied in randomised pairs. No observed loss of spacing or landmarks.

Keep the short trial on Spire alone for integrated checks. Visible goal partial, automated route met, maker reproduction met. Family Q2 provisional and scene grades hold. No rollout to Fir or Mantle. A free approach to the nearest collision point, rapid strafe and turn, uninterrupted motion, all shared sites, professional comparison, independent rebuild and performance remain unverified here. Recheck in final daylight under [#206](https://github.com/barnabyg/fierceRPG/issues/206). The recorded approach alone cannot rule out shimmer or clipping.

**Effort estimate, 14:40–15:09 London.** 29 elapsed minutes including about 1 setup, 2 first adaptation, 1 rejected work and revision, 1 reproduction checks, 3 review and documentation, 21 machine and queue waits after overlap. No placement work, human time, purchases, recurring cost or new licence. Service cost unknown. Count shared controls, coordinator review and integrated checks once in #206.
