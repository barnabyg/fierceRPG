# KIT-03 · 15 December 2026 · #158

[Original record and placement list](../README.md) · [study](../target.md) · [sword trial](../lesson/README.md)

At 13:34 the [pickup control](../Pool.jpg) shows thin yellow bands and the [ready control](../Dagger.jpg) loses the facets in glare. Preserve the short leaf outline and test muted copper and a readable central ridge in those packaged views and the draw. Reserve the turn and fare counter. Base 481f096 includes the revised lesson iron and Halvar displays. The earlier control still shows the shared gold sword during pickup. Use the [matched pickup](Control.jpg), [control clip](Control.mp4) and [camera track](Control.poses) for the decision. Those come from the parallel #160 run with the same lesson sword and changes only to a figure in another room.

## Player comparison

[Pool 20](Pool.jpg) · [pack 80](Pack.jpg) · [ready 145](Ready.jpg) · [draw 123](Draw.jpg) · [turn 170](Turn.jpg) · [full motion](Pool.mp4) · [poses](Pool.poses)

The central strip survives beside the fitting and through the draw and 30° turn. The glove covers most rings. Copper is strongest in the pack, warm on the stand and much paler in hand, where the diamond reads blue and the outer facets approach white. The revised iron stays visibly longer in the same lighting. Q3, P3 for these views. All five packaged Trade scenarios passed, including sale and retry.

## Independent decision

On 15 December a fresh reviewer locked all five choices before reveal. The revision narrowly won 20. The bright held item drew attention before the prompt, the blue line stood apart from stone and the old grip was darker. At 80 the portrait drew focus for the copper rings, diamond and blue-grey shading. At 123 the bright arch and drawn item competed, but the stripe survived glare and the rounded trim suited the glove. At 145 the item led and the detail fitted the curled fingers. At 170 the centre stripe held against the wall where the old surface looked solid white. Both cuffs overlap without obvious finger clipping. Keep the revision. The luminous finish and weak copper in hand remain limitations. See the [combined review](../combined/README.md) for motion.

[The model](../../../Scripts/Hands/dagger.py) keeps the short outline. Two dark bands carry the centre line through the bright pool light. The diamond, warm ends and rings use the same dye in both poses and the portrait comes from the pickup. No new maps, materials or purchases. Only the three dagger assets changed in Content. The common rebuild still uses the tracked Inlay for both swords. No edits to the sword models, gloves, exposure, item definitions or camera.

Halvar’s [buy list](../Offers.jpg) uses text. There is no trade portrait to grade there. Check the pack comparison against [the control](../DaggerPack.jpg) at 1280 × 720. Verify the extra practice copies on the CombatRoom table and by the ArmouryRoom entrance separately from the adventure plinth. Combined timings, practice imagery, independent preference and manual play are open at this stage.

## Verification

With [the project prerequisites](../../../README.md), from the root in PowerShell 7 run

```powershell
pwsh -File ./Scripts/Game.ps1 Package -Tests HollowVault.Trade -Launch
```

[Make a character](../../routes.md#make-a-character) first.

Visit Halvar and look for the Cistern dagger under Buy. Leave it there, finish the smithy lesson and descend past the mural. At the plinth check the Take prompt and the space beside the ferry fitting. Take the dagger with E, choose it with Tab, arrows and Enter, close the pack and draw with R. Turn towards the arch. Check for copper against the glove and a shorter profile than the lesson iron. Return to Halvar to check sale of the spare item.

For the audit run `pwsh -File ./Scripts/Hands/Rebuild.ps1 -Dagger` twice from the root. Two clean Blender 5.2.2 exports and UE 5.9 imports into separate Saved/Hands-* projects. As in [the lesson audit](../lesson/README.md), reloaded slot zero was /Game/Supplies/Inlay. Re-exported each with vertex colour. Comparing unordered faces including sorted position, UV and dye corners produced zero differences across repeats. Both Blender files had 632 faces each. Unreal re-export had 1,502 for HeldDagger and 1,490 for Dagger after triangulation. The decoded portrait MD5 matched at 080b19757929f24ccd24d6edca5af3d4. The shared CarveSupplies export also completed. The old collision trace setting is retained. The staged import replaces only this family. Avoid running it while an editor test holds these files open.

## Effort

Estimated active agent minutes, London time. Control and placement review 1, original leaf treatment 1.5, adapting the existing material and portrait process 0.5, shared rebuild switches including setup shared with the next family 1, lint and rework 1, repeated import checks 1. The first switch conversion failed and the first copy met an editor file lock. Repeated the imports after restoring the original collision flag. Machine waits overlap. Editor build and five trade scenarios 13:35–13:41. Export attempts, two final clean imports and audits 13:36–13:41 including shared build queue waits. Dungeon passed 13:43-13:46 including the Take prompt, equipment change and return to iron. Both Pool tracks are byte identical. Packaging and trade 13:40–13:42. A further standalone rebuild and audit matched at 13:43. Allow 2 active minutes for placement, evidence and write-up. No manual artist time recorded. £0 spent or committed. Service charges unknown.
