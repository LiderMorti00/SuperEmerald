# Seeding Spanish from Pokeemerald Base Hispana

`import_pbh.py` fills empty `es` cells from
[Pokeemerald Base Hispana](https://github.com/ivaantxo/Pokeemerald-Base-Hispana)
(commit 74c8121f, based on pokeemerald-expansion 1.15.0). A string is taken
only when Super Emerald's English matches the English of expansion 1.15.0 for
the same file and key (`exact`), the same text apart from capitals, line
breaks or a speaker name (`adapted`), or a unique text found elsewhere in
1.15.0 (`moved`). PBH's all-caps terms are converted to current
capitalisation, speaker names go to the name bar (names from
`localization/glossary.csv`), and message box text is re-wrapped if needed.
Rows it fills are marked `PBH` / `PBH adapted` in `notes`. Strings it cannot
adapt safely are written to `pbh_review.json` and left empty.

    git clone https://github.com/ivaantxo/Pokeemerald-Base-Hispana pbh
    git clone -b expansion/1.15.0 https://github.com/rh-hideout/pokeemerald-expansion exp115
    SE_ROOT=$PWD python3 -I tools/loc/seed/import_pbh.py $PWD exp115 pbh build/loc
