<!-- issue 00528 | source: tabularium 01M5XS1P14XE8A9PSN6Z37ERWF | written 2026-12-15 -->
# Findings from composing chiptune/SNES pieces (10-27): colour sevenths flagged, chordal parts read as lines, alternating bass, Q on chord change, big chords from melody, minor gaps

slug: findings-from-composing-chiptune-pieces
tabularium id: 01M5XS1P14XE8A9PSN6Z37ERWF
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-27   last event: 2026-10-27
tags: sonus, musica, componere, explicatio, censura, comitatus, chiptune
within: sound: the sound system (synthesis, mixing, output) - spec in the sexta worktree, PROPOSED (parcum, tractum = being worked)

## Description
Original title in English: "findings from composing (chiptune/SNES,
10-27): censura condemns colour sevenths, a chord part is read as a
line, alternating bass = inversions, Q on a new chord, big chords
swallow the melody, minor items".

Found while composing three scratch pieces (campus overworld D->E,
oppidum SNES town ballad in F, proelium chip battle in Em) in the
session scratchpad opus/ (gen.py gen2.py gen3.py -> opus*.stml).
(1) censura [the rule checker] 'septima non resoluta' (unresolved
seventh) fires on every maj7/m7 colour seventh of DECLARED chords in
generated pad/harp: 49/49 warnings in oppidum, drowning the useful
ones. Needs declared-harmony + style awareness -> D03TB (…D03TB) plus
a style/regulae [rules] knob per song (classical vs jazz-pop sevenths).
(2) explicatio [harmonic analysis] shapes each note by the
previous/next note IN ITS PART; a chordal part (comitatus '[1 2 3 4]'
pad, any written block chords) is not a line - its neighbours are
other chord members, so chord tones become 'passing' and windows go
unnamed (oppidum bar 4: C7sus4->C7 over a held C reads '?'; muting the
pad -> C7). Separate the voices inside a part (voice index for
generated parts, nearest pitch for written chords).
(3) windows split on every bass change: an alternating root-fifth
bass (comitatus 'B:2 Q:2') reads every bar as I then I64/IM43, and the
F6 final over C as 'Dm7/C' -> 'vi42'. Consider: bass arpeggiation
within a bar keeps the chord (the window's bass = lowest/first, or the
declared harmony when present).
(4) comitatus 'Q' on a gradus [step] where the chord CHANGES plays the
new chord's fifth - Gm7 | C9 at beat 3 gives G again, the bass holds G
all bar, the window can't be named. Q on a new chord should probably
be B (root).
(5) big chords assemble from the melody: D triad + passing G and B in
the melody -> 'Gmaj9/D' (IIIM9, proelium bar 7). The held-tone rule
checks only ADDED tones; the root/third of the bigger reading come from
candidates. Prefer readings whose root and third are held
(non-candidate), or penalise names whose core needs candidate notes.
(6) minor: songs cannot define their own '@' percussion (only the 9
sonitus [sound] presets; chip drums = fragor/passus/susurrus);
comitatus has no octave-bass voice (NES octave bass written by hand);
MML has no repeat construct (wrote a generator); repetitio collides
with through-written parts unless partes= is given (the error names
pars ''); recensio [review] shows a percussion part as 'notae 0 -..-'.
Worked well: pulse duty cycles as instrument data, comitatus 16th
arpeggios voice-leading between inversions, key-change analysis (D ->
E direct, no false pivot), sus4->3 and Picardy endings, triplets,
glides incl. octave slide, tempo ramp into a fermata, recensio levels
for balancing.

## Notes
- 2026-10-27: Progress 2026-10-27 (declared-intent plan, Fran approved
  each step): #1 colour sevenths - DONE: 2b (declared chord tones pass
  clavis [the key check]) + step 3 styles as data (d6cab3a5
  censura_carminis_forma / septimae_liberae; carmina.stml stylus
  popularis): oppidum 58 -> 1 warning, the remaining one a real
  declared-vs-heard disagreement. #2 chordal part as one line - DONE
  step 1 (1527b3ed CarmenNota.vox + .acordi). #3 alternating bass and
  #5 big chords from melody - DONE where <acorda> is declared (2a
  b2e25889); for UNDECLARED music still open = step 4 (bass
  arpeggiation within a held chord; root/third of a reading must not
  come from candidates). #4 'Q' on a chord change mid-bar - OPEN. #6
  minors - OPEN. Also noticed: comitatus matches voices by rank (G7 ->
  C seventh moves up, not down); a written bass part does not count
  toward bassus_sonat.
