# Does a shared material earn its place?

Use this procedure when deciding whether to invest in a reusable finish. For ordinary production, follow the [asset guide](environment-art.md#production-sequence) and use the best available method for the brief. A competing build is only useful when the result could change a decision.

The [loose pail trial](trial320/decision334.md) is a warning about what to measure. Through one revision, shared finishes took 1.40 minutes against 1.80 for fresh finishes. Total production took 16.17 against 14.97 minutes. The makers built different shapes and the judges preferred the fresh pail in both locations. That tells us which pail to keep. It leaves the effect of material reuse unresolved.

## 1. Define a fair job

The coordinator records the following in the issue before a maker opens the inputs.

| Decision | Fill in before starting |
| --- | --- |
| Question | Which finish, intended uses and likely number of distinct future fits justify the trial? What saving would change the decision? |
| Quality | Set the target, acceptable differences, hard failures, performance limits, named viewing distances and one withheld view. Use [Q4 for a finished family](asset-library.md#library-acceptance). |
| Scope | Choose **mapping and finish** or **finish only**. Use the same scope for the entire comparison. |
| Boundaries | Name the output, launch command, machine, tool versions, permitted inputs, support, equal time limit and revision allowance. Record rights and spending limits. |
| Measurement | Name the primary measure, timing precision, expected noise, one-off costs, maintenance horizon and how to handle incomplete attempts. |

Use two existing, rights-cleared shapes with different demands. A useful first pair is a broad flat timber panel with iron fittings and a curved staved vessel with hoops. Start with a surface-free export of each. Keep the installed art as a hidden visual control. Do not give either maker an existing finished version of the fixture.

**Freeze one input per shape.** Record its revision and SHA-256, units, axes, pivot, bounds, topology, vertex positions, normals, material regions, collision and LODs. Give both methods the same input bytes. Keep the scene, transforms, light, exposure, reference material and export settings fixed. Render a plain grey copy to confirm silhouette, scale and contact before timing.

- For **mapping and finish**, remove authored UVs, paint masks and finish-specific data. Allow independent UVs, texture baking and surface masks. Preserve the underlying shape. Count the mapping work.
- For **finish only**, supply identical UVs, tangents, texel density and masks. Verify they survive. This answers a narrower question about shading on prepared assets.

After import compare the geometry and assignments against the control. Exporters can split vertices at UV seams. Compare the triangles in object space and their material regions when vertex counts differ. If the shape needs repair, fix the common input and restart the affected pair. Keep the abandoned time visible. Record a method that cannot fit the shape without geometry edits as incompatible.

## 2. Rotate makers and isolate submissions

Give everyone the same raw maps, neutral tools, brief and output requirements. The shared method also gets the pinned library recipe and documented controls. The fresh method starts from the raw inputs. Keep each submission in an isolated workspace. Exclude finished atlases, competing outputs, earlier solutions and other makers’ timings. Log any extra help.

| Maker | First task | Second task |
| --- | --- | --- |
| A | Flat · shared | Curved · fresh |
| B | Flat · fresh | Curved · shared |
| C | Curved · fresh | Flat · shared |
| D | Curved · shared | Flat · fresh |

Start with A and B as a screening run. C and D repeat with the shape order reversed and no access to the first pair's work. Each maker crosses methods without remaking the same shape. Use fresh agent contexts and record the same model and effort settings for automated work. For people, record prior experience and possible learning effects. A shared-first maker may remember the recipe. Report order effects and repeat with fresh makers if they could explain the result.

Seal the output hashes, ledger and packaged views before feedback. Keep feedback private to each maker. Allow one consolidated revision per submission by default. Recheck the fixed inputs and seal again. Retain all failures and pre-revision evidence. An incomplete screen can rule out a method for this use, but cannot justify expanding it.

## 3. Measure the work

Copy the [blank ledger](material-effort.csv) into the trial record. Use one row per work interval, with UTC times and seconds. Use zero for measured absence and `unknown` for missing values. Give every retry its own attempt number. Link evidence using an opaque submission ID until review is locked.

| Account | What belongs here |
| --- | --- |
| Common preparation | Neutral geometry, common capture setup, shared references and test scene. Count once. |
| Method setup | Extraction, documentation, authoring tools, training and initial validation attributable to one method. Separate prior investment from new spend. |
| Recurring production | Discovery, mapping, finish, import, packaging, review, repairs and verification through the agreed quality target. Record each phase separately. |
| Maintenance | A second maker applies the same requested adjustment to each method, checks a sibling, restores the original and records time. |
| Queue | Exclusive machine reservation or unrelated interruption. Keep visible outside production. |

Record active human and agent time separately. Machine-only wait is time when the maker could do no other work on this task. Report elapsed time from the union of intervals, excluding queue time. Avoid adding overlapping work twice. Mark estimates and the measurement resolution. Record purchases, recurring fees, compute and unknown charges separately. A zero purchase total does not establish a zero production cost.

## 4. Judge before revealing the method

Capture both outputs using the same camera path, source resolution, exposure, compression, frame rate and duration. Match these at capture, including repeated groups. If one view differs, recapture it or label the comparison inconclusive. Keep a single example, a rotated group, close and ordinary distances, moving views, firelight and shade. Check fitted grain, repeated patterns, contact wear, seam leakage and glints. Score obscured views separately.

Two independent judges first lock absolute grades against the agreed references. Then randomise the labels and order separately for each judge. Record preferences, ties and regressions for each use. Reveal identities and time only after both reports are locked. Report sampled frames, continuous playback and human play separately.

For unequal quality report time to the agreed bar where both reached it. Record failures and time spent when they did not. Never count an abandoned attempt as a saving. Keep the player preference, library grade, measured speed and resource costs separate.

## 5. Decide and record

For each matched shape and maker pair, subtract shared time from fresh time. A positive difference favours reuse. Show each result through revision, the range and the effect of reversing order. Report mapping, finish, total production, installed bytes and resident memory separately. Do not pool estimates of agent activity with elapsed machine time.

Calculate payback in one unit at a time. Divide extra setup and fixed maintenance by the recurring saving per distinct fit after variable maintenance. Round up. If the denominator is zero or negative there is no measured payback. If changing plausible inputs reverses the decision, report uncertainty. For example, the pail's apparent 0.40 minute surface advantage would need 17 fits to recover 6.5 minutes of setup. The full production figures show no such return.

| Outcome | Action |
| --- | --- |
| Comparable quality and repeatable savings above noise across shapes and orders, with plausible demand beyond payback | Recommend reuse for the demonstrated cases. Check release readiness separately. |
| Benefits limited to one use, repetition defects, split preferences, order sensitivity or overlapping uncertainty | Retain the useful option for that use. Name the specific change worth testing next. |
| Failed quality, incompatible fit or no credible return | Stop expanding on efficiency grounds. Document any separate artistic, storage or maintenance rationale. |

Return the result to the [asset record](asset-record.md#decision). Keep recipes and the review key with the library. Link approved public evidence to the affected game rows only when a game change is proposed. Before adoption, run the [release checks](asset-library.md#library-acceptance) on the exact winner, even if the comparison used the other method for an earlier rehearsal.

## Copy into the trial issue

Keep this sheet private until scoring is locked. Give makers only their assigned brief and judges only the agreed references and anonymous media.

- **Decision and expected distinct uses** —
- **Scope and common input hashes** —
- **Tools, rights, permitted references and shared setup** —
- **Primary measure, meaningful saving, noise estimate and maintenance period** —
- **Quality target, failure conditions, time and revision limits** —
- **Camera paths, repeated group, held-back view and performance budget** —
- **Maker assignments, sealed submissions and [ledger](material-effort.csv)** —

| Pair and shape | Shared / fresh IDs | Grades and preference | Surface seconds saved | Production seconds saved | Maintenance difference | Weakest view or confounder |
| --- | --- | --- | ---: | ---: | ---: | --- |
| A/B flat | | | | | | |
| A/B curved | | | | | | |
| C/D flat | | | | | | |
| C/D curved | | | | | | |

- **Payback range and assumptions** —
- **Use, revise or stop, with limits** —
- **Chosen revision and evidence for installation, rebuild, variation and recovery** —
