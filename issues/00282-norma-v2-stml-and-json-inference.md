<!-- issue 00282 | source: tabularium 01M4EDSN0KZZ9K946DW3MPPK82 | written 2026-12-15 -->
# norma v2: STML (.norma) and inference from JSON - two more doors into the same library

slug: norma-v2-stml-and-json-inference
tabularium id: 01M4EDSN0KZZ9K946DW3MPPK82
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-08   last event: 2026-10-09
tags: norma, stml, canon, inferentia, json, schema
within: (none)

## Description
Fran 2026-10-08 (after the quarta merge): 'do we have any kind of json
object -> schema stuff? it might also be worthwhile to think about data
driven schema which might be written in stml'. Answer: no inference yet
(nearest: herbarium's _sceletum_scribere = a shape signature, not a
schema). FRAN'S DECISION (AskUserQuestion): STML and the C builders are
'two different interfaces to the library for different needs' - no
ownership rule. Proposed design (not specified): two small libraries so
the norma [norma = the house schema library] core does not depend on
stml - norma_stml (norma_ex_stml [from STML] with STML positions in
errors; norma_ad_stml [to STML]; norma.canon registered for .norma: the
canon is to STML as norma is to JSON) and norma_inferre [infer]
(inferentia_creare/addere/finire [create/add/finish]: union of keys,
required only if in all examples, int + float -> number, X + null ->
aut_nullum [or-null], incompatibles -> free with a note, discriminator
found where a text field matches with different keys, formats through
the JUDGE's own tests, NOTE mode by default, choice and bounds by option
only). Oracles for free: builder -> .norma -> reading exports and judges
the same; every example passes the schema induced from it. First
consumers: the herbarium specimens tool -> .norma for review; vates
perhaps the response schema from .norma. Touches wanted …EN4B (norma
v1, fulfilled).

## Notes
- 2026-10-08: norma-spec-2 committed (quarta cd963098; bundle A = STML
  face + generated C; B = inference, later). Plan
  project-specs/norma-plan-3.md written (A0-A6, not yet committed -
  with the A0.6 headers). Rules in the plan R1-R8: the canon built in
  through a generated table, not a capsule; the canon judges foreign
  citations/uniquenesses/modifiers; DOUBLE bounds (R3, to Fran); reader
  error with a cause; fixtures in the writer's form (measured: captions
  = children, the pretty writer chooses the capture form); STML writes
  attributes RAW -> the writer refuses keys with " & < >; generated C
  with no new identifiers beyond prefix + title; bin/norma through
  aedilis.
- 2026-10-09: 2026-10-08: BUNDLE A DONE in quarta (27fc1fd3..85bc4cf9;
  norma-plan-3 A0-A6 + final review). norma_gignens_titulus; norma.canon
  built in (lib/norma_canon.c); .norma reader + writer
  (lib/norma_stml.c); C emitter (lib/norma_ad_c.c) + bin/norma
  c|iudicare; vates response schema from lib/vates_responsum.norma ->
  generated C. Oracles I-V green, all plants [deliberately broken
  inputs] seen red. Deviations in norma-spec-2 'As built': names without
  the '#' sign (canon decision 2026-08-10), double bounds, form = stml
  formare with no final newline, multiline for text with a newline,
  empty attributes refused. The final review found two silent
  corruptions in the writer and fixed them (923b185c). Bundle B
  (inference) stays open - its own specification. Not yet in main.
- 2026-10-09: 2026-10-09: a second reviewer (subagent; Fran allowed a
  reviewer, not implementers) reviewed bundle A: 6 serious ones fixed in
  5f1dbb25 (multiline text changed by STML; format/gignens outside the
  canon's kinds; non-finite/subnormal bounds; a document without a root
  -> NIHIL [null]; canon message with no limit; a cycle between named
  normas -> generated C exhausting the stack). 5 minor ones deferred in
  build/norma-plan-3.progress.md (empty choice omitted, nullum
  aut_nullum and a discriminator without variants refused by the canon,
  electio="" as absent, a title with '*', bin/norma c header without a
  body). Report: build/norma-plan-3.recensio.md. Quarta
  27fc1fd3..5f1dbb25, not yet in main.
