<!-- issue 00523 | source: tabularium 01M5XR4F0M80P7H1QWW320PE4X | written 2026-12-15 -->
# repetitio: transposed generated accompaniment notes lose the chord's spelling (E7b9 prints Ab instead of G#)

slug: transposed-accompaniment-loses-chord-spelling
tabularium id: 01M5XR4F0M80P7H1QWW320PE4X
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-27   last event: 2026-10-27
tags: sonus, carmen, repetitio, comitatus, sexta
within: (none)
blocked by / blocks / follows / relates to: (none)

## Description
Original title in English: "repetitio [repeat of a section]: GENERATED
notes (comitatus) when transposed lose the chord's letters (E7b9 -> Ab
instead of G#) - move the letters by the interval".

From the 2026-10-26 sexta review (comitatus finding 9, low). carmen.c
_frustum_iterare clears note letters for any non-octave transposition,
so the letters come from the key (header: 'litterae ex clave -
<clavis> novam auctor scribit', i.e. "letters from the key - the
author writes a new <clavis>"). For written melody that is the
documented rule; for frusta [sections] GENERATED from <acorda> [chord
declarations] (comitatus >= 0) the chord's own spelling is known - D7b9
in F repeated +2 prints E7b9's ninth as Ab where the chord spells F
(=E#?)/G#. Fix idea: for comitatus frusta, transpose the chord letters
by the interval (letter steps from the semitone count, like
acordum_legere) instead of clearing them. Probe: scratchpad
recensio/comitatus/rep1.stml. Octave repeats keep their letters since
batch 3 (S % 12 == 0).

## Notes
(none)

## Original (Latin)
titulus: repetitio: notae GENERATAE (comitatus) transpositae litteras acordi amittunt (E7b9 -> Ab pro G#) - litteras per intervallum movere

corpus: From the 2026-10-26 sexta review (comitatus finding 9, low). carmen.c _frustum_iterare clears note letters for any non-octave transposition, so letters come from the key (header: 'litterae ex clave - <clavis> novam auctor scribit'). For written melody that is the documented rule; for frusta GENERATED from <acorda> (comitatus >= 0) the chord's own spelling is known - D7b9 in F repeated +2 prints E7b9's ninth as Ab where the chord spells F (=E#?)/G#. Fix idea: for comitatus frusta transpose the chord letters by the interval (letter steps from the semitone count, like acordum_legere) instead of clearing. Probe: scratchpad recensio/comitatus/rep1.stml. Octave repeats keep letters since batch 3 (S % 12 == 0).

## Audit (2026-12-15)
verdict: still valid
evidence: lib/carmen.c _frustum_iterare (line 2111), at 2197-2199:
  "octavae litteras servant; aliter ex clave" - x.littera is cleared
  for any non-octave transposition, with no special case for comitatus
  frusta.
suggest: keep
