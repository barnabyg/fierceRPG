# Burial bell and encounter light

[Assessment history](../../asset-register.md#assessment-history)

[#185](https://github.com/barnabyg/fierceRPG/issues/185) · 15 December 2026. VLT-15 and FX-04, importance 3, target Q4. The [rope](../177/StoneRope.jpg) crops the bell above its bright lip. At the guarded pull, preserve access, the teal figure and the pulse on the floor. Look up during the peal, compare the wisp crossing and reserve the return. Keep the integrated Deep budget of 16.67 ms p95 per segment.

## Test target

At the vestibule, about 13 m from the bell, the shoulder of the right pier should stay quieter than the Warden’s teal helmet and the bronze rim. At [4 m](../177/StoneRope.jpg), the white patch inside the mouth obscures the metal and the grip reads as a tube. At roughly 1.5 m, look for a real connection between the rope, clapper and yoke. The lit bridge sign must still guide the reverse turn without the [bright spot](../177/StoneReturn.jpg) on the closed door.

Preserve the original [bell profile, twelve studs, shelf and collar designs](../../../Scripts/CarveBelfry.py). Compare the value separation in dark pigeonholes with [Riverwood Trader](../references.md) and the smaller metal highlights with the smithy on the same page. The lighting and cameras differ. The [Kagrumez chamber](https://en.m.uesp.net/wiki/Skyrim%3AThe_Kagrumez_Gauntlet) is a closer lead for separating brass fittings from the stone supports. Direct inspection of that image was unavailable. No imported reference pixels or new concept needed.

## Route and evidence

Use [the Windows prerequisites](../../../README.md#play-on-windows). From the repository root in PowerShell 7 run

```powershell
pwsh -File ./Scripts/Game.ps1 Package -Tests HollowVault.Belfry -Launch
```

Take the root shrine route to the bridge and watch the wisp advance against the darker span. In the Tollhouse check the receipt slots behind Mara and the slack rope. Learn Edda’s rite, recover the roll and enter the Mourning Belfry. Check the Warden’s eyes between the brass bands on the piers and shelter behind one support when the floor lights up. Approach the pull, defeat the Warden and use the prompt. Look up immediately. Watch the clapper connection for thirteen strokes, turn toward the lit stair sign and descend to the ferry stone. Check the restored rope beside Mara too.

The [Belfry](../../../Source/HollowVault/BelfryTest.cpp) and [chapel route](../../../Source/HollowVault/PuzzleTest.cpp) tests use the existing [take recorder](../../../Source/HollowVault/VaultTake.h). To reproduce the clips after packaging with the game closed, use fresh GUIDs. The game writes one PNG per two fixed ticks into each GUID folder under `Saved/Package/Windows/HollowVault/Saved/Screenshots/Windows/Cast`. Play at 30 fps. Capture is separate from timed runs.

```powershell
$root = $PWD.Path
$logs = "$root/Saved/Checks"
. ./Scripts/Checks.ps1
. ./Scripts/ReviewVault.ps1 -FunctionsOnly
$display = @('-windowed', '-ForceRes', '-ResX=1280', '-ResY=720', '-d3d12', '-NoVSync')
$fixed = @('-UseFixedTimeStep', '-FPS=60', '-nosound')
$gpu = Enter-GpuReview
try {
    Invoke-Walk Peal RelicBelfry ($fixed + @("-CastWarden=$([guid]::NewGuid())", "-CastBellPeal=$([guid]::NewGuid())"))
    Invoke-Walk Span RouteChapel ($fixed + "-CastBridgeWisp=$([guid]::NewGuid())")
}
finally { $gpu.Dispose() }
```


## Build record

**Control.** Windows Development from dad9d62 plus the two capture hooks. [Pull and peal](BeforeBellPeal.mp4) at 1.59 m horizontal distance shows a disconnected cord and a bright flat plate that switches angle every 0.9 s. The game accepts the rite. The new camera test then checked the post-rite prompt too soon after looking down. Added 0.25 s for the HUD to refresh after the four-second take. The control clip completed before the failed assertion. [Warden](BeforeWarden.mp4) shows a strong floor ring and bright stair reflection.

**VLT-15, I3 Q2 P2.** In [CarveBelfry](../../../Scripts/CarveBelfry.py), closing the ends of each turning had sealed the mouth and all three bronze bands. Join the last profile ring to the first around the circumference for these four turnings. Keep the clapper, pin and studs solid. A vertical Blender ray from (20, 0, −100) cm now hits at z = +39.28 cm in the chamber. The control stopped at −52 cm. Two fresh exports and FBX readbacks gave the same vertex, face and UV digest `c26350eacfecb80cacf9627c9839686d8e09ef51f95d0eecd3b029a5da9c5e56`. Both mesh bounds were 140 × 140 × 141 cm. A first local-space probe ignored FBX scale and was discarded.

The first full export failed on Paper in the receipt slots. Registered the existing Supplies paper finish in both [export](../../../Scripts/CarveBelfry.py) and [import](../../../Scripts/ImportBelfry.py). The original direct import into the populated project crashed UE 5.9 while clearing the loaded M_Wave expression graph. The revised importer reuses an existing M_Wave. A repeat import into the populated staging project preserved its exact shader package hash. Use **fresh staging** to regenerate the shader. Three separate fresh imports passed, each producing an 88,935-byte bell. Only the second bell was installed. Content for the shelves, collars, sounds and floor effect is unchanged. Equal sizes alone do not prove equal shading. No independent rebuild claimed.

From the repository root, use the tracked UE materials, Blender 5.2, Unreal 5.9 and PowerShell 7. Build the package again after copying the bell.

```powershell
$ErrorActionPreference = 'Stop'
$root = $PWD.Path
$logs = "$root/Saved/Checks"
New-Item -Type Directory $logs -Force | Out-Null
. ./Scripts/Checks.ps1
$ue = & ./Scripts/Get-UnrealRoot.ps1
Invoke-Step ExportBell (Get-Command blender).Source @('-b', '--factory-startup', '--python-exit-code', '1', '-P', "$root/Scripts/CarveBelfry.py") 6
$stage = "$root/Saved/Bell-$([guid]::NewGuid())"
New-Item -Type Directory "$stage/Saved" | Out-Null
'{"FileVersion":3,"EngineAssociation":"5.9"}' | Set-Content "$stage/Art.uproject"
foreach ($folder in 'Vault', 'Cistern', 'Supplies') {
    New-Item -Type Directory "$stage/Content/$folder" | Out-Null
    Get-ChildItem "Content/$folder" -File | Copy-Item -Destination "$stage/Content/$folder"
}
foreach ($file in 'BurialBell.fbx', 'PierCollar.fbx', 'ClerkShelves.fbx', 'TollWave.fbx', 'BurialPeal.wav', 'HammerCall.wav') {
    Copy-Item "Saved/$file" "$stage/Saved"
}
Invoke-Step ImportBell "$ue/Engine/Binaries/Win64/UnrealEditor-Cmd.exe" @(
    "$stage/Art.uproject", '-EnablePlugins=PythonScriptPlugin,EditorScriptingUtilities',
    '-run=pythonscript', "-script=$root/Scripts/ImportBelfry.py", '-unattended', '-nullrhi',
    '-stdout', '-FullStdOutLogOutput', '-ini:Engine:[ConsoleVariables]:Interchange.FeatureFlags.Import.FBX=0'
) 10
Copy-Item "$stage/Content/Belfry/BurialBell.uasset" Content/Belfry
```

**Runtime.** In [VaultBelfry](../../../Source/HollowVault/VaultBelfry.cpp), pivot the bell 73 cm below the yoke at z = 458 cm. Swing between ±12° on the existing stroke timer. The first half-arc starts upright. The final −12° tilt matches the restored state. Tick only during the rite. Span the gripped end and the clapper with a movable cord. Preserve the original invisible cord collider, which stays vertical as the thin visual cord leans overhead. Add two nonblocking iron ferrules. Keep the thirteen sounds at their existing 0.9 s spacing. No change to encounter timing, route rules, camera settings or saved data.

Move the warm lamp out of the bell mouth toward the crossing at (5890, −1745, 326) cm. Reduce the cool overhead lamp from 6200 to 4650. Use 0.15 specular scale on the stair lamp alone. Keep the same light count, intensity of the warm lamps, colour and reach. This combined trial tests the whole mechanism and room. It cannot isolate preferences for individual changes.


## Packaged review

The [Fare view](Fare.jpg) shows the nine shelf openings and the five receipt stacks behind Mara at about 6.4 m. The lamp casts a clear shadow under the bottom board. The receipts sit in nearly identical piles and the board grain runs across the dividers. Compare the [earlier fare view](../../deep-vault/Fare.jpg). No placement changes to the office or the four collars.

[Deep](../../../Source/HollowVault/DeepReviewTest.cpp) at 2560 × 1440 Epic, reduced to 1280 × 720. Compare #177’s stone revision.

| View | Verdict |
| --- | --- |
| [Entrance before](../177/StoneBelfry.jpg) and [after](Belfry.jpg) | The bell silhouette and gold relief now read through the stone collars. The Warden stands clear against the tablets. The right shoulder remains pale. |
| [Rope before](../177/StoneRope.jpg) and [after](Rope.jpg) | The warm patch inside the bell is gone. The handle has two dark stops. The teal patina is lighter, with strong gold on the helmet. The hard round shadow on the wall draws attention. |
| [Reserved return before](../177/StoneReturn.jpg) and [after](Return.jpg) | The bright dot on the closed door subsides. The stair sign and illuminated threshold remain visible. The central pier catches more warm light. |

The coordinator graded VLT-15 Q3 from the candidate stills before the paired comparison. Bell and figure draw attention. The cylinder grip remains simple beside the Warden’s detailed finish. The stair glint remains visible. My provisional grade is also Q3, score 3 P3. SCN-05 remains Q3 P3 and VLT-01 Q3 P2. Check the stairs with the door open.

### Interactions

[Warden](AfterWarden.mp4) and [control](BeforeWarden.mp4) run for 16 s, including a turn behind the pier and an exposed second warning. The floor ring is clear against the flags at 3 s. The lamp glint near the sign at 4 s is softer. The gold crest catches light above the teal plate at 7 s. The next ring grows from the feet around 11 s and reaches the camera by 13 s. The exposed walk goes from 88 to 64 health with the same timing. The pulse is a hard, even stripe. Keep the cue and verify any future edge treatment against the warning time.

[Peal](AfterBellPeal.mp4) and [control](BeforeBellPeal.mp4) run for 4 s. The first second shows the prompt. In the new clip the cord meets the clapper through both directions of travel and the mouth opens into shadow. The dark inner wall merges with the surroundings at maximum tilt. The camera pivots abruptly by design to show the first swing. This take omits the last strokes and has no audio.

Packaged Belfry, RelicBelfry and DeepReview passed. The route covers retries, the restored rope, stair access and the inscription. The camera stops at interaction range. Capsule contact and a person’s ability to spot the turn have not been tested. The clips are real-time playback at 30 fps from 60 Hz fixed steps. Maker review used sampled frames. Manual play, blind motion grading against professional footage, clean independent reproduction and integrated frame cost remain open under [#165](https://github.com/barnabyg/fierceRPG/issues/165).

[Bridge wisp](BridgeWisp.mp4) runs for 9 s. RouteChapel passed. The cool light enters from the left at 1.5 s and pulls the eye away from the warm arch. By 3 s the cyan core blooms near the reticle, framed by the curled roots. After 4 s the sentinel reads clearly. Unlike the broad gold floor ring, the wisp stays compact above the parapet. Keep both effects. FX-04 I3 provisional Q3, score 3 P3. Review the hard ring, core brightness and other encounter trails before extending that grade to every placement. The coordinator found no new concerns in the sampled peal and Warden sequences. Blind pairs prepared for #165. No changed wisp footage to compare.

## Effort and next work

Approximate agent minutes. Shared route setup 2, VLT-15 design and mechanism 3, VLT-15 rework on the hollow profile and import failures 3, FX-04 capture setup 1, review and records 3 for the bell and 1 for the effects. No paid assets, commitments or human play, £0 spend. Service cost unknown. Existing local materials were sufficient. No repeat placement. The second export and import reused the same staging recipe with under one minute of additional agent work.

Overlapping machine time was roughly 9 minutes across three packages and focused Belfry runs, 9 minutes across control and candidate Warden walks, 2 minutes on RouteChapel, 30 seconds on the Deep survey, about 4 minutes on Blender and staged import checks and 8 minutes of GPU queueing. Treat these as observations on a shared machine. Next check the grip at closest contact, light on the crest, the long shadow under the pull and stair contrast through a moving return before raising the grade.
