<!-- issue 00612 | source: tabularium 01M7K9EX32C22HC68SW0BFK8SG | written 2026-12-15 -->
# auris: measurements for the close pairs of the blind test - noise in the body, decay time, grain density, noise/tone ratio at the onset

slug: auris-measures-for-blind-test-pairs
tabularium id: 01M7K9EX32C22HC68SW0BFK8SG
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-11-16   last event: 2026-11-16
tags: auris, caecum, mensurae, arcus-gradus-4
anchored to: tools/auris_caecum.sh, lib/auris.c
within: auris: Claude sees sound - fourier, WAV reading, loudness, auris_metiri, report, picture, auditio -inspicere (parcatum: parked)
blocked by / blocks / follows / relates to: none

## Description
Blind test of auris T11 (2026-11-16): 17/17 correct, but a fresh
agent named these pairs as decided on thin margins. Each comes with
the measurement it said would settle it.

(1) fragor vs tympanum_grave [crash vs low drum]: same downward glide
(about 110 to 60 Hz), all energy in the low band; split only on
length and depth. Wanted: a noise or broadband share in the body
after the attack, and an explicit decay time constant (tau, or T60 of
the envelope).

(2) cymbalum_clausum / cymbalum_pedis / quassatio [closed hi-hat /
pedal hi-hat / shaker], and scopae vs quassatio [brushes vs shaker]:
short bright noise; split on centroid and attack shape. Wanted: an
envelope per band, and a grain or micro-onset density inside one
event (a shaker = many sub-onsets).

(3) baculum vs punctum [stick vs dot]: both read as pitched blips.
Wanted: a noise-to-tone ratio of the onset transient against the
body.

(4) crepitus vs rivus [crackle vs stream]: split on onset count (45
against 1) and crest. Wanted: event rate and regularity (pops per
second, inter-onset spread).

These feed arc step 4 (vocabulary and roughness) and step 5 (matching
a sound). Key and reports: scratchpad caecum/ (seed 1); harness
tools/auris_caecum.sh.

Signature: Opus 5.5.

## Notes
(none)

## Original (Latin)
titulus: auris: mensurae pro paribus vicinis probationis caecae - strepitus in corpore, tempus lapsus, granorum densitas, ratio strepitus/toni ad initium

corpus: Blind test of auris T11 (2026-11-16): 17/17 correct, but a fresh agent named these pairs as decided on thin margins. Each comes with the measurement it said would settle it.
(1) fragor vs tympanum_grave: same downward glide (about 110 to 60 Hz), all energy in grave; split only on length and depth. Wanted: a noise or broadband share in the body after the attack, and an explicit decay time constant (tau, or T60 of the envelope).
(2) cymbalum_clausum / cymbalum_pedis / quassatio, and scopae vs quassatio: short bright noise; split on centroid and attack shape. Wanted: an envelope per band, and a grain or micro-onset density inside one event (a shaker = many sub-onsets).
(3) baculum vs punctum: both read as pitched blips. Wanted: a noise-to-tone ratio of the onset transient against the body.
(4) crepitus vs rivus: split on onset count (45 against 1) and crest. Wanted: event rate and regularity (pops per second, inter-onset spread).
These feed arc step 4 (vocabulary and roughness) and step 5 (matching a sound). Key and reports: scratchpad caecum/ (semen 1); harness tools/auris_caecum.sh.

## Audit (2026-12-15)
verdict: still valid
evidence: include/auris.h:27-60 lists the measurements; it has decay
  to -20 and -60 dB below peak (lapsus_viginti, lapsus_sexaginta),
  but these were already there at T6 (git log -S finds them in
  d387e8d50, 2026-11-16, before this ticket). Not found: a noise share
  in the body after the attack, an envelope per band, a micro-onset
  or grain density, a noise-to-tone ratio of the onset, an event rate
  or inter-onset spread. Last change to lib/auris.c is 90291789d
  (2026-11-18, crackle fix), unrelated.
suggest: keep (perhaps note that T60-like decay already exists as
  lapsus_sexaginta, so item 1 needs only the noise share and tau)
