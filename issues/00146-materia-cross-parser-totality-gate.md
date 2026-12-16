<!-- issue 00146 | source: tabularium 01M1FAE2QEP8QQV6R89DDGEK20 | written 2026-12-15 -->
# materia: a cross-cutting totality gate - any parser (function + registry) under random bytes / mutations / truncations / depth: does not crash, returns a tree, emission == source

slug: materia-cross-parser-totality-gate
tabularium id: 01M1FAE2QEP8QQV6R89DDGEK20
kind: wanted (desideratum)
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-09-01   last event: 2026-09-01
tags: materia, css, html, silva, totalitas, porta, probationes, oraculum, transversale
within: none
blocked by / blocks / follows / relates to: none
written by: Fable 5.1

## Description

ORIGIN 2026-09-01: Fran named two goals for all parsed languages - byte-exact round trip parse->emit, and 'never falls for any source'. A probe written for this (scratchpad, ~40 lines) found two defects in css_arbor the same day (sister questions: FINIS [end-of-input] consumed once; depth SIGSEGV) that the four existing gates (bytes/structure/STML/comparator) never saw - the corpus is well formed.

WHY MATERIA [the shared syntax-tree substrate]: the contract is language-agnostic. materia already holds half - materia_scribere_nodum emits any tree byte for byte (probes: where a tree is returned, always SAME). The other half (the parser never returns NIHIL [NULL]/crash) is fulfilled per language but can be MEASURED through materia: adversarial source generators are generic - random bytes, corpus mutation (1/40), truncation at N steps, replication of opening tokens from the lexicon (a known role/form; closing pairs to be supplied per language or derived from 'open/close' titles).

PROPOSED FORM: a helper in materia/probationes 'materia_totalitas_probare(parser fn, registry, lexicon, corpus[])' under CREDO_NON_RUIT (fork before the expression - WIFSIGNALED detection) + CREDO_NON_NIHIL + memcmp. Consumers: css (now), html (phase 4), silva through the shim (phase 5). Seed: this session's scratchpad probe.

DOCTRINAL CAUTION: 'the header cries TOTAL' without a gate = a lying comment. New tools receive a gate at birth (the doctrine of tool fidelity) - parsers too.

## Notes

- 2026-09-01: SILVA UNDER THE SAME FORMS (arbor.sh -nudum -tacitus): unclosed to the END (parentheses, brackets) -> complete tree, error node, exit 0 - WHICH css_arbor does NOT do; depth x20000 closed -> SIGSEGV (shared class); random bytes 4KB -> parse SOUND, then the STML writer REFUSES clearly ('token value not safe for text' - NUL in a token, _nul_fert). So: the round trip can be BYTE-total; the STML round trip over arbitrary bytes CANNOT (NUL is not text) - a clear refusal, not a crash; the harness contract should distinguish this (memcmp of emission = total; STML = total EXCEPT NUL).

- 2026-09-01: CSS INSTANCE BORN (8ec5bf03): css/probationes/probatio_css_totalitas.c - generators (seeded LCG, mutation I/XL, truncation XXIII, nesting of VI forms) + assertions (CREDO_NON_RUIT, non-NIHIL, memcmp) + the offending source written out. CCCXLII (342) cases. Red before the remedy 01M1FACW, green after. REMAINS (this wanted item stays open): a general harness in materia/probationes - parser + registry as arguments, nesting forms supplied per language; consumers html (phase IV) and silva through the shim (phase V). The harness form to be extracted from this instance when a second client (html) asks for it - not before (one instance does not show uniformity, §5.5).

## Original (Latin)

### titulus

materia: porta totalitatis transversalis - quilibet parsator (functio + registrum) sub octetis fortuitis / mutationibus / truncationibus / profunditate: non ruit, arborem reddit, emissio == fons

### corpus

ORTUS 2026-09-01: Fran duo fines omnibus linguis parsatis nominavit - circuitus octetim parse->emit, et 'numquam cadit pro quolibet fonte'. Sonda ad hoc scripta (scratchpad, ~40 lineae) duos defectus in css_arbor eodem die invenit (quaestiones sorores: FINIS semel consumptum; SIGSEGV profunditatis) quos quattuor portae exsistentes (octeti/structura/STML/comparator) numquam viderunt - corpus bene formatum est.

CUR MATERIAE: contractus est linguae-agnosticus. Materia iam dimidium tenet - materia_scribere_nodum quamlibet arborem octetim emittit (sondae: ubi arbor redditur, IDEM semper). Dimidium alterum (parsator numquam NIHIL/ruinam reddit) per linguam impletur sed per materiam MENSURARI potest: generatores fontium adversariorum sunt generici - octeti fortuiti, mutatio corporis (1/40), truncatio ad N gradus, replicatio lexematum apertorum ex lexico (munus/forma nota; paria clausurae per linguam tradenda aut ex titulis 'aperta/clausa' derivanda).

FORMA PROPOSITA: materia/probationes auxilium 'materia_totalitas_probare(parsator fn, registrum, lexicon, corpus[])' sub CREDO_NON_RUIT (furca ante expressionem - detectio WIFSIGNALED) + CREDO_NON_NIHIL + memcmp. Consumentes: css (nunc), html (phasis 4), silva per shim (phasis 5). Semen: sonda scratchpad huius sessionis.

CAUTIO doctrinae: 'caput clamat TOTALIS' sine porta = commentarium mendax. Instrumenta nova portam a nativitate accipiunt (doctrina fidei instrumentorum) - parsatores quoque.

## Audit (2026-12-15)

verdict: partly done
evidence: per-language totality suites now exist for css, html, xml,
  crusta, toml, md, oratio, briar and musicxml
  (e.g. html/probationes/probatio_html_totalitas.c,
  toml/probationes/probatio_toml_totalitas.c). The general harness the
  ticket asks for does not: no materia_totalitas_probare symbol
  anywhere, and nothing named *totalitas* in materia/probationes/.
suggest: rewrite (the case for extracting the shared harness is nine
  separate per-language suites, not one (their likeness not checked); name it as the extraction of a common helper
  from the existing suites)
