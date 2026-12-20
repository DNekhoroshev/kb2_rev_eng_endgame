# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## What this repository is

A reverse-engineering study of the 1993 DOS game **King's Bounty 2** by Sergey Prokofiev, plus a Java 21 / LibGDX continuation called **Malgrimia** (the sixth continent, which the original cuts off with "КОНЕЦ ПЕРВОЙ СЕРИИ"). The repo language is Russian: documentation, UI strings, code comments, and test names are in Russian.

- `docs/` — reverse-engineering knowledge base: `assets_format.md`, `data_structures.md`, `game_mechanics.md`, `function_map.md`, `KB2.EXE.c` (Ghidra decompilation), `strings_cp866.txt`, and `malgrimia_design.md` (the approved design: save mapping, balance, map, architecture).
- `reverse/` — exported assets (`export/png`, `export/json`) and Python analysis scripts.
- `game/` — the Maven multi-module implementation (the actual deliverable).
- `task/task1.md` — original assignment.
- `KB2.EXE` - executable file of original game

## Commands

Run Maven from the repository root against `game/pom.xml` (there is no root POM).

```powershell
# Full build + all tests; produces game/kb2-desktop/target/malgrimia.jar (shaded, runnable)
mvn -f game/pom.xml clean package

# All tests only
mvn -f game/pom.xml test

# One module (use -am to build its dependencies)
mvn -f game/pom.xml -pl kb2-model -am test

# One test class / one method
mvn -f game/pom.xml -pl kb2-model -am test -Dtest=BattleTest -Dsurefire.failIfNoSpecifiedTests=false
mvn -f game/pom.xml -pl kb2-campaign -am test -Dtest=UndinBossTest#waterShieldAbsorbsFirstHitButNotSpells -Dsurefire.failIfNoSpecifiedTests=false

# Run the desktop game
java -jar game/kb2-desktop/target/malgrimia.jar
# Optional: directory scanned for *.KB2 / KB2.DAT saves and autosave.json (default: ./saves)
java -Dkb2.saves=C:\path\to\saves -jar game/kb2-desktop/target/malgrimia.jar
```

Build requires JDK 21+ (`maven.compiler.release=21`) and Maven 3.9+. LibGDX 1.13.1 is pulled from Maven Central; the shaded jar embeds all dependencies.

### Python reverse-engineering scripts

Scripts live in `reverse/scripts/` and use only the standard library. They resolve the repo root as `Path(__file__).resolve().parent.parent` and expect to sit in `<repo>/scripts`, with `KB2.EXE` at the repo root — the files were moved under `reverse/` and `KB2.EXE` now lives at `game/kb2-legacy/src/main/resources/legacy/KB2.EXE`. Before running `index_kb2.py`, `show_func.py`, `dis86.py`, `ds_xref.py`, `dump_save.py`, `build_map.py`, `check_malgrimia.py`, or `unpack_assets.py`, either copy/symlink them into `<repo>/scripts` or adjust `ROOT`/paths.

Useful scripts: `dump_save.py` (save fields), `save_layout.py` (byte layout), `balance_sim.py` (battle balance simulation), `build_map.py` (regenerates `map.json` from `docs/maps/malgrimia_scheme.txt`), `check_malgrimia.py` (map reachability), `show_func.py` / `dis86.py` / `ds_xref.py` (EXE analysis).

## Architecture

Four Maven modules under `game/` with a strict dependency chain:

```
kb2-model (core.model, core.model.battle)   — pure Java, no Gson, no LibGDX
   ↑
kb2-legacy (core.legacy)                    — + Gson; parses original KB2 resources/saves
   ↑
kb2-campaign (core.campaign.malgrimia)      — + Gson; Malgrimia content and campaign logic
   ↑
kb2-desktop (core.view)                     — + LibGDX/LWJGL3; rendering, input, main class
```

Never add LibGDX to the three lower modules: all game rules must stay headless and JUnit-testable.

### `kb2-model` — original rules

