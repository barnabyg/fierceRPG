# VIL-10C · wagon adoption · 17 December 2026

[#313](https://github.com/barnabyg/fierceRPG/issues/313) · [Register](../../asset-register.md) · [Control](../303/README.md) · [Extraction](../305/README.md)

**Game Q3 provisional for review. Containers in trial.** Second art pass. The [barrel catalogue](https://github.com/barnabyg/fierceAssets/blob/v0.2.0/catalogue/barrels.md) owns editable construction and finishes. Original work restricted to authorised private owner projects. Unreal terms apply. [Map sources and credits](../303/README.md#input-rights-and-transfer). Cargo or dry storage in other settings may reuse these profiles. No Q4 or savings claim.

## What changed

The game owns [placement](../../../Source/HollowVault/VaultVillageArt.cpp), world detail and collision policy. Static BlockAll at local (−39, 0, 64) and (32, 0, 64) cm in the unchanged 8° wagon frame. Unit scale, upright. Base rings enter the 64.5 cm deck by the original 5 mm. The bands bed 2 mm into the nominal wood per the catalogue. Four annular bands per cask. Rounded edges, rivets and seated boards affect local triangle contact under the [owner condition](https://github.com/barnabyg/fierceRPG/issues/313). No changes to gameplay, lighting or other placements.

The rebuilt chassis lost precisely 5,204 and 5,442 faces inside the two load envelopes. [Blender comparison](../../../Scripts/Village/check_barrels.py) found all 21,620 remaining triangles identical in winding, position, normals, UV, tint and material. Supply original then current Wagon.fbx after Blender's -- separator. Both exports used Blender 5.2.2 LTS, village.py, first at e752792. Advancing eight UV pairs per missing load preserved downstream mapping. [Grain comparison](../../../Scripts/Village/check_grain.py) on sibling exports matched all 20 other meshes including LogCart, Bench and Well, plus Needles.png bytes. Only Wagon.uasset copied from the new import. Shared game finishes and shop and smithy cask construction untouched.

[Wagon](../../../Source/HollowVault/WagonTest.cpp) runs separately from timed Market. Editor and packaged Development checks cover both approach directions with movement input, turn, HUD targeting with no false use prompts, blocking responses, profile heights and clearance. Simple and complex visibility rays check both ends, flanks, gap, rail, deck and boards. At local (5, 1) cm the underside is 1.35 cm above the base and the heads are 85 and 98 cm above it. Market also passed. The empty chassis failed all eight expected flank hits before mounting.

Compare [approach](WagonRun.mp4) and [wheel](WagonWheel.mp4) with the [original takes](../303/README.md#what-was-visible) under matching settings. The close approach shows separate profiles and continuous visible bands. The rail masks support and the taller rim crops out. The wheel pan leaves the load. Reverse take withheld for independent review. Manual play, full motion assessment and final performance comparison remain separate.

## Pin and recovery

First installation used [v0.2.0](https://github.com/barnabyg/fierceAssets/tree/v0.2.0) at c460529. From that private checkout run `python install.py 0.2.0 chestnut oak C:/Stage` into an existing empty folder. Preserve [pin.json](../../../Plugins/FierceAssets/pin.json) with the plugin. For subsequent adoptions include every selected ID in a single install. Review the manifest, replace the complete plugin, update the SHA-256 in [CheckAssets](../../../Scripts/CheckAssets.ps1) and rerun placement checks. For exact rollback restore the full consumer commit including placements, assets and checker. e752792 recovers the pre-plugin game.

The two-ID install used 19,315,868 bytes. UnrealPak listed exactly two meshes, two materials, six maps and six bulk entries, 20,958,343 cooked bytes excluding alignment and shared shaders. 32,140 cargo triangles. A fresh Git index export of project, plugin and checker passed without the library. Removing Oak or changing the engine association to 5.8 failed before build. A fresh installer run reproduced the two-ID pin with SHA-256 8a5092252898ce443ea59b5c8fa49062c41b7764b2c5b870aadb2dec39867c4a and verified payload.

About nine agent minutes including rework and overlapping machine time. First cook and stage 20 s, initial editor and game compilation about 80 s combined, focused camera run about one minute. Rechecked after adding board depths and typing the Blender counters. No human play time recorded. £0 purchases, no new subscriptions, service charges unknown.

## Manual test

Use the [Windows build prerequisites](../../../README.md), UE 5.9.0 CL 61469031 and PowerShell 7 from the game repository root.

```powershell
pwsh -File ./Scripts/Game.ps1 Package -Tests HollowVault.Wagon -Launch
```

Click the game, walk with WASD and turn with the mouse. Approach the cask wagon on the left of the starting road, look across each rim, pass the wheel, turn quickly and walk back. Expect two distinct supported loads with no floating iron or use prompt. The road should stay clear. Check the second cart still carries logs.
