# Loose pail in play · 18 December 2026

Historical record. See the [owner decision](../decision334.md) for adoption, permissions and current launch instructions. Use game revision 0172e45 to repeat the original control.

[Game comparison #332](https://github.com/barnabyg/fierceRPG/issues/332) · [VLT-04D controls and references](../README.md) · [Trial #320](https://github.com/barnabyg/fierceRPG/issues/320)

## Decision

**Keep the installed bucket pending review.** Both reviewers provisionally preferred I at both placements, then R, then O. Both replacements clear the still-image Q3 threshold. I is the first choice to revisit, but R wins several close and reverse views. Neither is cleared for adoption until motion, reference quality, human play, performance and rights are resolved. Revisit O's provisional Q3 at both sites in light of two Q2 reads. This comparison gives no Q4 library rating.

## Matched play

The links below preserve the encoded originals. Each opens one continuous two-second game take at 1280 × 720, 30 fps. Start with the approaches and play at 1×. The WellBack return centres on the **suspended** pail, which is common to all three builds. The parapet hides the loose one. Do not grade the replacement from a close view of the wrong object.

| Design | Village approach | Well return | Camp approach | Camp return |
| --- | --- | --- | --- | --- |
| O · installed #281 | [LoosePail](O/LoosePail.mp4) | [WellBack](O/WellBack.mp4) | [Stores](O/Stores.mp4) | [StoresBack](O/StoresBack.mp4) |
| R · shared #327 B | [LoosePail](R/LoosePail.mp4) | [WellBack](R/WellBack.mp4) | [Stores](R/Stores.mp4) | [StoresBack](R/StoresBack.mp4) |
| I · independent #328 B | [LoosePail](I/LoosePail.mp4) | [WellBack](I/WellBack.mp4) | [Stores](I/Stores.mp4) | [StoresBack](I/StoresBack.mp4) |

Independent reviewers received separate randomly ordered A/B/C folders by placement, with a fresh order for comparison after recording absolute grades. They saw both endpoints and could examine the intervening footage. Extra angles included CrateLight at the fire and Windlass and Rim beside the well. Each code below reads left to right as A, B, C.

| Reviewer | Placement | Absolute key | O | R | I | Comparison key | Preference |
| --- | --- | --- | --- | --- | --- | --- | --- |
| 1 | Camp | O R I | Q2 | Q3 | Q3 | I O R | I > R > O |
| 1 | Well | R I O | Q2 | Q3 | Q3 | O R I | I > R > O |
| 2 | Camp | R I O | Q2 | Q3 | Q3 | O I R | I > R > O |
| 2 | Well | R O I | Q2 | Q3 | Q3 | I O R | I > R > O |

**Reviewer 1** found O's black hardware and lost floor weak at both sites. R separated the hardware but showed repetitive stripes. I read as worn wood with bright seams inside at camp and a dark interior at the well. I led on Stores and CrateLight overall. R led near and on StoresBack. I led throughout LoosePail. R led early on WellBack and Windlass, with the close views obscured. Rim was inconclusive. Used written targets, frames 0, 12, 24, 36, 48, 59 plus consecutive 54–59 for CrateLight and LoosePail.

**Reviewer 2** found O smooth and dark, R pale and striped with dotted seams, I varied and weathered with thin bright lines and a dark interior. I led on the Stores and CrateLight approaches, R on their close views and throughout StoresBack with less distracting seams. I led throughout LoosePail. R led early on WellBack and Windlass. Later views and all of Rim were off target. Absolute samples covered 0, 27–31 and 51–59. Comparison included all 60 frames as reduced crops plus larger frames 0, 21–28 and 59.

Neither reviewer established uninterrupted 1× playback or direct parity with the [outside references](../brief.md). Treat these as provisional frame-based grades. The two independent judgements agree on overall order and on the reversals above. They do not settle shimmer, transient glints or the strength of repeated staves at normal speed.

## Installation and fit

Frozen O from [#321](../README.md). From game revision 4b5f8f9, two private Win64 Development builds selected the revised submissions from [fierceAssets a9a495e](https://github.com/barnabyg/fierceAssets/commit/a9a495e). R used the 0.3.0 release descriptor with Chestnut, Oak, Coffer and Bucket. I kept the 0.2.2 descriptor and trio, adding the independent B closure. Both changed only the loose mesh lookups to `/FierceAssets/Containers/Bucket.Bucket` and used a temporary exact pin and matching hash guard. No published plugin, source or pin changes. The original loose mesh stayed on disk and dropped out of both cooks. Neither candidate is licensed for public distribution.

[Package SHA-256](Packages.csv) covers the five containers, inner executable and local selection pin for each build. Verified installed file hashes and complete selected content using CheckAssets. UnrealPak -List matched the [24 original plugin entries](../../pilot302/316-fix/Cooked.csv) by name, size and hash in both. R added three entries totalling 366,316 bytes. I added eight totalling 8,933,398 bytes. Each contained exactly its selected assets, with one new Bucket and the same 48,177-byte Village/WellBucket, cooked hash `9436ec2105ddca773797accbf53dcb72b6841b5b`. These entry sums exclude changes elsewhere in the cook. The inner executables differ by hash at equal size. Across 48 installed files excluding runtime Saved data, R totalled 1,236,560,814 bytes (−2,114,171) and I 1,245,116,019 bytes (+6,441,034) against O at 1,238,674,985 bytes.

Separate diagnostic copies of each cook ran with the same temporary test executable. The checks found exactly one new mesh at each [frozen position](../README.md), with unchanged rotations and scales, disabled mesh collision and local minimum Z of 0 to 0.001 mm. Measured unscaled bounding boxes were 392.00 × 353.66 × 566.77 mm for R and 380.00 × 356.55 × 569.36 mm for I. R exceeds the nominal width by 12 mm. Both show a gap to Coffer in the approach and no visible lamp overlap. The bail still crosses dark wood on the well approach. Floor pivot and route checks cannot prove contact at every stone. The extra raised wagon cameras were outside grading.

## Packaged checks

Both passed HollowVault.Stores and HollowVault.Wagon. Stores exercises the aisle from both directions, the original Coffer visibility guard, lamp at 30 cm, empty prompts, Runa conversation, Field journal reading, Rowan tonic pickup and exit prompt. Wagon checks both loads against deck height, collision and visibility rays, then walks by in both directions.

The same private packages passed the non-timing checks for Market, Journey and Vault. The Vault return aims at the well and verifies “Bring the Namesake” before and after use, then circles the stalls. Journey includes the shop, camp and return. [Capture SHA-256](Captures.csv) records the 19 Market and 24 Journey poses per build with HUD and clean PNGs, ten Vault views including Near, and ten Wayside endpoint pairs with their movies. Pose logs match the [control](../Fingerprints.csv) for both preview walks. Vault used the normal walk, with no assertion of pixel identity.

Used the frozen machine, Epic profile, D3D12, TAA and 100% scales. For each arm, reviewed one 2560 × 1440 Journey preview pass, one Market preview and the Vault screenshot pass without profiling. For motion, visited the same 41 Wayside poses at fixed 60 Hz and recorded only the three wagon takes plus the seven bucket views, retaining both hidden returns. All 41 logged start poses match. FFprobe verified each two-second take at 60 frames. The longer Journey and Market films were not repeated for this comparison. Separate the resource measurements in [#333](../verify333/README.md) from these captures.

## Repeat by hand

Windows 11 with the [game prerequisites](../../../README.md#play-on-windows). From the game root in PowerShell 7, run **one** line per session. First is the public control. Second and third require the retained private packages under Saved in the trial workspace. They launch the exact review builds without overwriting either selection. No private connection at runtime.

```powershell
pwsh -File ./Scripts/Game.ps1 Package -Tests HollowVault.Stores -Launch
& ./Saved/Checks/Trial320/R/Windows/HollowVault.exe -windowed -ResX=1280 -ResY=720 -d3d12
& ./Saved/Checks/Trial320/I/Windows/HollowVault.exe -windowed -ResX=1280 -ResY=720 -d3d12
```

Use the [route and controls](../../pilot302/317/README.md#repeat-the-player-check). Pass the wagon and shop, circle the well, then descend and return through the camp aisle. Watch for the tilted bail merging into the rim, a floating base or bright flashes during turns. Expect a stationary ground pail, a separate swinging pail with the Namesake prompt, space beside the crate and no new use prompt on the bucket. Talk to Runa, read the Field journal, take the Rowan tonic and reach the door. Live human play remains unverified.

## Effort

18 December UTC. Shared preparation started around 10:04. Both builds used the same temporary installer, with independent manifest and hash checks. R ran first with cold compilation. I benefited from the warm tree. These elapsed intervals include machine waits and cannot establish authoring speed.

| Work | R | I |
| --- | --- | --- |
| Package plus Stores and Wagon | 10:06:51–10:08:48 | 10:08:49–10:09:50 |
| Wayside and encoding | 10:09:50–10:12:10 | 10:12:10–10:14:20 |
| Journey, Vault and Market | 10:14:20–10:19:29 | 10:19:29–10:24:48 |

Times rounded where the stages overlap. Roughly one minute active agent integration per arm and the rest largely machine time. No art retries. Shared comparison work included randomisation, verification and documentation overlapping the captures. Shared diagnostic compilation needed one retry to correct a pointer declaration, then both checks and the raised wagon shots finished by 10:25:34. No purchases or new licences. Human time and service charges unknown.