- `Hero`, `Army` (10 slots: 0–4 front, 5–9 reserve), `SpellBook` (14 spells matching `DS:D158` order), `Inventory`, `Workers`, `AncientMap`, `TroopType`, `TroopCatalog`, `Ability`.
- `TroopType` carries explicit abilities (`Ability`) instead of inferring behavior from the troop id; original troops are loaded from `legacy/troops.json`, Malgrimia troops from campaign `troops.json`.
- `WorldMap`: 66×66, stored **column-major** `[x][y]`, tile code `(bank << 4) | index`; terrain autotiling mirrors `FUN_25ef_0ca5`. Special Malgrimia tiles: `0x90` black rock, `0x91` locked gate, `0x93` deep water.
- `battle.Battle` (6×5 field, `BattleStack` keeps `count` and HP `pool` separately), `Damage` (formulas from `game_mechanics.md` §4), `EnemyAi`, `BattleRule` hooks for special fights, `BattleSettings`, `Rng` (Borland `Random(n)` semantics: argument truncated mod 65536).
- **Intentional fidelity:** original quirks are reproduced on purpose (e.g. `Damage.apply` kill-count rounding, resurrection behavior, flying units spending a turn to fly). The only documented fix is the infinite week-end loop when `gold == upkeep`. Do not "correct" these without updating docs and tests.

### `kb2-legacy` — original resources and save import

- Original assets are bundled in `kb2-legacy/src/main/resources/legacy/` (`KB2.EXE`, `KB2.FNT`, `MAPS.TXT`, `*.PIC`, `TESTSAVE.KB2`, `troops.json`) and read via `LegacyResources` classpath access.
- `LegacySave`: raw save is exactly **27,729 bytes** = 2,727 flag bytes + 25,002 data bytes; `file = 2727 + (DS − 6FE2h)`; flag at `DS:y` is bit `y − 1AACh`. The full raw file is kept so unparsed fields survive.
- `SaveImporter`: maps the save into `ImportedGame` (`Hero`, `AncientMap`, difficulty, host state, murlants, `LegacySave`). The authoritative field mapping and expected values from `DIMA.KB2`/`TESTSAVE.KB2` are in `docs/malgrimia_design.md` §2 and asserted by `SaveImporterTest`. When the mapping changes, update `SaveImporter`, the test, and §2 together.
- Gotchas: an empty army slot is identified by `type >= 100` (code treats `type >= 30` as empty); weeks are not validated against ≤200; murlant records come from the save and use `cost` low byte as life weeks / high byte as body type.
- `LegacyWorld.read` parses original maps/castles/towns/dwellings/armies for completeness, but Malgrimia does not depend on it.
- `PicDecoder` decodes EGA 640×350 screens (4 planes in order 3,2,1,0, RLE) and 96×60 sprite banks; index 10 is transparent. `FontDecoder` handles the 240-glyph 8×8 CP866 font and encodes UTF-8 strings to IBM866.

### `kb2-campaign` — Malgrimia

