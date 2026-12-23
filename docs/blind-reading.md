# Blind reading

A blind reading checks whether the story makes sense to someone who has never seen the game. A scripted walk plays the adventure from the road to the well and records each view with its words. Fresh AI readers then see those moments in order. They answer neutral questions at nine points and cannot change an answer after seeing what comes next.

## Record a story

```powershell
Set-Location C:/docs/git/fierceRPG; pwsh -File ./Scripts/Game.ps1 Test -Tests HollowVault.Story -CaptureStory && New-Item -ItemType Directory -Force Saved/BlindRead/new && Copy-Item Saved/Screenshots/WindowsEditor/Story/*.png Saved/BlindRead/new && Select-String StoryBeat Saved/Checks/TestsStory.txt -Raw | Set-Content Saved/BlindRead/new/beats.txt
```

Clear old images from both folders first if the walk has become shorter. The walk records text without checking it, so it can also record an earlier script: check out the older speaker files, record to another folder, then restore them.

The walk finds the passenger roll before the relic, shows the relic to Runa, finishes the burial rite and goes home. It is not part of `Verify`.

## Run the readers

This needs a signed-in `claude` command. It sends the recorded screenshots and dialogue to Anthropic and uses your Claude allowance.

```powershell
Set-Location C:/docs/git/fierceRPG; python Scripts/BlindRead.py Saved/BlindRead/answers old=Saved/BlindRead/old new=Saved/BlindRead/new
```

Each reader runs in an empty folder without tools, web access, project files or personal instructions. The run stops if the reader reports any tools. Readers aren't told the version name or what is being tested. The default is four readers for each version.

## Interpret the answers

Several readers confused at the same point is a problem worth fixing. A pass is weak evidence because readers study every line, while players skim. The route is fixed, so this cannot show where a player would wander. It says nothing about enjoyment, combat or what a player notices while moving. Fights are left out, and the readers are told so.

Record results as predictions from AI readers in the [adventure review](adventure-review.md), never as observed play.
