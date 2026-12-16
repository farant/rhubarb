<!-- issue 00003 | source: tabularium 01KXJ2JF3HN5SV1Y2YY00Q7Q2H | written 2026-12-15 -->
# Per-project filter configuration (one format for exclusions, macro filters and overrides)

slug: per-project-filter-configuration
tabularium id: 01KXJ2JF3HN5SV1Y2YY00Q7Q2H
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-07-15   last event: 2026-07-16
tags: legatus, examen, aedilis, messis-2026-07
within: C89 development stack
relates to: Unified exclusion configuration (paths/files given special
  treatment) (parcatum, parked)

## Description
Surgical exclusions of particular macros or files (the class of noise
that comes from amalgamated sources). A convergence has been named:
the test exclusions of examen [the test/check harness] + legatus's
macro filters + aedilis overrides are ONE philosophy, so design the
format once.

## Notes
- 2026-07-16: New evidence. lib/vigilia.c is a POSIX-sanctioned file
  (it uses stat, and the seam is marked by a comment). examen.sh
  -posix ACCEPTS it, but legatus's diagnostics judge it in ordinary
  mode and so REJECT it falsely, on a file that is correct. A per-file
  configuration (this path = posix mode) is exactly what this parked
  item asks for; this is the second concrete case after the
  exclusions.

## Original (Latin)
Configuratio filtrorum per proiectum

Excludenda chirurgica macrorum/plagularum (classis strepitus
amalgamatum). Convergentia nominata: exclusiones examinis + filtra
macrorum + aedilis overrides = philosophia UNA - formam semel designa.

## Audit (2026-12-15)
verdict: partly done
evidence: the lib/vigilia.c case is handled another way: legatus now
  gives a file that includes POSIX headers its own derived
  preparation ("praeparatio derivata (design B 2026-07-27)",
  officina/instrumenta/legatus.c:109-120), following the decision
  "Derivatio ex inclusionibus (varians a): POSIX solum derivetur, ISO
  semper adsit" (2026-07-25), which says the exclusion divergence
  dissolves. lib/vigilia.c includes postulata_posix.h. No single
  shared configuration format for examen exclusions + legatus macro
  filters + aedilis overrides was found; exclusions are still pinned
  per file (decision of 2026-10-26 on examen_corporis).
suggest: rewrite: drop the vigilia.c case (solved by derivation) and
  keep only the one-format question, or merge with "Unified exclusion
  configuration (paths/files given special treatment)"
