<!-- issue 00610 | source: tabularium 01M7JKX7RJFKZT5VX6J5NPE98M | written 2026-12-15 -->
# auris: Claude sees sound - fourier, WAV reading, loudness, auris_metiri, report, picture, auditio -inspicere

slug: auris-claude-sees-sound-arc
tabularium id: 01M7JKX7RJFKZT5VX6J5NPE98M
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-11-16   last event: 2026-11-16
tags: auris, sonus, sexta
within: none
blocked by / blocks / follows / relates to:
  contains (its children):
  - auris T1: headers fourier.h and WAV reading (sonus_wav.h) - perfectum (done)
  - auris T2: fourier implementation - perfectum (done)
  - auris T3: WAV reading implementation - perfectum (done)
  - auris T4: headers sonoritas, auris, auris_relatio, auris_pictura - perfectum (done)
  - auris T5: sonoritas (loudness) implementation (BS.1770, EBU 3341/3342) - perfectum (done)
  - auris T6: auris_metiri I (level, envelope, bands, shape, onsets, faults, stereo, spectrogram) - perfectum (done)
  - auris T7: auris_metiri II (pitch by YIN, partials, chroma) - perfectum (done)
  - auris T8: auris_relatio (report, JSON, compare) - perfectum (done)
  - auris T9: auris_pictura (Mandata + PNG) - perfectum (done)
  - auris T10: auditio -inspicere (-imago, -json, -conferre, -circulus, -wav) - perfectum (done)
  - auris T11: pinned presets and blind test - perfectum (done)
  - auris: measurements for the close pairs of the blind test - apertum (open)
  - note: "cantus/mixtura: single spikes +0.47 in the render (auris found the crackle)" (nota)

## Description
auris arc [the "ear" project], steps I-II (spec
project-specs/auris-spec.md, plan project-specs/auris-plan.md, in
sexta [the sixth worktree]; Fran approved 2026-11-16). Tasks T1-T11
within. Later steps of the arc (D1): III song against score, IV
vocabulary + roughness, V matching a sound, VI a side in the vicus
[the village].

Signature: Opus 5.5.

## Notes
(none)

## Original (Latin)
titulus: auris: Claudius sonum videt - fourier, lectio WAV, sonoritas, auris_metiri, relatio, pictura, auditio -inspicere

corpus: Arcus auris gradus I-II (spec project-specs/auris-spec.md, planum project-specs/auris-plan.md, in sexta; Franus probavit 2026-11-16). Opera T1-T11 intra. Gradus posteriores arcus (D1): III carmen contra partituram, IV vocabularium + asperitas, V sonum aequare, VI latus in vico.

## Audit (2026-12-15)
verdict: already done (steps I-II), still parked for later steps
evidence: all eleven tasks T1-T11 inside it are perfectum (per its
  links); lib/auris.c, auris_pictura.c, auris_relatio.c exist; git
  log shows T6, T7, T9, T10 commits on 2026-11-16 and a final review
  4bbd67e1f on 2026-11-17. The only open child is the wanted
  measurements ticket 01M7K9EX (still valid). Later arc steps III-VI
  have no tickets of their own here.
suggest: close (steps I-II done), with the open measurements ticket
  and steps III-VI moved to a new park, or keep parked as the arc's
  home - Fran's call