- 2026-10-27: Step 4 b0500ea4 - #3 and #5 now also handled for
  UNDECLARED music (a bass leap to a sounding class with only the bass
  starting keeps the window; a bigger reading whose root/third come
  only from candidates is rejected when the held notes already form a
  complete chord). Remaining open here: #4 comitatus 'Q' on a mid-bar
  chord change, #6 minors (custom percussion sounds, octave-bass figure
  voice, MML repeats, repetitio vs through-written parts, recensio
  percussion 'notae 0'), plus comitatus rank voice-matching (G7->C
  seventh up) and a written bass not counting for bassus_sonat.

## Original (Latin)
titulus: componendo inventa (chiptune/SNES, 10-27): censura septimas colorum damnat, pars acordorum ut linea legitur, bassus alternans = inversiones, Q in acordo novo, acorda magna melodiam devorant, minora

corpus: Found composing three scratch pieces (campus overworld D->E, oppidum SNES town ballad F, proelium chip battle Em) in the session scratchpad opus/ (gen.py gen2.py gen3.py -> opus*.stml).
(1) censura 'septima non resoluta' fires on every maj7/m7 colour seventh of DECLARED chords in generated pad/harp: 49/49 monita in oppidum, drowning the useful ones. Needs declared-harmony + style awareness -> D03TB (…D03TB) plus a style/regulae knob per song (classical vs jazz-pop sevenths).
(2) explicatio shapes each note by the prior/next note IN ITS PART; a chordal part (comitatus '[1 2 3 4]' pad, any written block chords) is not a line - neighbours are other chord members, so chord tones become 'passing' and windows go unnamed (oppidum bar 4: C7sus4->C7 over held C reads '?'; muting the pad -> C7). Separate voices inside a part (voice index for generated parts, nearest-pitch for written chords).
(3) windows split on every bass change: alternating root-fifth bass (comitatus 'B:2 Q:2') reads every bar as I then I64/IM43, and the F6 final over C as 'Dm7/C' -> 'vi42'. Consider: bass arpeggiation within a bar keeps the chord (bass of the window = lowest/first, or declared harmony when present).
(4) comitatus 'Q' on a gradus where the chord CHANGES plays the new chord's fifth - Gm7 | C9 at beat 3 gives G again, the bass holds G all bar, the window can't be named. Q on a new chord should probably be B (root).
(5) big chords assemble from melody: D triad + passing G and B in the melody -> 'Gmaj9/D' (IIIM9, proelium bar 7). The held-tone rule checks only ADDED tones; the root/third of the bigger reading come from candidates. Prefer readings whose root and third are held (non-candidate), or penalise names whose core needs candidate notes.
(6) minor: songs cannot define their own '@' percussion (only the 9 sonitus presets; chip drums = fragor/passus/susurrus); comitatus has no octave-bass voice (NES octave bass written by hand); MML has no repeat construct (wrote a generator); repetitio collides with through-written parts unless partes= is given (error names pars ''); recensio shows a percussion part as 'notae 0 -..-'.
Worked well: pulse duty cycles as instrument data, comitatus 16th arpeggios voice-leading between inversions, key-change analysis (D -> E direct, no false pivot), sus4->3 and Picardy endings, triplets, glides incl. octave slide, tempo ramp into fermata, recensio levels for balancing.

## Audit (2026-12-15)
verdict: partly done
evidence: #1, #2, #3, #5 done per the 2026-10-27 notes. Remaining:
  #4 - lib/comitatus.worklog.md:24 still describes Q as taken from the
  chord sounding just before the step; #6 - include/cantus.h shows no
  MML repeat construct; comitatus voices are B/Q/T/A/1..9
  (lib/comitatus.c:275), no octave-bass voice. Rank voice-matching and
  bassus_sonat not checked.
suggest: rewrite: shrink to the open items (#4, #6 minors, rank
  voice-matching, written bass vs bassus_sonat)
