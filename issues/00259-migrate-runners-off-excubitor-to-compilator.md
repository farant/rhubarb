<!-- issue 00259 | source: tabularium 01M406DW7G8SW0G7DMBT0W0ZBW | written 2026-12-15 -->
# Migration to the compiler (excubitor retired)

slug: migrate-runners-off-excubitor-to-compilator
tabularium id: 01M406DW7G8SW0G7DMBT0W0ZBW
kind: campaign
status: aperta (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-03   last event: 2026-10-14
tags: (none)
within: "Fabrica: the annotation should DECLARE the artifact + recipe,
  not the output path (silent staleness measured twice)" (01KZYN4VPZ,
  parked work, parcatum = parked)
blocked by / blocks / follows / relates to:
  - born of: inventory "consumers of excubitor" (01M406CB29,
    inventory, no status)

## Description
Fabrica plan 2 T7 (Fran 2026-10-03: migrate first, then delete).
Excubitor [the 'watchman': the old mtime-based rebuild guard] against
the thesaurus [content store] in 4 tree states: a false alarm for a
touched header (B), it does not see -I shadowing at all (D). But ~18
runners build by mtime and rely on it as a guard - deleting it before
migration would remove the guard. After the last order is done: delete
excubitor.sh, fabrica.tsv, compile_tests.sh:1225, the hook
excubitor-custos.sh (and settings.json).

## Notes
- 2026-10-13: Rubric v3 (runners to gradus [steps] T6, 2026-10-13): the
  goal is now GRADUS (examples css 0c81e1bd, md d8c73a8e, silva
  a828a58e; toml 18019b81 outside this campaign - it did not consume
  excubitor). Orders added: briar, ludus_tessera (they call excubitor,
  were missing from the 10-03 inventory) - both CLASS B (they build
  tools), likewise officina, tessera. materia/compile_probationes.sh
  does not call excubitor, so it stays outside the inventory, but is
  also to be converted to gradus (generation-I runner otherwise). crusta
  (v2*) and compile_tests.sh (v2*, root already composite
  probationes_radicis) not yet under v3. Hand-written -I roots:
  tools/radices_manu.tsv (118 owed, gate vexilla VI ratchet).
- 2026-10-14: materia/compile_probationes.sh made INTO GRADUS f8cc0de4
  (composite probationes_materia; coctor section VI root TMPDIR; oracle
  14/14; warm 4.1 -> 1.6 s). Order added but 'facere' [do] is refused:
  the inventory of excubitor consumers does not have it (the runner did
  not call excubitor) - the order stays open NOT because it is not
  done.

## Original (Latin)
titulus: migratio ad compilatorem (excubitor emeritus)

corpus: Fabrica plan 2 T7 (Fran 2026-10-03: migrate first, then delete). Excubitor (mtime) contra thesaurum in IV statibus arboris: falsum alarmum pro capite tacto (B), obumbrationem -I omnino non videt (D). Sed ~XVIII cursores per mtime aedificant et eo ut custodia nituntur - deletio ante migrationem custodiam tolleret. Ultimo ordine facto: delere excubitor.sh, fabrica.tsv, compile_tests.sh:1225, uncum excubitor-custos.sh (et settings.json).

## Audit (2026-12-15)
verdict: still valid
evidence: excubitor.sh, fabrica.tsv and .claude/hooks/excubitor-custos.sh still exist; .claude/settings.json:37 still runs the hook. compile_tests.sh:197 and 1355 say parts have moved to the store.
suggest: keep
