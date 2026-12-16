<!-- issue 00451 | source: tabularium 01M5B3BT9R71F9RVB2WQ0PTQZS | written 2026-12-15 -->
# credo v2: migrate the ~241 subsystem test suites, pilot on css first, silva last

slug: credo-v2-subsystem-suite-migration
tabularium id: 01M5B3BT9R71F9RVB2WQ0PTQZS
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-19   last event: 2026-10-21
tags: credo, credo-III, migratio, subsystemata
within: credo III: the API before the subsystem migration, plus missing
  capabilities (comparison with Unity/Check/cmocka/Criterion/gtest/
  Catch2/Go/Rust/pytest/Hypothesis/insta, 2026-10-19) (wanted, open)
blocked by:
  - credo III: where the new section fields live - signa [tags] as the
    seat of extension (the word 'gravis', the scope CREDO_MEMORIA_MB),
    or order macros (CREDO_SECTIO_SIMPLEX / _PLENA), or both - before
    the 241 suites (question, closed)
  - credo III: the suite's 'read-only' fixture and interning - an
    interner per section, or a rule 'order-free (idempotent) caches
    are allowed' in credo.h + lint, or the fixture offers only const
    views (question, closed)
gave rise to: oratio_vocabula: streaming input for nexus.tsv (172 MB,
  growing) - the vocabula tool (lint on every commit) reads the whole
  file (parked work, parked)

## Description

Status 2026-10-19 (main f633c6c4): the whole of probationes/ [the root
test folder] is on credo v2 except credo and credo_processus
(deliberately v1). Subsystems: 1 suite on v2 (silva_examen), 241 on v1.

The root process (agents working per batch, plus a deterministic
checker: the count of CREDO_* assertions and HEAD's Totalis [total]
must equal the new ones, SECTIONES k/k, examen [the silva C linter]
gives ACCIPE [accept], memory guard) - in the scratchpad as
migratio_verificare.py. 11 conversions changed the count and 27 wrote
the file's state (both kinds repaired).

DIFFERENCES for the subsystems:
(1) the checker `sonda.sh -domus` builds against the root lib/, but
    subsystem suites link their own fontes/ [sources] and manifests:
    the checker must build the way the build composite does, and be
    proven red with a plant [a deliberately planted fault] BEFORE the
    agents start;
(2) shared expensive fixtures (grammars, corpora, interners) -> the
    fixture question;
(3) merge-level gates: run the subsystem's gate by hand before
    committing;
(4) order: css 10, toml 13, saltuarius 13 (as the pilot), then batches
    per subsystem (one commit per subsystem), silva last.

Lesson from the merge of 2026-10-19: tests that read LIVE suites as
their input (vindex, canon_corpus) break under the migration - look for
such tests beforehand (paths probationes/... in the sources of officina
and silva).

## Notes

- 2026-10-19: both questions decided (decisions 01M5B812AVQ3
  signa/scope/constants; 01M5B814PFMY fixture is read-only except for
  interning) - the blockers are resolved. FIRST STEP of the migration
  now: the interning exception in the fixture comment of credo.h and in
  examen's status rule (92-95), with a red plant, BEFORE silva; then
  the subsystem checker and css as the pilot. Converting sections that
  need the fixture's interner: f->intern (the exception), not an
  interner of their own, where names are compared with the fixture by
  pointer.
- 2026-10-20: recount (main 7f1c85c5): 236 subsystem suites on v1
  (silva 54 + 1 already v2, briar 20, crusta 20, oratio 19, tessera 15,
  officina 15, html/materia/md 14, toml/saltuarius 13, css 10,
  ludus_tessera 8, gesta 7), ~141k lines, ~11k assertions; 241 was an
  overcount. 17 root suites besides credo/credo_processus are still v1
  (window/GUI suites + a flatura benchmark), out of scope. FRAN DECIDED
  10-20: steps 0-2 done inline (0 = interning exception in credo.h +
  examen 92-95, tested with a plant; 1 = subsystem checker built
  through <sub>/compile_probationes.sh, tested with a plant; 2 = pilot
  css, then toml + saltuarius). Step 3 (the middle subsystems) by
  AGENTS in batches. A suite whose converted sections hit the memory
  ceiling (credo_memoria, 256/1024 MiB) is NOT fixed by an agent: the
  checker pulls it out of the batch as MEMORIA and it is investigated
  hands-on with Fran (likely answer: build corpora once in the suite
  fixture). silva last, together with park 01M5CQYDD841.
