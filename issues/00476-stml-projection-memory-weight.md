<!-- issue 00476 | source: tabularium 01M5EGAWD5NT504BX9ZCR6JC37 | written 2026-12-15 -->
# stml/materia: the weight of the STML projection after the growable Xar

slug: stml-projection-memory-weight
tabularium id: 01M5EGAWD5NT504BX9ZCR6JC37
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-21   last event: 2026-10-21
tags: stml, materia, memoria, xar, perf
links: none

## Description

stml/materia: the weight of the STML projection after the growable Xar
[the house growable array] - StmlNodus 48%, lazy Xars, sedes_verificare
projects twice.

After xar's growable segment table (quinta fac4fc74, header 240 -> 64
B), the plain STML projection of a 70 KB TOML file is 17.6 MiB (263 B
per input byte). The probe build/sonda_stml/sonda_proiectio.c (run via
tools/sonda.sh -nudus <file>) breaks it down: StmlNodus 152 B x 58k =
48%, Xar headers 33%, strings/interner 11%. Next levers, by size: (1)
create StmlNodus attributa/liberi [attributes/children] Xars lazily
(53k of 96k empty in the plain projection) - stml API, callers may
assume non-NIHIL [non-null] for elements; (2) a slimmer StmlNodus, with
rare fields (fragmentum_id, augmentum_clavis, attributum_titulus,
indentatio, the four trivia pointers) moved to a side struct; (3)
materia_sedes_verificare builds TWO full projections (nuda + ornata
[bare + decorated]) to compare them - 156 MiB of toml_stml's original
298 MiB circuit; a comparison without the second projection would
halve it. Not blocking the credo migration (toml_stml corpora now 184
MiB < 256). Measure across subsystems before choosing.

## Notes

- 2026-10-21: A second client of the same weight (probe
  build/sonda_partes): oratio_partes_annotare ~7-10 KB and ~170
  allocations PER WORD (~950 B and ~16 allocations per analysis).
  cicero.txt (92 KB, 13369 words, 141985 analyses): piscina [arena]
  +126 MiB, peak RSS 65 -> 300 MiB (annotation scratch ~100 MiB more).
  Per analysis: a materia node (24 B + ~15 slots x 24 B), three derived
  values (_copia + MateriaToken: lemma/nativum/sensus not interned),
  lists (umbrae, the word's analyses) each an Xar. Levers: intern
  lemmas/native forms (sum, est... thousands of times), small Xar lists
  without a full segment, slots per kind not per maximum.
  probatio_oratio_partes V (corpus) is MEMORIA [over the memory
  ceiling] because of this - not accumulation in the test.
- 2026-10-21, later: oratio_partes itself lightened (piscina +126 ->
  +81 MiB, 791 -> 277 ms; see oratio/fontes/oratio_partes.worklog.md) -
  the remaining weight is the STML PROJECTION and MateriaValor. (a) the
  circuit of Hilary's annotated tree: 11.5 KB of source -> 9.3 MB STML;
  materia_arbor_scribere_nodum first builds the whole StmlNodus
  projection (+116 MiB, ~12.7 B per byte emitted), reading +130 MiB.
  (b) probatio_oratio_stml CORPUS 988 MiB alone (HEAD the same) against
  the gravis ceiling of 1024 - in a parallel run once 1024.5, FRACTA
  [broken]: the oratio gate can turn red BY CHANCE until the projection
  is lightened. Levers: MateriaValor 24 -> 16 B (#5, ~40 uses of
  datum.lista); an STML writer that streams without the whole StmlNodus
  tree; StmlNodus itself (48% of the projection arena).

## Original (Latin)

titulus: stml/materia: pondus proiectionis STML post Xar crescentem - StmlNodus 48%, Xar pigri, sedes_verificare bis proicit

corpus: After xar's growable segment table (quinta fac4fc74, header 240 -> 64 B), the plain STML projection of a 70 KB TOML file is 17.6 MiB (263 B per input byte). The probe build/sonda_stml/sonda_proiectio.c (run via tools/sonda.sh -nudus <file>) breaks it down: StmlNodus 152 B x 58k = 48%, Xar headers 33%, strings/interner 11%. Next levers, by size: (1) create StmlNodus attributa/liberi Xars lazily (53k of 96k empty in the plain projection) - stml API, callers may assume non-NIHIL for elements; (2) a slimmer StmlNodus, with rare fields (fragmentum_id, augmentum_clavis, attributum_titulus, indentatio, the four trivia pointers) moved to a side struct; (3) materia_sedes_verificare builds TWO full projections (nuda + ornata) to compare them - 156 MiB of toml_stml's original 298 MiB circuit; a comparison without the second projection would halve it. Not blocking the credo migration (toml_stml corpora now 184 MiB < 256). Measure across subsystems before choosing.

## Audit (2026-12-15)
verdict: partly done
evidence: lever (2) in part: commits 58bae608a and 770310fe8
  (2026-10-22) packed StmlNodus 152 -> 144 -> 127 bytes without an API
  change. include/stml.h:214 says attributa may be NIHIL ('NIHIL =
  nulla'); whether liberi/attributa are now created lazily was not
  confirmed. materia_sedes_verificare still exists
  (materia/fontes/materia_sedes.h:34); whether it still builds two
  projections not read. MateriaValor (#5) unchanged (see 01M5FK1HK7ZT).
  Nothing measured.
suggest: rewrite: record the 127-byte StmlNodus and re-measure the
  projection before choosing the next lever.
