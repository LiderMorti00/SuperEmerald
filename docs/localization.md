# Translations (English / Spanish)

Super Emerald builds one ROM per language from the same commit. English is
the code itself; other languages are swapped in at build time from CSV
catalogs, so game logic, flags, events and the save format are shared.

| Command | Output |
| --- | --- |
| `make` (or `make LANG_ROM=en`) | `pokeemerald.gba`, objects in `build/emerald` |
| `make LANG_ROM=es` | `pokeemerald-es.gba`, objects in `build/emerald-es` |

Both builds can live side by side: switching language does not clean the
other one, and the English ROM is byte-identical to a build without this
system.

## How it works

1. `make loc-dump` runs `preproc` over every C and assembly source exactly as
   the build does, and records each string: the file it is written in, a key,
   and a hash of its English text (`build/loc/dump`).
2. `make loc-extract` (runs `loc-dump` first) syncs `localization/text/` with
   the code: one CSV per source file, mirroring the source tree.
3. `make LANG_ROM=es` validates the CSVs, writes one table per source file to
   `build/loc/es/strings/` and passes them to `preproc -t`, which replaces
   each English string by the translation whose hash matches.

## The CSV files

```csv
key,en,es,status,notes
PetalburgCity_Text_CitySign,Petalburg City\n“Where people mingle with nature.”$,Ciudad Petalia\n...$,,
[ITEM_POTION].name,Potion,Poción,,PBH
```

| Column | Meaning |
| --- | --- |
| `key` | Where the text is: the label in assembly (`Label`, `Label#1` for the second string after it), or a name taken from the C code (`[ITEM_POTION].name`, `gText_Foo`). Keys that repeat in a file get `@` and part of the hash. Don't edit. |
| `en` | The English text as written in the code. Don't edit it here: edit the code and run `make loc-extract`. |
| `es` | The translation, in the same syntax as the code. Empty means the English text is used. |
| `status` | `stale:es`: the English changed after translating; review the translation and clear the flag. `obsolete`: the key is gone from the code (the row is kept with its translation until `make loc-extract PRUNE=1`). |
| `notes` | Free text. `PBH` / `PBH adapted` marks text taken from Pokeemerald Base Hispana; `HnS` / `HnS adapted`, text taken from Heart & Soul en castellano. |

Syntax rules, checked by the build:

* Keep the control codes: `\n` (new line), `\l` (scroll), `\p` (new page),
  `{PLAYER}`, `{STR_VAR_1}`, `{B_ATK_NAME_WITH_PREFIX}`... The placeholders must
  be the same as in English; line breaks may move.
* End with `$` exactly when the English does.
* Escape double quotes as `\"`. Every character must be in `charmap.txt`
  (`á é í ó ú ñ ü ¿ ¡ « »` are).
* Message box text (`data/maps`, `data/text`, `data/scripts`) must fit in
  208 px per line, measured with the game's font.
* Fixed boxes are checked too: item descriptions (3 lines × 109 px), move
  descriptions (2 × 154 px), ability descriptions (1 × 158 px) and PokéNav
  journal entries (5 × 212 px). See `BOXES` in `tools/loc/loc.py`.
* `{OA}` prints "o" or "a" by the player's gender (`¡Bienvenid{OA}!`). It only
  works in message box text.
* Speaker names use the name bar codes, as in English:
  `{TEXT_COLORS BLUE LIGHT_BLUE WHITE}Nombre:{TEXT_COLORS DARK_GRAY LIGHT_GRAY WHITE} `
  (`RED LIGHT_RED` for female speakers).

Errors stop the build and are listed in `build/loc/es/report.txt`, with
missing and stale strings. `make loc-report LANG_ROM=es` prints the whole
report; `make loc-stats` shows coverage. `LOC_STRICT=1` turns missing or stale
translations into errors.

## Updating a translation when the English changes

1. Change the English text in the code as usual and build.
2. Run `make loc-extract`. Changed strings keep their translation and are
   marked `stale:es`; new strings get an empty `es` cell; a string whose key
   changed but whose English didn't keeps its translation.
