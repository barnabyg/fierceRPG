# Container review · 17 December 2026

[#316](https://github.com/barnabyg/fierceRPG/issues/316) · [Register](../../asset-register.md) · [Trial and recovery](../316-fix/README.md)

**No Q4 award.** Keep the [Containers v0.2.2](https://github.com/barnabyg/fierceAssets/releases/tag/v0.2.2)
trial at `9b10e3a8f05990d77ebd77333a8fdfdd1647bf94`. The game selects Chestnut,
Oak and Coffer. Beacon uses Chestnut. Depot uses Chestnut, Coffer and Freight.
Open has showroom evidence only. The fourth game cask pass corrected an underside
reflection. Keep both game placements at provisional Q3. The crate improved
from Q2 with clearer side boards. All five library designs remain in trial. See [rights](../303/README.md#input-rights-and-transfer),
[wagon construction](../313/README.md) and [lamp support](../314/README.md).

## What the evidence covers

Use the [cooperage and slatted crate references](../../art264/265/References.md)
to test how hoops restrain staves, how heads seat and how boards meet the ends.
The [professional stills](../../art165/references.md) set narrower checks.
Compare roadside separation in Medieval Dynasty, bright iron against timber
in Kingdom Come Deliverance II and stock in dim corners in Skyrim. Differences
in subject, light and camera limit those comparisons. Equivalent professional
gameplay in motion and independent uninterrupted normal-speed playback
remain open. Neither consecutive frames nor a working video file establishes
how a moving highlight reads at speed.

Two independent graders received the selected evidence before the blind comparisons.
Each showroom set had neutral, day, fire and shade, near and far, a view from below
and an orbit including high and reverse angles. Five sheets of 60 consecutive
frames cover each 10 s orbit. The prior low case beside Freight is context only.
The clean examples supply stills, with no matched approach or return. Use
the [library catalogue](https://github.com/barnabyg/fierceAssets/tree/7715410ea065591349a0bab7e06cef228b379712/catalogue)
for studio previews and orbits. Check the revision before comparison.
Some previews predate the finish changes. Recreate the shots from tagged releases.

| Set | Static trial use | Studio / near camera radius | Source |
| --- | --- | --- | --- |
| A Chestnut | Short closed cargo on the wagon and in dry stores | 1.68 / 1.31 m | #315 then #316 |
| B Oak | Taller closed wagon load | 1.93 / 1.50 m | #309 |
| C Open | Empty dry goods bin, visible floor | 1.32 / 1.03 m | #309 |
| D Coffer | Low stores with lantern on the 30 cm bearing surface | 1.30 / 1.01 m | #315 |
| E Freight | Braced depot case | 2.15 / 1.68 m to pair centre | #310 |

These are sampled views at unit scale. For Freight the two centres are 1.10 m
apart. See the [camera calculation](https://github.com/barnabyg/fierceAssets/blob/v0.2.2/showroom/Source/Studio/InspectionMode.cpp).
No continuous distance range, loaded bin, opening lid, moving cargo, stacked
load or alternate seed is certified.

## Selected game captures

Each link opens a complete two-second take from the final reapplication in
[#316](../316-fix/README.md#matched-views). Each preview pairs frames 0 and 59.
Same [control settings](../303/README.md), 1280 × 720 at 30 fps, fixed
60 Hz simulation, 90° FOV, exposure bias −1.7, motion blur off. Views 3 and 6
were held back. The scripted paths do not establish free movement or fast turns.

| Take | What to isolate | Endpoints |
| --- | --- | --- |
| [1 WagonRun](WagonRun.mp4) | Tall Oak on left, short Chestnut on right. Rail obscures deck contact. | ![Wagon approach](WagonRun.jpg) |
| [2 WagonWheel](WagonWheel.mp4) | Score visible cargo only. The wheel takes over. | ![Pan down](WagonWheel.jpg) |
| [3 WagonBack](WagonBack.mp4) | Near Oak masks Chestnut. Look at the exposed hoop against the end rail. | ![Wagon return](WagonBack.jpg) |
| [4 Stores](Stores.mp4) | Check separation from the floor past the bucket. | ![Camp approach](Stores.jpg) |
| [5 CrateLight](CrateLight.mp4) | Check lid grain, latch and lamp seating. | ![Lamp](CrateLight.jpg) |
| [6 StoresBack](StoresBack.mp4) | Track the end wall as the lamp shadow crosses it. | ![Camp return](StoresBack.jpg) |

## Independent grades for 0.2.1

Both reviewers gave **Q3** to each design and to both game placements
at normal distance, near and through the visible sequences. Both inspected
25 orbit sheets and six game sheets, including reduced views. Neither
reported an obvious pop. Fine shimmer, frame pacing and clean consumer
motion remain ungraded.

| Subject | Reviewer 1 · first focus, use, strongest and weakest | Reviewer 2 · first focus, use, strongest and weakest |
| --- | --- | --- |
| A | Warm belly and dark hoops, sealed liquid cargo. Head and bung fit. Grain streaks and rim facets show near, lower bands vanish in shade. | Warm staves and bright hoops, liquid cask. Seated head and laps. Soft coarse grain and a white reflection from below. |
| B | Pale tall body, bulk liquid transport. Strongest wagon silhouette. Uniform vertical marks and regular bands look mechanical near. | Tall pale head, bulk liquids. Cooler wood separates the pair. Speckles compete with seams and shade hides low bands. |
| C | Bright rim, empty tub. Best standalone design from overhead. Repeated grain and bright floor against dark walls. | Bright opening, empty tub. Strongest depth and planks overhead. Small steps and hairlines below. |
| D | Rope grip and boards, portable supplies. Clear straps and lid. Grip attachment uncertain, latch merges with shadow. | Rope loop and pale lid, portable supplies. Grip and straps convincing. Soft cord and thin hook lost in firelight and overhead. |
| E | Pale lid and rope end, reinforced case. Distinct diagonals on long face but their gap weakens the construction. End and lid resemble D. | V braces, reinforced cargo case. Best in Depot, indistinct end and top. |
| Wagon | Wheel and rails before cargo. Best separation in 2. No obvious restraint, seating concealed and A hidden in 3. | Wheel in 1–2, tall cask first in 3. Best at start of 2. Pan loses load, rail hides contact, B grain coarse on return. |
| Camp | Fire then lamp, supplies and stand. Clearest lid and catch in 5. Hard rectangular shadow and lost rope end in 6. | Fire in 4 and 6, lamp in 5. Best front in 5, bucket and shadow obscure details. Lamp dominates return. |

Beacon and Depot show bright metal against black. They offer limited evidence
of support. The liquid readings describe appearance only. The
[barrel recipe](https://github.com/barnabyg/fierceAssets/blob/v0.2.2/source/Barrel.py)
uses seven bevelled floor boards and up to 3.8 mm of Open rim variation.
Those details explain visible seams and unevenness. Watertightness is untested.
The [Freight diagonals](https://github.com/barnabyg/fierceAssets/blob/v0.2.2/source/Crate.py)
leave clearance for the cord. The shared end hides that distinction. For
another pass, test a clearer brace termination and grip attachment from the
side and below. Keep the latch clearance and lamp bearing surface fixed.

## Blind comparisons for 0.2.1

Two fresh judges saw randomly assigned L and R folders per pair after both
absolute reviews. Both used stills and scaled consecutive sheets. They
agreed on every pick. T denotes equivalent visible evidence, I insufficient
visibility. In the wagon rows the first vote is Chestnut and the second Oak.

| Pair | 0.2.1 side | Judge 1 | Judge 2 | What decided it |
| --- | --- | --- | --- | --- |
| 1 WagonRun | L | L/L | L/L | Curved bands and continuous staves, clearer warm short cask |
| 2 WagonWheel | R | R/R | R/R | Less faceted iron and clearer cargo before the pan |
| 3 WagonBack | L | I/L | I/L | Fewer apparent knobs between bands, short cask hidden |
| 4 Stores | R | R | R | Side planks and floor corner separate |
| 5 CrateLight | R | R | R | Lid boards, latch, framing and side visible, cool shade |
| 6 StoresBack | R | R | R | Oblique trim and slats survive the turn |
| 7 WagonRun | R | R/T | R/T | Warmer cask breaks repetition |
| 8 WagonWheel | R | R/T | R/T | Colour holds on the shaded approach |
| 9 WagonBack | L | I/T | I/T | Only a sliver of Chestnut |
| 10 Stores | R | R | R | Subdued lid with less repeated grain |
| 11 CrateLight | R | R | R | More natural falloff across the boards |
| 12 StoresBack | L | T | T | Lamp dominates, lid change too slight to prefer |
| 13 Studio Chestnut | L | R | R | Prior wood looks more matte under the rim light |

Pairs 1–6 compare the [original](../303/README.md) with 0.2.1.
Pairs 7–12 compare the [pinned run](../315/README.md) of 0.2.0 with the
same 0.2.1 takes. Lamp seating was equivalent. The version change left the
side and support visually equivalent. The only isolated comparison available
at matching camera positions was Chestnut. The two cases in E have different
framing from D. Open and Freight have no game original. No preference assigned
to those unmatched cases.

The library Git content at `bbb9480` (#309) gains only crate assets through
0.2.0 (`c460529`). From `8309200` (#310) to 0.2.1, only Chestnut and Coffer
change in plugin content. This supports reuse of the earlier Oak, Open and
Freight captures.

## Reproducing the isolated loss

The broad white strip appears on wood between the hoops, most clearly when
looking up from below. The two initial images in pair 13 had different
native resolutions. We reduced the 1440p view to the 720p display size of
the earlier capture. To isolate the finish from resolution, we then built
a fresh studio from the 0.2.0 tag and compared it with #315 at native
2560 × 1440. Both used the same showroom code. From each tag's root run

```powershell
python -m showroom chestnut --capture
```

In the printed capture folder, test the same spot between bands in FFmpeg.

```powershell
ffmpeg -v error -i base.png -vf "crop=70:100:1245:330,signalstats,metadata=print:file=-" -f null - | Select-String 'YAVG'
```

The mean luma rose from **61.473 to 168.536**. The stripe persisted at
matched resolution. The [recipe difference](https://github.com/barnabyg/fierceAssets/compare/v0.2.0...v0.2.1)
changes Chestnut tint and UV cuts. The same UVs sample timber colour,
normals and roughness. The material and maps were unchanged. The [correction](../316-fix/README.md)
restored the earlier UVs with the warmer palette. In 0.2.2 the stripe
disappeared and the same sample measured **52.141**. Both the upgrade and
reapply matched the new cooked inventory. Rollback matched 0.2.1.

## Independent recheck of 0.2.2

Two fresh reviewers inspected corrected Chestnut and the wagon before new
blind comparisons. Both noticed the short reddish cask first and inferred
sealed cargo. Daylight and the elevated orbit showed bowed staves, riveted
bands, a fitted head and bung. The base appeared closed. Close grain looked
soft and the bottom hoops receded in shade and firelight.

Both found the strongest stable profile on approach in 1. View 2 dropped
to the wheel and Oak hid Chestnut in 3. Rails obscured the seat and no
restraint was apparent. Beacon and Depot showed clear silhouettes.
Reviewer 1 gave Chestnut and the wagon provisional Q3, citing a regular
rim and mottled grain. Reviewer 2 gave Q4 for visible gameplay. Retain
**provisional Q3** for both. The stronger daylight view leaves the shadow
and close grain limitations unresolved. Both used reduced consecutive
sheets. Neither supplied the missing normal-speed review.

### Fresh blind votes on corrected Chestnut

A new pair of judges saw independently randomised comparisons after the
recheck. Both used stills and consecutive sheets. Pair numbers below refer
only to this second round. Both studio comparisons used native 2560 � 1440
views. In 2, 8 and 16 the wheel-only interval was excluded.

| Pair | Other version | 0.2.2 side | Judge 1 | Judge 2 | Observation |
| --- | --- | --- | --- | --- | --- |
| 1 WagonRun | Original | L | L | L | Smooth hoops, fewer distracting protrusions |
| 2 WagonWheel | Original | L | L | L | Even curved highlights |
| 3 WagonBack | Original | L | I | I | Cask hidden |
| 7 WagonRun | 0.2.0 | R | T | T | Different hues equally plausible |
| 8 WagonWheel | 0.2.0 | L | T | T | Neither finish leads |
| 9 WagonBack | 0.2.0 | L | I | I | Cask hidden |
| 13 Studio | 0.2.0 | R | T | T | Credible grain and fitted hoops on both |
| 14 Studio | 0.2.1 | L | L | L | Matte timber replaces the glossy stripe from below |
| 15 WagonRun | 0.2.1 | L | L | L | Clearer boundaries and subdued sheen near |
| 16 WagonWheel | 0.2.1 | R | T | T | Equivalent while visible |
| 17 WagonBack | 0.2.1 | L | I | I | Cask hidden |

Both judges preferred the correction in four comparisons, tied four and
could not judge three. Neither preferred the older versions. The earlier
preference for warmer wood over 0.2.0 did not repeat. Retain 0.2.2 for the
resolved underside glare and visible wagon improvement over the original.
The [final cook](../316-fix/README.md#results) confirms that the other game
objects remained unchanged, so the prior Oak and camp assessments stand.

## Checking the lid and the shadow

The clearest change at camp predates the finish upgrade. These are mean
8-bit RGB samples from the uncompressed frame 59 PNGs, in x, y, width,
height from the top left. Compare each surface with the ground directly
below in the image. The samples describe these pixels only.

| Crop | Original #303 | Pinned 0.2.0 | Final 0.2.2 |
| --- | --- | --- | --- |
| CrateLight face 505,534,40,20 | 30.9,14.0,6.2 | 44.2,42.0,39.8 | 44.1,42.0,39.8 |
| Floor 505,578,40,20 | 27.9,22.3,20.0 | 27.6,22.2,19.9 | 27.5,22.2,19.9 |
| Lid 475,411,94,68 | 216.1,100.1,30.2 | 207.9,135.7,73.5 | 205.3,129.8,66.9 |
| StoresBack grip area 764,518,36,16 | 17.4,4.4,1.5 | 20.2,7.5,3.7 | 20.1,7.5,3.7 |
| Shadow 764,558,36,16 | 10.7,2.8,1.4 | 10.5,2.8,1.3 | 10.4,2.8,1.3 |

The front now stands clear of the floor. The return still puts a dark grip
against nearly black shadow. The small change to lid grain leaves both
findings intact. The [rehearsal](../315/README.md#matched-views) shows
the lid and Chestnut changes reversing on rollback and returning on reapply.
Oak serves as the unchanged neighbour across the version switch.

## Recheck

From the game root with [Windows build prerequisites](../../../README.md),
PowerShell 7 and Unreal 5.9, run

```powershell
pwsh -File ./Scripts/Game.ps1 Package -Tests HollowVault.Wagon -Launch
```

Approach the wagon and turn back at the wheel. Expect two distinct profiles
and continuous bands. [Reach camp](../../camp.md#hollowmere-and-the-barrow),
pass the pail and turn beside Runa. Look for a seated lantern and a visible
side above the floor in shade. After exit, reproduce the cameras with FFmpeg
on PATH and `pwsh -File ./Scripts/ReviewWayside.ps1 -Group All`.

From the private library v0.2.2 root with [studio prerequisites](https://github.com/barnabyg/fierceAssets/blob/v0.2.2/showroom/README.md),
run

```powershell
python -m showroom chestnut oak open coffer freight
```

Use 1–4 to change light, O to orbit, B to look under the bases and F to fly.
Inspect board ends, rivets, shadow contact and the inside of the empty bin.
For the recorded framing launch each ID alone except `coffer freight` together.
Play the linked takes and studio orbits end to end at 1×. Record shimmer,
texture transitions, any visible gaps and the matched professional comparison
before reconsidering Q4. Free play and owner sign-off remain outstanding.
