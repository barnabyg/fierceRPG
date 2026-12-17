# VLT-05A · Runa’s woven runner · #288

Codex · 17 December 2026 · I3 · provisional Q3 → goal Q3 · [register](../../asset-register.md)

At the [locked control](../287/README.md), the fire draws attention first. RunnerNear is weakest. The left end looks like a comb in shadow and the border along the aisle looks cut from board. Keep the warm field and exposed inlay. Gather warp into bent ties, round the bound edge and bunch the cloth locally between supports. Look for a readable break in the long outline as well as better floor contact.
## Construction and evidence

The [reference notes](../287/References.md) identify firm sides and tied warp in The Weaver’s Journal. Bannered Mare is a lead for patterned rugs near firelight. Its distance and motion are unverified. Reuse the original kit from fbd72f7 because the stepped medallions already read in Journey. All geometry is original procedural project work using existing project wool. No external inputs, generated images, new attribution or purchases.

One construction pass. Sample the folded edge more closely, bring the checked yarn around the side, and gather 61 straight tabs per end into 30 bent, pale ties. Keep two local creases towards the aisle. The underside follows the raised cloth. No wear pass. The first export extended the positive end by 2.8 mm. Shorten the brushes by 4 mm to restore clearance and identify side faces by layer for stable UVs on slopes.

The local Blender 5.2.2 proof in Saved/Construction.txt compares the original Lodgings export and Saved/Run3/TravellersKit.fbx. On reimport, select runner faces below 10 cm. In the exposed strip with |x| under 50 cm and Blender y below −40 cm, the highest vertex rose from 1.67 to 4.15 cm. The whole runner now spans −98.07 to 162.32 cm in x and −46.40 to 78.40 cm in Blender y, inside the old bounds. Minimum z moved from −5.49 mm to 0.2 mm. No collapsed UV triangles on the runner. The remaining 1,940 faces matched the original by material, position and UV using [check_grain.surfaces](../../../Scripts/Village/check_grain.py). All four PNGs matched by bytes.

## Rebuild and review

From the project root with Blender 5.2.2 on PATH, run the following in PowerShell 7. [WeaveCamp](../../../Scripts/WeaveCamp.py) uses seed 124, centimetres relative to the table, and [VaultCuts](../../../Scripts/VaultCuts.py) seed 347 with Y forward and Z up. Only runner() changes. Restore this function from fdd046a to reverse independently.

~~~powershell
foreach ($name in 'RunnerA', 'RunnerB') {
    $out = (New-Item -ItemType Directory "Saved/$name").FullName
    Blender -b -t 3 --factory-startup --python-exit-code 1 -P Scripts/WeaveCamp.py -- $out
}
Blender -b -t 3 --factory-startup --python-exit-code 1 -P Scripts/Village/check_grain.py -- Saved/RunnerA Saved/RunnerB
~~~

13,156 mapped faces matched on repeat. SHA-256 for this standalone export follows. FBX metadata can change on rebuild.

| File | SHA-256 |
|---|---|
| WeaveCamp.py | E748A5DA6C03724A52BCA2772B165D414ED1B12C945D98C7275D62CD0767A6D7 |
| TravellersKit.fbx | F1337A790C3EBAFCC6585EB651730A55F750AF27FF002EFB6D02B2D491AA7704 |
| WoolDye.png | 3051792DA252C4DBB8587C3167A21110343BBA3A37B6B79D53B75CE3A1FB81EF |
| WoolFold.png | 654DC140B40F2162B54CE35B73E4ADE4000CCC233240ED0EAD9229E26CF04F03 |

Integration owner runs `pwsh -File ./Scripts/RebuildLodgings.ps1` and selects /Game/Lodgings/TravellersKit with #289. Preserve [table placement and disabled collision](../../../Source/HollowVault/VaultCamp.cpp). Follow [launch, controls, manual scenario and timing budget](../287/README.md). Compare Journey Runner, nearest and moving views plus Vault Hearth from both sides before and after pickups. Inspect the shadowed fringe for shimmer and gaps, the lit crease for clipping and the inlay for clearance. Check feet, roll, journal and tonic. Reserve the reverse for reviewers.

Pending packaged construction, manual play, independent judgement and timings. No new grade claimed. Estimated 4 active agent minutes including 0.5 minute of clearance and UV refinement, excluding shared integration and review. £0 spent.

## Fringe revision after group comparison

The first construction above won one comparison and lost three. RunnerNear showed a regular orange band despite the better border. Preserve the hem and folds. Let some warp ends disappear into the binding and vary remaining widths, sweep and knot spacing in small groups. Most use rust or blue wool with isolated gold ties. A local seed of 288 controls the groups without advancing either shared stream.

On the combined 86b28b0 kit, measure each disconnected fringe piece along x including the root. The first pass had 60 pieces spanning 5.74–8.17 cm, mean 6.86 cm. The revision has 98 spanning 3.06–7.95 cm, mean 5.40 cm. The local Saved/Fringe.txt check compared reimported faces outside these pieces by material, position and UV with no differences. Ruff and mypy passed. Reuse the rebuild and manual checks above. Inspect the near corner in motion for overlap or shimmer and compare separation in shadow. Packaged review pending. Estimated additional rework 2 active agent minutes, £0.

Revision SHA-256 for WeaveCamp.py is 53FB144C63154FFCF861E58AEC9879865B90F522B67242BD5E5EA709C2CECBEF and Saved/A2/TravellersKit.fbx is 5950FD2D7FA80121955DD8132AF5C4F5C45EA50DC07E53BD9F4623AA450C2852.
