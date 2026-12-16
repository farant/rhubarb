<!-- issue 00128 | source: tabularium 01M0B7RS69P9FD4Q0J4T0AJCZJ | written 2026-12-15 -->
# silex renovare: false CONFLICT when both sides are byte-identical

slug: silex-update-false-conflict-identical
tabularium id: 01M0B7RS69P9FD4Q0J4T0AJCZJ
kind: wanted (desideratum)
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-08-18   last event: 2026-08-18
tags: silex, renovare, conflictus, instrumenta
within: none
blocked by / blocks / follows / relates to: none
written by: Fable 5

## Description

Measured 2026-08-18 in the laboratorium: renovare -f rhubarb [silex's update-vendored-files verb] cries CONFLICT for css_lexema.h/.c ("both moved - your hand is needed") when cmp proves that the laboratorium's copy and the rhubarb source are BYTE-IDENTICAL.

The trivial merge compares the committed base against each side but never the sides against each other - if local == source, the conflict is empty and the right verdict would be UNTOUCHED (and the base should be updated).

Harm: fumus.sh calls renovare on every run, hence perpetual noise that will hide REAL conflicts (warning fatigue).

## Notes

(none)

## Original (Latin)

### titulus

silex renovare: CONFLICTUS falsus cum ambae partes octetim aequales sunt

### corpus

Mensuratum 2026-08-18 in laboratorio: renovare -f rhubarb CONFLICTUS clamat pro css_lexema.h/.c ("ambae motae - manus tua opus est") cum cmp probat exemplar laboratorii et fontem rhubarb OCTETIM AEQUALES esse. Fusio trivia basim conditam contra utramque partem confert sed numquam partes inter se - si localis == fons, conflictus vacuus est et verdictum rectum esset INTACTA (et basis renovanda). Noxa: fumus.sh renovare quoque cursu vocat, ergo strepitus perpetuus qui conflictus VEROS celabit (fatigatio monitionum).

## Audit (2026-12-15)

verdict: already done
evidence: rhubarb dd41b2c2e, lib/silex.c:4831-4838 in the renovare
  classification: when the vendored file has changed and the local
  copy's seal equals the new source's seal (`sig_nunc == sig_novum`),
  the file is marked intacta ('iam recens manu' = already current by
  hand) instead of CONFLICTUS. Not checked: whether the base is then
  updated to the new seal. Not run.
suggest: close
