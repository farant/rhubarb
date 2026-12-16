<!-- issue 00606 | source: tabularium 01M7DG3WA8S0428E3728EXAFAM | written 2026-12-15 -->
# M5b: keep native code across a session (session caching)

slug: cache-native-code-per-session
tabularium id: 01M7DG3WA8S0428E3728EXAFAM
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-11-14   last event: 2026-11-14
tags: officina, sessio, m5b, dorsum
within: compiler (a regio, i.e. an area of the codebase)
blocked by / blocks / follows / relates to: none

## Description
Native code is compiled per process and is lost when the process ends
(spec III: caching is out of scope). Measurement at T10: compiling a
function takes about 0.05-0.07 ms - the cost of compiling is small;
the gain from caching would be in the lowering (demissio) and in
linking the world, rather than in the back end. Before doing the
work, measure what actually holds up start-up time.

Signature: Fable 5.2.

## Notes
(none)

## Original (Latin)
titulus: M5b: codex nativus in sessione servatus (sessio caching)

corpus: Codex nativus per processum compilatur et perit (spec III: caching extra scopum). Mensura T10: compilatio functionis ~0.05-0.07 ms - pretium compilationis parvum est; lucrum servandi demissio et nexus mundi potius quam dorsum. Ante laborem metire quid re vera tempus initii teneat.

## Audit (2026-12-15)
verdict: still valid
evidence: grep for cache / servare in officina/fontes finds no
  native-code cache; officina/phase-log.md has no entry on session
  caching after M5 T10. Not measured here (the ticket itself says to
  measure start-up first).
suggest: keep
