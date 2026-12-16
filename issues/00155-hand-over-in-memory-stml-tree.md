<!-- issue 00155 | source: tabularium 01M1JAYBWB7ATJ2ZDMR6TS4KPX | written 2026-12-15 -->
# Arbor: hand over the in-memory STML tree (the writer already builds it) instead of a write-then-read round trip in the corpus tests; trigger = first interactive consumer

slug: hand-over-in-memory-stml-tree
tabularium id: 01M1JAYBWB7ATJ2ZDMR6TS4KPX
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-09-03   last event: 2026-09-03
tags: arbor, silva, stml, probationes, perficiendum, parcum
within: (none)
blocked by / blocks / follows / relates to: (none)

## Description

Profile 2026-09-02: four silva corpus tests (canon_corpus,
exemplaria_lint/inutilia/obsoleta) build the STML parse tree through
silva_arbor_scribere_parsuram, write it to text, join the text with
the rules document (a multi-root document = the only way, since there
is no in-memory constructor), read it back through stml_legere, and
then expand/judge: lint 59%, inutilia 28%, canon 16% of the time.

Plan:
(I) SilvaArborScriptura carries an additive field 'radix' (the
StmlNodus* of the <parsura> element) — text and position table byte
for byte the same;
(II) a document-node constructor + grafting (parse + rules root, read
once per test; expansion returns a new tree, the original untouched —
but grafting changes the parent: a new document node per file, or
duplication);
(III) the test gate: the in-memory tree == the re-read tree,
structurally, over 156 files (trivia nodes to be queried; interning
shared per test);
(IV) the file stays in text (the round trip is the thing tested).

Estimated gain ~38 s of 251 s serial; wall time on 4 threads 79 ->
~65. RISK: a second representation of the same document to be guarded
forever; a divergence would show in lint output, not at the seam.

DECIDED (Fran, 2026-09-02): not now — today there is no consumer
outside the tests; the trigger is interactive lint through the
delegate [legatus], or tree mutation. Alternatives with no semantic
surface for the suite: splitting big tests per file (tail), a fast
path for the first xar segment.

## Notes

(none)

## Original (Latin)

titulus: Arbor: traditio arboris STML in memoria (scriptor eam iam aedificat) pro circuitu scribere->legere in probationibus corporis; ansa = consumens interactivus primus (lint in editore per legatum, mutatio arborum)

corpus: Profilum 2026-09-02: quattuor probationes corporis silvae (canon_corpus, exemplaria_lint/inutilia/obsoleta) arborem STML parsurae per silva_arbor_scribere_parsuram aedificant, in textum scribunt, textum cum documento regularum iungunt (documentum multi-radicale = via sola sine constructore in memoria), relegunt per stml_legere, deinde expandunt/iudicant: lint LIX%, inutilia XXVIII%, canon XVI% temporis. Consilium: (I) SilvaArborScriptura campum additivum 'radix' (StmlNodus* elementi <parsura>) fert - textus et tabula sedium octetim idem; (II) constructor nodi documenti + insitio (parsura + radix regularum, semel per probationem lectae; expansio arborem novam reddit, originalis intacta - sed insitio patrem mutat: nodus documenti novus per plagulam aut duplicatio); (III) porta probationis: arbor in memoria == arbor relecta structuraliter super CLVI plagulas (nodi triviae interrogandi; internamentum commune per probationem); (IV) plagula manet in textu (circuitus est res probata). Lucrum aestimatum ~XXXVIII s de CCLI s seriatim, murus IV filis 79 -> ~65. PERICULUM: repraesentatio altera eiusdem documenti custodienda in perpetuum; divergentia in fructu lint appareret, non in commissura. DECISUM (Fran, 2026-09-02): non nunc - consumens extra probationes hodie nullus; ansa = lint interactivum per legatum aut mutatio arborum. Alternativae sine superficie semantica pro suita: fissio probationum magnarum per plagulas (cauda), via celeris segmenti primi xar.

## Audit (2026-12-15)
verdict: still valid
evidence: SilvaArborScriptura (silva/fontes/silva_arbor.h:240-259)
  has no 'radix' StmlNodus* field; it holds successus, textus, causa,
  sedes, sedes_valorum, census. Fran's 2026-09-02 decision (not now)
  stands. The same idea was built for materia instead
  (materia_arbor_proicere_nodum, see ticket 01M24Z4Q5Y), which could
  serve as the model.
suggest: keep (parked by Fran's decision); mention the materia
  precedent
