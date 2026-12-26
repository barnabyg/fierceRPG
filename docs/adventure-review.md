# Adventure review of The Hollow Vault

**Designer spoilers.** Reviewed 23 December 2026 at game revision `56e8212` with [adventure-review](https://github.com/barnabyg/adventure-quality-review/tree/75fbb6b9ea87a80cbaa4928ded00e7e7ccb72c13/skills/adventure-review) at `75fbb6b`. This covers the whole adventure. The earlier [opening pilot](https://github.com/barnabyg/adventure-quality-review/blob/75fbb6b9ea87a80cbaa4928ded00e7e7ccb72c13/pilots/visual.md) and [bridge review](https://github.com/barnabyg/adventure-quality-review/blob/75fbb6b9ea87a80cbaa4928ded00e7e7ccb72c13/validation/visual.md) stopped at the first crossing.

The second adventure has its own [outline and review](sealers-mine.md#review), on paper only, and so does the [third](haunted-house.md#review). Their finding IDs carry on from the ones here.

## Status after the first revision

The findings below describe `56e8212`. On 23 December 2026 the owner decided that Mara, Edda and Tor are **the dead**. The dialogue now follows that decision.

| Finding | Status | What changed |
| --- | --- | --- |
| NAR-001/01 Runa's reaction | Resolved in the text | Runa has a line for the relic and another for the restored names. The names take priority when both are true. She says she will meet the player at the well, which sets up the ending. |
| CRE-003/02 Ferry folk | Resolved in the text | Each says how they died the first time they speak, in either branch order. Tor adds that even the crab leaves him be. Edda gives the last stroke to Tor as well as the crossing, and he answers it after the rite. |
| NAR-001/02 The goal | Resolved in the text | Runa's greeting asks the player to find the Namesake and bring it home. The road objective still ends at "Find Runa in the barrow". |
| INF-001/02 The well | Resolved | The well asks once before ending the adventure if the player has read the tally, holds the passenger roll or has learned the rite. **Not yet** is selected first. A player with no lead goes straight to the ending and sees no hint of the quest. The game now goes on afterwards, so the question says what is lost instead. See the [third revision](#status-after-the-third-revision). |
| CRE-003/01 Creature placement | Resolved in the text | See the [second revision](#status-after-the-second-revision). |
| INF-001/01 The provisions sign | Unchanged | No action planned. |
| PRO-001/01 Curious players stop earning early | Resolved in the numbers and in scripted fights. Player reactions untested | [Attributes](combat.md#strength) add weapon damage to the level-up choice. [Levels](inventory.md#level-increases) now go to 6 at 800 XP, and every award in the barrow counts. Levels 2, 4 and 6 also bring a [skill](combat.md#skills). [Scripted fights](combat.md#builds-in-the-barrow) show that each attribute and skill helps with some weapon and that none is required. That every mixture of them can win is [an inference](combat.md#what-each-choice-is-worth). |

The `Tollhouse`, `Ferry`, `Registry`, `Belfry` and `RelicBelfry` scenarios replay the retests for the first three findings. They show that the right words appear at the right time. The blind reading below tests whether the words are understood. How human players react is unknown. The figures still look like living people.

## Status after the second revision

On 23 December 2026 the owner played the merged game. They reported that creature locations seemed random, that a player could go straight to the exit and miss the bell story, and that finding the axe and shield early made fights easier by luck. They asked for geography rather than a locked gate. This is one player's report, and the owner knows the game.

| Finding | Status | What changed |
| --- | --- | --- |
| [AGY-001/01](#agy-00101--the-exit-was-closer-than-the-story) The exit was closer than the story | Resolved in the design. The owner walked the rough version and said that it works well. | The stair to the bridge has collapsed. The way on passes Mara, the burial tablets, Edda and the bell. The chapel door is barred from the bridge side. |
| CRE-003/01 Creature placement | Resolved in the text | The bridge has one fixed Oathbound guard. Watch orders by the bell say who keeps each post. The stamina draught says that wisps gather where root sap runs. |
| [REW-004/01](#rew-00401--equipment-found-by-luck) Equipment found by luck | Resolved in the design. Axe [compared in scripted fights](combat.md#what-each-choice-is-worth), shield unmeasured | The shield rests at the watch post, beside the walkway and before the first fight. The axe stays at the forge as the reward for the optional wing. |

`RouteFerry` reads the orders before the first hound, then meets every post that they name except the forge. `RouteChapel` covers the forge and the wisp. The moth and crab remain plausible wildlife. How a new player explains any of them is unknown.

**Neighbouring routes.** Either order of the ferry quest still works, and so does taking the relic first (`Belfry`, `RelicBelfry`). A player who ignores every speaker can still finish (`RouteDirect`). The Belfry now saves on first arrival, because players reach the Warden before they have the leads, and saves again once they hold both.

## Status after the third revision

On 25 December 2026 the ending stopped closing the game ([#483](https://github.com/barnabyg/fierceRPG/issues/483)). Returning the Namesake completes the adventure, gives 50 XP and leaves the player by the well. Both ending texts are unchanged. This pass covers the ending, its reward and what the player finds afterwards. It was read from source and checked with scripted walks. Nobody was observed.

| Finding | Status | What changed |
| --- | --- | --- |
| [INF-001/02](#inf-00102--the-well-ends-the-run-without-warning) The well | Resolved, retested with the new behaviour | The question no longer says that the adventure ends. It says that the twelve names can never be restored once the relic is returned, and that the player can carry on. |
| [NAR-001/05](#nar-00105--the-village-speaks-as-if-the-relic-were-still-missing) Lines after the ending | Resolved in the text. See the [fourth revision](#status-after-the-fourth-revision) | New. Several speakers still asked for what the player had done. |
| [INF-001/03](#inf-00103--a-player-without-a-lead-gets-no-warning) No warning without a lead | Accepted, no action planned | New. It follows from keeping the quest hidden from players who never met it. |
| [PRO-001/01](#pro-00101--curious-players-stop-earning-early) Growth | Resolved as before | The return adds 50 XP on every route. |

**INF-001/02 retest.** Each case starts with the relic in the pack at the well.

| Lead held | Expected | Result |
| --- | --- | --- |
| Only the roll | A choice, with **Not yet** first. Declining changes nothing. | As expected (`WellChoice`, declining by both keys) |
| All, crossing unfinished | The same choice. Returning the relic ends the ferry quest for good. | As expected (`Homecoming`, `ResumeRelic`) |
| None | The ordinary ending at once, with no hint of the quest | As expected (`Treasury`, `RouteDirect`) |
| Crossing finished | The restored ending at once | As expected (`Belfry`, `ResumeFerry`) |

**After the choice.** The bell cannot be tolled and says why: the Namesake is at the well, too far away to take the names. In every order that restores the names, the relic is still in the barrow when the bell tolls, so this breaks nothing that a player has seen. The Belfry door stops asking for the leads. No checkpoint waits for the rite.

**Reward.** The 50 XP is the same for both endings, so it does not press a player to finish the ferry quest or to skip it. The restored ending keeps its own reward, which is Runa's brother.

| Route | Before the return | After it |
| --- | --- | --- |
| Direct, past the crab and the Warden | 300 XP, level 3 | 350 XP, level 4 |
| With the wing and the shrine, past the crab and the Warden | 390 XP, level 4 | 440 XP, level 4 |
| Everything | 440 XP, level 4 | 490 XP, level 4 |

Every route therefore leaves for the next adventure at level 4. A direct player gains the level from the return itself, and the notice waits until they close the ending. Points spent then have no fight to serve until the second adventure exists.

**Neighbouring routes.** Going home first and declining still leaves the whole ferry quest open (`RelicBelfry`). Revisiting the barrow afterwards finds the doors open and the foes down, and neither the double gate nor the sun arch traps a player who has given up the relic or sold the sword (`Homecoming`). **Protect** these, and the silence towards players without a lead.

**Unknown.** Whether players understand that the loss is permanent, whether they want to walk on, and whether the relic on the rim is noticed.

## Status after the fourth revision

On 25 December 2026 all six speakers gained a line for the ending, the merchants began to restock, and Bryn gained the lead to the second adventure ([#485](https://github.com/barnabyg/fierceRPG/issues/485)). This pass was read from source and checked with scripted conversations and trades. Nobody was observed, and the new lines have no recordings yet.

| Finding | Status | What changed |
| --- | --- | --- |
| [NAR-001/05](#nar-00105--the-village-speaks-as-if-the-relic-were-still-missing) Lines after the ending | Resolved in the text, retested | Everyone speaks of the finished adventure. Bryn, Halvar and Runa have words for each ending. Runa says why she is back at her fire. |
| [INF-001/03](#inf-00103--a-player-without-a-lead-gets-no-warning) No warning without a lead | Accepted, as before | The dead no longer teach a rite that cannot be done, so a late visitor hears of the loss without being sent after it. |

**NAR-001/05 retest.** `Aftermath` speaks to all six after each ending.

| Speaker | Ordinary ending | Twelve names restored |
| --- | --- | --- |
| Bryn, Halvar | Thank the player and offer **Is there more I can do?** | The same offer, with thanks for the twelve |
| Runa | She has read the rim. Ivar isn't on it, and the fire is as near as she can sit to him. | She read his name aloud, then came back down to tell him |
| Mara, Edda, Tor | Each keeps something: the notches, the rope, the boat. Nobody asks for the roll or the rite. | As after the rite. These lines were already true. |

| Criterion | Assessment | Evidence | Open question |
| --- | --- | --- | --- |
| NAR-001 Motive and payoff | Supported | The people who asked for the relic answer its return. The lead has a motive of its own: Bryn's iron came from the mine, and it was shut in the same week as the barrow. | Does the ordinary ending feel sad rather than like a scolding? No line blames the player. |
| CRE-003 Coexistence | Supported for the speakers | Runa has a reason to be in the barrow after both endings. Each of the dead still says how they died if the player first meets them after the ordinary ending. | Runa is at the well in the restored ending and at her fire as soon as the player walks there. Does anyone notice? |
| INF-001 Information before commitment | Supported | Halvar says that both counters had fresh goods on the day the Namesake came home, which stays true once they are sold. Bryn says only that the road to the mine is open. Once the player has both heard that and seen the door, the objectives and Bryn say that there is nothing more to do there for now. | Whether players expect to get in. |
| REW-004 Reward utility | Unknown | The new stock is the same after both endings, so it does not favour either. | It has little use until the second adventure has fights. |
| ECO-001 Purchasing power | Supported | One tonic, one draught and one dagger at Halvar's, five ingots and four leather at Bryn's. A player who spent everything can still sell salvage or a spare weapon. Restocking happens once, and no purchase or recipe sells for as much as it cost (`Restock`, `TradeCycles`). | Whether one tonic and one draught are enough before the next dungeon. Decide with Phase 5. |

**Neighbouring routes.** Halvar sends the player to Bryn only until they have heard the lead, so either can be asked first. A player who asks nobody still sees "Ask Bryn what comes next." on the road, even after a visit to the mine. Bryn tells the lead in full the first time, in words that are true before and after that visit. The objectives then send the player to the mine, or say that it is shut if they have seen it (`Aftermath` plays both orders). Lines before the ending are unchanged. **Protect** the silence about who shut the mine and why, because Phase 5 decides it.

## Status after the fifth revision

On 25 December 2026 the owner walked the rough mine and called its clues and dialogue baffling: "short sentences with little context". The barrow and the village were written the same way, so the owner asked for all of it to be rewritten. The new lines follow the [writing rules from that walk](sealers-mine.md#the-owners-walk). Only the words changed. Every speaker, reply, clue, discovery and ending stays where it was.

The revision rereads the findings that rest on particular words.

| Finding | Status | Where the words are now |
| --- | --- | --- |
| NAR-001/01 Runa's reaction | Still resolved in the text | She knows her mother's hand on the relic. After the rite she counts thirteen strokes, says that Ivar should now be on the rim, and promises to meet the player at the well. |
| NAR-001/02 The goal | Still resolved in the text | "Will you find the Namesake for me and bring it home?" ends her greeting. She now says first that the Namesake is a relic her mother made. |
| CRE-003/02 Ferry folk | Still resolved in the text | Mara, Edda and Tor each say how they died the first time they speak. Tor still says that the crab leaves him alone. Edda gives the last stroke to the crossing and to Tor. |
| CRE-003/01 Creature placement | Still resolved in the text | The watch orders name the same posts. |
| INF-001/02 The well | Still resolved | The question still says what is lost for ever and that play goes on. |

Quotations elsewhere in this review are the words of the revision that each section describes. The [blind reading](#blind-reading-23-december-2026) used the old words and has not been repeated. How the new ones read to a player is for the owner to judge.

## Status after the sixth revision

On 26 December 2026 the mine opened in the ordinary game ([#493](https://github.com/barnabyg/fierceRPG/issues/493)). The [outline's own review](sealers-mine.md#review) covers the second adventure. This section covers what the change does to the end of the first.

| Finding or criterion | Status | What the player meets |
| --- | --- | --- |
| NAR-001/05 Completed adventures | Still resolved | Nobody says that the mine is shut. Bryn's lead now gives a reason to go: people can hear knocking behind the doors. |
| INF-001 Information before commitment | Supported | The doors say **Locked. Ask at Bryn's forge.** until Bryn has given the lead. The objective then names the west road. A save from before the mine opened gets the same words, whatever it had seen (`Aftermath`). |
| NAR-001 Motive and payoff | Supported | Each ending of the mine changes what Bryn, Halvar and Runa say from then on. Bryn will only bring out iron again if the miners have had their answer. |

**Neighbouring routes.** A player who climbs the road first finds the doors locked and is sent to Bryn. A player who leaves the mine halfway hears Bryn and Runa ask them to finish below first. The dead of the Barrow say the same as before. **The silence about who shut the mine is now answered** in the mine alone. No line before it gives the name away.

## Status after both dungeons

On 26 December 2026 one new character was taken through both adventures by script ([#496](https://github.com/barnabyg/fierceRPG/issues/496)). The [mine's review](sealers-mine.md#review) covers what happens below ground. This section covers what the two add up to.

| Finding or criterion | Status | Evidence |
| --- | --- | --- |
| PRO-001/01 Growth | Holds across both | Everything gives 490 XP in the Barrow and 450 in the mine, which is 940 and level 6. The least that finishes both gives 250 and 200, which is level 4. No award pays twice after a relaunch. |
| NAR-001/05 Completed adventures | Still resolved | Both endings of the Barrow open the way to the mine, whether or not the ferry's dead were named. |
| ECO-001 Purchasing power | Supported | The first sword leaves 8 marks. The mine's salvage adds 60 and nothing can be sold twice. |

**Unknown until played.** Whether 200 XP in the mine feels like enough to a player who hurries. How long both adventures take together.

## Status after the shop gained goods

On 26 December 2026 the owner asked for more to buy. Halvar now also sells a strong tonic, heather ale, oatcakes, smoked trout and a mail shirt ([effects and prices](inventory.md#food-drink-and-mail)). This pass covers the shop alone. It was read from the numbers and checked by script. Nobody was observed.

| Finding or criterion | Status | Evidence | Open question |
| --- | --- | --- | --- |
| ECO-001 Purchasing power | Supported | The first visit still leaves 8 marks to spend beside the reserve for the ingot. They now buy a tonic, two oatcakes or a trout, or can go towards leather. The larger doses and the mail are out of reach until the player sells salvage. Nothing sells for as much as it cost (`TradeCycles`). | Whether a player saves for the mail or spends on supplies. |
| REW-004 Reward utility | Supported in the numbers | Mail takes 3 off each hit, between leather at 2 and the brigandine at 4, so the mine's armour is still an improvement. No new weapon competes with the axe or the bar. | With mail on, the brigandine adds 1 where it added 2 over leather. Does it still feel like a find? |
| Healing for sale | Changed | Halvar's shelves held 40 health before each adventure. They now hold 175, for 39 marks. This answers the fourth revision's question of whether one tonic was enough. | Whether a player who buys all of it finds Hakon too easy. Lower the stock before the doses if so. |

**Neighbouring routes.** A player who never shops meets the same fights and finds. `BalanceRoute` still wins the Barrow without any of these goods. A save from before the change finds the new goods on the shelf at their opening quantity.

## Status after the haunted house

On 26 December 2026 the owner asked for a third adventure, with ghosts and skeletons. [Orm's House](haunted-house.md) opens when the mine is complete. Its [own review](haunted-house.md#review) covers what happens inside. This section covers what it changes for the first two. It was checked by script and nobody was observed.

| Finding or criterion | Status | Evidence | Open question |
| --- | --- | --- | --- |
| NAR-001/05 Completed adventures | Still resolved | When the mine is complete the objective names Halvar, and he gives the lead himself (`Objectives`, `HouseShop`). His words about the mine still come first. | Whether a player tires of being sent from one person to the next. |
| PRO-001/01 Growth | Reaches its limit | The three adventures give 490, 450 and 400 XP. Level 6 needs 800, so a thorough player gains no level in the house. One who takes only what the endings need arrives with 450 and can still gain one. | Whether finds and story are enough reward by then. |
| ECO-001 Purchasing power | Supported | The candlesticks sell for less than their value of 40 marks, as other salvage does, and there is one pair. | None |

**Neighbouring routes.** Before the mine is complete the house is locked and its door says so. Both endings of the mine lead to it. Bryn, Runa and the dead say the same as before.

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

**Protect.** The roll and the rite can be learned in either order, the relic can come before or after the rite, and the Belfry door in the Tollhouse always names the missing lead. Speakers stand beside the way on and never block it. Keep the ordinary ending available without the ferry quest.

## Evidence and coverage

Read from source, item text and the room guides. The [original expansion spec](https://github.com/barnabyg/fierceRPG/issues/41) supplies the intended story. No build was run, no frames were inspected and no players were observed. What a player notices, remembers or enjoys is unknown throughout.

The owner's [earlier impressions](https://github.com/barnabyg/adventure-quality-review/blob/75fbb6b9ea87a80cbaa4928ded00e7e7ccb72c13/pilots/calibration.md#the-hollow-vault) were that the game felt like a proof of concept, that civilians seemed implausibly close to monsters and that encounters lacked a reason for being there. The characters and build behind those remarks were not recorded.

| Criterion | Assessment | Evidence | Open question |
| --- | --- | --- | --- |
| NAR-001 Motive and payoff | Concern | Runa's dialogue ignores the rite and the relic. The goal is stated outside the main conversations. | Do players ask Runa why she came? |
| CRE-003 Coexistence | Concern | Three speakers live beyond a seal that Runa could not open. | Are they alive? |
| INF-001 Information before commitment | Concern | Returning the relic ends the run without a warning. | Do players expect the ending there? |
| AGY-001 Alternatives | Supported | One way to the bridge, with an optional wing, an optional quest in either order and two endings. The Warden can be fought or passed behind the piers. | Do players stop for the speakers? |
| PRO-001 Growth | Concern at `56e8212`, since resolved in the numbers, see [PRO-001/01](#pro-00101--curious-players-stop-earning-early) | Thorough players reached the XP cap of the time before the last fights. | Does anyone notice? |
| REW-004 Reward utility | Supported | The shield is on the main path. The optional wing gives an axe, draughts and practice. The ferry quest gives a changed ending. | Is the axe worth the detour? In [scripted fights](combat.md#what-each-choice-is-worth) a careful fighter without points faces no fewer blows with it than with the iron sword. The shield is unmeasured in play. |
| ECO-001 Purchasing power | Supported | Ten marks force a choice of tonic or armour. Salvage pays for another visit. | |
| CHL-001 Fair challenge | Supported on paper | Every foe has a documented warning, and retry restores a consistent state. | Readability in play. |
| EXP-001 Orientation | Unknown | Signs and landmarks are authored on each branch. | Needs views from each approach. |
| PAC-001 Rhythm | Unknown | No first-visit timing exists. | |
| REP-001 Return visits | Outside scope | | |

## Narrative depth

The vault has 14 rooms, not counting Hollowmere. These are planned paths, not recorded ones.

| Route | Rooms | What it carries |
| --- | ---: | --- |
| Shortest success | 10 | Camp, mural, cistern, Tollhouse, Registry, Shaft, Belfry, bridge, burial hall, treasury. Every speaker except Tor is on the way and can be passed without a word. |
| With the armoury and chapel | 12 | Adds the axe and practice. Adds little story. |
| Thorough | 14 | Adds the lock, Tor, the roll, the rite and the second ending. |

| Measure | Count | Guide for 11 to 20 rooms |
| --- | --- | --- |
| Principal characters | 4: Runa, Mara, Edda and Tor. Bryn and Halvar serve the opening. | 3 to 4 |
| Revelations | 3: the ferry stone is blank, the barrow was sealed before the roll arrived, and Ivar is on the roll. | 3 to 5 |
| Decisions | 3: whether to explore the armoury, whether to fight the Warden or slip past, whether to complete the crossing. | 2 to 3 |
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

*This describes the game before it could go on after the ending. The [third revision](#status-after-the-third-revision) repeats the retest.*

### NAR-001/05 · The village speaks as if the relic were still missing

**Major · high confidence that it happens, medium confidence in the impact.**

- **Evidence.** After the ordinary ending Runa asks again for the Namesake and Edda still offers the rite and sends the player to toll the bell. After the restored ending Runa tells the player to bring the relic to the well and says that she will meet them there. After either, Bryn and Halvar send the player down to Runa. The restored ending places Runa at the well, but she still sits by her fire in the barrow.
- **Impact.** The player has just been thanked by the whole valley, and the first person they talk to has not heard.
- **Alternative explanation.** None. The lines were written when the game closed at the ending.
- **Change.** Give each of them a line for the completed adventure, for each ending where it differs. Say why Runa is back at her fire, or move her.
- **Retest.** After each ending, speak to everyone. Nobody should ask for the relic, the roll or the rite, or point to a task already done.

*This describes the game before the [fourth revision](#status-after-the-fourth-revision), which repeats the retest.*

### INF-001/03 · A player without a lead gets no warning

**Minor · high confidence that it happens, low confidence in the impact.**

- **Evidence.** The well asks only when the player holds a lead. Someone who has passed Mara and Edda without a word returns the relic at once. They can then walk back, learn of the twelve names and find that the bell can no longer be tolled.
- **Impact.** They discover a loss that nobody warned them about, in a world that now remembers it.
- **Alternative explanation.** A warning would reveal the quest to someone who found none of it, which INF-001/02 set out to avoid. The speakers stand on the only way to the relic.
- **Change.** None recommended. The bell's prompt explains the loss. Reconsider if a player reports feeling cheated.
- **Retest.** Finish without a lead, then read the tally and visit the bell. The bell should say why it is too late.

### CRE-003/01 · Creatures placed as lessons

*This describes the game before the [second revision](#status-after-the-second-revision).*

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

### AGY-001/01 · The exit was closer than the story

**Major · reported by the owner in play.**

- **Evidence.** After the first hound, three paths opened at the bell. The stair to the keeper was straight ahead, the ferry story to the left and the equipment to the right. The shortest success crossed 6 of 14 rooms and met one speaker, who could be ignored.
- **Impact.** A player could finish without learning that anyone was missing from the relic, or meet the rooms in an order that told the story backwards.
- **Change.** Route the main path through the story. The stair has collapsed, and the view across it still shows where the path leads. The cost is a longer shortest route, from 6 rooms to 10.
- **Retest.** From the bell, reach the bridge without speaking to anyone. The route should pass Mara, the tablets and Edda, and no door should need a quest. Then finish the crossing in both orders.

### REW-004/01 · Equipment found by luck

**Minor · reported by the owner in play. The axe has since been compared in scripted fights, the shield has not.**

- **Evidence.** The axe and shield both lay in the optional armoury. The shield cuts the cost of a block from 15 stamina to 6 in every later fight.
- **Change.** Put the shield on the main path before the first fight. Leave the axe as an earned advantage against guards who raise a shield.
- **Retest.** Take the main path only. The shield should be offered before the hound. The bridge guard should fall to the iron sword alone.

### PRO-001/01 · Curious players stop earning early

**Minor · high confidence in the arithmetic, low confidence in the impact.**

- **Evidence.** Progress stops at 200 XP. The mural (100), hound (50), crab (25) and moth (25) reach that exactly, so the Bell Warden, bridge and keeper then add nothing. The chapel route reaches it with the wisp. A direct player arrived at the keeper with 175. Since the second revision every route reaches the cap by the bridge guard.
- **Alternative explanation.** The cap keeps the keeper fight even across routes, which the spec asks for.
- **Change.** None recommended. The rite, equipment and shortcut already reward those fights. Reconsider only if a player remarks on it.
- **Revision, 24 December 2026.** The owner chose to raise the cap in [#461](https://github.com/barnabyg/fierceRPG/issues/461). Rewards are unchanged.

  | Route | Before the keeper | With the keeper |
  | --- | --- | --- |
  | Direct, past the crab and the Warden | 200 XP, level 3 | 300 XP, level 3 |
  | With the wing and the shrine, past the crab and the Warden | 290 XP, level 3 | 390 XP, level 4 |
  | Everything | 340 XP, level 3 | 440 XP, level 4 |

  All three routes still meet the keeper at level 3 with the same points, which keeps the evenness that the cap gave. The crab, Warden, bridge and keeper now add XP whenever they are fought. Before the keeper, the optional fights bring level 4 closer but no extra level.
- **Skills, 24 December 2026.** Long Guard, Riposte and Second Wind change what a player does with a block, and only one can be learned before the keeper on any route. Measured: each works as its text says with the sword, dagger and shield, or the axe for Riposte (`SkillFight`). Counted, not played: the [hits that a riposte saves](combat.md#why-these-skill-amounts). Unknown: which one players take, and whether it changes how they fight.
- **Striking and stamina skills, 24 December 2026.** Heavy Hand, Breaker and Steady Breath complete the six, so one of six can be learned before the keeper. Measured: each works as its text says, and Breaker stops the hound, the keeper and the crab only with the axe (`SkillStrikes`). REW-004/01 made the axe the reward for the optional wing, for use against raised shields. A sword with Breaker now opens them too, so the shield takes half of that blow. Counted, not played: the axe still fells a sentinel for [less stamina](combat.md#why-these-skill-amounts). Known limit: Breaker does next to nothing with the dagger, and its description says so. Unknown: whether a player finds any of the three worth a point over the guard skills.
- **Fights, 24 December 2026.** [Full results](combat.md#builds-in-the-barrow).
  - **Measured with scripted fighters.** The standard fighter and three contrasting builds finish the four fights of the direct route with the iron sword, no armour and no tonic. The points of one build heal: with half the guards failing, Vigour gives the Duellist back the 24 health lost to the moth. That build also wins with the healing withheld, so it decides nothing. With perfect blocks nobody is hurt. With half the guards failing, the standard fighter takes 64 damage and each build 44. No attribute or skill is required. Heavy Hand was useless with a sword at 30%, so it is now 40%. Endurance and Steady Breath help least: one blow fewer for a careful sword fighter.
  - **Counted.** Breaker with the axe can stop the hound, the crab or the keeper once at most, because the second such strike fells them.
  - **Unknown.** Whether players notice the growth, which builds they choose, whether the fights feel easier or better, and how hard they are for a person. A scripted fighter knows every opening and never misreads an attack.
- **Retest.** `BalanceTable` and `BalanceRoute` repeat the comparison. `Levels` earns every award and checks 340, 440 and 490 XP. `RouteDirect` and `RouteChapel` check the XP before the keeper on the first two routes. Whether players notice is unknown.

### INF-001/01 · The provisions sign from the forge

**Unverified, low priority.** Carried forward from the pilot. It needs a view from the anvil before payment, and nothing in this pass settles it.

## Memory and progress

| Decision | What the player can check | Assessment |
| --- | --- | --- |
| Is the main job done? | The pack shows the relic. The pause screen changes to the return journey. | Supported once the relic is held. Before that, see NAR-001/02. |
| What does the ferry quest still need? | The Belfry door names the missing lead. Mara repeats where the names went. Edda repeats the rite. The roll can be reread. | Supported, but only by walking back. |
| Is the crossing finished? | The stone, the relic's description, Mara, Edda and the Belfry bell all change. | Supported. Runa is the exception. |
| Is it safe to use the well? | If the ferry quest is unfinished, the well says that the names can never be restored afterwards and that the game goes on. | Supported after INF-001/02. |
| Is the relic returned? | It rests on the rim of the well and has left the pack. The road and the pause page send the player to Bryn for the next lead. | Supported. The speakers know too, see NAR-001/05. |

The player can now continue from the last save, so these checks also matter after a break. A quest log is not justified. If one aid is added, let the pause screen name a ferry lead the player already holds.

## Follow-up

1. Say who sealed the barrow, and why, if the blind readers’ question comes up in play.
2. Judge the rite in the game before changing it. All eight readers of the stills found it flat.

Keep these finding IDs when revising. For each change, record the revision, replay the retest and check the neighbouring route. Mark each finding resolved, persistent or unverified here.
