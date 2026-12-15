# Pack, crafting, reading and trade

[Assessment history](../../asset-register.md#assessment-history)

[Issue 188](https://github.com/barnabyg/fierceRPG/issues/188) · 15 December 2026 · Windows Development from 98eb909 with extra screenshot requests on existing player routes.

## Review plan

Check the pack at the [launcher](../../../Scripts/Game.ps1) window size of 1280 × 720. The nearest permitted view is the same size. There is no portrait zoom. The [pack canvas](../../../Source/HollowVault/VaultPackHUD.cpp) draws one item at a time at about 263 px square, or 239 px with a level point to spend. Read each beside the preceding and following row. Preserve the equipment comparisons, shared compass emblem, appraisal, purse, action prompts and body slot. Hold the treasury back for the final check. Keep the 16.67 ms p95 route budget.

Compare [Skyrim's equipment screen](https://www.eurogamer.pl/skyrim-jak-zdobyc-daedryczna-zbroje-i-bron) for scanning from the left list to the chosen weapon, value and effect at right. Only the indexed gameplay image description was accessible. Use that comparison for information order alone. A professional motion and text-size match is still outstanding. The existing design is settled. No new concepts, generated art or purchased resources.

## Play

With the [Windows prerequisites](../../../README.md#play-on-windows), run this in PowerShell 7 from the repository root.

```powershell
pwsh -File ./Scripts/Game.ps1 Package -Tests HollowVault.Inventory -Launch
```

Take Bryn's lesson. Buy one ingot, use the anvil, check the recipe and equip the sword. Buy two leather and craft armour at the bench. Open Tab and equip the armour. Check the body slot and the matching worn row. At Halvar's bronze pan, compare the purse with the first offer before buying. At camp take the journal and flask. Move between them with the arrows. E should open the journal and Escape should restore the same selection. Check that the tonic keeps its red silhouette.

## Capture recipe

After packaging, close the game. From the repository root run the following in PowerShell 7. The fixed-step walks share the GPU with other reviews through the existing reservation. Outputs are in `Saved/Package/Windows/HollowVault/Saved/Screenshots/Windows`. Play the Pool and Rack sequences under Cast at 30 fps.

```powershell
$ErrorActionPreference='Stop'
$root=$PWD.Path
$logs="$root/Saved/Checks"
. ./Scripts/Checks.ps1
. ./Scripts/ReviewVault.ps1 -FunctionsOnly
$display=@('-windowed','-ForceRes','-ResX=1280','-ResY=720','-d3d12','-NoVSync')
$fixed=@('-UseFixedTimeStep','-FPS=60','-nosound')
$gpu=Enter-GpuReview
try {
    Invoke-Walk PanelInventory Inventory ($fixed+@('-SampleBook','-CaptureInventory'))
    Invoke-Walk PanelTreasury Treasury ($fixed+@('-TreasuryRoom','-CaptureTreasury'))
    Invoke-Walk PanelShop Shop ($fixed+@('-CaptureRoutes'))
    Invoke-Walk PanelLeatherBench LeatherBench ($fixed+@('-CaptureRoutes'))
    Invoke-Walk PanelChapel Chapel ($fixed+@('-ChapelRoom','-CaptureChapel'))
    Invoke-Walk PanelEquipment Equipment ($fixed+@('-EquipmentDungeon',"-CastPool=$([guid]::NewGuid())","-CastRack=$([guid]::NewGuid())"))
}
finally { $gpu.Dispose() }
```

## Native views and decisions

**UI-02 · importance 4 · provisional Q3 towards Q4 · 4 P3.** The weakest view is [Halvar's offers](Offers.png). The 8 at the end of the reserve sentence separates from “marks each” on the second line. The selected tonic, stock, purse and Buy one command are readable. Keep price and unit together in a future typography pass. The coordinator independently identified the same break and graded Q3. This falls below the programme's threshold of 5 for further work.

* [Leather bench](LeatherRecipe.png) keeps the required and owned quantities on one line above the active recipe. The laced armour stays visible above the controls. In [the pack](LeatherPack.png), Body, Worn and Remove agree. The shared compass remains in place for armour. UI-04 through UI-08 remain proposals.
* [Field journal](Journal.png) and [Watch ledger](Ledger.png) show one and three pages respectively. The ledger's second page keeps the final word above the turn and return controls. The one-page clue omits the page-turn action. The fire at right stays outside the reading area.
* In [the full comparison state](Shield.png) the level choice compresses the item description. Text is smaller than the comparison line but both fit. Gold marks the inspected item and grey marks the current one. Under the same conditions, compare the [dagger](Dagger.png). Recheck small type with a person playing at their usual viewing distance.

**UI-03 · importance 3 · provisional Q3 at goal Q3 · 0 Keep.** Independent coordinator assessment also Q3. All nine assigned designs can be identified at the displayed size. The finish varies most between the smooth book cover and the worn metal and timber of the shield.

| Selected item | What survives at 1280 × 720 |
| --- | --- |
| [Field journal](Inventory.png) | Square inlay, clasps and cream page block. The shared cover relies on the title to distinguish writings. |
| [Rowan tonic](TonicPack.png) | Round red flask, single belt and warm cork between the journal and Sunbrand. Visible facets on the shoulder. |
| [Stamina draught](DraughtPack.png) | Blue-green, upright silver ribs and angular shoulders. Two doses, full stamina and 6 marks each. Clearly separate from the tonic even by outline. |
| [Sunbrand](PackEquipment.png) | Pale blade and warm circular centre on the guard. The tiny emblem itself is hard to resolve. |
| [Iron sword](Iron.png) | Slim straight blade, red grip and square centre. Closest match to Sunbrand in outline, with a colder guard. |
| [Cistern dagger](Dagger.png) | The short leaf shape, copper rings and dark central stripe distinguish it from the sword directly above. |
| [Hand axe](Axe.png) | Curved head and gold linework hold up against the green panel. The haft is darker than the dagger grip. |
| [Round shield](Shield.png) | Boss, worn gold rings and rim studs remain distinct from the compass behind. The equipped axe appears immediately above. |
| [Namesake](RelicPack.png) | The reserved treasury check retains the blue centre, rays and silver rim. The rim markings read as repeated wedges. Only one row in this fixture. |

The [Pool](Pool.mp4) and [Rack](Rack.mp4) takes run six seconds each at real-time speed, 180 frames at 30 fps from fixed 60 Hz walks. Pool frames 61 and 75 switch from iron to dagger. Rack frames 159 and 178 switch from axe to shield with the new main hand visible. The shield appears near the end, before it is equipped. The stills are original PNGs. Review used sampled frames. See also the [earlier equipment studies](../../equipment/refinement/README.md) for the corresponding finds and the [inventory guide](../../inventory.md) for shared source models.

## Scope and cost

Packaged Inventory, Treasury, Shop, LeatherBench, Chapel and dungeon Equipment passed. The three added capture points exercise existing UI states in [Inventory](../../../Source/HollowVault/InventoryTest.cpp), [Treasury](../../../Source/HollowVault/TreasuryTest.cpp) and [Chapel](../../../Source/HollowVault/PuzzleTest.cpp). No changes to game art, runtime, bindings, progression or imports. No qualifying P1/P2 gap, revised candidate or blind pair. No shared surface trial or rebuild needed. SCN-02 and SCN-04 hold Q3 P2. SCN-03 and SCN-05 hold Q3 P3. These checks cover overlays, not a new assessment of the rooms.

Human play, independent motion review, reference matching and integrated timing remain open under [#165](https://github.com/barnabyg/fierceRPG/issues/165). Camera timings cannot certify item selection hitches. No Q4 claim.

Estimated agent minutes shared setup 2, UI-02 review and records 2, UI-03 capture hooks 1 and review and records 2. Under one minute of rework to use the existing equipment takes and select the tonic frame. No extra placement or human intervention. Machine time about 6.5 minutes for build, package and Inventory, 1 minute waiting for the GPU and 3.5 minutes for the six serial walks. Lint and encoding each under 15 seconds. Machine time overlaps review. £0 spent, no quote or licence required. Service cost unknown.
