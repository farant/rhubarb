<!-- issue 00526 | source: tabularium 01M5XR6Z98JBDXDNKVR015S0AA | written 2026-12-15 -->
# sexta review (accompaniment): remaining minor faults - broken chords in partitura, silently dropped chords, error offsets, comitatus ictus

slug: sexta-review-accompaniment-minor-leftovers
tabularium id: 01M5XR6Z98JBDXDNKVR015S0AA
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-27   last event: 2026-10-27
tags: sonus, comitatus, carmen, partitura, recensio-sextae
within: sound: the sound system (synthesis, mixing, output) - spec in the sexta worktree, PROPOSED (parcum, tractum = being worked)

## Description
Original title in English: "sexta review (comitatus): remaining minor
items - partitura writes broken {..} badly, a declared chord silently
omitted, offsets of chord/figure/repeat errors, comitatus ictus".

From the 2026-10-26 sexta review (accompaniment reviewer; probes +
fuzz.c in the session scratchpad recensio/comitatus/). Fixed: rootless
voicings, altered fifths, re-root after a mid-bar change (4609d175),
octave repetitio letters, tie past section end (batch 3).
Generated-chord spelling under transposition: separate park ...0PE4X.
OPEN:
(5) partitura [the printed score view] _partem_scribere: broken chords
{..} (starts 1/64 apart, common end) never group - one 4/4 bar prints
'C3:1 C4:~3780 E4:~3720 G4:~3660 C5:~3600 E5:~3540' (reads as ~5
bars). The score is the non-listening agent's view: print a {..} group
(or carry a fractum [broken] flag on the note).
(6) a declared chord on which no figure step starts is dropped
silently (C:2 G7:2 under '{B 1 2 3 4 5}:1': G7 never sounds). Make it
a vitium [error] or a recensio [review] warning.
(7) error identity: acorda/figura/repetitio errors report 'frustum -1
offset N' into a text the message never names; 'residuum nimis breve'
(remainder too short) points at the bar's first chord (offset 0 for
'C:2 G:2 F', F is at 8); repetitio errors carry pars '' (empty part
name).
(10) <comitatus ictus=...> is accepted (_positionem_legere returns
VERUM) but always fails 'mensura figurae ... non congruit' (figure's
bar does not match) at offset 0 - refuse ictus or explain it.

## Notes
(none)

## Original (Latin)
titulus: recensio sextae (comitatus): reliqua minora - partitura {..} fracta male scribit, acordum declaratum tacite omissum, offsets vitiorum acordorum/figurae/repetitionis, comitatus ictus

corpus: From the 2026-10-26 sexta review (accompaniment reviewer; probes + fuzz.c in session scratchpad recensio/comitatus/). Fixed: rootless voicings, altered fifths, re-root after mid-bar change (4609d175), octave repetitio letters, tie past section end (batch 3). Generated-chord spelling under transposition: separate park ...0PE4X. OPEN:
(5) partitura _partem_scribere: broken chords {..} (starts 1/64 apart, common end) never group - one 4/4 bar prints 'C3:1 C4:~3780 E4:~3720 G4:~3660 C5:~3600 E5:~3540' (reads as ~5 bars). The score is the non-listening agent's view: print a {..} group (or carry a fractum flag on the note).
(6) a declared chord that no figure step starts on is dropped silently (C:2 G7:2 under '{B 1 2 3 4 5}:1': G7 never sounds). Vitium or recensio monitum.
(7) error identity: acorda/figura/repetitio errors report 'frustum -1 offset N' into a text the message never names; 'residuum nimis breve' points at the bar's first chord (offset 0 for 'C:2 G:2 F', F is at 8); repetitio errors carry pars ''.
(10) <comitatus ictus=...> accepted (_positionem_legere VERUM) but always fails 'mensura figurae ... non congruit' at offset 0 - refuse ictus or explain.

## Audit (2026-12-15)
verdict: still valid
evidence: (5) lib/partitura.c has no broken-chord grouping (grep for
  a fractum flag or '{' group output finds none). lib/carmen.c 416-451
  now has some ictus handling ('ictus cum mensura solum', a range
  check), so (10) may have changed; I did not run it. (6) and (7) not
  checked.
suggest: keep; re-check item 10
