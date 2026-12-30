# constitutio worklog

## 2026-12-26 — the shared table of declared values (Ginger Ale)

What it is: modules and plugins declare named, typed values; the game
reads them through handles; what anyone says about a value is a layer,
and layers resolve lowest to highest: module default, generator,
plugins in order, hand edits, progress. Live simulation state is not
here and is never logged.

Files:
- `constitutio_valor` — one tagged value, its form (type, range,
  options), checking, text form. Knows nothing about the table.
- `constitutio` — declarations, layers, resolution, edits, notices,
  reports, bindings. Works purely in memory.
- `constitutio_acta` — an edit layer joined to a log (historia on a
  volumen): undo, redo, checkpoints, suspended acts, upgrades.
- `constitutio_lectio` + `constitutio_canon` — STML module and plugin
  files. The canon checks the file's shape; the table checks values.

### Design

- **Everything is a cell.** A value, a field of a record, and a
  record's life are all cells. One layer's statement on one cell is a
  `nexus`. Enabling a plugin, removing a record or undoing an edit is
  then the same thing: mark cells dirty, re-solve them once at the end
  of the batch. Uncovering what was below costs nothing extra.
- **The result does not depend on insertion or hash order.** Rank
  decides; two generators may not speak about the same value (the
  second is refused). Lists come out sorted by id or by place.
- **An edit is checked whole, then logged, then applied.** With a log
  attached the ops are tried, rolled back, written, and applied through
  `constitutio_proicere`, the same path replay uses, so live and
  replayed tables cannot drift apart by having two code paths.
- **Three strictnesses.** Live edits obey state rules (is the record
  alive, does the id exist). Replay skips those: the act was legal when
  made, and plugins may differ today. Declarations and value checks
  apply always.
- **Record ids.** Each layer has its own space: `gen:rule:attempt`,
  `plugin.x`, plain hand ids, `progressus:x`. Two layers can never mint
  the same id. A generated id is only stable while the generator's
  rule and attempt numbering is: changing a rule's meaning needs a new
  rule name.
- **NaN and infinity are always refused**, also without a range;
  out-of-range is refused, never clamped; -0 becomes +0. `gradus`
  (step) is a hint for a panel, not a law: a float cannot hold a step
  exactly.

### Why historia and not the entity store

The entity store (entitas/persistentia) replays its whole log on open,
has no undo cursor, branches or checkpoints, stores properties as text
and does not record author or replaced value. historia has the first
four; the act text carries the rest.

### Logs

- Agenda hashes its whole state per act. Here every edit layer keeps an
  additive digest updated per operation, so sealing is O(operations).
- What cannot be understood is suspended, never dropped: unknown
  operation, newer act version, missing plugin, value no longer
  declared. It is listed with its reason, survives checkpoints and
  reopening, and `constitutio_acta_renovare` tries again.
- An act written in a plugin's name is suspended whole while the plugin
  is absent; one bad operation in an otherwise good act is suspended
  alone.
- STML attributes are raw both ways (see agenda.worklog.md), so text is
  percent-escaped; empty text is `%_` because the interner refuses "".

### Finds

- `chorda_ut_f64` accepts "0x10"; the value reader has its own
  whitelist of decimal characters.
- A canon can name ONE root element. Files here have two (`modulus`,
  `additamentum`), so the reader checks the root itself. Found by the
  first file test: every module file was refused.
- `chorda_aequalis` calls memcmp with a null pointer and length 0 when
  one side is an empty chorda. UBSan reports it; it is harmless in
  practice and older than this code, so it was left alone.

### Tests

`probatio_constitutio_fortuita` runs seeded random edits, undos, redos
and plugin switches against a slow, simple model and compares after
every step, with reopening into a second table. Planted faults
(winner comparison, undo of a plugin switch, dependency order, lost
operation in the act text, record life rule, unlinking, omitted
`infra`) all go red in one of the suites; the last was first caught
only when `probatio_constitutio_acta` got its drift section.

### Numbers (tools/constitutio_mensura.c, -O2)

| | Linux (WSL) | Windows |
|---|---|---|
| read through a handle | 1.9 ns | 1.8 ns |
| edit in memory | 0.9 us | 1.5 us |
| edit with log, checkpoints included | 53 us | 193 us |
| undo at 10,000 acts | 25 ms | 56 ms |
| open 10,000 acts | 42 ms | 89 ms |
| replay 10,000 acts from nothing | 38 ms | 68 ms |
| build 10,000 records of 8 fields | 29 ms | 44 ms |

