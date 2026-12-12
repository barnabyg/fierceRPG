# Bryn’s smithy

Use the [Windows and Unreal prerequisites](../README.md#play-on-windows) and stereo headphones. In PowerShell 7 at the repository root, run

```powershell
pwsh -File ./Scripts/Game.ps1 Play
```

1. Check the arrival objective and press Esc. Both should point to the blacksmith by the well. Resume and follow the road. From the well look right towards the sun arch. A gold anvil hangs over the open workshop. Listen for blows from the forge that fade as you walk away.
2. Aim at the leather bench, the anvil in front of the fire and the counter marked **MATERIALS**. Each should show its own prompt. Press E at each before taking the lesson. Each should direct you to the blacksmith.
3. Talk to Bryn, choose **Leave**, then come back. Choose **Teach me** this time. Expect the direction to buy one iron ingot. Walk back to the well and check Esc again. Return to Bryn and expect the same instruction, with no second **Teach me**.
4. Walk between Bryn and the materials counter into the market. Return around the well. The road, Halvar’s shop and the stairs under the sun arch should remain accessible.

For a repeatable walk and offscreen views, use `pwsh -File ./Scripts/Game.ps1 Test -Tests HollowVault.Smithy -CaptureRoutes`. The images are in `Saved/Screenshots/WindowsEditor`.

## Rebuilding the art

The game uses the checked-in assets. To regenerate them with Blender 5.2 and the project’s Unreal toolchain, use `pwsh -File ./Scripts/RebuildSmithy.ps1` for the shelter and stations, or `pwsh -File ./Scripts/Humans/Rebuild.ps1 -Character Bryn` for the speaker and portrait settings.
