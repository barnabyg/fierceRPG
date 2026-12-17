# VLT-07C · Bell Cistern ring drain · #254 under #251

Codex, 17 December 2026. Started 10:46 GMT. Improve all eight SluiceRing grates in [SCN-05](../../asset-register.md) and retain the surrounding [VLT-07](../../art225/229/README.md) family. Importance 3, ? pending review, target Q3.

## Control and brief

[Earlier packaged arrival](../../deep-vault/Cistern.jpg) shows the dagger, hound and bell first. Keep that order. Across the water the drain reads as repeated pairs of bright lines. At the left edge one grate appears to hang from the step. From the dry edge look down for a bearing surface, open slots and signs of replacement. Follow the ring on foot, then whip back to the crossing. Withhold a return from the Tollhouse for combined review. No gaps at the ends, flashing bars, apparent extra footing or new interactions.

Use the inclined bars and anchored frame of [Gridley’s inlet rack, sheet 140](https://www.gridleyca.gov/DocumentCenter/View/151/Construction-Standards-PDF#page=140) as construction cues from the indexed drawing description. Compare dark metal against wet stone in [Skyrim SE, Ragged Flagon Cistern at 4 h 20 min 24 s](https://www.youtube.com/watch?v=upnawdAig0o&t=15624s). The walkthrough index identifies a 2160p PC recording. Camera distance, motion, mods and lighting match are unverified. [Earlier gameplay comparisons](../../art165/references.md) cover waterline contrast at the wreck only. No matching reference frames inspected. Adapt the original project kit and finishes for £0, with no third-party assets, generated studies or new licence obligations.

Keep world origin, centre (4000, 0) cm, dry edge radius 792 cm and spoke breaks. [Basin courses](../../../Scripts/CarveCistern.py) start at radii 707 and 751 cm, tops −53 and −26 cm. Water ends at radius 709 cm at −68 cm, so only the toes can show through it. Leave the water, lighting, collision, pickup, hound and travel unchanged.

## Reproduction and play

Use a project checkout with PowerShell 7.2+, Blender 5.2.2 on PATH and UE 5.9. From the repository root run this command for manual review with the [Windows prerequisites](../../../README.md).

```powershell
pwsh -File ./Scripts/Game.ps1 Play -ResourceRoom
```

Approach the dagger and check the far grates against the hound silhouette. Clear the hound, follow the dry curve and look back down the nearest bars. Distinguish the stone lip from the walking edge, then turn quickly between grates. Check for shimmer and false footholds, cross the spokes and return from the Tollhouse.

For isolated reproduction use the [Deep recipe](../../../Scripts/RebuildDeep.ps1) with the output restricted to one package. From the same root in PowerShell 7 run

```powershell
. ./Scripts/Scenery.ps1
Invoke-SceneryBuild -Name Drain -Dependencies Vault -Packages Deep/SluiceRing.uasset -ExportScript "$PWD/Scripts/CarveDeep.py" -ImportScript "$PWD/Scripts/ImportDeep.py"
```

Keep only Content/Deep/SluiceRing.uasset. FBX, decals, logs and other packages stay under Saved/Drain-*. [World placement](../../../Source/HollowVault/VaultDeep.cpp) remains non-blocking. Blender uses metres internally, Y forward and Z up on export. No manual Unreal edits.

## Trial 1 · Fit the bars to both steps

The f79e213 control at 2560 × 1440 (Batch251/Before/Details) supports provisional Q2, score 3, P3. In Grates the iron appears split into two combs on each step. In Lip the upper ends go into the riser, emerge on top without fittings and repeat right down the curve. Grates looks from a dry spoke at about 3.8 m. Lip is a 2.4 m detail proxy over the ledge, outside the dry walkway. Check the closest playable angle separately. A scratch Blender reimport also fails the submerged footing check at the first grate. No metal reaches the bed at z −78 cm. Fit continuous bent bars over the corner with broader side bearings and a bedded toe. Expect daylight between fewer bars and clear contact at both ends. Break the pair repetition with occasional replacement straps, readable below the waterline without a new light.

Nine folded iron bars sit between bevelled granite cheeks. The upper strap sinks into the −26 cm step and the submerged sill runs to −80 cm. A heavier flat carries a bronze patch down to a replacement sill on four racks. The others retain a centre stiffener. The moss lip projects 3 cm past the course. Keep the bar underside above both step corners and vary the signed patch index between −3 and 3, with zero for original iron.

The isolated export and UE import completed without diagnostics. Blender reimport passed the bed check on all eight racks. The mesh grew from 25,392 to 38,144 triangles. Four material slots remain in order (Moss, Granite, Iron, Bronze). Changed parts use projected UVs at 100 cm for hardware and cheek blocks. Keep seeds 131 for stone and 347 for VaultCuts mapping. The additional ties, patches and pins restore the UV stream. Against f79e213 the nine other FBXs matched by sorted triangles with material and per-corner position and UV. Both decal PNGs matched byte for byte. No sibling packages replaced.

## Decision

Keep for packaged review at Q2 provisional, P3. Compare Grates and Lip with the original and replay both turns (Batch251/Before/Film). Check the return angle, readable underwater repairs, route and timing in the combined pass before awarding Q3. Independent grades, blind votes, closest playable inspection, frame times and clean integrated rebuild remain open.

Estimated agent effort 7 minutes including research and local checks, no art rework. About 1 minute of machine work including baseline export, scratch checks and isolated import. Shared captures, packaging, independent review and human play are counted centrally. No external purchases or subscriptions. Agent service cost unknown.
