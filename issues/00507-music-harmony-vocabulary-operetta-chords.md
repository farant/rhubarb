<!-- issue 00507 | source: tabularium 01M5R2PWPFGP47RD4CSSX043HA | written 2026-12-15 -->
# music: harmony vocabulary - augmented, added sixth (C6 vs Am7), passing dim7, ninths, modulation in functio

slug: music-harmony-vocabulary-operetta-chords
tabularium id: 01M5R2PWPFGP47RD4CSSX043HA
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-24   last event: 2026-10-28
tags: sonus, musica, harmonia, functio, novello
within: sonus: the sound system (synthesis, mixing, output) - spec in
  worktree sexta, PROPOSED (parked, status tractum [taken up])
blocked by / blocks / follows / relates to: none

## Description
Novello brainstorm 2026-10-24. Interwar operetta harmony: augmented
triads, added-sixth chords (C6 - deliberately unnamed so far, reads as
Am7: harmonia.h "sextae nondum, Franus 10-23" [no sixths yet, Fran
10-23]), diminished sevenths as passing/common-tone chords, ninths,
chromatic inner lines under a held chord. Without names, recensio /
censura [review / voice-leading checker] misread the music (as
"tertia" misread arpeggios before ...D03RH). The final-refrain key
change should show cleanly in functio [harmonic-function analysis]
output.

## Notes
- 2026-10-27: (dated 2026-10-26, worktree sexta) four planned steps
  DONE - ef4ce8cb (AcordumProprietates [chord properties] table),
  7b093767 (6, m6, add9, 9, 7b9, maj9, m9, 7sus4, 7#5; added tones must
  be held; root omission in comitatus [accompaniment]), 609746d6
  (functio pivot dominant at key changes, "G: V7:1"; Picardy reads
  neighbours in the window's key), 4b4efd4f (lilia uses sixths/ninths,
  ends Iadd6; harp bass rings; added-tone chords drop the root before
  the fifth). NOT yet covered from this wish's corpus: diminished
  sevenths as PASSING / common-tone chords (dim7 is named, but not
  analysed as a passing function), chromatic inner lines under a held
  chord. Censura still flags chromatic tones of declared chords
  (D7b9's Eb, D7's F#) -> D03TB. Left open for those.
- 2026-10-28: Modulation in functio 2026-10-27 (sexta): arrival under
  a fermata (d97a231d), new key on the line + common chord "vi=A: ii"
  (ae44723d), a peregrinatio [wandering/tonicization] study (281c6a70);
  augmented sixths It/Fr/Ger by spelling (411f8b6e). Remaining for
  43HA: passing dim7, chromatic inner lines.

## Original (Latin)
titulus: musica: vocabularium harmoniae - augmentata, sexta addita (C6 vs Am7), dim7 transiens, nonae, modulatio in functio

corpus: Novello brainstorm 2026-10-24. Interwar operetta harmony: augmented triads, added-sixth chords (C6 - deliberately unnamed so far, reads as Am7: harmonia.h 'sextae nondum, Franus 10-23'), diminished sevenths as passing/common-tone chords, ninths, chromatic inner lines under a held chord. Without names recensio/censura misread the music (like 'tertia' misread arpeggios before ...D03RH). Final-refrain key change should show cleanly in functio output.

## Audit (2026-12-15)
verdict: partly done
evidence: as the notes say, sixths, ninths, augmented sixths and
  modulation are in. lib/functio.c handles ACORDUM_DIMINUTA_SEPTIMA
  (lines 129-131) only as a dominant-function / applied chord; no
  passing or common-tone analysis of dim7 and nothing on chromatic
  inner lines was found (searched for transiens / chromat). Last
  change to lib/functio.c: ecf2b52b1, 2026-10-27.
suggest: rewrite (narrow the title to what remains: passing /
  common-tone dim7 and chromatic inner lines under a held chord)
