# Sharing Timber with the game · 18 December 2026

[Game #323](https://github.com/barnabyg/fierceRPG/issues/323) · [Shop baseline](../shop322/README.md) · [Trial](../README.md)

**Keep the current game bindings.** Sharing the two matching maps removed 1.375 MiB of Shop texture allocations and lowered the median paired peak by 50.10 MiB on this PC. The gain is brief and the dependency would couple five game materials to a barrel selection. Keep this evidence for a future versioned finish release.

## Experiment

The [#322 trace](../shop322/Peak.csv) suggested that even a small saving could keep the transient Halvar upload in an existing heap. Test whether sharing just the two byte-matched wood maps prevents the rise. Use the same intervention trigger of a 64 MiB median paired change beyond control spread sustained at least five seconds, or reproducible pressure or new hitches. Require p95 ≤16.67 ms in each segment. A smaller benefit would still need to justify the added dependency.

**B** is the [frozen v0.2.2 installation](../Package.csv), verified by SHA-256 of all five containers and the inner executable. **C** is an isolated cook at `a1c50ab` with identical game code, plugin and configuration. The rebuilt executable has the same size but a different hash. No bucket change. No allocator or streaming tweaks.

[17 texture bindings](Bindings.csv) were checked through Unreal after saving and again after rollback. Nine samples in five game materials switched from Vault to Containers. All five use diffuse and four also use ARM. The two normal textures have different BC5 data and retained separate paths. Colour space and compression settings matched. The plugin material retained its three references.

All five materials must move together to omit both game maps from the cook. A source path search also finds their names in 44 other game packages, including the wagon, well, shutters, cottage doors, shields, machinery and dungeon props. This is an exposure estimate. Visible placement counts may differ. The two plugin barrels already use these maps. Coffer uses a separate crate set.

[Cook comparison](Cook.csv) includes the wood maps and every changed UnrealPak listing entry by name, byte count or hash. The 24 plugin entries stayed identical. Only the five materials and container header changed, with two Vault textures and their bulk omitted. Both distinct normals kept their original hashes. The 48-file Windows tree excluding Saved fell from 1,238,674,985 to 1,234,153,391 bytes, saving 4,521,594 bytes (0.37%). The five containers plus inner exe fell by 4,521,280 bytes. Source textures stayed in the checkout.

## Walk and appearance

[Timing walks](Timings.csv) used the [same host, renderer and route](../shop322/README.md#timing-control). Each table entry uses the worst percentile or frame, total late frames and range of process-local video memory peaks from three measured walks per build after warm-up. Paired Shop reductions were 50.62, 45.58 and 50.10 MiB. The 50.10 MiB median exceeds B's 2.63 MiB spread, but falls below the trigger. No comparable reduction elsewhere.

| Segment | Build | p95 ms | p99 ms | Worst ms | >16.67 ms | Peak MiB |
| --- | --- | ---: | ---: | ---: | ---: | ---: |
| Road | B | 9.88 | 10.39 | 24.63 | 3 | 1325.43–1328.68 |
| Road | C | 9.89 | 10.39 | 24.74 | 4 | 1327.05–1329.80 |
| Row | B | 9.55 | 9.96 | 15.13 | 0 | 1359.85–1363.23 |
| Row | C | 9.52 | 10.01 | 15.13 | 0 | 1361.73–1364.10 |
| Fair | B | 10.17 | 10.74 | 19.70 | 9 | 1346.73–1349.86 |
| Fair | C | 10.17 | 10.73 | 21.83 | 8 | 1348.36–1349.94 |
| Ridge | B | 9.56 | 10.22 | 24.43 | 3 | 1337.24–1342.91 |
| Ridge | C | 9.91 | 10.58 | 25.01 | 3 | 1339.11–1340.91 |
| Shop | B | 10.20 | 10.75 | 28.82 | 14 | 1425.88–1428.50 |
| Shop | C | 10.57 | 11.30 | 31.01 | 14 | 1377.59–1380.30 |

All segments passed. Shop's worst frame increased by 2.19 ms and total misses stayed level. Fair [crossed 20 ms](Hitches.csv) twice in measured C and never in measured B at 11.75 s. The same hitch occurred on pinned and pre-pilot builds in #322. No reliable frame-time win.

[Tracked allocations](Allocations.csv) show C using a single pair of 2048² wood maps from the plugin by frame 1800. In Shop this replaces both B’s Vault pair at 2048² and its plugin pair at 1024², saving 2 × 0.6875 MiB. One risk is that barrels can now sample more detail when a nearby game surface requests a higher mip. Both normal chains retain their original sizes. Iron and Coffer allocations match.

[Diagnostics](Trace.csv) use the same columns as [#322](../shop322/Trace.csv). The fixed-step tracked pair again misses the spike in both builds. In an additional uncapped Free run C peaked at 1,378.30 MiB during Shop with no 64 MiB step. At frame 12000 the Texture2D counter reached 126.750 MiB compared with 128.125 in #322 B. This supports the transient heap explanation. A single diagnostic on one PC cannot predict whether the saving persists with other drivers or content.

Both packaged builds passed Wagon, Camp, Architecture, Equipment, PackArt and Market. [19 matched 1440p views](Views.csv) from the tracked walks gave RGB SSIM ≥0.999626 in FFmpeg (planar RGB, alpha ignored). Eight pairs were pixel-identical, including Goods and Merchant. In Cart, Shutters and Goods I saw no change to facade grain, barrel shading or counter relief. No dedicated close barrel orbit, full dungeon visual review or human playtest. No rating changes.

## Dependency decision

Under [library ADR 001](https://github.com/barnabyg/fierceAssets/blob/7715410ea065591349a0bab7e06cef228b379712/DECISION.md) retain the [v0.2.2 selection](../../../Plugins/FierceAssets/pin.json). Neither Timber nor Iron is independently selectable here. A consumer of these transitive maps would silently depend on retaining a barrel. A new selection that omits both barrels could pass its own integrity check while breaking the game.

Before sharing in production, declare the finishes as explicit selectable dependencies with complete closures, stable package paths and rights in a reviewed immutable release. Preserve separate normal variants unless appearance is requalified. Treat changed channel meaning, normal convention, removed paths or lost dependencies as incompatible. Keep Iron's rock maps untouched. Its normal also differs and the [observed duplicate trio](../shop322/Allocations.csv) adds only 0.75 MiB here. Require coordinated game rebuild scripts, an isolated cook and placement review across all consumers before upgrading. Stage into an empty directory, verify the reviewed pin and revert pin, content and game bindings together on failure.

## Reproduce and roll back

Use a clean disposable checkout at `a1c50ab` with the [Windows prerequisites](../../../README.md#play-on-windows). Build B first, preserve Saved/Package/Windows separately, then make C. From the checkout root this command prepares either build for manual verification.

```powershell
pwsh -File ./Scripts/Game.ps1 Package -Tests HollowVault.Wagon -Launch
```

Inspect the barrel staves and wagon deck at an angle, turn towards the shutters, pass the well and open the shop with E. Approach Halvar, talk and return outside. Expect intact grain and relief, no missing material and clear passage. Close before benchmarking.

1. For C, save the following as `Saved/Share/Change.py` and use the UnrealEditor-Cmd Python commandlet after building HollowVaultEditor. Run only in the clean scratch checkout. An initial explicit material recompile failed because the commandlet had no renderer. Saving the edited expressions and letting the cook compile succeeded.

```python
import unreal as u

names = ["Village/M_Timber", "Village/M_FrontageTimber", "Village/M_FrontagePaint",
         "Supplies/M_ShieldOak", "Vault/M_Oak"]
materials = [u.load_asset("/Game/" + name) for name in names]
textures = {"medieval_wood_" + s: u.load_asset("/FierceAssets/Containers/medieval_wood_" + s)
            for s in ("Diffuse", "arm")}
assert all(materials) and all(textures.values())
count = 0
for node in u.ObjectIterator(u.MaterialExpressionTextureSample):
    if node.get_outer() in materials:
        tex = node.get_editor_property("texture")
        if tex.get_name() in textures and tex.get_path_name().startswith("/Game/Vault/"):
            node.set_editor_property("texture", textures[tex.get_name()])
            count += 1
assert count == 9
for material in materials:
    assert u.EditorAssetLibrary.save_loaded_asset(material, False)
```

```powershell
$ue = & ./Scripts/Get-UnrealRoot.ps1
& "$ue/Engine/Binaries/Win64/UnrealEditor-Cmd.exe" "$PWD/HollowVault.uproject" -nullrhi -unattended -stdout -FullStdOutLogOutput '-EnablePlugins=PythonScriptPlugin,EditorScriptingUtilities' -run=pythonscript "-script=$PWD/Saved/Share/Change.py"
```

2. Package C and preserve its Windows tree. In a fresh commandlet inspect the same expressions plus the plugin material, logging each texture path, srgb and compression_settings. Compare the two archives with UnrealPak -List. Restore only the five changed game material files from HEAD, run Scripts/CheckAssets.ps1 and repeat the binding inspection. This restored the tracked tree and all original references. Use B for the post-rollback walks.
3. Follow the [#322 recipe](../shop322/README.md#reproduction) with B and C in place of A and B. Run B0 C0 for warm-up then B1 C1 C2 B2 B3 C3. Repeat only the fixed-step Tracked diagnostic on both with -CaptureRoutes for screenshots. Keep screenshots out of the timing walks. Run the #322 Free diagnostic on C alone. For the extra gameplay tests use Game.ps1 Package -Tests with the respective HollowVault scenario filter or run the same packaged automation commands against the preserved trees.

Shared investigation outside the maker arms. About 25 minutes elapsed including one technical retry, eight timing walks and three diagnostics. Estimated eight minutes agent activity overlapping machine time. No human time logged or purchases, service cost unknown.
