# Review the Hollow Vault opening

From the game root, run with Python 3.12, Node 24.13 and a sibling [reviewer](https://github.com/barnabyg/adventure-quality-review) checkout with dependencies installed. No build or save required.

```powershell
python Scripts/TestAdventureReview.py ../adventure-quality-review
```

The test renders the actual review and checks its conclusions. To read it, use PowerShell 7.4 or later.

```powershell
$export = New-TemporaryFile
python Scripts/AdventureReview.py > $export.FullName && node ../adventure-quality-review/src/report.ts $export.FullName Scripts/OpeningReview.json
```

Compare the bridge after each approach and the three camp balances. Expect unknown visibility. Omit OpeningReview.json for evidence alone.

OpeningEvidence.json maps the reviewed revision by hand. The exporter verifies SHA-256 of each cited UTF-8 file with LF endings and removes those checksums before printing version 1. It reads the working files. A missing or changed file stops export. Changes elsewhere can also affect gameplay, so use these conclusions only at the recorded revision. Before updating hashes, review all relevant changes, update citations and revision, and reassess the separate notes and test.