- 2026-10-20: STEP 0 DONE: a3c5cb6d in quinta [the fifth worktree]
  (per-commit gates green, 35 min; 15 heavier gates deferred to the
  merge check). The interning exception is written in credo.h, in
  examen's credo-rules comment, and in the code 94 messages and gloss.
  The comments also state that 94 checks only the first level. Design
  for step 1 (b), found while reading: build the deep 94 rule the same
  way code 82 is built (_signata_fluxus_examinare,
  silva_c89_semantica.c ~13868), which replays provenance (stirps) per
  block from stirpes_introitus and judges at use events by walking up
  from the leaf. A credo policy makes c->suita (and conversions of it)
  a provenance root SUITA. 'o->m' is a USUS [use] of o (pinned rule:
  p->a reads p), so at each USUS of a SUITA-rooted local, walk up the
  access chain. Flag it if the chain is a write target or an argument
  to a non-const parameter (parametrum_constans), unless the callee is
  internamentum_*. The dataflow's 'never follow the arrow' rule
  (01KYMYW75S) is a VALUE-tracking limit (pointee values need
  points-to analysis); provenance doesn't need it, and a pointer copied
  through memory loses its root, so the rule goes quiet rather than
  reporting something false. Tests: probatio_silva_examen.c ~2343
  (four existing 94 cases) + new deep cases; then measure false
  positives on the root fixture suites.
- 2026-10-21: Step 1 (b) DONE in quinta b1926510: examen 94 profundum
  [deep] (fixture pointer members via dataflow provenance; exception
  keyed on the InternamentumChorda* type). 344 v2 suites: 80 -> 0 hits
  (insula_attributum const, 3 helpers const, 47 tolerated with cause:
  30 git/pictor -> park 01M5DWCWHCV4Q1Q8Z8767WTA47, 17 canon/stml ->
  park 01M5DWFJ3YVRT9HSBRYKEA7J8D). Commit tooling defect found on the
  way: park 01M5DYA87AG7X9P1FMH9QX6SQ0. Next: canon/stml const (Fran OK
  10-20), then step 1's subsystem checker.
- 2026-10-21: Step 1 DONE in quinta 1cc4c006:
  tools/credo_conversionem_probare.py checks each conversion through
  the subsystem's own runner. Its rules: same assertion count and
  Totalis as HEAD, k/k sections, CREDO_ORDO=mixtus seeds, examen
  ACCIPE, MEMORIA verdict -> pull out. Plant-tested 3x. Step 2 started:
  credo_convertere refuses all 10 css suites (lexicon ratum before
  blocks, no titles), so css is hand work; probatio_css_corpus is the
  first, BONUM [good]. Open for Fran: should a conversion always keep
  the counts, with restructuring in a separate commit?
- 2026-10-21: Step 2 css pilot DONE in quinta (1cc4c006, 9505784a,
  aef7492a): all 10 css suites v2, 43 sections, all BONUM (same counts
  as HEAD, 3 mixed-order seeds, examen ACCIPE). credo_convertere
  refused all 10 (prelude -> fixture). No MEMORIA hits. Patterns
  written as the step 3 agent briefing in lib/credo.worklog.md
  2026-10-21. Follow-ups: split totalitas and canon iudicium (aggregate
  floors). Next: toml, then saltuarius.
- 2026-10-21: toml part I in quinta 549801c7 (api, corpus, computus,
  oraculum, stml; all BONUM). The first MEMORIA verdict (toml_stml
  corpora, 313 MiB) was handled hands-on per Fran's rule: probe of the
  STML projection -> xar growable segment table fac4fc74 (header
  240->64 B; parser peak -17..-45% across 8 subsystems, golds
  regenerated); toml_stml now 184 MiB. Projection leftovers parked
  01M5EGAWD5NT504BX9ZCR6JC37. Remaining toml: differentia, lector,
  registrum, arbor, canon, coctum, totalitas, scalaris; then
  saltuarius.
- 2026-10-21: toml DONE in quinta (549801c7, a9dcabb3, 0d0c3464). All
  13 toml suites are v2 and BONUM. A shared scratchpad converter
  (conv_sectiones.py: banner + block, optional ratum fixture,
  per-section opus) did registrum, arbor, coctum and scalaris. Patterns
  new beyond css: static case counters that only label failures go (the
  message names the case source); file-scope config statics become
  functions; per-section opus piscina [arena]; visor callbacks reach
  fixture data through a Status pointer. Next: saltuarius (13 suites,
  1 mechanical). Most build a nexus + state in the prelude, and some
  blocks deliberately depend on earlier blocks' state (bibl: LRU
  cache). Plan: each section rebuilds the state it needs with
  non-asserting setup calls, so counts stay equal.
