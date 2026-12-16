<!-- issue 00153 | source: tabularium 01M1GB2MMJB2AJ2A18MBMMY24T | written 2026-12-15 -->
# examen accepts a signed/unsigned comparison that clang -Wsign-compare (via -Wextra) rejects

slug: examen-misses-clang-sign-compare-errors
tabularium id: 01M1GB2MMJB2AJ2A18MBMMY24T
kind: question
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-09-02   last event: 2026-09-02
tags: silva, examen, codex, clang, oraculum
within: (none)
blocked by / blocks / follows / relates to: (none)

## Description

2026-09-02, lib/cliens_tabularii.c:83: `integer k; ... k <
cliens->mora_excitationis_ms` (an i32, which is unsigned). examen [the
house C checker], run through pythonica applicare [the edit-and-apply
step], ACCEPTED it; clang with the suite's flags: error -Wsign-compare
(in C turned on by -Wextra). The suite's first compile caught it — but
after the write, not before (applicare had called its gate green).

New examen code: comparing operands of different signedness without an
explicit conversion = suspect/violation (house types: i32/i64 are
UNSIGNED, s32/s64 signed, integer/longus signed).

Class: examen as an oracle second to clang — whatever clang -Werror
rejects, examen should reject too, otherwise the applicare gate lies.

## Notes

- 2026-09-02: HIT again the same day: probatio_silva_computus.c:201
  `idx = -I` into an i32 (and `idx = i`, i32 -> s32) — examen
  ACCEPTED, clang -Wsign-conversion error. Twice in one session = a
  measured cost.

## Original (Latin)

titulus: examen ACCIPIT comparationem signorum diversorum quam clang -Wsign-compare (per -Wextra) reicit

corpus: 2026-09-02, lib/cliens_tabularii.c:83: 'integer k; ... k < cliens->mora_excitationis_ms' (i32 = insignatus). examen (per pythonica applicare) ACCIPE; clang cum vexillis suitae: error -Wsign-compare (in C per -Wextra accensum). Prima compilatio suitae id cepit - sed post scripturam, non ante (applicare portam suam viridem dixit). Codex novus examinis: comparatio operandorum signi diversi sine conversione explicita = suspectum/violatio (typi domus: i32/i64 INSIGNATI, s32/s64 signati, integer/longus signati). Classis: examen ut oraculum secundum clang - quidquid clang -Werror reicit examen quoque reiciat, aliter porta applicare mentitur.

## Audit (2026-12-15)
verdict: partly done
evidence: examen now has codes EXAMEN_CODEX_COMPARATIO_SIGNORUM
  ("parity with -Wsign-compare") and EXAMEN_CODEX_CONVERSIO_SIGNI /
  _SEVERA (silva/fontes/silva_c89_semantica.h:302-332), with fixtures
  silva/probationes/fixa/examinis/comparatio_signorum.domesticum and
  conversio_signi.domesticum. But they are graded DOMESTICUM, and the
  conversion fixture says outright "verdictum examinis ACCIPE manet"
  [the examen verdict stays ACCEPT] — the rows flag, the verdict does
  not refuse. Whether pythonica applicare refuses on these rows was not
  checked.
suggest: rewrite — narrow to: should a DOMESTICUM sign row make the
  applicare gate refuse, as clang -Werror would?
