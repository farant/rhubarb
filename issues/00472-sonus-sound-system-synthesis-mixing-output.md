<!-- issue 00472 | source: tabularium 01M5DQ045E5YYNXBEV9MGB28WA | written 2026-12-15 -->
# sonus: a sound system (synthesis, mixing, output) - spec in sexta

slug: sonus-sound-system-synthesis-mixing-output
tabularium id: 01M5DQ045E5YYNXBEV9MGB28WA
kind: parked work
status: tractum (being worked on)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-20   last event: 2026-10-21
tags: sonus, sexta, audio, arcade
anchored to: project-specs/sonus-spec.md
answered by:
  - note: sonus S1-S3 + silva stringification in main (ff a1a2d8ad)
  - Claude sends notification melodies into vicus (melodies per
    context) (wanted, done)
contains (64 tickets are recorded as within this one):
  - a decision: sonus: atomics without C11 - circulus (an SPSC ring,
    pure C89) over atomus (two ordering functions per compiler)
  - 33 wanted, done (music analysis and censura [the music checker]
    rules, new instruments and presets, stereo and reverb, sung text,
    MusicXML reader, comping figures, tempo maps and more)
  - 16 wanted, open:
    - musica: an edit shows the censura findings it creates or removes
    - musica: edit part attributes (gain, instrument, mute) through
      auditio, not by hand
    - musica: clean MML text - remove redundant state commands after
      many edits
    - musica: harmony vocabulary - augmented, added sixth (C6 vs Am7),
      passing dim7, ninths, modulation in functio
    - auditio (and the music tools): warn if the binary is older than
      the libraries it links
    - cantus: relative octave in MML (as LilyPond relative), '<' '>'
      correct it
    - musica: freeze the accompaniment into a written fragment so
      single bars can be edited by hand
    - sonus: organ stops - 16' pedal (octave below) for the bass, 4'
      brightness
    - sonus: ride cymbal with a metallic ping over the wave
    - censura: range per part (pars ambitus="60..79"; SATB defaults in
      the chorale style)
    - carmen: augmented sixth declared in chords (F+6 or written
      spelling)
    - censura: warn of an undeclared modulation (cadence in another
      key without a key signature)
    - auditio: compare a whole book (-carmina -conferre dir: analysis
      lines and censura of all songs before/after)
    - auditio: -liber several (a study song beside the house book
      without copying carmina.stml)
    - auditio: the book's songs as a playlist (all in order, shuffled,
      style filter; Ctrl-C next)
    - musica: censura of modal polyphony - musica ficta (cadential
      leading tones, Picardy third in a mode) and the final per voice
  - 6 parked work, parked: four review leftovers of sexta (harmony;
    tempo/sound; accompaniment; tests without a discriminating case),
    the chiptune/SNES composing findings (10-27), and tools/auditio.c
    with ~10 pre-existing lines over 72 columns
  - 5 parked work, closed; 1 'desiderium' (censura: warn 'repeat
    without chords' when the source section has <acorda>)

## Description

sonus [sound]: a sound system (synthesis, mixing, output) - spec in
sexta [the sixth worktree], PROPOSED.

Sound system designed 2026-10-20 in ../rhubarb-sexta:
project-specs/sonus-spec.md (not yet approved). Pure core (sonus
primitives, sonitus sfx voice, tibia instruments, mixtura mixer, cantus
sequencer) + one quarantined real-time thread behind auditus.h
(AudioUnit callback, two SPSC rings) - the house's single thread
exception, approved in principle by Fran. Commands scheduled in frames
(determinism: offline render == live). Consumers: Claude notification
sounds in vicus [the house terminal/pane host] replacing the afplay
hooks in ~/.claude/settings.json (muteable), a theremin pane, the
arcade (Tetris-like first), UI sounds, later sound-design/music panes.
Reference: ../solarium synth/mixer/reverb/wav/platform_audio. Open
questions in spec §X (names, patch format, mute granularity,
sounds-only-while-vicus-runs, 48k f32, S4/S5 order).

## Notes

- 2026-10-21 (for 10-20): spec approved by Fran (names sealed, §X). S1a
  COMMITTED in sexta c82e8073: include/sonus.h + lib/sonus.c (DDS wave,
  ADSR envelope, one-pole filter, hold, decimation, pitch), probatio_sonus
  88 assertions, 10 red plants. 7 gates healthy; aedilis deferred to the
  merge. Next: S1b sonitus (header to be shown to Fran), then a WAV
  writer via filum [the house file library] + a listening tool.
- 2026-10-21 (for 10-20): S1b COMMITTED cde98ce4 (sonitus: 20 sfxr
  parameters + offsetof schema, one voice path, 8 presets with Latin
  names after solarium's, no seam; 53 assertions, 10 red plants + 1
  probe correctly green). Next S1c: WAV writer via filum + a listening
  tool (preset -> .wav, afplay).
- 2026-10-21 (for 10-20): S1 COMPLETE. S1c committed 80d17acd
  (sonus_wav: pure encode + write via filum, 16-bit little-endian PCM,
  gold computed by hand, 5 red plants; tools/auditio.c via aedilis,
  afplay). Fran listened to all 8 presets: 'those all sound good!'.
  Merge gates deferred: aedilis, oratio. Next S2: offline mixing
  (voices, handles, routes, scheduled commands, ramps, messages).
- 2026-10-21 (for 10-20): S2 COMMITTED 4e56ab2b (offline mixing:
  Mixtura + MixturaRector, commands scheduled in frames, fixed groups,
  ramps, constant-power panning, messages VOX_FINITA/CENSUS [voice
  finished / census]; 79 assertions, 13 red plants). A name changed
  after approval: FINIS_SISTITA -> FINIS_IUSSU. Next S3: atomus +
  circulus (SPSC) + macOS auditus (AudioUnit) - first teach silva
  __atomic (or an exemption), spec X.7.
- 2026-10-21: silva 96df46f3 (postulata_atomica.h: the compiler surface
  through a postulate header; code 85 does not count '__' names) and
  S3a 8375a1ea (atomus + circulus; a two-process test via mmap
  MAP_SHARED + fork, without threads; the 'bare atomus' probe RED on
  Apple Silicon - reordering measured). Full silva gate (merge level)
  55/56: arbor_plagula lib/sonitus.c stringification - park ...YR99SJ1,
  to be fixed BEFORE the merge (Fran 10-21). Next S3b: macOS auditus
  (AudioUnit) + a smoke tool.
- 2026-10-21: S3 COMPLETE. S3b committed 8c5477bf (macOS auditus via
  AudioUnit DefaultOutput; posix stub; smoke: latency 15.2 ms, 8/8
  voices, nothing late/lost, 0.04 s CPU for 2.8 s). Fran by ear: 'it
  works!'. Next: S4 notification sounds in vicus (master + notification
  mute), then S5 theremin. Before the merge: park ...YR99SJ1 (silva
  stringification).
