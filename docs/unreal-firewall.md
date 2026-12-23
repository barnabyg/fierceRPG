# Windows Firewall prompts during Unreal development

## Findings from 18 December 2026

Multiple developers report [firewall prompts in offline Unreal games](https://forums.unrealengine.com/t/disable-the-windows-firewall-security-alert-popup/2389497), including [a Shipping build](https://forums.unrealengine.com/t/how-to-disable-firewall-popup-when-starting-the-shipping-build-of-my-singlepalyer-game-with-no-network-features-ue5/655298). These reports establish the symptom. Different projects can have different listeners.

On the development PC, 169 of 181 distinct approved fierceRPG game paths were in worktrees. [Microsoft documents](https://learn.microsoft.com/windows/security/operating-system-security/network-security/windows-firewall/rules) that ordinary application rules require a full path and that an unmatched listener can trigger a prompt. Moving a build to another checkout changes the path. A prompt every run from the **same** path would need separate investigation.

The local packaged Development log at `Saved/Package/Windows/HollowVault/Saved/Logs/HollowVault.log` reported trace control listening on TCP 1985 even though UnrealTraceServer.exe was unavailable. In UE 5.9 under `Engine/Source/Runtime/TraceLog/Private/Trace`, `Control.cpp` tries 1985 and then alternative ports. `Detail/Windows/WindowsTrace.cpp` binds to all IPv4 interfaces. This makes trace control a likely trigger. No individual firewall event was correlated to a socket.

## Existing options

- **Routine iteration** can use [Game.ps1 Test](../Scripts/Game.ps1) from each worktree. This launches the same installed UnrealEditor-Cmd.exe. Keep Package for cooked content checks and the [required local Verify run](../README.md) on the handoff commit. Where practical, reuse the same integration checkout for successive verification runs. Keep concurrent builds isolated.
- **Windows notifications** can stay disabled on the Private profile if silent blocking of other apps is acceptable. [Microsoft documents this setting](https://learn.microsoft.com/en-us/powershell/module/netsecurity/set-netfirewallprofile). It leaves existing approvals intact. For a stable offline game path, declining the prompt creates block rules under the conditions described in [Microsoft's firewall guide](https://learn.microsoft.com/windows/security/operating-system-security/network-security/windows-firewall/rules).
- **Engine builds** can disable socket control with `UE_TRACE_ALLOW_TCP_CONTROL=0`, as [Epic Pro Support suggests](https://forums.unrealengine.com/t/full-tracing-in-shipping-is-not-supported/2628210/2). UE 5.9 evaluates this in `Runtime/TraceLog/Public/Trace/Config.h` when compiling TraceLog. The installed engine already supplies `Intermediate/Build/Win64/x64/UnrealGame/Development/TraceLog/Module.TraceLog.cpp.obj`. A game module definition cannot change that object.
- **Launch flags** address separate features. [Epic's Insights reference](https://dev.epicgames.com/documentation/unreal-engine/unreal-insights-reference-in-unreal-engine-5) describes server startup, automatic recording and threading. None of those switches documents disabling the game control socket. Shipping normally disables full tracing, but [our tests](../Source/HollowVault/BelfryTest.cpp) depend on development automation.

## If further investigation is needed

Compare two launches of the same packaged scenario in one checkout with a launch from a second checkout. Record the actual game executable path, process ID, TCP listeners and UDP endpoints during each run. Check for new prompts only if notifications are enabled. A quiet desktop with notifications suppressed cannot establish that a listener disappeared. Investigate other sockets before changing plugins or building custom infrastructure.
