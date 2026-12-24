# Glove colours

24 December 2026 · [#476](https://github.com/barnabyg/fierceRPG/issues/476) · [Register](../../asset-register.md) · KIT-01

Three colours for the player’s gloves. Walnut brown is the pair the game has always had and stays the default. Iron black and moss green are new.

| ID | Name | Source of the colour | Leather |
| --- | --- | --- | --- |
| `Walnut` | Walnut brown | The painted gloves | Untouched `M_Glove` |
| `IronBlack` | Iron black | Iron salts on bark-tanned hide | Neutral charcoal, with the folds a little lighter than true black |
| `Moss` | Moss green | Weld over woad | Dull olive, darker than the foliage |

## Views

Unreal Editor Development, D3D12, HUD on. Each sheet shows walnut, black and green from the top. The 1440 sheets are halved from 2560 × 1440. The 720 sheets keep the native pixels of 1280 × 720.

| Place | 2560 × 1440 | 1280 × 720 | What to look for |
| --- | --- | --- | --- |
| Hollowmere in daylight | [Sword](Day1440.jpg) · [Shield raised](DayShield1440.jpg) | [Sword](Day720.jpg) · [Shield raised](DayShield720.jpg) | The colours part at a glance against the road |
| Camp firelight | [Sword](Camp1440.jpg) · [Shield raised](CampShield1440.jpg) | [Sword](Camp720.jpg) · [Shield raised](CampShield720.jpg) | Black is the weakest here. Its fingers stay apart but lose most of their grain. |
| Camp, away from the fire | [Sword](Shade1440.jpg) | [Sword](Shade720.jpg) | The gaps between the fingers and the lit pads |

![Walnut, black and green by the fire](Camp720.jpg)

## Use in code

[VaultGloves.h](../../../Source/HollowVault/VaultGloves.h) lists the colours in the order to offer them. Each has a permanent ID, a display name and a dye. An unknown ID gives the default. `AVaultCharacter::ApplyGloveColour` dyes both hands. The colour belongs to the hands, not the glove meshes, so it stays when the shield swaps the left glove.

To add a colour, add a row with a new ID and repeat the captures below. Never rename or reuse an ID.

## Asset record

**Brief**

- **Ownership and history.** Game-specific variant of KIT-01. This is a recolour in the family record. KIT-01 has had [one dedicated pass](../README.md) and a [review](../../art165/186/README.md).
- **Baseline.** I5, Q3, goal Q4, score 5, P2.
- **Player goal.** Recognise the chosen colour at once in the first-person view, in firelight and in daylight.
- **Fixed constraints.** Meshes, poses, brass, thread, sleeve, grain, roughness and the default gloves stay as they were.
- **Pass conditions.** The colours part at a glance at both sizes. Fingers stay separate in shade. Every weapon and the shield show the colour on both hands.
- **Colours to avoid.** Garnet and gold mark health and exhaustion in the interface. Amber and gold light mark the keeper and the moth’s ink. Bright blue marks the wisp’s shot. The keeper’s hands are pale bone.
- **Reuse.** The dye method would suit other vertex-painted leather. No second use is planned, so it stays local. No [FierceAssets](../../asset-library.md) file changed.
- **Method and rights.** Original project work derived from the existing glove material. No purchase, outside art or new licence.
- **Reference access.** Not applicable. No new design or grade is claimed.

**Trials**

| Attempt | Question | Result | Decision |
| --- | --- | --- | --- |
| 1 | Do five dyes read in daylight, fire and shade? | Black took a blue cast and lost its folds by the fire. Green was too vivid. Blue was close to the wisp’s colour. Pale buff was close to walnut by day and to the keeper’s hands. | Drop blue and buff. Revise the other two. |
| 2 | Do a lighter neutral black and a duller olive hold? | Both part from walnut in every view above. Fingers stay separate in shade. | Keep |

**Rebuild**

The dyed leather is one material, `/Game/Supplies/M_GloveDye`, with a `Dye` parameter. [dye.py](../../../Scripts/Hands/dye.py) copies `M_Glove` and dyes only the paint that has the colour ratios of leather. Brass, thread and the sleeve keep their own. From the repository root in PowerShell 7 run

```powershell
pwsh -File ./Scripts/Hands/Rebuild.ps1 -Dye
```

This needs Unreal Engine 5.9 and Blender 5.2 on PATH. It writes only `M_GloveDye.uasset`. Repeat it after [rebuilding the gloves](../../equipment.md#content-and-rights) or changing their paint, because it starts from the checked-in `M_Glove`.

**Checks**

```powershell
pwsh -File ./Scripts/Game.ps1 Test -Tests HollowVault.Gloves
pwsh -File ./Scripts/Game.ps1 Test -Tests HollowVault.Gloves -CaptureInventory
```

The first draws, guards and stows all four weapons in every colour, with and without the shield. On every visible frame it checks both gloves, and that the dye has not reached the weapon or the shield. It checks that the default still uses the original material. The second takes the views above at both sizes into `Saved/Screenshots/WindowsEditor`.

**Decision**

| Check | Result |
| --- | --- |
| Colours part at a glance | Met in the maker’s reading of the stills |
| Fingers separate in shade | Met for all three. Black by the fire is the weakest view. |
| Default unchanged | Met. The meshes and `M_Glove` have no changes. |
| Packaged build | Unverified. `/Game/Supplies` is always cooked and the character refers to the material. |
| Independent review, motion and human play | Unverified |

KIT-01 holds Q3, goal Q4. Spend £0. The character record, save and creation screen come in the second part of #476.
