# VLT-17A · Tollhouse desk · #256

17 December 2026 · SCN-05 · [VLT-17](../../asset-register.md) · importance 4 · Q4 goal. Keep [VLT-15 shelves](../../art238/247/README.md), the doorway in the same FBX, light and interactions fixed. Reserve the live return to Mara.

## Control and trial

Packaged f79e213, Batch251/Before/Details and Film, Counter (about 4 m) and Tally (1.8 m to book), stills and one-second samples. At Counter the ten narrow panels merge into horizontal stripes under the rail. At Tally square pins hang below the iron strips, and the oak book looks cut from the counter. Provisional Q2, score 8, P1. Check closest reach separately. Expect fewer wider arched fields, fitted feet and pegged stiles to show how the counter stands. A curved bound back and fine page edges should separate the ledger from the boards. Keep Mara and twelve strokes first.

Adapt the carved arches of [the Met’s New Haven chest](https://www.metmuseum.org/art/collection/search/1995), omitting flowers. Use the [cabinet study](../../shop02/Study.png) for eased edges and [Belethor comparisons](../../halvar-refinement/README.md#reference-check) for a quiet centre and page light. Those shop images are modded Skyrim. No matched professional motion reference. Adapt the original project kit and licensed Vault finishes for £0. No imported reference art, new concept, purchases or licence changes.

## Build and checks

In [tally](../../../Scripts/CarveDeep.py) set six uprights at 60 cm centres on separate shoes, with the ends at world X 4156 and 4456 cm over the [existing legs](../../../Source/HollowVault/VaultRoutes.cpp). Pin the rail joints through the faces. Each field has a 46 cm arch above a bevelled shoulder. Turn projected oak UVs on the posts and panels. The lower cover sits at 88 cm. Six staggered sections, three binding ribs and a front catch bring the book to 96.7 cm, below the 99 cm tally surface. Leave the desk nonblocking.

From the repository root with Blender 5.2.2 on PATH, PowerShell 7.2+ and Unreal 5.9 rebuild with

```powershell
pwsh -File Scripts/RebuildLandmarks.ps1 -Name CountingDesk
```

First isolated import and repeat through the shared script passed. Only Content/Deep/CountingDesk.uasset refreshed. Blender reimports agree on all 8,640 triangles (formerly 3,600), comparing sorted triangles by material and corner positions and UVs. Slot order stays Oak, Iron, Bronze, Flagstone, Granite. Against 46c6c6f all nine sibling meshes and the embedded doorway matched by that measure. Both decals matched byte for byte. The old 42 non-Flagstone parts consumed two random coordinates apiece. Restore that sequence for the door. The separate placement generator needs no draws. Normals and package binary identity were outside this check.

## Manual review

From the repository root with the [Windows prerequisites](../../../README.md#play-on-windows) run

```powershell
pwsh -File ./Scripts/Game.ps1 Play -ResourceRoom
```

Clear the hound, take the [Tollhouse route](../../tollhouse.md) and approach from the left. Look along the feet for unsupported ends and check that the book rests flat. Read the boarding tally with E, speak to Mara and find Flooded Lock and Registry. Return to Mara and reopen the tally. Expect twelve passengers, an uninterrupted prompt and no flickering seams or shelf changes.

Hold Q2 provisional until the matched packaged views, motion and reserved return are reviewed. Check that arch shadows survive at Counter, the clasp stays secondary at Tally and the additional triangles fit the combined timing budget. Independent review, gameplay and full Verify remain with integration.

Estimated direct work 5 minutes including 0.5 minute type corrections, zero visual iterations after import. Machine work about 2 minutes overlapping authoring. Shared build tooling, capture, timing, packaging and review counted centrally. Agent cost unknown.
