# Bryn's workplace

VIL-13 and SCN-02 · [#169](https://github.com/barnabyg/fierceRPG/issues/169) · Codex · 15 December 2026

## Brief · 18:01 UTC

[Register](../../asset-register.md#hollowmere) I5, previously unassessed. In the e7c97ec packaged controls the white anvil face and bucket read as plastic against the fire. At the leather station the roll ends resemble targets, and the form has little surface relief. VIL-13 Q2, 10 P1. The bright hearth and sign find the workplace from the path and the separate scale and MATERIALS board identify the counter. SCN-02 Q3, 5 P2, subject to combined review. Aim for Q4 on each.

Use the existing silhouette and the project's [cast finishes](../../../Scripts/Humans/surfaces.py) as the study. Look for broken reflections and visible wear from roughly arm's length to 2 m. Keep the 97.5 cm anvil face, 88 cm tables, aisles, lighting, seated silhouette, prompt clearance, controls and lesson intact. Reserve the oblique Smithy view. Require the [programme](https://github.com/barnabyg/fierceRPG/issues/165) limit of p95 ≤16.67 ms per segment in three Epic walks at 2560 × 1440, without new recurring spikes. Adapt existing geometry and neutral swatches already in the game. No external image, commission or purchase needed.

## Reproduce

From the repository root with Blender 5.2.2 and the [Windows build prerequisites](../../../README.md), run `pwsh -File ./Scripts/RebuildSmithy.ps1`. Keep Anvil, LeatherBench and Materials in Content/Village/Smithy. Leave the unchanged shelter package at its committed version. [Generator](../../../Scripts/Village/smithy.py) uses cm, +Z up, -Y towards the aisle, unchanged local origins and the VaultCuts seed of 347. [Import](../../../Scripts/Village/import_smithy.py) reads the neutral M_Leather and M_Brass swatches from /Game/Runa/Outfit, except at the bench, where M_Leather comes from /Game/Bryn/Outfit. No character asset changed. Recheck the stations if either outfit changes. The surface is metallic even on the quench tub, a local approximation only.

The first build removed the old end discs, shifting the random stream for subsequent wood grain. Before comparison I kept the five solid calls per roll as binding turns and reused the existing water surface. The [grain comparator](../../../Scripts/Village/check_grain.py) matched the timber positions and UVs to e7c97ec on all four meshes. Two fresh Blender exports matched exactly on position, UV and assignment across 2,876 anvil faces, 9,028 bench, 17,662 materials and 21,316 shelter faces. That compares exported surfaces, not cooked bytes. Four Unreal import runs were clean. A repeat import into a fresh project with only the required outfit textures and materials produced the same material references as the packaged meshes. The project worktree started clean and used tracked inputs. Independent reproduction remains open.

## Play

From the repository root in PowerShell 7 with Unreal 5.9 installed, run

```powershell
pwsh -File ./Scripts/Game.ps1 Package -Tests HollowVault.Smithy -Launch
```

Walk around the well, face Bryn and press E. Choose **Teach me**, buy one ingot at MATERIALS, then use the anvil beside the fire. Buy two hides, craft at the leather bench and walk back around the well. Expect the matching prompt on each approach, 2 marks left, one sword and one suit of leather armour. Check the counter, return route and fire-side reflections while turning.

Packaged [Smithy, AnvilLesson, AnvilTrade and LeatherBench](../../../Source/HollowVault/SmithyTest.cpp) passed, covering early prompts, leaving and returning, buying, recipes, crafting and equipment. Only Smithy ran with graphics for this review. Manual play remains open.

## Packaged comparison

Both builds used the Smithy route, Epic at 2560 × 1440, 100% scale, DirectX 12, fixed 60 Hz simulation, HUD on. The [walk helper](../../../Scripts/ReviewVault.ps1) supplies the settings. Run from the root after packaging.

```powershell
$root = $PWD.Path
$logs = "$root/Saved/Checks"
. ./Scripts/Checks.ps1
. ./Scripts/ReviewVault.ps1 -FunctionsOnly
$reservation = Enter-GpuReview
try {
    Invoke-Walk SmithyAfter Smithy @('-CaptureRoutes', '-UseFixedTimeStep', '-FPS=60', '-nosound')
} finally {
    $reservation.Dispose()
}
```

| Check | Control and result | Assessment |
| --- | --- | --- |
| Anvil | [Before](BeforeAnvil.jpg) · [After](Anvil.jpg) | The dark sides hold together under the streak of firelight across the top. The pale bucket no longer pulls attention. The tub surface still looks solid. |
| Materials | [Before](BeforeMaterials.jpg) · [After](Materials.jpg) | Speckled iron and russet leather separate better at the counter. The nearest scale support catches a distracting bright spot. |
| Leather | [Before](BeforeLeatherBench.jpg) · [Trial](Pale.jpg) · [After](LeatherBench.jpg) | Replaced the targets with spirals and cord. The first leather trial merged into the planks. The darker Bryn swatch separates the hide from the boards. The wound edges lose contrast and the rigid shape of the form remains visible. |
| Direction | [Bryn](BrynGreeting.jpg) · [Before](BeforeSmithy.jpg) · [After](Smithy.jpg) | The dialogue keeps the speaker clear. On return the sign and fire point towards the anvil but the top is harder to pick out against the hearth. The path and counter still read separately. |

The station captures are close prompt checks before accepting the lesson. The wider view follows the purchase and omits the bench. They cannot demonstrate what a first-time player actually noticed or the closest reachable angle. The [Kingdom Come Deliverance II workshop](https://www.sportskeeda.com/esports/7-best-trosky-merchants-kingdom-come-deliverance-2) and [Skyrim tanning rack](https://wand.com/maps/the-elder-scrolls-v-skyrim-special-edition/skyrim/checklist/crafting/tanning-rack) are prospective comparisons only. Direct screenshot inspection was unavailable. No external assets were used.

## Decision

Keep the local revision for the combined walk. VIL-13 reaches a provisional Q3 (5 P2) and SCN-02 holds Q3 (5 P2). Do not expand the finish yet. The next check should follow the anvil against the hearth while approaching from the well and inspect the specular spots in motion. Independent absolute grades, blind pairs, full-speed motion, human play and the three serial timing walks are open under [#165](https://github.com/barnabyg/fierceRPG/issues/165). The fixed-step capture supplies no performance result. [Register history](../../asset-register.md#assessment-history).

Effort estimates from 18:01 UTC · 2 agent minutes on control and setup, 2.5 on station finishes and roll construction, 1 on UV correction, 1.5 on leather rework, 3 on review and records. Machine time overlapped this work. About 5 minutes for imports, packages, lint and tests, 2 for capture, 2.5 waiting for the GPU directly, plus other work while queued. No separate placement work, human intervention, new licence, purchase or subscription. Service cost unknown.
