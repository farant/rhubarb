# sonus_qoa worklog

## 2027-01-01 - first version

Written from the published specification, version 1.1 (2026-09-27), not
from the reference C code. The golden vector in the tests was computed
by a separate decoder written from the same document in Perl, so the
encoder and the decoder are not only checked against each other.

**Limit of the format.** The largest residual step is 14336. A
full-scale white noise jumps further than that from one sample to the
next, so it comes back with only about 5 dB of signal over noise. That
is the format, not a bug here. Recordings at ordinary levels do not come
near it. The test thresholds for noise and square waves are set with
this in mind.

**Scale search.** The encoder tries all 16 scales for every slice and
keeps the one with the least squared error. The sum also carries a
penalty once the predictor weights grow large (limit 2303, shift 18):
without it the weights can run away on loud, tonal material and a whole
stretch turns to noise.

**A bug worth remembering.** A slice is built in two 32-bit halves. The
four scale bits must start in the LOW half, because the twenty residuals
then push them up into the high half. Starting them in the high half
shifts them out completely: every slice then decodes with scale 0 and
the signal over noise goes negative.

**Very quiet recordings.** QOA stores 16 bits, like a CD. A recording
that is later amplified a lot (nox_hiemis, about 100 times) should be
raised to a normal peak first: `bin/qoa IN OUT.qoa -apex 0.9`. The
ambient sound player levels its files itself, so the loudness in the
game does not change.

## 2027-01-01 - checked and measured

- ffmpeg's own QOA decoder and this one give the same samples, bit for
  bit, for all 22 recordings of the overworld (files written by this
  encoder).
- The 22 recordings cut to the part the overworld reads (45 s loops,
  120 s voices), mono: about 20 MB at 48 kHz, 10.3 MB at 24 kHz. The
  originals are 648 MB.
- Decoding: 45 s of mono in 9.8 ms on the Mac mini, about 4600 times
  faster than it plays. Encoding the same: 62 ms.
- Loading the 16 loops through sonus_ambiens_circulum_legere, files in
  the disk cache: cut WAV 887 ms, QOA 568 ms. The gain is that the QOA
  files are already at 48 kHz; where the WAV was too, QOA costs about
  4 ms more per loop.
- Signal over noise: 17 to 46 dB. Lowest: nox_hiemis 17 (21 after
  -apex), frondes 22, folia_cadentia 23. These are wind and leaves,
  where the noise hides under the sound itself.

## 2027-01-01 - the overworld uses it

Fran heard practically no difference in the blind test and said go, with
the originals kept. `tools/soni_comprimere.sh` writes FONS.qoa beside
FONS.wav; the games take the QOA first.

Compared through the game's own loader: same loop lengths, same number
of voices, 23 to 49 dB signal over noise, except nox_hiemis 17. That one
is so quiet that the game's amplification reaches its limit of 100.
Raised to peak 0.9 like the others it came out about 15 dB louder than
the original, so it keeps its own level.

Hidden run of the overworld on the Mac mini with a folder that had no
WAV: 22 of 22 sounds found, loops at the same loudness as from the WAV.
