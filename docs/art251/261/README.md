# VLT-16B · Treasury Sun Seat · [#261](https://github.com/barnabyg/fierceRPG/issues/261)

17 December 2026 · Codex · [VLT-16 and SCN-05](../../asset-register.md) · I4 · ? → target Q4. Maker clock starts with the brief. One design shared by Deep and the focused treasury.

## Before carving

The [earlier close view](../../art165/187/Namesake.jpg) draws my eye to the cyan teeth around the crown. The much smaller white pickup shares the same silhouette. The [gate turn](../../art165/189/Namesake.mp4) sampled at 1 s intervals shows the spike tips glinting, then a second glowing diamond below the cap after collection. The bronze panel actually hangs clear of the plinth. The low rays pass through the slab and there is no visible foot under the stone wheel.

Give the wheel two pinned shoes, leave a dark field behind the Namesake and fit its foot to a visible empty socket. Keep the existing light, open centre, stepped footprint, collision settings, gate sightline, interaction, portrait and relic. Hold back the view along the slab from the gate side after collection for combined review. Check the closed gate prompt, aisle approach, pickup and empty turn with hands and HUD.

Use the [Met study of Hispanic silver](https://resources.metmuseum.org/resources/metpublications/pdf/New_Identities_of_Some_Old_Hispanic_Silver_The_Metropolitan_Museum_Journal_v_29_1994.pdf#page=11) for alternating rays and pinned base mounts. Follow the [small object contrast study](../../art165/references.md) in Skyrim’s Riverwood Trader for silhouettes in recesses and the Kingdom Come forge for restrained metal highlights. The latter looks down and neither still tests a moving pickup. Reference only. Adapt project geometry and finishes. A decal could mask the glare but could not support the wheel in profile. No copied artwork, paid assets or generated studies.

Fresh f79e213 Deep control (Epic 2560 × 1440). In Altar the cyan band and gate dominate. In Crown the lower teeth touch the relic outline, several tips enter the slab and the wall cuts the rightmost rays short. Assess Q2 provisional. Shorten the wings toward both walls and concentrate the longest rays above the opening. Test for a legible silhouette without overshooting the stone. Recheck against the moving control.

At two samples per second in the Altar and Crown approach films the pickup merges into the band from the aisle and separates only on the turn. Baseline art f79e213 with the c85c018 capture route.

## Trial 1 · pinned shoes

Carry the ring on two iron forks, with bronze pin surrounds and splayed stone shoulders below the slab. Use short wings and a high fan of iron lances with narrow bronze spines. Replace the suspended luminous diamond with a bronze inset backed against the shaft. Four stops outline the 19 × 9.5 cm relic foot when empty. Leave all emission on the pickup within this assembly. Other makers can use the same sequence of a bearing surface, a dark outline and a small fastening. Judge the silhouette before adding wear.

## Reproduction

From the repository root with PowerShell 7, Blender 5.2.2 on PATH and UE 5.9 installed, use the shared batch command.

```powershell
pwsh -File Scripts/RebuildLandmarks.ps1 -Name SunSeat
```

The maker ran its [isolated scenery steps](../../../Scripts/Scenery.ps1) directly twice. [CarveTreasury](../../../Scripts/CarveTreasury.py) takes the temporary Saved path after `--`. [ImportSupplies](../../../Scripts/ImportSupplies.py) takes `-SunSeatAssets`. Keep only /Game/Supplies/SunSeat. Use the [existing granite texture and project metals](../../architecture.md#source-and-rights) unchanged. No new rights required. VaultCuts seed 347, 215 cm projection. Restoring the random sequence after the seat preserves the standard. Keep the ring at local x 47 and z 169 cm, inner radius 48, outer 67. Longer side rays risk the wall. Pivot at floor under pickup, facing −X. [Placement](../../../Source/HollowVault/VaultDeparture.cpp) at entrance +875, −148, yaw −62°, pickup contact z 106.5 cm.

Reopened FBXs in Blender. SHA-256 prefixes of Python repr of sorted triangles by material and sorted corners, first positions only then positions with UV. Raw face order varied even on the unedited staging trial.

| Export | Triangles | Geometry | With UV |
| --- | ---: | --- | --- |
| Original seat | 13,740 | c3f0c2cd2af2df22 | 862e0fc71d606331 |
| Both seat trials | 13,188 | 2ae43c174c714d2b | f4df0b5bb6115179 |
| Namesake throughout | 11,940 | 7b8198f1ff4a9514 | f30f6c43e97ccd7d |
| Standard throughout | 3,940 | abb9cb4195179bd0 | e61097617b15dbb7 |

Both Unreal imports report bounds (−25.2, −74.36, 0) to (61.2, 74.36, 273.29) cm. Retain Granite, Bronze and Iron, drop Ice. No sibling or portrait package touched. Both use complex collision, so contact follows the revised profile. Binary hashes differ (fcc256ce and 45f9a0b2). Import paths differ, remaining binary variation unresolved. Check wall clearance and movement beside the narrower wings in play.

## Decision pending

From the root with [Windows prerequisites](../../../README.md#play-on-windows), build and launch the focused treasury.

```powershell
pwsh -File ./Scripts/Game.ps1 Package -Tests HollowVault.Treasury -TreasuryRoom -Launch
```

Walk the aisle, try E at the gate and expect a missing relic prompt. Turn left and look for one luminous centre on the altar. Press E twice, check Tab for a single Namesake with its original portrait, then Esc. Inspect the empty socket and both feet. Open the gate with E and cross to Hollowmere.

Estimated direct agent time 7 min including reproduction 1 and placement review 1, no rework or human play. Machine time about 1 min overlapping. Shared capture, independent comparison, human play, timing, clean package and retained grade belong to #251. No reuse beyond these two placements proposed. £0 spent or committed, service cost unknown.
