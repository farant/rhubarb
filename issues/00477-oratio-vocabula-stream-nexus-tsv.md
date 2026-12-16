<!-- issue 00477 | source: tabularium 01M5FEKND716VG7KXT6DAT6SJ0 | written 2026-12-15 -->
# oratio_vocabula: a streaming entry point for nexus.tsv - the vocabula lint reads the whole file

slug: oratio-vocabula-stream-nexus-tsv
tabularium id: 01M5FEKND716VG7KXT6DAT6SJ0
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-21   last event: 2026-10-21
tags: oratio, memoria, credo-v2, nexus
anchored to: oratio/instrumenta/vocabula.c; symbol oratio_vocabula_symbola
born of: credo v2: migrate the ~241 subsystem test suites, pilot on css
  first, silva last (wanted, open)

## Description

oratio_vocabula: a streaming input for nexus.tsv (172 MB, growing) -
the vocabula tool (lint on every commit) reads the whole file.

oratio/instrumenta/vocabula.c (-symbola; the Latin lint on every commit
and merge) reads the WHOLE of build/nexus.tsv into a piscina [arena]
(_plagulam_legere [read the file]) and calls oratio_vocabula_symbola
once. The file was 172 MB on 2026-10-21 and grows with the tree.
probatio_oratio_vocabula IV did the same (arena 209 MiB) - it now
streams in parts (a 16 MiB box, filum_octeti_* [file byte functions],
parts aligned to lines; symbola keeps nothing from the nexus), arena 19
MiB. The right remedy: a library entry point
oratio_vocabula_symbola_fluere(vc, via, exclusa, tractatae) [stream
the symbols: path, excluded, handled] (or a filum reader) that the test
and the tool share, and the test's _nexum_fluere is removed. A change
to a library API -> Fran decides. Also: the tractatae [handled] table
is rebuilt per call in vc->piscina (small).

## Notes

(none)

## Original (Latin)

titulus: oratio_vocabula: introitus fluens pro nexus.tsv (CLXXII MB, crescens) - instrumentum vocabula (lint omnis commissionis) plagulam totam legit

corpus: oratio/instrumenta/vocabula.c (-symbola; lint Latinus in omni commissione et fusione) build/nexus.tsv TOTAM in piscinam legit (_plagulam_legere) et oratio_vocabula_symbola semel vocat. Plagula 172 MB 2026-10-21 et cum arbore crescit. probatio_oratio_vocabula IV idem faciebat (arena 209 MiB) - nunc per partes fluit (capsa XVI MiB, filum_octeti_*, partes lineis alignatae; symbola nihil ex nexu retinet), arena 19 MiB. Remedium rectum: introitus bibliothecae oratio_vocabula_symbola_fluere(vc, via, exclusa, tractatae) (aut lector filum) quem probatio et instrumentum communicant, et _nexum_fluere probationis tollitur. Mutatio API bibliothecae -> Franus decernit. Etiam: tractatae tabula per vocationem in vc->piscina refecta (parvum).

## Audit (2026-12-15)
verdict: still valid
evidence: oratio/instrumenta/vocabula.c:283-284 still reads all of
  build/nexus.tsv with _plagulam_legere; no
  oratio_vocabula_symbola_fluere anywhere in oratio/ or include/; the
  test keeps its own _nexum_fluere
  (oratio/probationes/probatio_oratio_vocabula.c:323, 686).
suggest: keep
