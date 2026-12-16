<!-- issue 00620 | source: tabularium 01M9PEM0K849PN0Q6R6J63Z24T | written 2026-12-15 -->
# officina M5b section III: native code calls interpreted code (qsort first) - what stays red after section II

slug: officina-m5b-section-three
tabularium id: 01M9PEM0K849PN0Q6R6J63Z24T
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-12-13   last event: 2026-12-13
tags: officina, m5b, sectio-iii
within: none
blocked by / blocks / follows / relates to:
  contains:
  - cursor: 20 suites exit on a genuinely failed assertion under the interpreter (after section II) - which show a different computation? - apertum (open)
  - cursor: compilator, multiplexor, secretum_mittere change their outcome between runs - apertum (open)
  - explicit fma: floating-point fusion written in the source - apertum (open)

## Description
From section II's REPORT (officina/phase-log.md, 2026-12-12).
Status: cursor 251/476 (267 within 300 s), cursor gate 229; census
11614/13068 (88.8%), census-nativus gate minimum 88.

Red: vendor 112 suites (sqlite 103, BearSSL 9 - wanted ticket
01M7DZE7, not this line), network 28 (socket 21, select 4),
processes/descriptors 17, libc 10, house code outside the world 10,
bad exits 20 (not investigated), faults 6, not finished within 300 s
5. Native refusals 1454: sqlite 839, BearSSL 227, interpreter-only
builtin 128, others 260.

Section III is only sketched in spec V (re-entrant machinula_vocare,
native -> interpreted call, cursor -nativum); spec not yet written.
My advice (not Fran's decision): sort out the 20 bad exits before
section III, because the interpreter is the oracle.

Signature: Fable 5.2.

## Notes
(none)

## Original (Latin)
titulus: officina M5b sectio III: codex nativus interpretatum vocat (qsort primum) - quae post sectionem II rubra manent

corpus: Ex RELATIONE sectionis II (officina/phase-log.md, 2026-12-12). Status: cursor 251/476 (267 sub CCC s), porta cursor 229; census 11614/13068 (88.8%), porta census-nativus minimum 88. Rubra: vendor 112 suitae (sqlite 103, BearSSL 9 - desideratum 01M7DZE7, non huius lineae), rete 28 (socket 21, select 4), processus/descriptores 17, libc 10, codex domus extra mundum 10, exitus mali 20 (non investigati), vitia 6, non finitae CCC s 5. Recusationes nativae 1454: sqlite 839, BearSSL 227, aedificatum interpretis solius 128, cetera 260. Sectio III in spec V solum adumbrata (machinula_vocare re-entrans, vocatio nativa -> interpretata, cursor -nativum); spec nondum scripta. Consilium meum (non Frani decretum): exitus malos XX ante sectionem III discernere, quia interpres oraculum est.

## Audit (2026-12-15)
verdict: still valid
evidence: its figures match the section II REPORT
  (officina/phase-log.md:7221-7341). No section III spec or plan
  found (no officina-m5b-plan-3 or section III spec in project-specs;
  phase-log.md moves straight to M6 after 2026-12-12). All three
  children are open.
suggest: keep
