# Rebuilding the #238 set for #249

On 17 December 2026 a separate Windows checkout started at c5a0b31 with no Saved inputs. It advanced to 9f04d83 for the PackArt test during staging. The change between those revisions touched no assets or generators. All eleven fresh imports reported zero errors and zero warnings. The Windows Development package passed HollowVault.PackArt with the rebuilt content. Its HollowVault-Windows.ucas SHA-256 was `2EF030B83ED86F8301F27E248236FC525584D999263002DB201A974E219C8161`. The checkout then returned to the makers’ committed binaries.

## Repeat from the repository root

Use a clean disposable checkout, [Windows build prerequisites](../../../README.md#play-on-windows), PowerShell 7.2+, Blender 5.2.2 on PATH and Unreal 5.9 with Python and Editor Scripting Utilities. The following replaces five meshes and six portrait packages in Content. Each import stages in its own empty project. The [portrait command](../../../Scripts/RebuildPackPortraits.ps1) also runs independently and starts with a fresh FBX export so it cannot pick up an earlier roll, cleat or book from Saved.

```powershell
& {
    $ErrorActionPreference = 'Stop'
    foreach ($item in 'Trestle', 'FieldBook', 'PassengerRoll') {
        ./Scripts/RebuildSupplies.ps1 -Name $item
    }
    foreach ($mesh in 'ClerkShelves', 'PierCollar') {
        ./Scripts/RebuildBelfry.ps1 -Mesh $mesh
    }
    ./Scripts/RebuildPackPortraits.ps1
    pwsh -File Scripts/Game.ps1 Package -Tests HollowVault.PackArt
}
```

Expect eleven paths from `git diff --name-only -- Content`, a successful PackArt result in Saved/Checks/PackagedPackArt.txt and an executable in Saved/Package/Windows. PackArt opens the empty pack and cycles through fourteen designs. It checks selection and assignments. Recognition and motion require separate visual review.

## What matched

Two independent 512 × 512 renders per portrait matched each other and the full SHA-256 values in the linked records. We decoded with System.Drawing Format32bppArgb and hashed the BGRA bytes, including alpha. Every outermost pixel was fully transparent. Each image also had opaque and partially transparent pixels. The final column counts identical bytes from the end of each imported package back to the first difference against Git.

| Portrait | Transparent pixels | Opaque pixels | Matching suffix in bytes |
| --- | ---: | ---: | ---: |
| [Iron ingot](../239/README.md) | 178598 | 81545 | 173972 |
| [Leather](../240/README.md) | 175637 | 84035 | 202059 |
| [Leather armour](../241/README.md) | 138862 | 120669 | 295559 |
| [Ferry fitting](../242/README.md) | 205271 | 54041 | 165748 |
| [Passenger roll](../243/README.md) | 217310 | 42909 | 135932 |
| [Field book](../245/README.md) | 137729 | 121972 | 216126 |

We loaded the committed and rebuilt meshes in separate UE projects with the same material dependencies. Bounding boxes, ordered material paths and collision trace flags matched. We exported the meshes with Unreal AssetExportTask and FbxExportOption with collision and level_of_detail disabled. The [surface comparison](../../../Scripts/Village/check_grain.py) matched each face by material and unordered corners with position and UV, preserving multiplicity.

| Mesh | Matched triangles after Unreal re-export | Rebuilt minus committed bytes |
| --- | ---: | ---: |
| [Trestle](../244/README.md) | 2340 | −69 |
| [Field book](../245/README.md) | 2400 | −30 |
| [Passenger roll](../246/README.md) | 4972 | −56 |
| [Clerk shelves](../247/README.md) | 12340 | +436 |
| [Pier collar](../248/README.md) | 5276 | −326 |

All six supply meshes matched across the three world exports and the portrait input export, including the book and roll. Both belfry exports matched. Against b2fb667, the last change to the retained cleat package, unchanged faces matched for the ferry fitting (952), flask (1188), root phial (516), burial bell (2840) and toll wave (960). BurialPeal and HammerCall WAVs matched byte for byte. Git found no other Content edits.

All eleven packages differ at the byte level. Unreal records distinct staging paths. The portrait differences end in the header region documented by each maker. The mesh size differences remain partly unexplained. The surface check ignores winding, normals and vertex paint, and matching collision flags alone cannot demonstrate gameplay contact. Retain the originals and compare the rebuilt package in play before drawing visual conclusions.

## Packaged comparison

We ran the Pack and World parts of the [supply review](../../../Scripts/ReviewSupplies.ps1) again in the clean checkout’s rebuilt package. The original candidate and the independent package use 9f04d83. For each image, match resolution, level state, camera and sequence. [Image results](Parity.csv) give file equality and full-frame peak signal-to-noise ratio in dB. A value of inf denotes equal pixels.

All 60 native illustration regions, including the empty compass, matched pixel for pixel. The crop rectangles in pixels (left, top, width, height) were (752, 155, 263, 263), (741, 141, 239, 239), (1504, 310, 526, 526) and (1482, 281, 477, 477) for Normal, Compact, Large and Reduced. The complete panels have small differences outside the illustration, including on the empty pack. The lowest full-frame ratio was 64.60 dB.

Nine of 14 world captures matched byte for byte. Bands, Capital, ClerkWall, Piers and Trestle differed, with a minimum of 71.78 dB. No visible shift in the designs was apparent. Camera agreement and these comparisons support repeatable appearance. They do not establish deterministic Unreal binaries or motion equivalence.

After that comparison, review consolidated the six portrait recipes and the shared colour ramps. Rebuilding the revised scripts again matched all six decoded hashes. The legacy default trio still imports. The additional selection fixture tests an unassigned tonic after an illustrated sword and restores the original assignment on exit.

## Shared effort

Allow roughly six active agent minutes for this independent reproduction and documentation, including about one minute correcting local comparison scripts. No design rework, new licences or purchases. Service charges unknown. Machine time was 81 seconds for world assets and 104 seconds for portraits with 18 seconds overlap, then 153 seconds for compilation, cooking and PackArt. Additional comparison work overlapped the build. Count this once under integration, separate from the makers’ estimates.
