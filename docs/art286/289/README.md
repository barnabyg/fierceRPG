# VLT-05B · Strapped bedroll · #289

I3 · Q2 provisional → Q3. At Bedroll the table dominates. From BedrollNear the
woven stripe runs flat between two faint bands. Neither a coil nor its weight
is apparent. Test deeper compression, a raised lap and coiled ends at unchanged
placement. The low angle is diagnostic. Judge visibility in Journey and Vault.

Journey’s Runner control puts the tonic and Runa ahead of the dark blanket.
The Bedroll motion sheet keeps the end faces mostly hidden. A raised front
edge and stronger interruptions in that stripe should help even from the front.
Use [Read’s paired ties and the camp bedding on timber](../287/References.md)
for silhouette and scale. The strap pressure is inferred. Original procedural
work in [roll()](../../../Scripts/WeaveCamp.py) reuses the project’s Wool, Iron
and Bronze and preserves the wrapper’s longitudinal and angular coordinates.
The newly shaped ends use planar wool UVs. No downloaded inputs or new rights.

## Construction check · 17 December 2026

From the root with Blender 5.2.2 LTS d13f752e3b9c on PATH, run on this
ticket’s tree and separately on fdd046a.

```powershell
Blender -b -t 3 --factory-startup --python-exit-code 1 -P Scripts/WeaveCamp.py -- (New-Item -ItemType Directory -Path "Saved/Roll-$([guid]::NewGuid())").FullName
```

Local proof in the art289 worktree at Saved/proof.txt, Saved/check.py and
Saved/export3. Compare the two TravellersKit FBXs with
[the surface reader](../../../Scripts/Village/check_grain.py) on faces
below 10 cm. All 13,960 runner faces match including UVs and material.
All four PNG files match by bytes. No collapsed UV triangles on the roll.

Measure wool above 10 cm. The lowest point moves from 21.599 to 23 cm,
the [crossbar top](../../../Scripts/CarveSupplies.py). Within 3 cm of its
centreline 39 vertices touch within 1 mm, up from two. Peak height within
10 cm of the middle minus peak within 3 cm of each strap centre goes from
3.09 and 3.18 to 4.89 cm each. Inside a 10 cm radius at each end beyond
44 cm from centre there are now 799 distinct points per end, previously
zero. The spiral is sculpted relief on one closed shell.

SHA-256 for this isolated pass, before shared integration. FBX metadata
can change between runs.

| Input or output | SHA-256 |
|---|---|
| WeaveCamp.py | 47AC46293460BABF8A716F147C92C845AD9ECB07D988131946589C7A9469F2AA |
| Original FBX | 700982FBB3F9A952A59DA2A408797ACF7287EAF616EE9C58485EDADF63325692 |
| Trial FBX | 2632B25088D1F1218C413EBEAE395B27B70744EB534EDF835C1E001ABA796330 |

Ruff format, lint and mypy passed. Estimated maker time 5 minutes including
1 minute adjusting end clearance, sampling and types. £0 spent. No wear pass.
Use the [shared build, import, launch and timing checks](../287/README.md).
Pending packaged construction, ordinary Journey and Vault, motion, independent
review and timing. Circle the table and check whether the coils and pressure
remain readable in shadow. Check both supplies remain visible, collect both,
read the journal and return to the aisle without obstruction. Retain Q2
provisionally until the comparisons establish a gain.
