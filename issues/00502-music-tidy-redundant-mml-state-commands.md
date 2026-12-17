<!-- issue 00502 | source: tabularium 01M5NVZKFF61MKV26ZXQP69C03 | written 2026-12-15 -->
# music: tidy MML text - remove redundant state commands left after many edits

slug: music-tidy-redundant-mml-state-commands
tabularium id: 01M5NVZKFF61MKV26ZXQP69C03
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-24   last event: 2026-10-24
tags: sonus, musica, emendatio
within: sonus: the sound system (synthesis, mixing, output) - spec in
  worktree sexta, PROPOSED (parked, status tractum [taken up])
blocked by / blocks / follows / relates to: none

## Description
After many `-copiare` / `-substituere` [copy / substitute] edits, the
"vigilia" melody reads `o5 b2 a4 g4 o4 | o5 a2. g4 o4 | ...`: each
substitution restored the old end state (`o4` [octave 4]), and the
next bar was later replaced by a text starting with its own `o5`,
making the restore dead. Correct, but noisy for a human reader.

A tidy pass (emendatio_textum_purgare?): drop a state command whose
value is overwritten before any note reads it; the same notes are
guaranteed (re-judge + note-for-note compare, like the existing
guards).

## Notes
(none)

## Original (Latin)
titulus: musica: textum MML purgare - mandata status superflua post emendationes multas tollere

corpus: After many -copiare / -substituere edits 'vigilia' melody reads 'o5 b2 a4 g4 o4 | o5 a2. g4 o4 | ...': each substitution restored the old end state ('o4'), and the next bar was later replaced by a text starting with its own 'o5', making the restore dead. Correct but noisy for a human reader. A tidy pass (emendatio_textum_purgare?): drop a state command whose value is overwritten before any note reads it; same notes guaranteed (re-judge + note-for-note compare, like the existing guards).

## Audit (2026-12-15)
verdict: still valid
evidence: no emendatio_textum_purgare or any "purgare" function in
  lib/emendatio.c or include/emendatio.h (last change to emendatio /
  auditio: ea39cb1a5, 2026-11-16).
suggest: keep
