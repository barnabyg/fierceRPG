# KIT-07 · Field book · #245

17 December 2026. One high-visibility pickup shared by the ordinary camp journal and the Inventory sample watch ledger. Keep their titles, assignments, interaction, origin, table contact and 24 × 29 cm footprint. No ledger at ordinary camp. Use the [batch](https://github.com/barnabyg/fierceRPG/issues/238) Epic 1440p budget of p95 ≤ 16.67 ms per run.

## Before building

Maker assessment Q2 → target Q3. In the packaged Binding view the page end identifies a book but the cover and clasp collapse into shadow. In Boards the red tonic catches my eye first. The spine reads as a black edge with two bright strips. Compare the [earlier camp walk](../../art165/189/Supplies.mp4). Check Binding and Boards again on the approach, closest inspection, turn and departure. Withhold Clasp for integration.

Take the overhanging boards, raised binding and clasp construction from the [Chicago Library binding study](https://www.lib.uchicago.edu/collex/exhibits/a-book-by-its-cover/medieval-and-early-modern-binding/). Follow [Riverwood Trader](../../art165/references.md) for small-object separation in shadow, allowing for different lighting. A pale parchment panel should reveal the leather outline before the prompt. Keep the ruby diamond. Test the exported geometry and both pack sizes against the packaged view. Adapt the original model and existing finishes for £0. No purchased or generated imagery.

## Trial and rebuild

The first export added a broad panel, six staggered sections, four raised bands and a folded strap with a silver pin. The original portrait now showed the wrong cover. Keep the existing camera and assignments and render both titles from this mesh. At default exposure the parchment washed out. Using the equipment exposure of −1.4 stops restores contrast. The first trial extended the trim by 1.2 mm overall. Pulling it in restored the original 23.6 × 29 × 5.45 cm bounds with the base at zero. The world model costs 2,400 triangles against 1,260 and one extra material slot for existing silver. Check for flat parchment, bright pins and narrow bands breaking up in motion.

Use PowerShell 7.2+, Blender 5.2.2 on PATH and the [Windows UE 5.9 setup](../../../README.md#play-on-windows) from the repository root in a clean checkout.

```powershell
$ErrorActionPreference='Stop'
./Scripts/RebuildSupplies.ps1 -Name FieldBook
$stage=(Get-ChildItem Saved/FieldBook-* -Directory | Sort-Object LastWriteTime -Descending | Select-Object -First 1).FullName
Copy-Item "$stage/Saved/FieldBook.fbx" Saved
$root=$PWD.Path
$logs="$root/Saved"
. ./Scripts/Checks.ps1
Invoke-Step Book (Get-Command blender).Source @('-b','--factory-startup','--python-exit-code','1','-P','Scripts/PackPortraits.py','--','--book') 10
. ./Scripts/Scenery.ps1
Invoke-SceneryBuild -Name BookPortrait -Packages 'Supplies/PortraitFieldBook.uasset' -ImportScript "$PWD/Scripts/ImportPackPortraits.py" -ImportArguments '-BookAssets' -Prepare { param($logs) Copy-Item Saved/PortraitFieldBook.png $logs }
```

A Blender check of upward-facing Paper triangles above 5 cm failed on the original at 0 cm² and passed on the trial at 396.6 cm² before overlaps. Two isolated rebuilds matched on triangle positions, UVs and face materials after sorting. The same comparison against the original export passed on the trestle, flask, roll, fitting and phial. Repeated portrait renders decoded to BGRA SHA-256 `904A41E5D14DAAB3896C3E5AF67CB84110DA13C68EBA78E09C7BCA77A7F0FF45`. Portrait imports match from offset 10806 onward. Stage paths vary. Mesh packages differ by four bytes in length despite identical bounds and source triangles. Binary equivalence remains unverified. Only FieldBook and PortraitFieldBook changed under Content. Ruff format, Ruff check and mypy passed on the three edited scripts.

## Play checks

Ordinary packaged route from the repository root.

```powershell
pwsh -File ./Scripts/Game.ps1 Package -Tests HollowVault.Route -Launch
```

Walk to Runa’s camp with WASD and mouse. Find the book before the prompt. Turn around the table, aim and take it with E. Open Tab, select the journal and press Enter to read the mural clue. Check the same cover and no ledger.

Separate two-book sample from the repository root.

```powershell
pwsh -File ./Scripts/Game.ps1 Play -SampleBook
```

Take both books. In Tab select each title, compare the shared image, read the ledger with Enter and turn pages with Down and Up. Esc returns to the correct item. Check that filtering and reopening retain the correct text.

Maker work from 08:59 to 09:06 GMT, approximately five active minutes including one minute of rework and two minutes waiting on builds and checks. Importance 3, provisional Q2 P3 pending the batch packaged comparison, human walk, independent grades, timing and final decision. No human play or grade increase claimed here.
