#requires -Version 7.2
. "$PSScriptRoot/Scenery.ps1"
# Only install the two ferry meshes. The lock and sounds share the original exporter.
$materials = 'Vault/M_Iron.uasset', 'Vault/M_Bronze.uasset', 'Vault/M_Oak.uasset',
'Vault/medieval_wood*.uasset', 'Puzzle/*Heartwood*.uasset', 'Supplies/M_Hide.uasset'
Invoke-SceneryBuild -Name Ferry -Dependencies $materials `
    -Packages 'Crab/WreckDeck.uasset', 'Crab/WreckStrakes.uasset' `
    -ExportScript "$PSScriptRoot/CarveCrab.py" -ImportScript "$PSScriptRoot/ImportCrab.py" -Minutes 15