- 2026-10-21: merge blocker ...YR99SJ1 (silva stringification) RESOLVED
  a1b658d4. Next: S4 (notification sounds in vicus) - or merge sexta
  into main first (fusio_probare [merge check], ask Fran before the
  fast-forward).

## Original (Latin)

titulus: sonus: systema soni (synthesis, mixtura, exitus) - spec in sexta, PROPOSITUM

corpus: Sound system designed 2026-10-20 in ../rhubarb-sexta: project-specs/sonus-spec.md (not yet approved). Pure core (sonus primitives, sonitus sfx voice, tibia instruments, mixtura mixer, cantus sequencer) + one quarantined real-time thread behind auditus.h (AudioUnit callback, two SPSC rings) - the house's single thread exception, approved in principle by Fran. Commands scheduled in frames (determinism: offline render == live). Consumers: Claude notification sounds in vicus replacing the afplay hooks in ~/.claude/settings.json (muteable), a theremin pane, the arcade (Tetris-like first), UI sounds, later sound-design/music panes. Reference: ../solarium synth/mixer/reverb/wav/platform_audio. Open questions in spec §X (names, patch format, mute granularity, sounds-only-while-vicus-runs, 48k f32, S4/S5 order).

## Audit (2026-12-15)
verdict: already done (the system itself; follow-on wishes remain)
evidence: in main at dd41b2c2e: include/sonus.h, sonitus.h,
  sonus_wav.h, mixtura.h, atomus.h, circulus.h, auditus.h, cantus.h,
  tibia.h, concentus_auditus.h, vicus_sonus*.h; theremin as
  include/aetherophonum.h + lib/aetherophonum.c. Linked note 'sonus
  S1-S3 + silva stringificatio in main (ff a1a2d8ad)' and the S4 wish
  (notification melodies in vicus) is impletum [done]. 16 child wishes
  remain open (listed above).
suggest: close; the open children stand on their own.
