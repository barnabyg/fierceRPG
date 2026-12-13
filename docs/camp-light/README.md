# Light in Runa’s camp

Follow the [Windows prerequisites](../../README.md#play-on-windows) with PowerShell 7 and UE 5.9. From the project root run

```powershell
pwsh -File ./Scripts/Game.ps1 Package -Tests HollowVault.Route -Launch
```

Follow [Bryn’s lesson](../camp.md#hollowmere-and-the-barrow) through the sun arch. Pause at the foot of the stairs, step right towards the chipped pier and look across the fire. Expect the projecting blocks and the stones beneath them to remain distinct. The flame and blue shaft should still draw the eye. Talk to Runa, open the oak gate and look back through the two arches. Continue to the mural. Look for the bright marks above the seal and match **pine, sun, waves** to lift it.

## Packaged views

The [rib comparison](../camp-ribs/README.md) supplies the original lighting. Both sets use the [journey settings](../journey-review/README.md) at 2560 × 1440 on Epic. Compare the clear frames after a one-second hold. The flames and particles can move.

| View | Original | Revised |
| --- | --- | --- |
| Foot of the stairs | [Arrival](../camp-ribs/AfterArrival.jpg) | [Arrival](Arrival.jpg) |
| Right aisle | [Arches](../camp-ribs/AfterArches.jpg) | [Arches](Arches.jpg) |
| Pier base | [Pier](../camp-ribs/AfterPier.jpg) | [Pier](Pier.jpg) |
| From the gate | [Return](../camp-ribs/AfterReturn.jpg) | [Return](Return.jpg) |

[Greyscale comparison](Greyscale.jpg) shows the original on the left at each stop. The passage still crops the closest stonework. Through the opening the dark arch around the sun separates the gate from the lighter rib. The biggest difference appears in the side views. You can trace the raised diamond on the near pier and see the courses beneath its bronze band. The next pier sits against a darker strip of wall. On the return both piers on the left catch light below the shaft, with the stair opening still visible beyond the two arcs.

Two grazing lights replace the evenly spaced pools along the right aisle. The farther one scatters in the existing fog. Low diffuse fill reduces contrast at the feet of the piers while two weaker lights preserve wall detail. The new fill casts no shadows. Hard shadows remain on the outer wall. The fire, overhead shaft and global fog settings stay unchanged.

The Windows development package used d441c47 plus this lighting change. The [18 poses](Poses.txt) match all 16 stage 0 records and add Pier and Return. Both packaged routes passed, including opening the seal. The preview reached [Runa](Runa.jpg), crossed the gate, reached the Waves prompt and returned to the square. The route past the fire stays visible and the amber marks stand out against the [mural](Chamber.jpg). Use the combined pilot review for motion and timing. This fixed-step capture cannot establish frame times.
