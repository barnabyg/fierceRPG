# Weapon art pass

This is the original game brief. See the [combined results](equipment/combined/README.md) and [refinement](equipment/refinement/README.md). For new work, apply the [library strategy](asset-library.md) to weapon families, grip lengths, sockets and fitting. Keep gameplay statistics and rewards in the game.

**Proposed · 15 December 2026 · [starting revision](https://github.com/barnabyg/fierceRPG/tree/5a93612)**

Start with the sword the player sees after Bryn’s lesson. Then test the same visual treatment across the counter at Halvar’s and underground. The aim is to make each item feel at home in this world and recognisable as it moves between the scene, the player’s hands and the pack.

Use the [production guide](environment-art.md) and one [asset record](asset-record.md) per family. Keep the current camera, lighting, gloves, animations, room layouts, interactions, item IDs, saves and game balance fixed. Keep shop decorations decorative. Include shields because they share the frame with the weapons. Exclude new equipment, general room upgrades and creature redesigns.

## 1. Establish the baseline

Capture a clean packaged build at the starting revision or record the newer revision used. Reconcile the [register](asset-register.md) with [item definitions](../Config/DefaultGame.ini), actual placements and the views below. Save a full frame and a short moving sequence for each primary view. Record pose, resolution, graphics settings, exposure conditions and hardware. Reuse existing walks where they show the item clearly. Add repeatable close views for gaps before editing art.

| Order | Existing art and current grade | Primary comparison | Check elsewhere |
| --- | --- | --- | --- |
| 1 | KIT-02 · Iron sword and Sunbrand · Q3 shared | First-person view after the smithy lesson and the same framing underground | Sunbrand in practice scenes, world model, gloves and both pack entries |
| 2 | SHOP-19 · [Halvar’s two displays](../Scripts/Village/shop.py) · ungraded | Both pairs of swords and their sun shields from the customer side | Closest legal view, opposite bay, Halvar and full counter composition |
| 3 | KIT-03 · Cistern dagger · ungraded | Cistern pickup in pool light and first-person view | [Fare counter](../Source/HollowVault/VaultFareCounter.cpp), pack and practice scenes |
| 4 | KIT-04 · Hand axe · Q3 and KIT-05 · round shield · ungraded | [Armoury](deep-vault/Armoury.jpg) pickups in forge light and both items in frame | Daylight, shield reverse, current gloves and portraits |
| 5 | FOE-03 · [Sentinel](../Source/HollowVault/VaultSentinel.cpp) mace and shield | Moving figure against the forge | Nearest visible pose and separation from armour |
| 6 | FOE-07 · [Bell warden](../Source/HollowVault/VaultBellWarden.cpp) clapper | Moving figure in the belfry | Contrast against the casing and floor effect |

Both enemy grades are Q3 for the whole character. Assess their equipment separately before deciding whether it needs work. Check UI-03 portraits at actual pack and trade size throughout. Record missing evidence as unknown. Reorder steps 3–6 if the baseline shows a larger visible problem. Skip changes where the existing art already meets the target.

## 2. Prove the look on one family

The [iron sword and Sunbrand](../Config/DefaultGame.ini) currently share their world art, held art and portrait. Compare them side by side before committing to separate assets.

1. Generate an original study using the current game frames. Show plain, workaday Hollowmere iron alongside a silvered Sunbrand with the vault’s sun motif. Include a shop panel in the study so the colour choices can be judged across the room. Save the prompt, inputs, alternatives and chosen crop. Ignore invented scenery and cinematic light.
2. Pick two or three visible goals from the study. Start with broad reflections that move smoothly, a readable contrast between metal and worn leather, and a sun motif that remains legible at game scale. Compare with independently sourced gameplay at similar framing.
3. Change the first-person iron sword first. Check the [existing ready view](deep-vault/Play-Awake.jpg) against fresh matched frames in daylight and low light. Watch for white streaks, flat grey surfaces, shimmer and overlap with the glove. Stop after two unsuccessful revisions and record what is limiting the result.
4. Try the Sunbrand treatment using the same editable source. Compare unnamed views in random order. Can a reviewer tell which belongs to Bryn’s lesson and which carries the vault motif, and explain why? Keep distinct appearances only if the difference survives normal play. If retained, register the variant and carry it through the world art and portrait in the same change. Verify actual item availability before claiming a placement on the main route.

**Decision** — Keep a clear improvement at player distance that survives motion and a clean rebuild. If only the enlarged crop improves, keep the cheaper version. Record the cost of the first design separately from the variant.

## 3. Test transfer in the shop

Halvar’s displays are built separately in the shop generator. A change to the player item leaves both bays untouched. Try one bay first, retaining the green and red identities and the central sun. Use broad areas of light and dark that hold together across the counter. Compare the changed bay with its own baseline under identical lighting.

Check whether the display reads as merchandise while Halvar’s face remains the first focus during conversation. If detail disappears, simplify it. If shadow hides the entire display, record a SHOP-01 lighting dependency and leave lighting for a separate comparison. Apply the accepted treatment to the other bay, then reveal the held-back [Turn](shop02/left/Turn.jpg) view. Recheck both cabinets, counter, trade screen and the room in motion.

**Decision** — Record which colours, finishes and source controls transferred, what needed adapting for distance, and the extra minutes for the second bay. Share only what improved both settings.

## 4. Complete the dungeon pass

Give the dagger muted copper accents that remain distinct in cool light. Check the axe and round shield together for separation between dark iron, warm wood and bronze near the forge. Preserve the visual link between each pickup, portrait and first-person appearance. Review them individually before accepting the pair.

For the sentinel and warden, judge the complete moving figure first. Limit changes to equipment whose outline or material disappears against the figure or room. Preserve the existing visual cues and timing. Reserve a moving view from a different angle for final review of each encounter.

## 5. Acceptance and handoff

- **Visual review** — For refinements, ask an independent reviewer to grade the candidate against its study and comparable professional gameplay first. Record that judgement before showing the old build. Randomise matched A/B pairs for a separate preference check. Record first focus, preference, ties and regressions per view. Require a win in the primary view, no material regression in the held-back view or motion, and a specific explanation of what improved. Keep a useful Q3 improvement if warranted. Award Q4 only with the independent gameplay comparison and motion evidence required by the register.
- **Reproduction** — From tracked inputs, repeat the export and import twice. Compare geometry, texture placement, material assignments and maps separately, allowing for file ordering. Check neighbouring assets and packaged frames. Extend the [grain check](../Scripts/TestGrain.ps1) approach to the affected generators where needed. Document any remaining variation.
- **Play and performance** — Run affected packaged shop, smithy, inventory, trade, route and encounter checks. Use the [Market](market/README.md) and [Deep](deep-vault/README.md) walks for matched motion and timings. Run GPU passes separately. Keep each measured segment below 16.67 ms p95 at 2560 × 1440 Epic on the reference RTX 3090 and investigate regressions against the matched baseline.
- **Cost** — Start at £0 purchases. Reuse project finishes first. Consider a generic licensed surface only after a visible shortfall survives a trial across two families. Record price, rights, expected reuse and time saved before requesting purchase approval. Track human and agent minutes, machine waits, rework, shared setup, individual assets and placements separately. Forecast remaining effort after the sword and shop trials.
- **Closeout** — Publish matched images, clips, timings, verdicts and unresolved gaps alongside the asset records. Update the register, grades, priorities and dated history for every affected placement. Distinguish manual checks from automation and record anything unverified.

### Manual review

From the repository root in PowerShell 7 with the Windows game build prerequisites installed, prepare and launch the packaged game with the [route check](deep-vault/README.md).

```powershell
pwsh -File ./Scripts/Game.ps1 Package -Tests HollowVault.Route -Launch
```

[Make a character](routes.md#make-a-character) first.

Visit Halvar and turn past both displays. Check the smithy result in daylight and underground. Inspect the cistern and armoury pickups, compare their pack images and watch the sentinel and bell warden in motion. Expect consistent colours and motifs, clear sightlines, stable highlights and unchanged prompts. Cover practice-only items separately in the packaged fixtures.
