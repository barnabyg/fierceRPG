# Vault entrance and hearth

[#179](https://github.com/barnabyg/fierceRPG/issues/179) · Codex · 15 December 2026 · 18:24 UTC

[Register](../../asset-register.md) FX-03 I5 Q3 → Q4 P2, SCN-04 I5 Q3 → Q4 P2, FX-01 I4 Review → Q4. Improve one entrance placement and assess the shared flame. Keep the existing warm camp design, cool stone and depth between arches. No concept redesign or purchases.

The packaged Journey control fails at Arrival. Against the legible left post, the lower right stonework merges into shadow within a metre of the player. On Return from 14.7 m the door should stay a clear exit under the successive arches. Lower and centre the existing threshold bounce, increasing power by 52%. Require block joints above a dark foot, no competing hotspot, an unbroken line to the hearth and Runa, then the mural. Hold back Pier. Preserve exposure, fog, hearth, route, collision and cues. Keep every segment under #165’s p95 budget.

## Trial and rebuild

The [runtime placement](../../../Source/HollowVault/VaultGameMode.cpp) moves one cool point from (−30, −35, 240) to (−12, 5, 160) cm in world space. Power 890 → 1350. Same 680 cm attenuation radius, tint, shadows and light count. Placement only. No mesh, UV, material, imported asset, save or control changes. No generation step. One placement gives no evidence of independent reuse.

From the repository root with [Windows, PowerShell 7 and UE 5.9](../../../README.md#play-on-windows), run

```powershell
pwsh -File ./Scripts/Game.ps1 Package -Tests HollowVault.Camp -Launch
```

Walk past the well into the barrow. Pause under the lintel. Approach the fire until stopped by the logs, watch for ten seconds, speak to Runa, walk through to the mural and return facing the stairs. Expect dark framing around the entrance, a warm hearth with rising sparks, a readable face and prompt, three clear symbols and daylight between successive arches on the way out.

## Comparison

The packaged Development control at e7c97ec and trial on 14b73dc plus this light used `pwsh -File ./Scripts/Game.ps1 Package -Tests HollowVault.Camp -JourneyPreview`. Shop-only changes separate those base commits. Journey used D3D12, RTX 3090, 2560 × 1440 Epic, 100%, TAA, fixed 60 Hz. All recorded poses match exactly. JPEGs reduced to 1520 pixels wide. The scripted Camp and Journey checks passed, including fire clearance, conversation, clue, mural prompt and ascent.

| View | Reading |
| --- | --- |
| [Arrival before](BeforeArrival.jpg) and [after](Arrival.jpg) | More of the right post’s corner and low horizontal joints read. Both bases stay darker. Retain for review. The cut stone still looks mirrored. |
| [Return before](BeforeReturn.jpg) and [after](Return.jpg) | Little change from here. Daylight framed by three layers of stone remains clear. The far left aisle is still nearly black. |
| [Arches](Arches.jpg) and reserved [Pier](Pier.jpg) | The hearth leads to the warm pier. Cool light picks out chips opposite. The side wall still drops into shadow. |
| [Runa](Runa.jpg) and [Chamber](Chamber.jpg) | Dialogue and the three symbols remain legible. Runa is easy to miss behind the table from Arrival. A deep shadow still crosses one eye in conversation. |

Keep FX-03 and SCN-04 at Q3 P2. Manual play, independent grading against comparable gameplay, blind pairs, continuous reverse movement, encounter cues and three matched timing runs remain open. A screenshot cannot establish frame cost or stability during travel.

## Hearth motion

The existing four-second Journey pan misses contact. The [Camp test](../../../Source/HollowVault/CampTest.cpp) now accepts an optional take with a longer hold. Other runs retain their timing. With FFmpeg on PATH run `pwsh -File ./Scripts/Game.ps1 Package -CaptureCast Hearth` from the root. The script rejected Hearth before this change. The [packaged result](Hearth.mp4) at 8d17886 plus this trial passed with 270 frames at 30 fps, 1280 × 720 Epic, fixed 60 Hz. The player walks from 2.02 m to 0.82 m horizontally from the centre and stays against the collision boundary.

- Reviewed the full flame sequence as a frame strip and sampled the near view. Long narrow tongues around 4 s give way to a low split flame at 6 s. No obvious short reset in that sequence. Broad white cores around 1.7 s merge into a bright patch above the logs. Provisional FX-01 Q3 P3. Keep the current effect. Inspect sparks and the core at playback speed before accepting.
- [Camp](../../../Source/HollowVault/VaultCamp.cpp) recycles individual sparks every 2.17–3.85 seconds, with vertical speeds of roughly 25–79 cm/s. The hold covers two lifetimes even at the slow end and a complete 2π-second light oscillation. These are source bounds. The [shader](../../../Scripts/Flame.ush) has no explicit short loop.
- Across frames 40–269, FFmpeg signalstats on a 66 × 70 crop at (476, 205) around Runa’s face gives mean luma 63.2–67.0, largest consecutive change 1.22 or less in eight-bit units. A gross flash would stand out here. This cannot rule out a distracting individual spark.
- The village square and smithy fires remain visible in the same Journey preview. Neither their crossed planes nor the forge coals in VaultRoutes share the entrance light. No shared flame or ember edits. Those placements still need motion review.

## Effort and decision

Approximate agent time from 18:24 UTC. FX-03 diagnosis and placement 1.5 min, scene comparison and record 1.5 min. FX-01 capture work 2 min, review and record 1.5 min. No design rework, repeat placement or human intervention. Overlapping machine time ~4 min for the first package and preview, ~6.7 min for the new take including ~3 min waiting for shared Unreal build locks. Two source checks ~0.4 min total. £0 purchases or commitments. Service costs unknown.

The first trial was held for combined review. See [register and history](../../asset-register.md#assessment-history). No claim of Q4 or independent preference.

## Restored threshold

The [blind review](../references.md#first-blind-still-review) preferred the darker control for framing Runa and the fire. Return tied. On 15 December we tested whether lowering the bounce at its original power with a small shift towards the centre could reveal the low right joint while holding both edges within four luma levels of the control. Same packaged Journey command and poses as above on c72811a with the point at (−23, −27, 178) cm, power 890. Both Camp and the Journey walk passed.

| Arrival | Low right corner | Right edge | Left edge | Runa and fire |
| --- | ---: | ---: | ---: | ---: |
| [Original](BeforeArrival.jpg) | 16.2 | 20.7 | 28.5 | 81.8 |
| [First trial](Arrival.jpg) | 25.5 | 39.7 | 39.3 | 72.8 |
| [Lower bounce](LowArrival.jpg) | 19.7 | 25.5 | 35.4 | 80.5 |

FFmpeg signalstats YAVG on the linked 1520 × 856 JPEGs. Crops in width × height at (x, y) order are 150 × 164 (1010, 546), 190 × 440 (1320, 310), 390 × 430 (10, 320) and 170 × 100 (510, 446). These are frame comparisons subject to compression and flame variation.

The fire stands out again but the broad left face brightens more than the right joint. Both edges miss the target. Restore the original (−30, −35, 240) cm at 890 and retain the Hearth capture. Accept the dark lower corner for now. Check framing and shadow detail on the walk above. Hold both Q3 grades. About three minutes active and four minutes machine time overlapping, no purchases. The first trial and Hearth clip above document the earlier build.
