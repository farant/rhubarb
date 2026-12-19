<!-- issue 00524 | source: tabularium 01M5XR6NFSSWKK723XV9TTQEQ3 | written 2026-12-15 -->
# sexta review (harmony): remaining minor faults in passing basses, figures, third-check, minor-key V/V, added-tone inversions, 7#5

slug: sexta-review-harmony-minor-leftovers
tabularium id: 01M5XR6NFSSWKK723XV9TTQEQ3
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-27   last event: 2026-10-28
tags: sonus, musica, harmonia, functio, explicatio, censura, recensio-sextae
within: sound: the sound system (synthesis, mixing, output) - spec in the sexta worktree, PROPOSED (parcum, tractum = being worked)

## Description
Original title in English: "sexta review (harmony): remaining minor
items - a passing bass loses its letter, a false figure on a foreign
bass, the third-check silenced by an unknown window, V/V in minor as
V/v, inversion of added-tone chords, 7#5 not dominant".

From the 2026-10-26 four-reviewer review of sexta (harmony reviewer;
all re-run by main; probes in the session scratchpad
recensio/harmonia/p1-p9.stml - copy what you need, scratch is
ephemeral). Already fixed: ii65 regression, pivot on old tonic,
fallback name, suspension part order, rest before pivot, header drift
(batches 1.2, 1.3, 3). OPEN:
(5) explicatio [harmonic analysis] _bassus_transiens copies the
previous window's harmonia including letters but never records the new
bass note's letter: written g#3 under C E Bb prints 'C7/Ab (G#3 tr.)'
-> call harmonia_litteram_notare on the bass.
(6) functio [harmonic-function labelling] _figura gives seventh-chord
figures to non-chord passing basses: C7 over a passing D -> 'V42'; over
G# -> 'V43'. Give a figure only if the bass interval == the row's
tertia/quinta/septima (third/fifth/seventh).
(7) censura [the rule checker] _fenestra_cum_tertia: an IGNOTA
(unknown) window carries all classes and silences 'sine tertia'
(without third) (C3 G3 C4 + leaping C#5 F#4 B5 -> no warning). Require
a named genus with tertia >= 0.
(9) functio _meta_minor uses natural minor: V/V in a minor prints
'V42/v' (B7/A). Treat V as major (raised VII) in minor.
(10) added-tone chords get no inversion figure (G9/B -> 'V9', same as
root position) and SEPTIMA_AUCTA (augmented seventh chord, 7#5) is
missing from the dominant lists (C7#5 in C -> 'I+7' not 'V+7/IV'; G7#5
-> C no cadence). Decide: figures for 9/7#5, and add 7#5 (maybe 7sus4)
to the dominant forms.

## Notes
- 2026-10-28: 'V/V in minor as V/v' fixed in 411f8b6e (_meta_minor: V
  is major in minor, like the reading itself) - the other items in
  this parked ticket remain.

## Original (Latin)
titulus: recensio sextae (harmonia): reliqua minora - bassus transiens litteram amittit, figura falsa basso alieno, censura tertia ab ignoto tacita, V/V in minore V/v, toni additi inversio, 7#5 non dominans

corpus: From the 2026-10-26 4-reviewer review of sexta (harmony reviewer; all re-run by main; probes in the session scratchpad recensio/harmonia/p1-p9.stml - copy what you need, scratch is ephemeral). Fixed already: ii65 regression, pivot on old tonic, fallback name, suspension part order, rest before pivot, header drift (batches 1.2, 1.3, 3). OPEN:
(5) explicatio _bassus_transiens copies the prior window's harmonia incl. letters but never records the new bass note's letter: written g#3 under C E Bb prints 'C7/Ab (G#3 tr.)' -> call harmonia_litteram_notare on the bass.
(6) functio _figura gives seventh figures to non-chord passing basses: C7 over passing D -> 'V42'; over G# -> 'V43'. Figure only if bass interval == tertia/quinta/septima of the row.
(7) censura _fenestra_cum_tertia: an IGNOTA window carries all classes and silences 'sine tertia' (C3 G3 C4 + leaping C#5 F#4 B5 -> no warning). Require a named genus with tertia >= 0.
(9) functio _meta_minor uses natural minor: V/V in a minor prints 'V42/v' (B7/A). Treat V as major (raised VII) in minor.
(10) added-tone chords get no inversion figure (G9/B -> 'V9', same as root position) and SEPTIMA_AUCTA is missing from the dominant lists (C7#5 in C -> 'I+7' not 'V+7/IV'; G7#5 -> C no cadence). Decide: figures for 9/7#5, and add 7#5 (maybe 7sus4) to dominant forms.

## Audit (2026-12-15)
verdict: still valid
evidence: item (9) fixed per the 2026-10-28 note. Checked two of the
  rest: (5) lib/explicatio.c _bassus_transiens (line 686) still copies
  the previous window's harmonia and sets only .bassus (about lines
  739-740), with no harmonia_litteram_notare for the bass; (6)
  lib/functio.c _figura (lines 298-318) still returns "42" for any
  other bass interval of a seventh chord, with no check that the bass
  is a chord tone. (7) and (10) not checked.
suggest: keep (drop item 9 from the list)
