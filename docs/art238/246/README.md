# KIT-07 · Passenger roll pickup · #246

Codex, 17 December 2026, Ferry Grave. Started 08:47 local. [Register](../../asset-register.md#kit-07) importance 3, component provisional Q2 → Q3, P3. [Older deck](../../deep-vault/Play-FerryRoll.jpg) and [pale boards](../../art192/201/After/Roll.jpg) show a bright straight tube with two thin stripes and a block. It stands out at the prompt but could be timber. These earlier package views predate the retained cleat. Check dc42075 separately in the [integrated review](../249/README.md) including closest inspection.

Use the [National Diet Library winding sequence](https://www.ndl.go.jp/file/en/preservation/manual/How_to_Handle_Handscrolls.pdf#page=3) for tension and tucked ends. Compare [Skyrim scroll](https://elderscrolls.fandom.com/wiki/Scroll_of_Fireball) for binding contrast at small size only. Matched professional gameplay remains unverified. Keep two oilskin ties from our own design. Model a raised paper lap constrained by the ties, exposed spindle shoulders and folded closures to distinguish it from the cleat before prompts. Adapt existing materials and original generated geometry for £0. No borrowed assets or image generation.

Keep the 38 cm rod on X, centre height 2.7 cm, support plane around −1 cm, pickup at (2250, −2635, 1), deck, lighting and cleat. Check the deck approach, close turn, departure and both pickups. Reserve a cleat-side return for integration. Aim for p95 ≤16.67 ms in all three Epic 1440p runs.

## Trial and checks

In the current original package the bright tube draws attention before the bronze salvage. In Ties and Salvage the paper has no visible seam and the bands look painted. This confirms the provisional Q2 assessment from the archived shots. These new frames arrived after modelling began. Withhold Rod from tuning.

Trial 1 replaces the straight tube with three turns of paper. The final lip lifts between broad bindings. A folded end passes through each keeper. The Blender preview shows the lip and rings at the spindle and catches narrow highlights on the folded rims. The tabs repeat and the paper remains uniformly coloured. For UI-08 try camera direction (0.7, 1, 0.87) and −35° rotation. World readability and whether the tabs survive motion remain provisional pending [integration](../249/README.md).

## Reproduction

Windows, PowerShell 7.2+, Blender 5.2.2 on PATH and registered Unreal 5.9 with Python and Editor Scripting Utilities. From the repository root run

```powershell
pwsh -File Scripts/RebuildSupplies.ps1 -Name PassengerRoll
```

[Source](../../../Scripts/CarveSupplies.py) uses centimetres, Z up, no random seed. Keep the binding positions aligned with the slack minima at −9 and 8.5 cm. Leave the 0.46 cm stylised layer thinner than the 0.51 cm winding pitch. The wrapper sends an isolated Saved directory after Blender’s double dash, omitting the absolute-path dagger exports. [Import](../../../Scripts/ImportSupplies.py) selects -PassengerRollAssets. Only /Game/Supplies/PassengerRoll is installed. The ordinary Blender export without arguments still writes all siblings to Saved for portraits.

A first staging attempt wrote FBXs to the repository because Invoke-Step sets the working directory. Passing the destination explicitly fixed this. Unreal reported zero errors and warnings. Repeated fresh imports measured X ±19, Y ±3.8 and Z −1.1 to 6.5 cm. The former protruding block reached Y 4.88. Support and length held. The existing complex collision setting remains. Package hashes vary across staging directories with different import paths. A local Blender FBX check failed on the old empty paper shoulder and passed on the new winding. The roll grew from 428 to 4,972 triangles. Reimported triangles matched between staged and full exports including UVs and material assignments. Comparing the seven other full exports to dc42075 after sorting oriented triangles by material and corner position with UVs found no changed triangles. Raw face order varies. Ruff, mypy and PSScriptAnalyzer passed.

## Play and decision

With [build prerequisites](../../../README.md), from the repository root run

```powershell
pwsh -File Scripts/Game.ps1 Package -Tests HollowVault.Route -Launch
```

Follow the quest to Ferry Grave. Approach the bow seat over the ribs and sidestep toward the cleat. Look for a wound record beside the metal fitting before either prompt. Aim at each and press E. Each should disappear separately. Open Tab, select Passenger roll with the arrows and press Enter. Expect twelve names ending in Ivar. Esc should return to the pack. No manual play claimed. See the combined review for automation, motion, independent comparison, timings, retained grade and decision.

Estimated maker work 6 agent minutes including 1 minute fixing staging, 2 minutes waiting for tools, no human play or paid assets. Shared packaging and review counted centrally. Keep as a candidate for this placement and the UI-08 trial pending those checks.
