# VLT-10 · Armoury grille · #231

17 December 2026 · Codex · [Register](../../asset-register.md) · [#225](https://github.com/barnabyg/fierceRPG/issues/225)

Effort begins at brief review. Family I3 Q3 → Q4 P3. Show how the bars carry the load while keeping equipment visible. Reserve the reverse view from beside the rack. Preserve guides, envelope, movement and sentinel encounter.

## Trial · pinned chain feet

The fresh packaged Deep Armoury.png at 2560 × 1440 from the #225 baseline (d424d5c) shows the closed grille almost edge-on behind the sentinel. Small glints repeat down the gate. It is hard to pick out a load path from that approach. Q3 is provisional for the moving part until a frontal inspection. Capture settings and matched views belong to the batch record.

Use [Crosby clevis hardware](https://www.thecrosbygroup.com/wp-content/uploads/catalog/2016/en-US/233.pdf) for the fork and pin principle and [Bandai Namco’s Dark Souls III gallery](https://en.bandainamcoent.eu/dark-souls/news/new-screenshots-dark-souls-iii) as a comparison target for metal silhouettes in combat. Reference only, no copied assets, studies or purchases. Keep the [existing shield and wheel motif](../../armoury.md). Adapt the original generator and Sentinel steel and brass. A surface decal would lose the gap under the link from the side.

The original solid anchor swallows the first link. Open its centre and run a brass pin through that link. Expect the fork to read on the oblique approach and paired collars to show how the rails grip the bars from the front. Chamfers widen from 0.75 to 1.9 cm between joints, catching light during the lift. Hold the 22 cm bar pitch, six rails, outside runners, sightlines, sill pivot, 216 cm travel and [single placement and trigger](../../../Source/HollowVault/VaultRoutes.cpp#L345). No edits to the guides, rack, audio or lighting.

## Rebuild

PowerShell 7.2+, Blender 5.2.2 on PATH and UE 5.9 with Python from the repository root. The staging recipe builds the whole assembly in Saved/GrilleFinal-*/Saved and copies back only the moving mesh.

```powershell
. ./Scripts/Scenery.ps1
Invoke-SceneryBuild -Name GrilleFinal -Dependencies Vault, Armoury/Sentinel -Packages 'Armoury/RackGrille.uasset' -ExportScript "$PWD/Scripts/CarvePortcullis.py" -ImportScript "$PWD/Scripts/ImportPortcullis.py"
```

[Source](../../../Scripts/CarvePortcullis.py) uses cm with +X towards the aisle and VaultCuts seed 347. Preserve the random state around extra hardware for the guides. [Import](../../../Scripts/ImportPortcullis.py) retains automatic collision.

Rejected an intermediate export whose upper corners exceeded the original convex hull by 0.44 mm. Seat the ends at 226 cm inside the rail. Comparing the reopened FBX vertices exclusive to each revision against the opposite Blender hull planes now gives no protrusions either way. This checks source geometry only. Both final Unreal imports report bounds (−7.85, −140, 0.474) to (20, 140, 232.23) cm. Confirm cooked collision in play.

Two isolated builds produced 39,072 triangles each (33,064 before). Ordered positions matched (SHA-256 prefix 7fdcb46074ec). Triangle order varied. Sorted triangle lists of sorted vertex-index and UV pairs matched (3f3ca1444296, Python string representation). Original and regenerated guides matched in positions and sorted faces with UVs (5b9addeed969), both WAV files matched byte for byte. Unreal packages differed (8b213884 vs 33294bb3). Staging paths and face order vary, further binary drift unresolved. No sibling packages changed in the checkout.

## Acceptance pending

With the [Windows prerequisites](../../../README.md#play-on-windows), run from the repository root.

```powershell
pwsh -File ./Scripts/Game.ps1 Play -ArmouryRoom
```

Take Sunbrand with E, draw with R, walk to the forge. Look through the bars at the gear, test E and confirm the sentinel blocks access. Parry with right mouse on the downswing and strike with left mouse during recovery. Watch the full lift after the final hit. The chains should follow the shoes without sliding, the guides should clear the brackets and passage should open only with enough headroom. Walk to the shield and turn back for the withheld view.

Defer the decision to #225. No human play, packaged after views, independent grades, blind votes, timing or route tests by the asset maker. Check close-up hardware, motion shimmer and the Epic 1440p p95 limit of 16.67 ms on every measured segment. Estimate 5 minutes active agent effort including 1 minute rework and 1 minute reproduction, about 2 minutes overlapping machine time. No placement work. Shared packaging and review separate. £0 spend, no new subscription, service costs unknown.