3. Translate the empty cells and review the stale ones (clear the flag).
   `make loc-report LANG_ROM=es` lists them.
4. `make LANG_ROM=es`, test, and commit the CSVs with the code change.

A stale translation is still used until it is reviewed, so the Spanish ROM
never shows English for a string that was translated once.

## Graphics with text

A PNG or BIN at `localization/graphics/es/<path>` replaces `<path>` in the
Spanish build: `preproc` and `scaninc` read `LOC_OVERRIDE_DIR` (set by
`localization.mk`) and redirect `INCGFX`/`INCBIN` paths whose source exists
there, including generated files (`x.png` also replaces `x.4bpp`, `x.bin`
replaces `x.bin.smolTM`). Keep the same size and palette indices as the
original; the English build never sees these files.

A translated image only replaces pixels: palettes (`.gbapal`) always come from
the original files, so a translated graphic is drawn with exactly the English
colours. To change a palette on purpose, add `x.pal` next to the override.

`types/move_types.png` is the 26 type icons stacked in the order of
`graphics_file_rules.mk`. After editing a translated type icon, regenerate it
with `python3 tools/loc/stack_types.py es`.

Adding or removing an override needs no manual cleanup: `scaninc` records in
each `.d` which override files it looked for and which existed
(`LOC_PROBE_*`/`LOC_FOUND_*`). When that set changes, `localization.mk` rescans
the affected sources and rebuilds their objects on the next `make LANG_ROM=es`.
After changing `tools/loc_override.h`, rebuild the Spanish ROM from scratch
(`rm -rf build/emerald-es`).

## Code that changes with the language

Grammar that strings alone can't express is handled under
`#if LOC_LANG_ES` (defined only by `make LANG_ROM=es`; `GAME_LANGUAGE` is an enum and can't be compared in `#if`): "salvaje"/"rival" after the Pokémon's
name in battle, "Base de NOMBRE" for secret bases, no possessive on the ability
pop-up, "Pokémon Geco Bosque" word order, metres/kilograms with a decimal comma
(`include/config/general.h`), the shorter "Pot." label in the HGSS Pokédex move
box, and item plurals. `src/data/item_plurals_es.h` is generated: edit a
`pluralName` row of `items.h.csv` (or the word lists in
`tools/loc/item_plurals.py`) and run `python3 tools/loc/item_plurals.py --write`.

Each block ends with a `#line` directive so the English line numbers (used in
assert messages) stay the same and the English ROM is byte-identical.

## What stays in English

* Easy Chat words (pending, planned for a later update). The words-by-letter
  index (`src/data/easy_chat/easy_chat_words_by_letter.h`) is hand-written and
  the repository has no tool to regenerate it, so the whole Easy Chat system
  is kept in English for now (rows noted `EN: Easy Chat`).
* The debug menu and `test/`.
* The "STATS" tab of the HGSS Pokédex (as in PBH) and the "Lv" glyph of the
  font.

## Terms

`localization/glossary.csv` lists the Spanish name used for each term
(characters, places, mechanics), with the source consulted. Official names
follow WikiDex; Super Emerald's own terms are recorded there too.

## Credits

Part of the Spanish text comes from
[Pokeemerald Base Hispana](https://github.com/ivaantxo/Pokeemerald-Base-Hispana)
(rows marked `PBH` in `notes`), adapted to current capitalisation.

Most translated graphics also come from Pokeemerald Base Hispana; the title
screen, status icons, trainer card headers, battle L buttons, HGSS Pokédex
labels and Kanto trainer card were adapted to Super Emerald's
layouts.

Another part comes from
[Heart & Soul en castellano](https://github.com/SergioBonet/hns_es) by SergioBonet
(rows marked `HnS` in `notes`), matched against its English base,
[Pokémon Heart & Soul](https://github.com/PokemonHnS-Development/pokehns-expansion) 2.0.6.
Credit chain: Pokémon Heart & Soul → pokeemerald-expansion (RHH) → pokeemerald (pret).