Undo rebuilds from the nearest checkpoint (512 acts apart), so its cost
is bounded by that, not by the length of the log. A slider dragged live
should send one edit on release, or many edits become many undo steps.

### Limits

- No undo without a log; the in-memory table only has edits.
- Resolved text lives in the table's arena: replaced texts are not
  freed before `constitutio_destruere`.
- One log per edit layer. Listing abandoned branches works
  (`constitutio_acta_enumerare`, status RELICTUM); switching to one
  would need a new marker in historia and is not built.

## 2026-12-26: first real client (aura), and constitutio_mores

`constitutio_mores` is the helper that came out of converting `aura`:
one constant table of name, kind, offsetof, range, step and
description declares and binds a whole settings struct. The default is
read from the struct, so no number is written twice.

To convert another module:

1. `XMores` struct and `x_mores_ordinarii` in the module; it must work
   without the registry.
2. `lib/x_constitutio.c`: the `ConstitutioMos` table and one
   `x_constitutio_instituere`. Family of the module in `strata.stml`.
3. In the walker: a field in `AmbulatorConstitutio`, one call in
   `ambulator_constitutionem_creare`.
4. Tests: defaults equal the old numbers, one name per table row
   reaches its field, a value out of range is refused.

What the real use showed:

- Switching a plugin on from a start option has to go through
  `constitutio_grex_activare`, so it is a hand edit and is logged. There
  is no way to say "on for this run only".
- The loader does not say which plugins it added; the walker compares
  `constitutio_ordo_additamentorum` instead.
- The first `constitutio_ligata_scribere` after binding writes every
  value, changed or not. Call it once with VERUM at the start, or the
  count means nothing.

## 2026-12-26: on for this run only; what the loader added; first write

The three points above are settled.

**Run-only plugins.** `constitutio_additamentum_hoc_cursu_ponere`
switches a plugin on or off without an edit. It takes its usual place
in the plugin layer, so resolving and explaining are the same as for a
logged one, but the hand layer, its digest and the log never see it and
it dies with the registry. The state is a second flag next to
`volitum`; a plugin is on while either flag says so. What follows from
that:

- Also switched on in the log: it counts once. Undoing or reversing
  the logged switch leaves it on for this run; ending the run-only
  switch leaves the logged one on.
- Undo and redo never touch the run-only switch, and there is nothing
  to undo after using it.
- A logged switch-on is refused if a plugin it requires is on for this
  run only: the log would open next time without it.
- A logged switch-off of a plugin that is on for this run only is
  refused with that reason, since there is no logged switch to end.
- An edit made while a run-only plugin is active records that plugin's
  value as what lay beneath it. If the plugin is absent next time, that
  shows as drift, as it does for any plugin whose value changed.

**Loader.** `constitutio_plagulas_instituere` also returns the modules
and plugins it added, in file order, with path and whether each is
sound. `constitutio_plagulas_onerare` is the same call without that.

**First write.** The count of the first `constitutio_ligata_scribere`
after binding includes every bound place, by definition: the registry
does not read the module's memory, so it cannot know what was already
right. The header now says so. Call it once with VERUM after binding;
later counts are changes only.

## 2026-12-26: second client (grex)

The table and the helper needed no change. One thing was new: a module
that copies its settings must be told. `AmbulatorConstitutio` now has a
"changed" flag per module, set by `ambulator_constitutionem_applicare`,
and the walker hands the new settings over when the herd flag is set.
Aura holds a pointer to its settings and needs no call.

## 2026-12-27 - header pass: three functions and a wrapper removed

Nothing called `constitutio_valor_electio`, `constitutio_valor_referentia`
or `constitutio_revisio_ansae`, not even a test. An ELECTIO or REFERENTIA
value is written with `constitutio_valor_crudus`: the table reads the text
by the declared form. `constitutio_plagulas_onerare` was
`constitutio_plagulas_instituere` with NIHIL as the last argument; only
tests used it, and they now call the latter.

## 2026-12-29 - player words in constitutio_tabella

`constitutio_tabella_inscribere` gives a list its player-facing words (label, off word, on word) for named settings. Only the drawing changes: the setting's own name still goes into recordings and "pone" lines, so old recordings replay. Settings without words draw exactly as before. A description wider than the canvas now wraps between words.
