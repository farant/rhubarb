<!-- issue 00618 | source: tabularium 01M9PBQHWNZ5PNEWYBGC8P5KM4 | written 2026-12-15 -->
# cursor: the compilator, multiplexor and secretum_mittere suites change their outcome between runs (select / null pointer / EXIT 1)

slug: cursor-suites-nondeterministic-outcomes
tabularium id: 01M9PBQHWNZ5PNEWYBGC8P5KM4
kind: question
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-12-13   last event: 2026-12-13
tags: officina, m5b, cursor, nondeterminismus
within:
  - officina M5b section II: root suites still red under the cursor (261 of 476) - class table from section I's REPORT (clausum: closed)
  - officina M5b section III: native code calls interpreted code (qsort first) - what stays red after section II (parcatum: parked)
blocked by / blocks / follows / relates to: none

## Description
M5b II.10 (2026-12-12), four full runs: three suites change their
outcome class between runs.
- compilator: TRAP 'select' (run 1, the long run) or FAULT 'memory:
  null/low pointer' (runs 2, 3).
- multiplexor: FAULT (1, 2, long... see the logs) or TRAP select.
- secretum_mittere: EXIT 1 or TRAP select.
None passes; the cursor's index is not touched. For compilator this
contradicts II.7b ('deterministic'). Suspicion, not proved (mine): a
timing race between the interpreted parent and the child
(processus_exsequi -> select). Logs:
officina/build/m5b/t10_cursus_{1,2,3,longus}.err. Not investigated.

Signature: Fable 5.2.

## Notes
(none)

## Original (Latin)
titulus: cursor: compilator, multiplexor, secretum_mittere exitum inter cursus mutant (select / monstrator nullus / EXITUS 1)

corpus: M5b II.10 (2026-12-12), quattuor cursus pleni: tres suitae classem exitus inter cursus mutant. compilator: DECIPULA 'select' (cursus 1, longus) aut VITIUM 'memoria: monstrator nullus/humilis' (cursus 2, 3). multiplexor: VITIUM (1, 2, longus... vide acta) aut DECIPULA select. secretum_mittere: EXITUS 1 aut DECIPULA select. Nulla praeterit, index cursoris non tangitur. Pro compilatore contradicit II.7b ('deterministica'). Suspicio non probata (mea): cursus temporis inter parentem interpretatum et prolem (processus_exsequi -> select). Acta: officina/build/m5b/t10_cursus_{1,2,3,longus}.err. Non investigatum.

## Audit (2026-12-15)
verdict: still valid
evidence: the section II REPORT (officina/phase-log.md:7221-7341)
  lists "three suites end differently from sweep to sweep (question
  01M9PBQH)" among named limits left open. M5b II.7 (phase-log.md:
  6935-6943) had already seen compilator crash in 9 of 12 solo runs
  (question 01M8X331449AXCGVT5YZ1K6RSA). No commit after 2026-12-12
  names this ticket and phase-log.md has no M5b entry after the
  section II REPORT. The cited logs under officina/build/m5b/ are not
  in this checkout. Not run.
suggest: keep (consider merging with question 01M8X331, the
  compilator crash, if that is still open)
