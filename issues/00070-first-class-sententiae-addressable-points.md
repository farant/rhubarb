<!-- issue 00070 | source: tabularium 01KYAJX10HR1EY1AGCQBEANN60 | written 2026-12-15 -->
# first-class sententiae: parsed into addressable points

slug: first-class-sententiae-addressable-points
tabularium id: 01KYAJX10HR1EY1AGCQBEANN60
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-07-24   last event: 2026-07-24
tags: forum, visio, apps
within: none
blocked by / blocks / follows / relates to:
  - is fulfilled by: Sententiae: location-addressed documents in the forum - the book as the thing, the tree as a projection [wanted, apertum = open] (01KYCKGJ6YNMHRHEK4MSYWTQGC)

## Description

From Fran's post 01KYA7CAMY (2026-07-24): "make sententiae a first class thing that we can parse and then have addressible points, etc." The kind sententia [saying] already exists (G1 live: text/source/year). Wanted = a higher layer: a sententia document parsed into addressable points (as scholia anchor lines of code, so these would anchor propositions) - a foundation for structured disputation / exact citation. Joined with typed relations (cites / responds / refutes).

## Notes

(none)

## Original (Latin)

titulus: sententiae primae classis: punctis addressabilibus parsatae

corpus:

Ex pipato Franis 01KYA7CAMY (2026-07-24): "make sententiae a first class thing that we can parse and then have addressible points, etc." Genus sententia iam exstat (G1 vivum: textus/fons/annus). Desideratum = stratum superius: sententia parsata in puncta addressabilia (ut scholia lineas codicis ancorant, sic haec propositiones ancorent) - fundamentum disputationis structuratae / citationis exactae. Coniunctum cum relationibus typatis (citat / respondet / refutat).

## Audit (2026-12-15)

verdict: partly done
evidence: the forum now has a SENTENTIAE tab of location-addressed
  documents: apps/forum/assets/index.html:4869 ("SENTENTIAE -
  documenta LOCIS INSCRIPTA", book = truth, tree = projection),
  sent_arbor = "fructus sententias_parsare" (:4885), clickable
  addresses (.linea-s[data-locus], :278-283); lib/sententiae.c
  exists; specs project-specs/sententiae-spec.md / -v2.md. Typed
  relations between points (cites / responds / refutes) not found.
suggest: merge with "Sententiae: location-addressed documents in the
  forum" (01KYCKGJ6Y), keeping only the typed-relations remainder.
