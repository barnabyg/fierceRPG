# VLT-17B · Burial hall eclipse arch facing · #259

Codex · 17 December 2026 · effort started 11:05. One SCN-05 placement under [VLT-17](../../asset-register.md), alongside VLT-01. Importance 4, ? → Q4 goal.

## Control and prediction

Packaged f79e213, Batch251/Before/Details and Film, Eclipse from 7.6 m and Reveal from about 2 m. Stills and one-second samples. Six identical blocks flatten into stripes behind the Keeper, with featureless iron bars ending abruptly at the front corners in Reveal. Provisional Q2, score 8, P1. The moving approach ends inside the figure. Reserve the live guard and cleared return for integration.

Use the concentric orders and columns of the [Met portal illustration](https://resources.metmuseum.org/resources/metpublications/pdf/Set_in_Stone_The_Face_in_Medieval_Sculpture.pdf#page=128) described in the index. Omit figures. Compare shadow separation using [Skyrim’s Riverwood Trader](../../art165/references.md), a dim interior with different staging. No matched moving reference. Adapt project stone and iron for depth across the turn. Expect vertical facets to survive behind the shoulders, with fitted collars and returned ends visible close up. Keep gate clearance and eclipse rays fixed.

## Build and checks

[Procession](../../../Scripts/CarveDeep.py) uses world cm facing −X, jamb centres Y ±153 and spring line Z 300. Place two staggered arch orders around the 120 cm inner radius, keeping their raised rib behind the sun. Each shaft has two stone rolls, a long iron drop with a bronze stud and three wraparound iron courses. Preserve the opening below and the gate at X 8800. Leave nonblocking placement, lighting and interactions alone.

From the repository root in PowerShell 7.2+, Blender 5.2.2 on PATH and Unreal 5.9 run

```powershell
pwsh -File Scripts/RebuildLandmarks.ps1 -Name EclipseFacing
```

One isolated Unreal import passed. Keep only /Game/Deep/EclipseFacing. Reuse Vault Granite and Iron, adding existing Bronze to this mesh. Projected UVs use the kit’s 215 cm scale with 87 cm on rolls. Restore the original 33 pairs of UV draws (VaultCuts seed 347). Placement seed 131 needs no adjustment.

On base 8cf3b5e the facing grew from 1,980 to 8,692 triangles. Blender reimport of a repeat export matched by material slots and sorted triangle corner positions and UVs. All nine siblings including ProcessionalWay matched their controls by that measure. Both decal PNGs matched byte for byte. This excludes normals and Unreal binary identity.

## Manual review

From the repository root with the [Windows prerequisites](../../../README.md#play-on-windows) run

```powershell
pwsh -File ./Scripts/Game.ps1 Play
```

Follow the [Keeper route](../../guardian.md) across the bridge, approach the awake Keeper and guard as both hands fall. Expect the mask, hands and eclipse to remain clear. Check the wrapped iron at the left jamb while the gate is bound. Defeat the Keeper, enter the treasury and turn back through the empty opening. Check for clipping, flashing joints and blocked passage.

Hold Q2 provisional for packaged comparisons, live encounter, timing, independent review and full Verify at integration. Check whether the drops separate from the dark stone without drawing the eye off the hands. Estimate 4 minutes direct agent work, no visual rework, about 1 minute overlapping machine time including reproduction and import. Shared captures, packaging and human review counted centrally. No new licences, purchases or subscriptions, £0 spend. Agent service cost unknown.
