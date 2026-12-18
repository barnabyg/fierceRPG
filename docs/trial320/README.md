# VLT-04D · production controls · 18 December 2026

Historical record. See the [owner decision](decision334.md) for adoption, permissions and current launch instructions. Use game revision 0172e45 to repeat the original control.

[Trial #320](https://github.com/barnabyg/fierceRPG/issues/320) · [Freeze #321](https://github.com/barnabyg/fierceRPG/issues/321) · [Asset register](../asset-register.md) · [Identical maker handout](brief.md)

## Decision before production

Keep the installed bucket unchanged. The [#281 pass](../art264/281/README.md) adapted James Ray Cock’s CC0 Wooden Bucket 01 with the [camp hook](../../Scripts/Camp/Bucket.py). One dedicated pass, 6,332 triangles. No released bucket in the library. Importance 3, Keep, score 0. **Provisional Q3 at both sites**, pending independent review.

| Local placement | Origin in cm | Yaw | Uniform scale | Risk |
| --- | --- | ---: | ---: | --- |
| [Camp floor beside Coffer](../../Source/HollowVault/VaultCamp.cpp) | 974, −287, 0 | 37° | 1 | Bail lost against dark interior, lamp and crate dominate |
| [Village well](../../Source/HollowVault/VaultVillageArt.cpp) | −2551, 209, 302 | −21° | 0.87 | Stave ends merge in shade, suspended bucket dominates |

Hold transforms, lighting, separate guards, targeting and the [swinging WellBucket](../../Source/HollowVault/VaultDeparture.cpp) fixed. Both replacements use the handout dimensions and hardware. Try the same finishes for coopered vessels in future market and cellar sets, with individual grain direction, scale, wear and gloss. Compare setup and ongoing mapping cost against avoided finish work before expanding. No savings assumed.

## Separation and scoring

Codex coordinates two distinct makers in private branch-backed worktrees. Give each only the handout, common tools, matching raw maps and neutral test harness plus its assigned inputs.

| Maker | Workspace | Access |
| --- | --- | --- |
| [#327](https://github.com/barnabyg/fierceRPG/issues/327) | s327/fierceAssets | Prepared Timber and Iron finishes |
| [#328](https://github.com/barnabyg/fierceRPG/issues/328) | s328/fierceAssets | Clean start with raw inputs only, no library history, game atlas or solution access |

Each keeps the handout ledger privately. Charge initial extraction and shared tooling once, outside both arms. Include integration and retries by arm. Compare surface and total costs only at comparable grades. Seal both submissions before sharing results. One revision each. Keep source, recipes, dependencies, rejected work and candidates private under owner control. [Prior permission](../../Plugins/FierceAssets/pin.json) covers the existing selection. Owner permits public review images and comparison footage. No new package publication authorised.

Two independent reviewers grade absolute quality per placement before randomised blind comparisons including the installed control. Allow ties, obscured and split decisions. Require a defensible gain, Q3 or better at both sites and no regression to adopt. Require independent Q4 evidence for library readiness. Review motion separately at 1×. Use the [handout references](brief.md) and [professional still observations](../art165/references.md) for sightlines, shaded timber and reflected light. The [KCD II well](https://www.destructoid.com/how-to-complete-miri-fajta-and-find-marika-in-kingdom-come-deliverance-2/) and [Medieval Dynasty well footage](https://www.youtube.com/watch?v=R_ONMqQScTs) are fixed comparison leads pending inspection. Record actual matches, limitations and time ranges before grading. No motion parity established.

Keep WellBack, StoresBack, WagonBack and showroom underside, opposite side and high interior views unseen by makers. Test silhouette and floor contact in repeats under neutral, daylight, firelight and shade. The shipping game control has no standalone showroom port here.

## Control identity

Clean game [9b17dc1](https://github.com/barnabyg/fierceRPG/commit/9b17dc162ab9f3f0d45960a4912a8f7f4626e640), [pre-pilot 6b678ad](../pilot302/303/README.md), [v0.2.2 selection](../../Plugins/FierceAssets/pin.json) from 9b10e3a8f05990d77ebd77333a8fdfdd1647bf94. [SHA-256 and bytes](Package.csv) cover the new cook, inner executable, pin and original mesh. Both .ucas and both .utoc hashes match [#317](../pilot302/317/Package.csv). The .pak differs at equal size. The executable differs by 512 bytes with intervening Wagon test edits. No assumption of binary identity.

Windows 11, Ryzen 5 7600, RTX 3090 driver 621.47, UE 5.9.0 CL 61469031 Win64 Development. Offscreen D3D12 Epic 3, TAA 2, both scales 100%, dynamic resolution, VSync and cap off. Market and Journey views use fixed 60 Hz at 2560 × 1440. Vault uses the normal review walk. Wayside uses fixed 60 Hz at 1280 × 720. Movies sample 30 fps. Dynamic GI and virtual shadows off, Nanite on. Keep profiling separate.

[Capture SHA-256](Fingerprints.csv) covers 226 PNGs, three pose logs and 43 complete movies retained locally under Saved/Checks. Omit the unique All-* folder within Wayside when comparing paths. Vault includes Near.png from the package screenshot folder. The nine other Vault images and Near are stills. Journey and Wayside supply moving camp views. FFprobe confirmed 750 frames each for Market and Journey (five concatenated takes per film), 60 per uninterrupted Wayside take, all 1280 × 720 at 30 fps. No full-speed human assessment. Allow image variation from fire and grass.

Shared setup only, 07:38:23–08:14:24 UTC, 36 min game packaging through encoding including about 2.5 min build and Wagon, 7 min Market, 5.5 min Vault, 15 min paired Journey with standard timing checks and 5.5 min Wayside. Reused one fresh package across reviews. Estimated 5 min agent activity overlapping waits. No art retries, purchases or new licences. Human time and service cost unknown. Showroom setup separate.

## Repeat the game

Use the [Windows build prerequisites](../../README.md#play-on-windows), PowerShell 7.2+, FFmpeg on PATH and exclusive GPU access. From the game root, use one command for free play.

```powershell
pwsh -File ./Scripts/Game.ps1 Package -Tests HollowVault.Route -Launch
```

Follow the [walk and controls](../pilot302/317/README.md#repeat-the-player-check). Inspect the loose pail from both directions while the other swings freely. Check both wagon barrels, enter and leave the shop and descend. Turn around the camp pail. Expect stable hoops and handle, no floating base, unobstructed aisle, unchanged lamp contact, Runa conversation, Field journal reading, Rowan tonic pickup and exit prompt. Human verification remains separate.

Run each line independently from that same directory to rebuild and record. Inspect Saved/Checks. Market should show wagon and well, Journey should return through the settlement after visiting camp, Vault should show the descent, hearth and return. Wayside covers the close approaches and reverses, including LoosePail, Stores and CrateLight.

```powershell
pwsh -File ./Scripts/Game.ps1 Package -Tests HollowVault.Wagon && pwsh -File ./Scripts/ReviewMarket.ps1 -FilmOnly
pwsh -File ./Scripts/Game.ps1 Package -Tests HollowVault.Wagon -ReviewJourney -NoPlay
pwsh -File ./Scripts/Game.ps1 Package -Tests HollowVault.Wagon -ReviewVault -NoPlay
pwsh -File ./Scripts/Game.ps1 Package -Tests HollowVault.Wagon && pwsh -File ./Scripts/ReviewWayside.ps1 -Group All
```

## Showroom controls

Private library cf0cf4c shares tree 494a58fd8ec7fdf7859a342a8c4be2d49c1abe5b with captured 3c97e4c. Release and exchange match v0.2.2. Release manifest SHA-256 `C148D8B74E616B37AAC73DCAAC242ED18E29CB24AC92F6D8E24A1C3C0F0981C3`.

Under the main game workspace’s Saved/Checks/Pilot302/Archive/LightReview, 45 near/far/base stills plus 15 orbits verified by ffprobe at 1280 × 720, 300 frames each, 30 fps. Aggregate SHA-256 `2B8E1E0E7474AB7F04CD5EC9EE48B729E72BD73F48A41CCA7368A96B1D12EA9F` over UTF-8 lines of ID/light/filename, space and uppercase SHA-256 sorted by PowerShell FullName, LF without terminal newline. Original cook unavailable. A fresh five-design package from `python -m showroom chestnut oak open coffer freight` produced these separate fingerprints.

| Studio-Windows | Bytes | SHA-256 |
| --- | ---: | --- |
| .ucas | 148510448 | 70A9D165797626AC5CCE43056877075D52E0B10D7FCF3B01FC22FE546E6C8CAC |
| .utoc | 135508 | A81AB3F0FC8DCBE79A8C025A35CFD5B4C6815B041CB158D5DC3FB6961F7D61AA |

From the private library root with [studio prerequisites](https://github.com/barnabyg/fierceAssets/blob/cf0cf4c/showroom/README.md), repeat one ID at a time, substituting oak, open, coffer and freight. Expect all three lights and full orbits of each original. Inspect hoops, underside, bin interior and recessed grips.

```powershell
python -m showroom chestnut --capture --hd --lights day fire shade
```
