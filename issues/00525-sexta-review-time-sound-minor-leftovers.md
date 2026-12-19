<!-- issue 00525 | source: tabularium 01M5XR6T5QPA2Q4YYHB6XVKVYN | written 2026-12-15 -->
# sexta review (time/sound): remaining minor faults - s64 overflow, extreme agogics UB, false TACET, '@title|t', held concentus, rounding drift

slug: sexta-review-time-sound-minor-leftovers
tabularium id: 01M5XR6T5QPA2Q4YYHB6XVKVYN
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-27   last event: 2026-10-27
tags: sonus, cantus, cantor, carmen, auscultatio, recensio-sextae
within: sound: the sound system (synthesis, mixing, output) - spec in the sexta worktree, PROPOSED (parcum, tractum = being worked)

## Description
Original title in English: "sexta review (time/sound): remaining minor
items - s64 overflow far out, extreme agogics UB, TACET with long
notes, 't' after @titulus|, concentus holding after mute, rounding
errors".

From the 2026-10-26 sexta review (time/sound reviewer; probes in the
session scratchpad recensio/tempus/; the ASan harness asan/harness.c
builds lib/carmen.c with -Dpiscina_allocare=sonda_allocare - rebuild
libr.a from current objects before reuse). Fixed: agogica [tempo
shaping] overflow (2effaef4), three glide/dynamics loudness bugs
(ba7ff8a7). OPEN:
(5) cantus.c _quadra_segmenti: 2*dp*48000*240*1000 overflows s64 past
~4e8 pulses (~104k bars of 4/4; the parser allows mensura 999000):
mensura 200000 -> negative quadrum [frame count]. Pre-reduce
(48000*240*1000/3840 = 3e6) or cap.
(6) carmen.c _gradum_addere: weights only checked > 0; agogica '1000
0.001' -> 6e10 float -> u32 (UBSan). Clamp or bound the normalised
weights (0.1..10).
(7) auscultatio [the listening check] _sonat uses written length: long
tied harp/cembalo notes -> false 'TACET 2-6' (silent bars 2-6). Count
onsets (or the first N ms).
(8) carmen _tempus_in_textu skips '@titulus' up to the next SPACE, but
cantus ends titles at a non-[A-Za-z0-9_]: '@tonus|t60' silently drops
t60. Use cantus's character class.
(9) LATENT: concentus_quiescere closes while a cantor [voice player]
holds (tenentes stays 1; the cantor never reaches finis) - a stale
hold if a concentus [ensemble/mixer] is ever shared. cantor_agere:
!concentus_apertum -> cantor_sistere.
(10) agogica drift of +10 ms over 18.5 min (each beat segment rounded
separately); the header claims 'sine errore cumulato' (without
cumulative error). Accumulate exact time and round absolute frames -
or soften the header.
Minor: census.limitata never reset per census; '&'/'/' after '|' or
'o N' accepted (post_notam not cleared).

## Notes
(none)

## Original (Latin)
titulus: recensio sextae (tempus/sonus): reliqua minora - s64 overflow longe, agogica extrema UB, TACET notis longis, 't' post @titulus|, concentus tenere post mutum, errores rotundandi

corpus: From the 2026-10-26 sexta review (time/sound reviewer; probes in session scratchpad recensio/tempus/, ASan harness asan/harness.c builds lib/carmen.c with -Dpiscina_allocare=sonda_allocare - rebuild libr.a from current objects before reuse). Fixed: agogica overflow (2effaef4), three glide/dynamics loudness bugs (ba7ff8a7). OPEN:
(5) cantus.c _quadra_segmenti: 2*dp*48000*240*1000 overflows s64 past ~4e8 pulses (~104k bars 4/4; parser allows mensura 999000): mensura 200000 -> negative quadrum. Pre-reduce (48000*240*1000/3840 = 3e6) or cap.
(6) carmen.c _gradum_addere: weights only checked > 0, agogica '1000 0.001' -> 6e10 float -> u32 (UBSan). Clamp or bound normalised weights (0.1..10).
(7) auscultatio _sonat uses written length: long tied harp/cembalo notes -> false 'TACET 2-6'. Count onsets (or first N ms).
(8) carmen _tempus_in_textu skips '@titulus' to the next SPACE but cantus ends titles at non-[A-Za-z0-9_]: '@tonus|t60' silently drops t60. Use cantus's character class.
(9) LATENT: concentus_quiescere closes while a cantor holds (tenentes stays 1; cantor never reaches finis) - stale hold if a concentus is ever shared. cantor_agere: !concentus_apertum -> cantor_sistere.
(10) agogica drift +10 ms over 18.5 min (each beat segment rounded separately); header claims 'sine errore cumulato'. Accumulate exact time, round absolute frames - or soften the header.
Minor: census.limitata never reset per census; '&'/'/' after '|' or 'o N' accepted (post_notam not cleared).

## Audit (2026-12-15)
verdict: still valid
evidence: (5) lib/cantus.c _quadra_segmenti (lines 212-223) still
  multiplies pulsus * SONUS_FREQUENTIA * CANTUS_SECUNDAE_INTEGRAE * M in
  s64 with no pre-reduction or cap; (8) lib/carmen.c _tempus_in_textu
  (~line 480-482) still skips '@' titles up to the next ' ' only. The
  other items were not checked.
suggest: keep
