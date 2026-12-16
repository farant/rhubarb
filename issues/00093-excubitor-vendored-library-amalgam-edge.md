<!-- issue 00093 | source: tabularium 01KYWC674XTJ7DB9MCRQQG71JP | written 2026-12-15 -->
# excubitor: add an edge from vendored library files to the amalgam (the StmlNodus class of silent drift)

slug: excubitor-vendored-library-amalgam-edge
tabularium id: 01KYWC674XTJ7DB9MCRQQG71JP
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-07-31   last event: 2026-07-31
tags: excubitor, amalgama, silva, vigilia
within: none
blocked by / blocks / follows / relates to: none
signature: Fable 5

## Description
From a finding of 2026-07-31: lib/stml.c gained the field
clausura_anonyma on 2026-07-30; the StmlNodus in silva.h (a CADENDA
copy [a hand-kept copy of another file's definition], hand-owned)
never did. From that day the amalgam [the single-file build of silva]
stood UNREGENERABLE, and this was invisible because the rule "run
amalgamare after editing sources" does not cover edits to the
VENDORED libraries (7 of them noted: stml / internamentum / chorda /
chorda_aedificator / xar / piscina / friatio ...).

Concrete form: rows in the generated fabrica.tsv of the shape
silva/amalgama/silva.c <- lib/<vendored>.c; excubitor [the staleness
watcher] then names the staleness on the standing channels on the very
day it happens.

A second, deeper step (named in the REPORT): the amalgamator ALREADY
parses both trees, so field parity of the CADENDA_DEFINITIO structs
against silva.h could be compared mechanically in the gate.

## Notes
(none)

## Original (Latin)
titulus:

    excubitor: margo bibliotheca-vendicata -> amalgama (deriva dormiens classis StmlNodus)

corpus (exactly as stored):

Ex inventione 2026-07-31: lib/stml.c campum clausura_anonyma 2026-07-30 accepit; silva.h StmlNodus (CADENDA - manu possessum) numquam; amalgama a die illo IRREGENERABILE stabat, invisibile quia regula "amalgamare post editionem fontium" editiones bibliothecarum VENDICATARUM (7 notae: stml/internamentum/chorda/chorda_aedificator/xar/piscina/friatio...) non tegit. Forma concreta: ordines fabrica.tsv generatum silva/amalgama/silva.c <- lib/<vendicatae>.c — excubitor tunc in canalibus stantibus staleness nominat die ipso. Gradus alter (profundior, in RELATIONE nominatus): amalgamator ambas arbores IAM parsat — paritas camporum CADENDA_DEFINITIO structurarum contra silva.h mechanice comparanda in porta.

## Audit (2026-12-15)
verdict: partly done
evidence: fabrica.tsv still has only 'generatum silva/amalgama/silva.c <- silva/fontes/' (no lib/<vendored>.c rows). But the amalgam chain is now declared to bin/fabrica in silva/aedificatio.stml (action fontes_silva, inputs of kind 'manifesta' from the aedilis closure build/fabrica/clausurae/silva__amalgama), which should cover vendored lib/ files through the closure (inferred from the declarations; not run), and excubitor is being retired (campaign 'migratio ad compilatorem'). The second step, a CADENDA_DEFINITIO field-parity check against silva.h, is not present: silva/instrumenta/silva_amalgama.c:635 only drops CADENDA types.
suggest: rewrite: drop step one (fabrica covers it), keep the field-parity check as the ticket