- 2026-10-21: STEP 2 COMPLETE in quinta (saltuarius 11ab9bee). css 10 +
  toml 13 + saltuarius 13 = 36 suites v2, all BONUM. One hidden order
  dependence found and fixed (saltuarius liber iunctio relied on
  strata's shared nexus). One MEMORIA (toml_stml) handled hands-on via
  xar fac4fc74. Step 3 briefing patterns in lib/credo.worklog.md (10-21
  entries). Open for Fran before step 3: promote scratchpad converters
  (conv_sectiones.py, conv_unus.py) into tools/, and the agent setup
  (one subsystem per agent in its own worktree; MEMORIA = stop and hand
  back). Nothing merged to main yet - quinta carries
  a3c5cb6d..11ab9bee.
- 2026-10-21: converters promoted to tools/ (8d1a7b31; Fran OK). STEP 3
  batch 1 launched: 4 agents in their own worktrees (html 14, materia
  14, md 14, gesta 7). They convert and verify with the checker but do
  NOT commit; main brings each subsystem into quinta, re-checks and
  commits. MEMORIA or a needed library change -> suite left at HEAD and
  reported. Remaining for later batches: oratio 19, crusta 20, officina
  15, briar 20, tessera 15, ludus_tessera 8; then silva (step 4).
- 2026-10-21: step 3 batch 1 committed in quinta: gesta ac3fa3c8
  (6/7), materia 79eb6b5e (14/14), html a9533956 (13/14), md 3040c550
  (13/14), each re-verified in quinta. Converter fixes 7ff21105 (refuse
  instead of silent drops; two-line titles). MEMORIA pulled out for
  hands-on: gesta tabularium (arena 294.5 MiB), html_md (arena 259
  MiB), md_stml (footprint +308 MiB, STML circuit - park
  01M5EGAWD5NT504BX9ZCR6JC37 territory). Batch 2 launching: oratio,
  crusta, officina; then briar, tessera, ludus_tessera.
- 2026-10-21: batch 2a. officina 3ce4bbc1 (13/15), crusta 1cf5025b
  (19/20) committed; oratio 16/19 being re-verified. Hands-on MEMORIA
  done: html_md and gesta tabularium (ac76e355; both were accumulation,
  now 115 and 13 MiB). ASan on tabularium found a pre-existing library
  stack overflow (ParatiClassis has 8 values, arrays sized 7): park
  01M5ENVH650V75ECWFYJ32ZS7G, awaiting Fran's OK. Open MEMORIA list for
  Fran: md_stml (+308 MiB, one 788 KB doc through the STML circuit),
  oratio_stml (+831), oratio_partes (+390), oratio_vocabula (268; a
  fixture is blocked by non-const oratio_vocabula_creare), crusta
  effectus (+1370, every house .sh in one piscina), officina renovatio
  (+405, in-process legatus index), officina legatus (RSS 708, baseline
  red without build/nexus.tsv). Batch 2b launched: briar, tessera,
  ludus_tessera (base 1cf5025b).
- 2026-10-21: STEP 3 DONE in quinta (last: oratio 55c60d18,
  ludus_tessera 1f0234da, tessera a91702ec, briar 6b42f59c; scaenam fix
  3932a212). Outside silva 174/182 suites v2, all re-verified in quinta
  before commit. Remaining 8 are MEMORIA, awaiting Fran's decisions:
  md_stml (+308) and oratio_stml (+831): STML circuit (park ...JC37);
  officina renovatio (+405) and legatus (RSS 708, baseline red without
  build/nexus.tsv): in-process legati index; crusta effectus (+1370),
  briar amalgama (+321), oratio_partes (+390): likely accumulation, to
  investigate by hand; oratio_vocabula (268): needs
  oratio_vocabula_creare const. Also open: tabularium stack overflow
  park 01M5ENVH650V75ECWFYJ32ZS7G (Fran's OK needed). Hidden order
  dependences / shared state found across step 3: 8 (materia pictor, md
  census, officina compendium + puncta, briar plagulae, oratio
  resolutio, saltuarius liber, gesta _ramo_insere counter). Step 4:
  silva (54 suites) + park 01M5CQYDD841.
- 2026-10-21 (after step 3, quinta): the remaining MEMORIA handled - 181
  of 182 non-silva suites on v2. gravis [the 'heavy' tag, a higher
  memory ceiling] (Fran's decision): md_stml, oratio_stml, officina
  renovatio + legatus (7ee0f07c; gravis on ALL sections where the
  process peak grows once). oratio_vocabula: creare made const (Fran's
  decision) + nexus.tsv streamed in parts, arena 209 -> 19 MiB
  (dec3157c). By hand without gravis: crusta effectus (piscina per
  script, 1370 -> 36 MiB; a latent bug of an unterminated string) and
  briar amalgama (piscina per file, 321 -> 128 MiB). tabularium
  overflow 76460f5b (park S7G closed). REMAINING: oratio_partes V
  (corpus) - the TRUE weight of the library (~950 B per analysis,
  cicero 92 KB -> peak 300 MiB; note in 01M5EGAWD5NT504BX9ZCR6JC37) -
  gravis or levers, Fran decides. Streaming lint park:
  01M5FEKND716VG7KXT6DAT6SJ0. The agents' worktrees deleted. Then: step
  4 (silva + 01M5CQYDD841).
- 2026-10-21: 182 of 182 non-silva suites on v2 (1e72bf0f).
  oratio_partes after lighter annotation e1c433df (piscina -36%, 2.9x
  faster): V corpus without gravis (89 MiB), STML circuit V b gravis
  (projection). Remaining: step 4 silva + 01M5CQYDD841; then the merge
  (ask Fran). To discuss with Fran: MateriaValor 24 -> 16 B (#5) and a
  direct STML writer without the StmlNodus tree (#6) - see
  01M5EGAWD5NT504BX9ZCR6JC37.
- 2026-10-21 (step 4 prelude): silva profile
  (silva/fontes/silva_arbor.worklog.md) - silva gate median 275 s, five
  corpus suites almost all of it. Data tables (biblia_dr,
  tabula_nodorum_data) moved out of the corpus by the DATA tag
  (decision 01M5G7HH7G8AMM66N3SVE7NM3G): 303 -> 163 s, peak ~3.5 ->
  ~1 GB per suite. Remaining before converting these suites to v2: the
  question of aedilis [the single-file build tool] closures, 8.2 s per
  suite; double read+expansion in exemplaria_lint; the STML writer
  (#6). Peak ~1 GB still > 256 MiB: gravis or #6.

## Original (Latin)

titulus: credo v2: migratio CCXLI suitarum subsystematum (silva LIV, briar XXV, crusta XX, oratio XIX, tessera XV, officina XV, md/materia/html XIV, toml/saltuarius XIII, css X ...) - verificator ad structuras subsystematum aptandus, gubernaculum css primum, silva ultima

corpus: Status 2026-10-19 (main f633c6c4): probationes/ tota in v2 praeter credo et credo_processus (consulto v1); subsystemata: v2 I (silva_examen), v1 CCXLI. Processus radicis (agentes per fasciculum + verificator deterministicus: numerus assertionum CREDO_* et Totalis HEAD = nova, SECTIONES k/k, examen ACCIPE, custodia memoriae) - scratchpad migratio_verificare.py; XI conversiones numerum mutaverunt, XXVII statum plagulae scripserunt (ambae refectae). DIFFERENTIAE subsystematum: (1) verificator sonda.sh -domus contra lib/ radicis aedificat - suitae subsystematum fontes/ et manifesta sua nectunt: verificator ut compositum fabricae aedificare debet, rubrum per plantam probatus ANTE agentes; (2) fixurae communes carae (grammaticae, corpora, internamenta) -> quaestio fixurae; (3) portae gradus fusio: currere portam subsystematis manu ante commissionem; (4) ordo: css X, toml XIII, saltuarius XIII (gubernaculum), deinde fasciculi per subsystema (commissio una per subsystema), silva ultima. Lectio fusionis 2026-10-19: probationes quae suitas VIVAS ut initum legunt (vindex, canon_corpus) migratione franguntur - quaere talia ante (viae probationes/... in fontibus officinae/silvae).

## Audit (2026-12-15)
verdict: partly done
evidence: at dd41b2c2e every subsystem suite outside silva uses
  CredoSectio (v2): briar 20/20, crusta 20/20, oratio 19/19, tessera
  15/15, officina 20/20, md/materia/html 14/14 each, toml/saltuarius
  13/13 each, css 10/10, gesta 7/7, ludus_tessera 8/8 (grep of
  <sub>/probationes/probatio_*.c). silva: 3 of 57 on v2
  (probatio_silva_examen.c, _forma.c, _lexicon.c); step 4 (silva) is
  not done. Both blockers are closed (decisions 01M5B812AVQ3,
  01M5B814PFMY in decreta.json). Root probationes/ still has 19 files
  without CredoSectio (credo, credo_processus + the 17 of ticket
  01M5B3ETJXZ1). Suites not run.
suggest: rewrite: retitle to 'credo v2: migrate the 54 remaining silva
  suites (step 4)' and drop the finished steps 0-3 from the body.
