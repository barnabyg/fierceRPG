# Camp integration · #283

17 December 2026 · [Batch #264](https://github.com/barnabyg/fierceRPG/issues/264) · [Locked originals](../265/Originals.md) · [Reference set](../265/References.md)

## Playable checks

Camp1 tested the content in f09ba2c after the road and market imports. Packaged Windows [RouteChapel and RouteDirect](../../../Source/HollowVault/PuzzleTest.cpp) passed at 13:40:32 and 13:40:39 UTC. Both scripts descend, speak to Runa, collect supplies and pass the seal. This covers prompted interaction, tonic collection and onward movement on scripted paths. Journal pickup and reading require a separate check. The matched eye-height cameras bypass collision. Human free play and deliberate attempts to target through or squeeze between props remain open.

Use the [single preparation and launch command with prerequisites and controls](../265/README.md#repeat-the-controls) from the repository root.

1. Circle the square fire, looking low across the fuel, then reverse past the loose bucket. Watch a full swing of the separate well pail. Check the bench, both counters, slope, arch and descent lights for steady frames and clear passage. Look back at both hanging lamps for changes in brightness.
2. [Learn smithing, forge the sword and open the arch](../../camp.md#hollowmere-and-the-barrow). At camp, circle the fire both ways. Turn quickly from the crate towards Runa, aim away and back, and speak to her about the mural. Expect the talk prompt only when aimed at her within reach. Try E against the bucket and crate. Expect no new interactions. Take the Field journal and Rowan tonic from the table and check the pack with Tab.
3. Walk along both rubble edges, double back and follow the light onward. Expect the same stopping distances and unobstructed route. Check the Tollhouse and Armoury lamps from both directions for stable wire, glow and support.

## Shared outputs and risks

The [rebuild](../../../Scripts/RebuildCampProps.ps1) stages seven meshes, five scan finishes and the pane material. These are the thirteen changed packages in f09ba2c. [ShapeCamp](../../../Scripts/ShapeCamp.py) applies each hook after centring at the floor and scaling in metres. [ImportCampProps](../../../Scripts/ImportCampProps.py) multiplies colour into diffuse or pane emission. Fuel, flame animation, textures, lights, collision guards, visibility logic and placement code are unchanged. Compare surfaces and contact again after the final clean import. Package size alone cannot verify reproduction.

- [Hearth](../278/README.md) sits flush in the square and 5 cm down at camp. Check the extended outer feet for stretching and the inner shoulders for fuel overlap.
- [Lantern](../279/README.md) sits at both camp approaches and on the [crate](../280/README.md). The new lid bears at 30 cm, matching the lamp origin. Check the battens against the foot. Include [village placements](../../../Source/HollowVault/VaultVillageArt.cpp) and [both Deep rooms](../../../Source/HollowVault/VaultRoutes.cpp). The [hanging lamps](../277/Corrections.md) use separate geometry but share M_LanternGlass via LanternPane. Recheck that finish if either lamp changes.
- [Bucket](../281/README.md) uses full scale at camp and 87% by the well. Check clearance of the leaning grip beside the crate. WellBucket is a separate moving mesh.
- [Rubble](../282/README.md) cycles through three variants in four groups of 33 at [camp](../../../Source/HollowVault/VaultCamp.cpp). Check dark feet for floating chips and the space between the lamps for false obstacles. Large village outcrops reuse Rubble0 and Rubble2. Check them separately for repetition or stretch.

## First review · Camp1

Compared Before and Camp1 under Saved/Checks/Batch264. All 1,440 camera lines matched in order across 24 takes at 1280 × 720, Epic, TAA and 100% scale. Two reviewers graded the candidates before two fresh judges compared anonymous pairs. Each vote covers the approach, close view and reduced sheet of 60 consecutive frames together. These are sampled observations. Uninterrupted real-time viewing remains unverified. The grades below are provisional. Neither Q4 target is established.

The judges chose the complete picture. Each pair below gives their choices in order, with N for the new scene, O for the original and = for no preference. Counts are new / original / tied votes on the listed shots. Overlapping shots cannot be added across designs.

| Design | Original → reviewers · goal | Shots and scene votes | Scene vote count |
|---|---|---|---|
| VLT-04A | Q3 → Q3, Q3 · Q4 | SquareRing NO, SquareBack NO, Ring NO, RingBack NO | 4 / 4 / 0 |
| VLT-04B | Q3 → Q3, Q3 · Q4 | BenchLight OO, WaresLight NN, GreensLight NN, GateNorth NN, GateSouth NN, Landing NN, StepsLight NN, Bank =N, CrateLight NN, StoresBack NN, EntryLight NN, ExitLight NN, TollLight NN, ArmouryLight NN | 25 / 2 / 1 |
| VLT-04C | Q3 → Q2, Q2 · Q3 | Stores NN, StoresBack NN, CrateLight NN | 6 / 0 / 0 |
| VLT-04D | Q3 → Q3, Q3 · Q3 | LoosePail NN, Stores NN, StoresBack NN | 6 / 0 / 0 |
| VLT-04E | Q3 → Q2, Q2 · Q3 | Moss ==, MossBack ==, Edge NN, FarEdge ==, Bank =N | 3 / 0 / 7 |

Across the 24 distinct shots there were 35 new, 6 original and 7 tied votes. Back shots were withheld from makers. Bank mainly shows the village outcrop. LoosePail provides additional well context. Stores and StoresBack each won both votes for the new scene. Those results cannot establish separate preferences for the crate and bucket.

### Decisions for the next build

- **Revise hearth.** Flames lead at both fires. The ring contains the fuel, but SquareRingNear loses the dark front stones and RingBack shows pronounced petal-shaped shadows on the floor. The lower original profile kept the fuel clearer for one judge. Retest both directions at both fires.
- **Carry lantern forward at Q3 provisional.** The diamond guards separate the light source from its frame on counters and in the Tollhouse. Outdoor glass still looks solid orange and the Armoury wall washes out the bright side. Both judges chose the original BenchLight scene. The votes alone cannot distinguish reactions to the lantern from reactions to the pale trial seat. The seat and market neighbours changed after Camp1 in abeb3cb. Check again with those supports. Landing passes through the gate and EntryLight through masonry, leaving only partial views of the route cues. Neither shot proves an unobstructed walk.
- **Revise crate.** The bright lamp draws attention first. Its foot appears seated, but the lit lid over black sides reads as a stand. Shared wins do not resolve the Q2 assessments. Raise side contrast and recheck Stores, StoresBack and CrateLight with the bucket in place.
- **Carry bucket forward at Q3 provisional.** The opening and grip read as a carrying vessel beside the crate. The well draws attention first in LoosePail and the bail still merges into shade. Recheck the contrast at both scales following the crate and well changes.
- **Revise rubble.** The pillar and route lights dominate. Chips merge into paving in Moss and MossBack. Edge favours the changed scene but gives little evidence of a better rock. Bank shows an overhanging mass in both versions. Recheck floor contact, natural variation and slope silhouettes against the controls.

Camp1 required one capture pass with no pose retries. No merge conflicts or purchases during this review. Estimated active integration review time 5 minutes excluding the independent readers, package and capture waits. Three corrections requested before final comparison. Record repeat captures, decisions and rework separately. Journal reading awaits HollowVault.Retry. Combined clean reproduction, ordinary walks, performance and owner decisions on gaps remain open.

## Final camp review

At 25167ab the hearth rim sits lower than in Camp1, the soot is softer, the crate sides are lighter and the moss has more contrast. Two independent AI graders assessed the references and [final captures](../284/README.md) before two fresh judges saw anonymous pairs in opposite orders. Both sets used 24 sheets of consecutive frames, plus stills. No uninterrupted playback. All grades are provisional.

These are **feature votes** on the focal views. N = revision, O = control, = means no preference. A pair gives the judges in order. Count a shot for multiple features only when separately judged. Keep the first trial's scene votes separate.

| Design | Grades | Votes | N / O / tie |
|---|---|---|---|
| Hearth | Q3 / Q3 | SquareRing ON, SquareBack ON, Ring NN, RingBack NN | 6 / 2 / 0 |
| Lantern | Q3 / Q3 | BenchLight NN, WaresLight NN, GreensLight NN, GateNorth NN, GateSouth NN, Landing NN, StepsLight NN, Bank NN, CrateLight NN, StoresBack NN, EntryLight NN, ExitLight NN, TollLight NN, ArmouryLight NN | 28 / 0 / 0 |
| Crate | Q3 / Q2 | Stores NN, StoresBack NN, CrateLight NN | 6 / 0 / 0 |
| Bucket | Q3 / Q3 | LoosePail NN, Stores NN, StoresBack NN | 6 / 0 / 0 |
| Rubble | Q2 / Q2 | Moss NN, MossBack NN, Edge ==, FarEdge NO, Bank NN for the outcrop | 7 / 1 / 2 |

The two judges gave the 24 whole shots 45 revised votes, two original votes and a tie. See the feature results above for decisions. In FarEdge the second judge preferred the original paving fragments while tying the overall scene. Edge improved as a scene because of the lamp and supplies. In Bank the vote on smaller loose chips alone was N=. Neither judge regarded the prominent outcrop as well supported.

- The flame draws attention first. Both liked the camp stones contacting the floor. At the square one consistently preferred the low original edge against paving and one the added separation. Retain the indoor gain with the outdoor split recorded. The fire still looks flat from the side.
- The portable light reads as a cage at the steps and supplies. Guards help even with Armoury glare. Counter support remains precarious and daylight glass reads as solid. Landing and EntryLight still pass through geometry.
- The lamp leads the eye at the crate. The end battens and lid now read from the front but StoresBack loses the shadowed side. One reader still saw a lamp stand. Keep Q2.
- The open mouth and handle indicate a bucket even in the reverse view. Confidence at LoosePail is lower because the well rope draws focus and the bail merges into shadow.
- The pillar leads at Moss. Both judges could distinguish chips more easily there, while one found the green conspicuous on dry paving in FarEdge. At Bank both preferred the new contour but the large blurred overhang remains. Keep Q2.
