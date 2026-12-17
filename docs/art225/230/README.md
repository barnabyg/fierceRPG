# VLT-08 · Bridge of Names

Codex · 17 December 2026 · #230 in #225. Improve the original memorials on both parapets.
[Register](../../asset-register.md) family I4 Q3 → Q4 P3. Preserve the crossing, defender cues,
broken span, far arch and stair. Reserve Overlook for evaluation.

## Effort

Started before reference selection. Setup and brief review in progress. £0 budget.

## Before editing

The fresh #225 Windows Deep baseline (d424d5c art, Epic 2560 × 1440,
Saved/Checks/Batch225/Before/Deep) shows the near left stems on Bridge standing
off a flat rectangle. In Names the right foreground has dark sticks under an
almost continuous cornice. Both retain a clear arch and visible defender.
Self-assessment of the component from these reduced previews is Q3 provisional.
Keep the arch dominant across the 24 m crossing. Within roughly 1–3 m the metal
should sit in visible sockets, without flashing during a turn.

Use the damaged metal lettering of [Westminster Abbey’s Cosmati pavement](https://www.westminster-abbey.org/history/explore-our-history/cosmati-pavement)
as a construction reference only. Keep the original bronze and seven signs.
Compare retention of surface detail in shade with the [team's Skyrim Riverwood assessment](../../art165/references.md).
The interior differs in scale and lighting. Direct independent comparison is pending.
Original geometry with existing [kit materials and rights](../../architecture.md).
No new sources imported, generated concepts, purchases or subscription changes.

## Trial 1 · Set bronze into stone

Change all 15 intact panels on one [BlockAll mesh](../../../Source/HollowVault/VaultRoutes.cpp)
at (6200, 0, 0) cm. The 112 × 39 cm plaques now have asymmetric clipped corners,
a broad shoulder and 8.5 mm deep bronze beds with varying slopes. The face meets
the former tips of the stems at 264.5 cm from centre. Ease exposed coping corners
within the original 196 × 43 cm footprint. Keep 527 cm between lower cap edges,
the gaps, broken ends, walking faces, stair, wall lights and actors fixed.
Expect the lip to catch raking light and the bronze to recede in shade.
The near end of Names is the critical contrast check.

An initial export left granite over the glyphs (1,040 edges shared by three faces).
Rejected before packaging and stopped its stalled import. Explicitly omit triangles
inside the glyph boundaries. The corrected version is the first playable candidate.
The original won all six blind picks reported in #236. In A the mid-distance
row almost disappears. In B and C the right-hand inscription blends into the
granite. The near view still shows the pattern but loses the strong dark stems.

## Trial 2 · Keep the coping and restore the relief

Reinstate the original panels and raised bronze, including their projection,
branch pattern and texture offsets. Keep the clipped coping ends and varied bevels.
Expect the original contrast to return at both ends of the crossing. This gives
up recessed lettering. Recheck in play before retaining the cap changes.
The family stays at Q3 pending fresh review. Allow about two extra agent minutes
for the revision including roughly 40 seconds of overlapping export and import.

## Reproduce

PowerShell 7.2+, Blender 5.2.2 on PATH and UE 5.9 from the repository root.
[CarveBridge](../../../Scripts/CarveBridge.py) uses cm with X along the span,
Z up, deck-centred pivot, seed 219 and [VaultCuts](../../../Scripts/VaultCuts.py)
UV seed 347. Cap loss varies from 2 to 6 cm by bay and side. [ImportSupplies](../../../Scripts/ImportSupplies.py)
selects only the bridge. The FBX and temporary project stay in Saved.

```powershell
$ErrorActionPreference = 'Stop'
$root = "$PWD"
$logs = "$root/Saved"
New-Item -ItemType Directory -Force $logs | Out-Null
. ./Scripts/Checks.ps1
$ue = & ./Scripts/Get-UnrealRoot.ps1
Invoke-Step "Export" (Get-Command blender).Source @('-b','--factory-startup','--python-exit-code','1','-P',"$root/Scripts/CarveBridge.py") 15
$stage="$logs/Bridge-$([guid]::NewGuid())"
New-Item -ItemType Directory -Force "$stage/Content/Supplies","$stage/Saved" | Out-Null
Copy-Item "$logs/NamesBridge.fbx" "$stage/Saved"
Copy-Item "$root/Content/Vault" "$stage/Content" -Recurse
Copy-Item "$root/Content/Supplies/M_*.uasset" "$stage/Content/Supplies"
'{"FileVersion":3,"EngineAssociation":"5.9"}' | Set-Content "$stage/Art.uproject"
Invoke-Step "Import" "$ue/Engine/Binaries/Win64/UnrealEditor-Cmd.exe" @(
        "$stage/Art.uproject", '-EnablePlugins=PythonScriptPlugin,EditorScriptingUtilities', '-run=pythonscript',
        "-script=$root/Scripts/ImportSupplies.py", '-BridgeAssets','-unattended', '-nullrhi', '-stdout', '-FullStdOutLogOutput',
        '-ini:Engine:[ConsoleVariables]:Interchange.FeatureFlags.Import.FBX=0'
    ) 20
Copy-Item "$stage/Content/Supplies/NamesBridge.uasset" "$root/Content/Supplies"
```

Trial 1 at 3a08046 passed two Blender exports and two fresh null-RHI imports. Reopened FBX
had 52,404 triangles (previously 70,684), zero non-manifold edges, matching
SHA-256 prefixes e694c7c1254ecc for sorted material and triangle corner positions
and 88321be05d372b including UVs. All 42,840 triangles with any corner outside
260 < |Y| < 308 and 95 < Z < 234 cm matched the old export including UVs
(ed6bf7f80cac7d). No sibling package changed. Unreal bounds matched from
(−1247.91, −634.50, −501.00) to (1247.91, 697.68, 684.96) cm. Unique staging
paths and newly created packages produced different binary hashes (21ed45aa,
d7e40133). Differences beyond metadata and independent reproduction remain open.

Trial 2 passed two new exports and isolated imports in Saved/Coping1 and
Saved/Coping2. Reopened meshes each have 71,524 triangles and zero non-manifold
edges. Both share 360 very small faces with the baseline. Geometry and materials
match between repeats (f5a957124b99fe), as do UVs (aa95deed800d3e).
The 66,546 faces outside the cap bands match baseline including UVs
(02d9c02369b1dd). Bands cover 263 < |Y| < 307 cm at 157 < Z < 173 cm
or 217 < Z < 233 cm. Unreal bounds were unchanged. Package hashes differed
(7f2629c7 and d0ae7074). Keep the second import. No other package changed.

## Play

With the [Windows prerequisites](../../../README.md#play-on-windows) run from the root.

```powershell
pwsh -File ./Scripts/Game.ps1 Package -Tests HollowVault.Route -Launch
```

Follow the cistern route to the bridge. Check defender attacks against the far arch,
cross both ways looking along both rails, turn close to the shaded lettering and
look down from the overlook. Drop through the break and climb the return stair.
Expect stable strokes and clear steps without snagging. Packaged review, independent
grades, blind votes, motion, human play, route checks and three Epic 1440p runs
(each segment p95 ≤ 16.67 ms) await #225 integration.

Estimated trial 1 agent effort 6 min including 1 min setup, 2 min modelling and reference
selection, 1 min topology rework and 2 min reproduction and documentation.
About 3 min overlapping machine time including blocked import. No placement work,
human play or shared packaging counted here. £0 spent. Service costs unknown.
