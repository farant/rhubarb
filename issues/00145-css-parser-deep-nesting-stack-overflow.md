<!-- issue 00145 | source: tabularium 01M1FAD8CMSH5CDS19AFMTZ6N4 | written 2026-12-15 -->
# css_arbor crashes (SIGSEGV) under deep nesting: recursive descent with no depth guard

slug: css-parser-deep-nesting-stack-overflow
tabularium id: 01M1FAD8CMSH5CDS19AFMTZ6N4
kind: question (quaestio)
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-09-01   last event: 2026-09-28
tags: css, materia, totalitas, defectus, ruina, profunditas, porta
within: none
blocked by / blocks / follows / relates to: none
written by: Fable 5.1

## Description

MEASURED 2026-09-01 with a crash probe, ulimit -s 8176 (ordinary macOS).

CLOSED parentheses (a{b:(((...)))}): x10000 SAME [round trip identical], x50000 SIGNAL 11. @media{ x10000 SAME, x20000 SIGNAL 11. Mixed ([{ x10000 SIGNAL 11. Recursive arms: _saeptum_consumere <-> _valorem_componentem_consumere <-> _functionem_consumere; _corpus_regularum_consumere <-> _regulam_apud_consumere. Only the bad path (_malam_consumere) is iterative with counted depth - a{a{a{ x1000000 (2MB) SAME.

The css_arbor.h header says 'Nothing ever falls' - false under this load. No CREDO_NON_RUIT [assert-does-not-crash] gate in the css/ materia/ silva/ tests (0 files, measured by grep).

OPTIONS (not applied): (a) a depth guard in the manner of tree-sitter - beyond threshold N, consume the rest flat as preserved leaves (the round trip holds byte for byte, the tree becomes flat); (b) an explicit stack (iterative) - bigger work, no threshold. silva GLR keeps its stack in a pool (not on the C stack) - to compare.

Sister: the question 'css_arbor is NOT total' (FINIS [end-of-input] consumed once) - a different defect.

Anchored to: symbols _valorem_componentem_consumere, _corpus_regularum_consumere; path css/fontes/css_arbor.c.

## Notes

- 2026-09-01: STAGE MEASURED (probe with a 'parsed' marker + SOLUM_PARSARE [parse only]): the crash is in css_arbor_parsare ITSELF, not in materia_scribere_nodum - emission x20000 deep is IDENTICAL, 40005 bytes. Thresholds: closed parentheses x20000 sound / x30000 SIGSEGV; @media{ x10000 sound / x12000 SIGSEGV (~3 frames per parenthesis level, ~700 bytes per @media level, 8MB stack). SILVA HAS THE SAME CLASS: arbor.sh on 'int x = ((((...20000' closed -> SIGNAL 11; {{{ x20000 -> SIGNAL 11; but unclosed x20000 SOUND (a flat error node). The silva stage was not measured (parse or write).

- 2026-09-01: PIN IN THE GATE (8ec5bf03): probatio_css_totalitas CREDO_RUIT_CUM(_totum(closed parentheses x50000), SIGSEGV) [assert-crashes-with] - it turns red when the remedy comes, and is then to be promoted to CREDO_NON_RUIT. Nesting up to M (1000) across VI closed/open forms is green. The policy decision (depth guard -> flat leaves, or explicit stack) once for all clients - to be made before HTML (phase IV); silva has the same class.

- 2026-09-15: MEASURED through the html client 2026-09-15 (H8, each run its own process): the html parse alone (ITERATIVE builder, Xar stack) LIVES at C (100) thousand deep open and closed; parse + materia_scribere_nodum lives at XL (40) thousand, L (50) thousand SIGSEGV (recursion of the SUBSTRATE, not the client); the STML projection is not a crash but a quadratic cost (II (2) thousand deep = LVI (56) million bytes 5 s; V (5) thousand = CCCLI (351), 85 s, 859 MB). Pins in probatio_html_totalitas: parse C thousand NON_RUIT, emission XL thousand NON_RUIT, emission L thousand RUIT_CUM SIGSEGV - turns red when the substrate remedy comes. Half of the client question answered: the iterative builder does not touch the C stack; the remedy belongs to materia_scribere / materia_arbor (an explicit walk).

- 2026-09-17: MEASURED through the crusta client 2026-09-16 (P9, -O2): the crusta [shell language] parse alone at C (100) thousand deep (VI forms) LIVES < 0.3 s - BUT earlier the 'iterative' builder descended recursively through a helper function (crusta_verbum_staticum -> _longitudo_cruda over the whole subtree: '$(' x C thousand, LXXX (80) s and SIGSEGV), fixed; lesson: the 'never recursion' pin must also cover CALLED functions. materia_scribere_nodum: XL (40) thousand nodes lives, XLV (45) thousand SIGSEGV (same as html). materia_arbor_scribere_nodum (STML): D (500) deep lives; X (10) thousand does NOT crash but runs for minutes (quadratic size: M (1000) = XIV (14) MB, II (2) thousand = LVI (56) MB 5 s, IV (4) thousand = CCXXV (225) MB 43 s); C (100) thousand SIGSEGV 0.07 s. The crusta evaluator (recursive): '1+(' CXXX (130) thousand lives, CLX (160) thousand SIGSEGV; bare '((((' never crashes (tail call under -O2). Pins in probatio_crusta_totalitas: parse C thousand NON_RUIT; emission XL thousand NON_RUIT, '$(' C thousand RUIT_CUM SIGSEGV; STML D NON_RUIT, C thousand RUIT_CUM; evaluator C thousand NON_RUIT, CC (200) thousand RUIT_CUM.

- 2026-09-28: (Written in English in the original.) 2026-09-28 toml Q11a measurements (a = [ x N, one process per stage): materia_scribere_nodum lives at 40 000, SIGSEGV at 100 000; STML projection (materia_arbor_scribere_nodum) lives at 500, SIGSEGV at 40 000 and 100 000, and runs >60 s at 10 000 (time, not a crash); materia_diagnostica_derivare is QUADRATIC in depth (10k 0.3 s, 20k 1.1 s, 40k 4.4 s, ~28 s at 100k). toml pins emission and STML as RUIT_CUM(SIGSEGV) in probatio_toml_totalitas (promote to NON_RUIT when fixed) and skips derivation on clean parses (equivalence asserted per fuzz case). Seventh client hitting the same substrate limits - a fix here lands for all clients at once.

## Original (Latin)

### titulus

css_arbor ruit (SIGSEGV) sub nidificatione profunda: descensus recursivus sine custode profunditatis

### corpus

MENSURATUM 2026-09-01 sonda ruinae, ulimit -s 8176 (macOS ordinarius).

Parentheses CLAUSAE (a{b:(((...)))}): x10000 IDEM, x50000 SIGNUM 11. @media{ x10000 IDEM, x20000 SIGNUM 11. Mixtum ([{ x10000 SIGNUM 11. Bracchia recursiva: _saeptum_consumere <-> _valorem_componentem_consumere <-> _functionem_consumere; _corpus_regularum_consumere <-> _regulam_apud_consumere. Sola via mala (_malam_consumere) iterativa est cum profunditate numerata - a{a{a{ x1000000 (2MB) IDEM.

Caput css_arbor.h: 'Nihil umquam cadit' - falsum sub hoc onere. Nulla porta CREDO_NON_RUIT in css/ materia/ silva/ probationibus (0 plagulae, mensuratum grep).

OPTIONES (non applicatae): (a) custos profunditatis more tree-sitter - ultra limen N, reliqua ut folia servata plana consumere (circuitus octetim tenet, arbor plana fit); (b) acervus explicitus (iterativum) - maius opus, nullum limen. Silva GLR acervum in piscina tenet (non in acervo C) - conferendum.

Soror: quaestio 'css_arbor NON totalis' (FINIS semel consumptum) - defectus alius.

## Audit (2026-12-15)

verdict: still valid
evidence: css/probationes/probatio_css_totalitas.c:446-456 still pins
  the crash: CREDO_RUIT_CUM(_totum(50000 closed), SIGSEGV), with the
  comment that it turns red when the remedy comes. Had a depth guard
  or explicit stack landed, that pin would have been promoted to
  CREDO_NON_RUIT. The only depth counter found in
  css/fontes/css_arbor.c (lines 452-494) is a local counter, not a
  guard on the recursive arms. No decision in decreta.json picks the
  policy (flat leaves vs explicit stack).
suggest: keep
