# Adventure review of The Hollow Vault

**Designer spoilers.** Reviewed 23 December 2026 at game revision `56e8212` with [adventure-review](https://github.com/barnabyg/adventure-quality-review/tree/75fbb6b9ea87a80cbaa4928ded00e7e7ccb72c13/skills/adventure-review) at `75fbb6b`. This covers the whole adventure. The earlier [opening pilot](https://github.com/barnabyg/adventure-quality-review/blob/75fbb6b9ea87a80cbaa4928ded00e7e7ccb72c13/pilots/visual.md) and [bridge review](https://github.com/barnabyg/adventure-quality-review/blob/75fbb6b9ea87a80cbaa4928ded00e7e7ccb72c13/validation/visual.md) stopped at the first crossing.

## Status after the first revision

The findings below describe `56e8212`. On 23 December 2026 the owner decided that Mara, Edda and Tor are **the dead**. The dialogue now follows that decision.

| Finding | Status | What changed |
| --- | --- | --- |
| NAR-001/01 Runa's reaction | Resolved in the text | Runa has a line for the relic and another for the restored names. The names take priority when both are true. She says she will meet the player at the well, which sets up the ending. |
| CRE-003/02 Ferry folk | Resolved in the text | Each says how they died the first time they speak, in either branch order. Tor adds that even the crab leaves him be. Edda gives the last stroke to Tor as well as the crossing, and he answers it after the rite. |
| NAR-001/02 The goal | Resolved in the text | Runa's greeting asks the player to find the Namesake and bring it home. The road objective still ends at "Find Runa in the barrow". |
| INF-001/02 The well | Resolved | The well asks once before ending the adventure if the player has read the tally, holds the passenger roll or has learned the rite. **Not yet** is selected first. A player with no lead goes straight to the ending and sees no hint of the quest. `WellChoice` replays the retest with only the roll. `RelicBelfry` declines with every lead and still finishes the crossing. |
| CRE-003/01 | Persistent | Unchanged. |
| PRO-001/01, INF-001/01 | Unchanged | No action planned. |

The `Tollhouse`, `Ferry`, `Registry`, `Belfry` and `RelicBelfry` scenarios replay the retests for the first three findings. They show that the right words appear at the right time. The blind reading below tests whether the words are understood. How human players react is unknown. The figures still look like living people.

## Blind reading, 23 December 2026

Eight fresh AI readers (`claude-sonnet-5-6`) saw a [recorded playthrough](blind-reading.md), four with the dialogue at `56e8212` and four with the revision. These are predictions from readers who study every line, not observed play. Every reader followed the same route and saw still images without sound or fights.

| Question | Old dialogue | Revised dialogue |
| --- | --- | --- |
| Are Mara, Tor and Edda dead? | None was sure. All four still asked at the end. | All four knew from Mara's first line. All said she looks alive. |
| What is the job after meeting Runa? | All four worked it out. Three said that nobody had stated it. | All four stated it without doubt. |
| Is Ivar known to be missing from the relic before the well? | No. | Not at the first visit to the well. All four knew after showing Runa the relic. |
| Does Ivar's place on the relic at the end make sense? | Two asked how the names got there. | **No, for all four.** Runa has just said that he isn't there. |
| What does the well do? | All four expected an ending and were reluctant. | The same. |
| Why are the creatures there? | Nobody knew. | Nobody knew. |

**New problems from the revision**

- **NAR-001/03 Ivar appears on the relic without explanation. Major, medium confidence.** Runa says he isn't on it, then finds him there. The pack engraving does change after the rite, but this walk did not reopen the pack and no character mentions the change. *Retest:* readers can say why his name is there.
- **NAR-001/04 Runa's answer about the names is unclear. Minor, medium confidence.** Three of four did not understand "The valley's lost". Two noticed that she sends the player to Mara's tally after they have read it. *Retest:* no reader is confused by the line, and she gives no directions to a place already visited.

**Retest after the fix**

Runa now says that no bell was tolled for Ivar, and after the rite that the Namesake takes each name the bell tolls for. Once the tally is read, she stops sending the player to it. Four new readers saw the same route with these lines.

- **NAR-001/03: resolved in the text.** None called Ivar's name on the relic a contradiction. All four described it as the result of the bell or of the finished rite. Two said that the relic's power is explained very late, and a third that the explanation comes only near the end.
- **NAR-001/04: resolved in the text.** Nobody misread the answer or mentioned repeated directions. One reader quoted "Mara could only count him" as the best line so far. Another wondered how Runa knew it.
- All four again knew the goal and that the ferry folk are dead. Three of the four now asked who sealed the barrow with people inside, and why.

**Shared by both versions**

- **The rite felt flat to all eight.** One press gives one line of text. The game also plays thirteen strokes and swings the bell, which stills cannot show, but it never shows the names being read. Judge this in the game before changing it.
- All eight asked why a family relic goes to a well instead of to Runa. Runa's new line explains it only to players who return to her first.
- All eight wanted to finish the ferry story before using the well. This supports the confirmation in INF-001/02, although nobody was surprised that the well might end the game.
- Several could not connect Ivar's "different hand" with the little boat Mara remembers.
- Confusion about "0 in stock", the quick forging and Tor's crab is unreliable. The recording left out the purchase, the recipe and the crab.

## Decision

**Promise.** A first-time player brings the Namesake home. If they follow their curiosity, they also restore the twelve names missing from it, including Runa's brother Ivar.

**Change first.** Let Runa respond when Ivar's name is restored (NAR-001/01). She is the person the ferry quest is for and the only one of its characters who never acknowledges it.

**Decide next.** Settle whether Mara, Edda and Tor are living people or the dead (CRE-003/02). Other dialogue changes depend on the answer. *Decided: the dead.*

**Protect.** Either ferry branch can come first, the relic can come before or after the rite, and the Belfry door always names the missing lead. Keep the ordinary ending available without the ferry quest.

## Evidence and coverage

Read from source, item text and the room guides. The [original expansion spec](https://github.com/barnabyg/fierceRPG/issues/41) supplies the intended story. No build was run, no frames were inspected and no players were observed. What a player notices, remembers or enjoys is unknown throughout.

The owner's [earlier impressions](https://github.com/barnabyg/adventure-quality-review/blob/75fbb6b9ea87a80cbaa4928ded00e7e7ccb72c13/pilots/calibration.md#the-hollow-vault) were that the game felt like a proof of concept, that civilians seemed implausibly close to monsters and that encounters lacked a reason for being there. The characters and build behind those remarks were not recorded.

| Criterion | Assessment | Evidence | Open question |
| --- | --- | --- | --- |
| NAR-001 Motive and payoff | Concern | Runa's dialogue ignores the rite and the relic. The goal is stated outside the main conversations. | Do players ask Runa why she came? |
| CRE-003 Coexistence | Concern | Three speakers live beyond a seal that Runa could not open. | Are they alive? |
| INF-001 Information before commitment | Concern | Returning the relic ends the run without a warning. | Do players expect the ending there? |
| AGY-001 Alternatives | Supported | Two routes to the bridge, an optional quest in either order and two endings. | |
| PRO-001 Growth | Concern | Thorough players reach the XP cap before the last fights. | Does anyone notice? |
| REW-004 Reward utility | Supported | The optional wing gives an axe, shield, draughts and practice. The ferry quest gives a changed ending and a stair to the bridge. | Combat value is unmeasured. |
| ECO-001 Purchasing power | Supported | Ten marks force a choice of tonic or armour. Salvage pays for another visit. | |
| CHL-001 Fair challenge | Supported on paper | Every foe has a documented warning, and retry restores a consistent state. | Readability in play. |
| EXP-001 Orientation | Unknown | Signs and landmarks are authored on each branch. | Needs views from each approach. |
| PAC-001 Rhythm | Unknown | No first-visit timing exists. | |
| REP-001 Return visits | Outside scope | | |

## Narrative depth

The vault has 14 rooms, not counting Hollowmere. These are planned paths, not recorded ones.

| Route | Rooms | What it carries |
| --- | ---: | --- |
| Shortest success | 6 | Camp, mural, cistern, bridge, burial hall, treasury. Runa can be passed without a word. |
| With the armoury and chapel | 8 | Adds equipment and practice. Adds little story. |
| Thorough | 14 | Adds the six ferry rooms, the rite and the second ending. |

| Measure | Count | Guide for 11 to 20 rooms |
| --- | --- | --- |
| Principal characters | 4: Runa, Mara, Edda and Tor. Bryn and Halvar serve the opening. | 3 to 4 |
| Revelations | 3: the ferry stone is blank, the barrow was sealed before the roll arrived, and Ivar is on the roll. | 3 to 5 |
| Decisions | 3: how to prepare, which way to the bridge, whether to complete the crossing. | 2 to 3 |
| Endings | 2 | 3 to 4 |

**Keep the size.** The story fits its space, and two clearly different endings suit a single promise. No new characters or rooms are warranted. The gaps below are missing links between beats that already exist.

## Findings in priority order

### NAR-001/01 · Runa never learns what you did for her

**Major · high confidence that it happens, medium confidence in the impact.**

- **Evidence.** Mara and Edda have a line for the completed rite. Bryn and Halvar have a line for the relic. Runa has neither in [VaultSpeaker.cpp](../Source/HollowVault/VaultSpeaker.cpp). After the names are restored she still opens with "Mind the blood" and can still send you to look for Ivar's stone. The rite ending then places her at the well, reading his name.
- **Impact.** A player who finishes the quest and walks back through the camp finds that it made no difference to the person who raised it. The payoff arrives only in the last paragraph.
- **Alternative explanation.** Saving her reaction for the ending may be deliberate. The repeated request to find the stone still contradicts what the player has done.
- **Change.** Add one greeting for the rite and one for carrying the relic, using the existing `OutcomeGreetings` and `CarriedItemGreeting`. A carried item currently overrides an outcome, so choose what she says when both are true. The cost is two or three lines and a dialogue check. Keep the reading of the name for the ending.
- **Retest.** Complete the rite without the relic and speak to Runa. Repeat with the relic only, then with both in each order. She should never send the player to find something already found. A player who skips the ferry quest should see no spoiler.

### CRE-003/02 · Nobody explains how the ferry folk survive

**Major potential impact · high confidence that it is unexplained, medium confidence that it matters.**

- **Evidence.** The stone seal is down until the player solves the mural, and Runa cannot turn the stones. Mara, Edda and Tor are all beyond it. No dialogue, inscription or item says how they arrived, what they live on or why the creatures leave them alone. Straight-line distances between starting positions, ignoring walls and height, are below.

| Speaker | Nearby threat | Distance |
| --- | --- | ---: |
| Edda | Bell Warden, on the floor of the Belfry | 8.9 m |
| Edda | Ink Moth | 11.4 m |
| Mara | Silt Crab | 12.9 m |
| Mara | Cistern hound | 16.1 m |
| Tor | Silt Crab | 17.4 m |
| Runa | Cistern hound, behind the seal | 32.8 m |

- **Impact.** This is the best candidate for the owner's remark about civilians and monsters. The pilot examined only Runa, who has the strongest explanation of the five.
- **Alternative explanation.** They may be the dead, waiting for the crossing to be finished. "I was the ferry clerk", "I was the ferryman", "I can leave the rope now" and "No fare is missing now" all lean that way. Nothing confirms it, and nothing shows the player that a mystery is intended.
- **Change.** Choose one reading, then make it inferable from one line each.
  - **The dead (recommended).** It explains survival, the creatures' indifference and why the rite matters to all three. It costs a few lines. It raises one new question, because Tor is not among the twelve names, so decide whether the last stroke is for him.
  - **The living.** Each needs a way in, a source of food and a reason the creatures keep away. It costs more text and possibly props.
- **Retest.** Visit each speaker once, in either branch order, without Runa's optional story. Ask what explains their presence. The answer should come from something said or seen there, and should hold after the nearby creature is dead.

### NAR-001/02 · The goal is easy to miss

**Minor · high confidence.**

- **Evidence.** The spec says Runa sends the player to bring home the Namesake. In the game, her greeting asks for no such thing. She mentions the relic only in reply to "Why risk coming here?", and even then does not ask for it. Bryn and Halvar never name it before you have it. The road objective ends at "Find Runa in the barrow" and still says so after you have met her. Before the relic is found, the pause screen is the only place that states the whole job. The well offers a hint with "Bring the Namesake".
- **Impact.** A player can open the vault, beat the keeper and reach the shrine without knowing what they came for or why it matters.
- **Alternative explanation.** Discovery may be intended. The pause screen gives the goal away regardless.
- **Change.** Put the request in Bryn's first speech or Runa's greeting. Keep Ivar in the optional reply. The cost is one sentence.
- **Retest.** Speak to Runa once and leave without choosing a reply. The player should be able to say what to bring back. Asking further should still reveal something new.

### INF-001/02 · The well ends the run without warning

**Minor · high confidence in the behaviour, medium confidence in the impact.**

- **Evidence.** One press of E on **Return the Namesake** opens **Adventure complete**, and the only way out of that page is to quit ([VaultDeparture.cpp](../Source/HollowVault/VaultDeparture.cpp)). The pause screen, Bryn and Halvar all direct a player with the relic straight there. The [route guide](routes.md) has to tell testers to leave the prompt alone.
- **Impact.** Someone partway through the ferry quest can lose the second ending. The game has no saves, so seeing it means starting again.
- **Alternative explanation.** Returning the relic is a natural finish, and the player was told to do it.
- **Change.** If the player has read the tally, recovered the roll or learned the rite but not completed it, ask once before ending. For example, "Twelve names are still missing. Return it now?" The cost is one confirmation. Do not mention the quest to someone who has found none of it.
- **Retest.** Take the relic with only the roll and use the well. Expect a choice, and expect declining to leave everything intact. Repeat with no ferry leads and expect the present ending at once.

### CRE-003/01 · Creatures placed as lessons

**Persistent from the bridge review · major potential impact · medium confidence.** The bridge party still depends on which enemies the player has met ([VaultRoutes.cpp](../Source/HollowVault/VaultRoutes.cpp)). Widening the check to the whole vault narrows the problem.

| Threat | Why it is there | Assessment |
| --- | --- | --- |
| Oathbound sentinel | Guards the rack that opens when it falls. The axe carries the forge watch's mark. | Supported |
| Barrow keeper | Its fall opens the treasury gate. Effigies flank the aisle. | Supported |
| Bell Warden | Stands over the burial bell and must fall before it can be tolled. | Supported |
| Ink Moth | Roosts among old records. | Plausible as wildlife |
| Silt Crab | Holds the intake in a flooded lock. | Plausible as wildlife |
| Root wisp | Hovers in the chapel. No stated tie to the roots or shrine. | Unknown |
| Vault hounds | One by the bell, one on the bridge. No stated owner, den or duty. | Concern |
| Bridge party | A mix of the above, chosen by what the player has practised. | Concern |

- **Change.** Start with the hound, because the direct route meets it twice. The cistern watch is already named on the dagger, so one line making the hounds the watch's animals would explain both posts. The cost is one item description or inscription. Keep the bridge selection rule, which protects the combat lessons.
- **Retest.** On the direct route, read only what is available before the second hound. The player should be able to say whose animals these are. On the chapel route, check whether the same line accounts for the sentinel and wisp. If the wisp still looks arbitrary, record that separately.

### PRO-001/01 · Curious players stop earning early

**Minor · high confidence in the arithmetic, low confidence in the impact.**

- **Evidence.** Progress stops at 200 XP. The mural (100), hound (50), crab (25) and moth (25) reach that exactly, so the Bell Warden, bridge and keeper then add nothing. The chapel route reaches it with the wisp. A direct player arrives at the keeper with 175.
- **Alternative explanation.** The cap keeps the keeper fight even across routes, which the spec asks for.
- **Change.** None recommended. The rite, equipment and shortcut already reward those fights. Reconsider only if a player remarks on it.

### INF-001/01 · The provisions sign from the forge

**Unverified, low priority.** Carried forward from the pilot. It needs a view from the anvil before payment, and nothing in this pass settles it.

## Memory and progress

| Decision | What the player can check | Assessment |
| --- | --- | --- |
| Is the main job done? | The pack shows the relic. The pause screen changes to the return journey. | Supported once the relic is held. Before that, see NAR-001/02. |
| What does the ferry quest still need? | The Belfry door names the missing lead. Mara repeats where the names went. Edda repeats the rite. The roll can be reread. | Supported, but only by walking back. |
| Is the crossing finished? | The stone, the relic's description, Mara, Edda and the Belfry bell all change. | Supported. Runa is the exception. |
| Is it safe to use the well? | The well says that the adventure will end if the ferry quest is unfinished. | Supported after INF-001/02. |

Quitting ends the run, so these checks cover distraction within one sitting. A quest log is not justified. If one aid is added, let the pause screen name a ferry lead the player already holds.

## Follow-up

1. Explain the hounds (CRE-003/01).

Keep these finding IDs when revising. For each change, record the revision, replay the retest and check the neighbouring route. Mark each finding resolved, persistent or unverified here.