- Content is data-driven from resources `campaign/malgrimia/`: `map.json` (66 rows by Y, start point, objects), `garrisons.json` (balance and enemy stacks as HP shares), `troops.json` (new troop types 30–33, 40). Tests pin these numbers (`CampaignContentTest`); `map.json` is generated from `docs/maps/malgrimia_scheme.txt`.
- `EntryGate`: a real campaign requires all 5 ancient-map parts and difficulty `3` ("Игра"); otherwise the UI starts a **trial campaign** ("Пробный поход") marked in UI and ending. None of the bundled saves currently satisfy the gate.
- `Campaign` is the pure-logic state machine: movement, time (52 weeks × 200 points), workers, dwelling recruitment, the town menu, fortresses G1–G4, seals, traps, castle stages. `CampaignState` is the whole mutable state and is serialized by `CampaignSave` to `autosave.json` (JSON DTO, no model internals) before assaults and on resume.
- Town menu (`Campaign.townMenu`, original §3.5–3.6): 1) contract on the next uncaptured fortress G1–G4 (estimate `V div 100`, reward `loot div 10` on capture), 2) ship for $500 placed on the nearest water cell by the original 3×3 scan (tile `WorldMap.SHIP` 0x0E; cancel from any town while ashore), 3) random fortress info with qualitative stack sizes (`qualitative`: 30/100/250/500 → Несколько/Немного/Много/Толпа/Армия), 4) town spell (assigned at start via the 0BDA table, price `SPELL_PRICES`, needs room in `SpellBook`), 5) siege engine $3000 (`hero.siegeEngine` gates castle/fortress gates), 6) workers (screen order плотники/лесорубы/землекопы/камнетесы, 500/500/800/800, stock per town from `map.json` `workers`, poor-discount rule when gold < 5001, refill of one random town every other week), 7) market (7 goods, `marketSpread` per town from `map.json`, refresh on town change or >40 steps after `leaveMarket`, Tab buy/sell, convoy/`maxBuy` persisted). Town state lives in `CampaignState`/`CampaignSave` (`contractId`, `shipX/Y/Under`, `aboardShip`, `townSpells`, `townWorkers`, `market*`, `convoy`, `maxBuy`, `marketSteps`, `weekParity`); old autosaves load with defaults.
- Sailing uses `Campaign.move` and the same 5×5 `MapViewport.at` as desktop rendering. On board (`aboardShip`), ship coordinates follow the hero and sprite 0x0F overlays the terrain. A water step must leave land visible in the destination viewport, including corners. Water, deep water, bridges and ships do not count as land. Landing restores the parked ship (0x0E) on the previous cell with its terrain saved in `shipUnder`. Town and dwelling dialogs keep the hero aboard. Workers, assaults and ship cancellation require landing.
- Enemy scale `A0 = max(15000, hero.authority at landing)` is fixed at landing; stack counts are `max(1, share · A0 div hp)`. `Garrisons` builds stacks, `UndinBoss` scales Undin's HP/attack, `UndinRule` implements the Tide (every 5th enemy turn, −10% current HP of hero stacks); seals (`Seals`) gate the Dark Castle; stages are `T1`, `T2`, `T3`.

### `kb2-desktop` — rendering and game loop

- `DesktopLauncher` (main class `core.view.DesktopLauncher`) starts LibGDX LWJGL3, 1280×700 window, internal canvas 640×350 (EGA palette, 16 colors).
- `MalgrimiaGame` is the single `ApplicationAdapter`: `START → MAP → BATTLE → VICTORY/DEFEAT`, dialogs, keyboard handling. It renders into `Canvas` (an `int[640*350]` RGB buffer), copies to a `Pixmap`/`Texture`, and scales the quad.
- `Assets` loads legacy PIC/FNT resources from the classpath and optional external PNG sprites for new troops. External PNG lookup order: `assets/malgrimia`, `game/assets/malgrimia`, classpath `/assets/malgrimia/`; names `troop<id>.png`, `troop_<id>.png`, `<id>.png`, or aliases (`naids`, `tritons`, `moroki`, `krakeny`, `undin`; also `nayady.png` for 30). Missing PNGs fall back to recolored original sprites.
- Saves on the start screen: bundled `TESTSAVE.KB2` plus `*.KB2`/`KB2.DAT` files found in the save directory. Autosave is `<saveDir>/autosave.json`.

## Working conventions

- Keep the layering: rules and formulas go in `kb2-model`; legacy parsing in `kb2-legacy`; Malgrimia flow/content in `kb2-campaign`; only rendering/input in `kb2-desktop`.
- Reference original behavior by `FUN_*` and document facts as `[EXE]` / `[DOC]` / `[НОВОЕ]` in design docs, matching the existing style.
- When changing original-derived behavior, reconcile `docs/game_mechanics.md` / `docs/data_structures.md` / `docs/malgrimia_design.md` and the JUnit expectations (tests encode values from real saves and the EXE).
- Russian UI text goes through `FontDecoder.encode` (CP866, limited glyph set: `ё/Ё`→`е/Е`, `—/–`→`-`, `…`→`...`, `«/»`→`"`).
- The map coordinate convention differs by file: save maps are `[x][y]` columns; `WorldMap` is `[x][y]`; campaign `map.json` rows are indexed by Y.