- 2026-10-09: 2026-10-09: bundle A (and the guard before herbarium use,
  …CP7626) merged into MAIN - fast-forward a3a15e52 after frigida_probare
  15/15 green. Next: bundle B1 (inference: core, kind/required rules,
  discriminator found, bin/norma inferre, oracles sanity/union/
  restoration from norma_gignere; table-like positions are noted).
  Fran's decision: B1 before the table type (ceteri [the rest]); the
  table type = norma_ceteri in an object (keys as data, value a common
  schema), its own bundle later. Evidence report and compare -> B2.
- 2026-10-09: 2026-10-09: bundle B1 specification written (quarta,
  project-specs/norma-spec-3.md, not yet committed): norma_inferre
  (formats through the public judge, discriminator by the 'gain' of
  required keys, table-like positions noted), bin/norma inferre (.json
  files or herbarium stacks), three laws (sanity, union, restoration
  from norma_gignere) + a smoke test on vates specimens; tasks
  B1.0-B1.3.
- 2026-10-09: 2026-10-09: BUNDLE B1 DONE in quarta (feefdf65 header,
  bbcb998b core, 1ba96bb9 discriminator, dcd113ed table-like +
  choice/bounds asked + bin/norma inferre). Four laws green, all plants
  red. Specification amendment: discriminator evidence = values seen at
  least twice (otherwise a quasi-identifier field gives a false
  discriminator). Smoke test on vates specimens: content[] stays
  undivided while a variant has one example - B2 (evidence report,
  compare) will explain it to the reviewer. Not yet in main. Next: B2 or
  merge.
- 2026-10-09: 2026-10-09: BUNDLE B2 DONE in quarta (ba05c872 headers,
  f9bc606b evidence in the sketch through a comment hook, 1a37f03d
  norma_comparare + bin/norma comparare). First report of
  vates_responsum.norma against the committed specimens:
  tool_use/thinking/redacted_thinking never seen, server_tool_use not
  declared, citations never seen, stop_sequence and cache_creation
  perhaps required. Minor items deferred: noise of rejected candidates
  at the root; an unnamed variant in findings inside a variant. Not yet
  in main. Bundles A, B1, B2 done; the table type (ceteri) remains if
  ever needed.
- 2026-10-09: 2026-10-09: B1 + B2 merged into MAIN - fast-forward
  df481502 (merge main into a clean quarta;
  compile_tests_fontes_generata.sh the same on regeneration),
  frigida_probare 15/15 green. Stale in main after the merge:
  bin/mensor_ui, bin/briar-spectator, bin/silex (they link the whole
  corpus) - healing offered to Fran, not done.

## Original (Latin)
titulus: norma v2: STML (.norma) et inferentia ex JSON - ianuae duae alterae eiusdem bibliothecae

corpus: Franus 2026-10-08 (post fusionem quartae): 'do we have any kind of json object -> schema stuff? it might also be worthwhile to think about data driven schema which might be written in stml'. Responsum: nihil inferentiae adhuc (proximum: herbarium _sceletum_scribere = signatura formae, non schema). DECRETUM Frani (AskUserQuestion): STML et aedificatores C 'two different interfaces to the library for different needs' - nulla regula possessionis. Designum propositum (non specificatum): bibliothecae parvae duae ne nucleus norma ab stml pendeat - norma_stml (norma_ex_stml cum sedibus STML in erroribus; norma_ad_stml; norma.canon registratum pro .norma: canon ad STML ut norma ad JSON) et norma_inferre (inferentia_creare/addere/finire: unio clavium, requisitum solum si in omnibus exemplis, int+fluitans -> numerus, X+null -> aut_nullum, incompatibilia -> liberum cum nota, discrimen inventum ubi campus textus cum clavibus diversis congruit, formae per IUDICIS probationes ipsas, modus NOTANDUM ordinarius, electio et fines optione solum). Oracula gratis: aedificator -> .norma -> lectio idem exportat et iudicat; omne exemplum schema ex se inductum transit. Consumptores primi: instrumentum specimina herbarii -> .norma ad recensionem; vates schema responsi ex .norma fortasse. Tangit desideratum …EN4B (norma v1, impletum).

## Audit (2026-12-15)
verdict: already done
evidence: Both doors exist: lib/norma_stml.c, lib/norma_inferre.c
  (include/norma_inferre.h 'STATUS: PROBATUM a Frano 2026-10-09'),
  lib/norma_ad_c.c, lib/norma_canon.c, tools/norma.c; notes record
  bundles A, B1, B2 merged into main. Only the table type (ceteri) is
  deferred (include/norma_inferre.h:14 'fasciculus posterior').
suggest: close; file the table type (ceteri) as its own wanted if
  still wanted
