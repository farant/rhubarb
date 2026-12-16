<!-- issue 00136 | source: tabularium 01M0GR6Y1T8ZV66Z711ZQMNV50 | written 2026-12-15 -->
# stml: fragment interiors are never pretty-written, and transclusion coverage is thin

slug: stml-fragment-pretty-transclusion-coverage
tabularium id: 01M0GR6Y1T8ZV66Z711ZQMNV50
kind: wanted (desideratum)
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-08-20   last event: 2026-08-20
tags: stml, arbor, transclusio, fragmenta, copertura
within: none
relates to (other tangit): STML macros v1 - parameterised fragments (expansion, slots, arbor as consumer) [01M0XJQAVPKF7V562WPFM459YC; clausum (closed); link vigens]
written by: Opus 5

## Description

Two related stml defects, named from the M1 tree, neither blocking M1 - so here as an item of its own, not buried in the tree's park.

(i) FRAGMENT INTERIORS ARE NEVER PRETTY-WRITTEN. lib/stml.c at lines 4070 and 4096 emits a fragment's children HARD non-pretty (stml_scribere_ad_aedificator passes them FALSE). Noted in T0 and deliberately left out of scope: 'file its own item if tree fragments ever wrap large subtrees'. THE TREE NOW USES FRAGMENTS (tokens shared between ambiguous arms), but wrappers only around single TOKENS, so the interiors are small and the defect does not bite. It will bite when someone puts a fragment around a large subtree - then part of the pretty document suddenly becomes flat, with no signal at all.

(ii) COVERAGE OF THE TRANSCLUSION WRITE PATH IS THIN. Spec v2 §10 named it: transclusion is written and tested, but more thinly than fragments - NO nested case, NO stability assertion (write->read->write). The plan said 'the tree's own gates will close this'. They PARTLY closed it: T5b/T6 write transclusions through the corpus, re-read them and assert pointer identity (ambiguous arms carry the SAME object). But two NAMED gaps remain open: (a) fragment inside fragment never tested; (b) two-cycle stability for documents carrying transclusion never asserted - and T0 measured this very class of defects to COMPOUND, so 'one green run' is NOT evidence here.

WHEN TO HANDLE: (i) when a fragment wraps a large subtree; (ii) before M2, because the full <parsura> form will use transclusions far more widely (the origins pool must carry shared tokens across files) and then gaps (a) and (b) will be on the hot path.

Both touch lib/stml.c, not silva - so the tests go in probationes/probatio_stml.c, not silva/probationes/.

## Notes

(none)

## Original (Latin)

### titulus

stml: interiora fragmentorum numquam pulchre scribuntur + copertura transclusionis tenuis

### corpus

Duo defectus stml cognati, ex arbore M1 nominati, neuter M1 impediens - ergo hic ut res propria, non in parco arboris sepultus.

(i) INTERIORA FRAGMENTORUM NUMQUAM PULCHRE SCRIBUNTUR. lib/stml.c lineis 4070 et 4096 liberos fragmenti DURE non-pulchros emittit (stml_scribere_ad_aedificator eis FALSUM tradit). In T0 notatum et consulto extra ambitum relictum: 'fila eius own item si fragmenta arboris umquam subarbores magnas involvant'. ARBOR NUNC FRAGMENTA ADHIBET (lexemata communicata inter bracchia ambigua), sed involucra sola circa LEXEMATA singula, ergo interiora parva sunt et defectus non mordet. Mordebit cum quis fragmentum circa subarborem magnam ponat - tunc pars documenti pulchri subito plana fit, sine ullo signo.

(ii) COPERTURA SEMITAE SCRIPTORIAE TRANSCLUSIONIS TENUIS. Spec v2 §10 id nominavit: transclusio scribitur et probatur, sed tenuius quam fragmenta - NULLUS casus nidificatus, NULLA assertio stabilitatis (scribere->legere->scribere). Planum dixit 'portae arboris ipsius hoc claudent'. PARTIM clauserunt: T5b/T6 transclusiones per corpus scribunt et relegunt et identitatem monstratoris asserunt (bracchia ambigua obiectum IDEM ferunt). Sed duo hiatus NOMINATI manent aperti: (a) fragmentum intra fragmentum numquam probatum; (b) stabilitas duorum cyclorum pro documentis transclusionem ferentibus numquam asserta - et T0 mensuravit hanc ipsam classem defectuum CUMULARE, ergo 'cursus unus viridis' hic evidentia NON est.

QUANDO TRACTANDUM: (i) cum fragmentum subarborem magnam involvat; (ii) ante M2, quia forma <parsura> plena transclusiones multo latius adhibebit (piscina originum lexemata communicata trans plagulas ferre debet) et tunc hiatus (a) et (b) in semita calida erunt.

Ambo lib/stml.c tangunt, non silvam - ergo probationes in probationes/probatio_stml.c, non silva/probationes/.

## Audit (2026-12-15)

verdict: out of date (rests on details no longer true) / partly done
evidence: lib/stml.c has been rewritten around its writer since; the
  cited lines 4070 and 4096 now sit in the token reader (fragment
  tokens are at 4311-4332), and the pretty writer (_scribere_nucleus,
  lib/stml.c:7320ff.) excludes fragments from its block and spine
  forms on purpose (7385, 7418: "conversio conservativa, formae
  auctoris manent"). Whether a large fragment's interior is now
  written flat in pretty mode was not run. (ii) tests:
  probationes/probatio_stml.c:4021-4034 tests nested fragments
  (non-pretty) and 4463-4468 asserts write -> read -> write stability
  for a document with two fragments; no write-read-write stability
  test found for a document carrying transclusions (only
  _probare_transclusio at 4556, parsing). The related macros ticket
  01M0XJQAVPKF7V562WPFM459YC is closed.
suggest: rewrite (re-measure (i) against the present writer; keep
  only the transclusion two-cycle stability test from (ii))
